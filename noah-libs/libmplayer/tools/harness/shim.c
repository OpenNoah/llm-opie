/*
 * shim.c: LD_PRELOAD for running libmplayer.so under qemu-user deterministically
 * (see README.md). Environment: MPH_LOG (log file), MPH_PCM (PCM output), MPH_DUMPEVERY
 * (dump every Nth changed frame as frameNNNN.rgb565 in the current directory),
 * MPH_STALL (seconds without virtual time progress before the run is ended, default 20),
 * MPH_WATCH (log a PC sample every second after N seconds, for hangs), MPH_FBGUARD (an
 * inaccessible page after the frame buffer: writes past its end fault and are logged).
 *
 * - /dev/fb0: a 320x240 RGB565 frame buffer backed by a temp file in the current
 *   directory (mmap works natively).
 * - /dev/sound/dsp, /dev/dsp: OSS emulation; written PCM goes to $MPH_PCM; the device
 *   drains at rate*channels*2 bytes per virtual second, buffer 8 x 4096 bytes.
 * - /dev/mixer, /dev/sound/mixer: accept everything, log volume writes.
 * - virtual clock: gettimeofday/time return it; usleep/nanosleep advance it (no real
 *   sleep), and so does every gettimeofday call (10 us).
 * - threads: the device glibc has LinuxThreads, which hangs under qemu-user; the
 *   application and libmplayer's playback thread run as two coroutines instead (see
 *   below), switching deterministically in virtual time.
 * - at every virtual sleep, the frame buffer is hashed; a changed hash is logged
 *   ("F <vtime_us> <hash>") and every $MPH_DUMPEVERY-th changed frame is dumped.
 * - crash signals, exit() and frees that glibc would reject are logged with the caller
 *   (library + offset); a stall (glibc's abort hangs in LinuxThreads) ends the run.
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>
#include <errno.h>
#include <pthread.h>
#include <sys/time.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <sys/soundcard.h>
#include <linux/fb.h>
#include <setjmp.h>
#include <stdint.h>

#define W 320
#define H 240
#define BUFSZ (8 * 4096)

static pthread_t main_thread;
static FILE *logf_, *pcmf;
static unsigned long long vclock = 1000000000ULL;   /* us */
static int fb_fd = -1, dsp_fd = -1, mix_fd = -1, mix2_fd = -1;
static unsigned char *fb_mem;
static unsigned int last_hash;
static int frames, dump_every;
static int rate = 44100, chans = 2, fmt = AFMT_S16_LE;
static double level;                 /* bytes in the emulated device buffer */
static unsigned long long level_t;   /* vclock of last level update */
static unsigned long long pcm_total;
static unsigned int pcm_hash = 2166136261u;
static pthread_mutex_t mu = PTHREAD_MUTEX_INITIALIZER;

static int (*r_open)(const char *, int, ...);
static int (*r_close)(int);
static ssize_t (*r_write)(int, const void *, size_t);
static int (*r_ioctl)(int, unsigned long, ...);
static void *(*r_mmap)(void *, size_t, int, int, int, off_t);
static int (*r_usleep)(useconds_t);

void mph_report(void);
static void init(void) __attribute__((constructor));
static void init(void)
{
    const char *s;
    main_thread = pthread_self();
    r_open = dlsym(RTLD_NEXT, "open");
    r_close = dlsym(RTLD_NEXT, "close");
    r_write = dlsym(RTLD_NEXT, "write");
    r_ioctl = dlsym(RTLD_NEXT, "ioctl");
    r_mmap = dlsym(RTLD_NEXT, "mmap");
    r_usleep = dlsym(RTLD_NEXT, "usleep");
    logf_ = fopen((s = getenv("MPH_LOG")) ? s : "/dev/null", "w");
    pcmf = fopen((s = getenv("MPH_PCM")) ? s : "/dev/null", "w");
    dump_every = (s = getenv("MPH_DUMPEVERY")) ? atoi(s) : 0;
    setvbuf(logf_, NULL, _IOLBF, 0);
    {
        void mph_watch(void);
        mph_watch();
    }
}

static void lg(const char *f, ...)
{
    va_list ap;
    if (!logf_) {               /* before init: stderr */
        va_start(ap, f);
        vfprintf(stderr, f, ap);
        va_end(ap);
        return;
    }
    va_start(ap, f);
    fprintf(logf_, "%llu ", vclock - 1000000000ULL);
    vfprintf(logf_, f, ap);
    va_end(ap);
}

static unsigned int fnv(const unsigned char *p, size_t n, unsigned int h)
{
    while (n--) { h ^= *p++; h *= 16777619u; }
    return h;
}

static void drain(void)
{
    double bps = (double)rate * chans * 2;
    level -= (vclock - level_t) * bps / 1e6;
    if (level < 0) level = 0;
    level_t = vclock;
}

static void check_frame(void)
{
    unsigned int h;
    if (!fb_mem) return;
    h = fnv(fb_mem, W * H * 2, 2166136261u);
    if (h != last_hash) {
        last_hash = h;
        frames++;
        lg("F %08x\n", h);
        if (dump_every && frames % dump_every == 0) {
            char n[64]; FILE *f;
            snprintf(n, sizeof n, "frame%04d.rgb565", frames);
            if ((f = fopen(n, "w"))) { fwrite(fb_mem, 1, W * H * 2, f); fclose(f); }
        }
    }
}

static void vsleep(unsigned long long us)
{
    pthread_mutex_lock(&mu);
    check_frame();
    vclock += us;
    pthread_mutex_unlock(&mu);
}

/* ---- coroutines: the application ("main") and libmplayer's playback thread ("play").
   A second stack is made with sigaltstack + a signal handler that setjmps (the
   device glibc has no working ucontext). Switch points: sleeps of either side, and
   gettimeofday of the playback side once the clock has passed main's wake-up time. */
#include <signal.h>
static jmp_buf main_jb, play_jb;
static int play_state;            /* 0 none, 1 runnable, 2 finished */
static int cur_play;              /* 1 while the playback coroutine runs */
static unsigned long long main_wake;
static void *(*play_fn)(void *);
static void *play_arg;

static void to_play(void)
{
    if (!_setjmp(main_jb)) { cur_play = 1; _longjmp(play_jb, 1); }
    cur_play = 0;
}

static void to_main(void)
{
    if (!_setjmp(play_jb)) { cur_play = 0; _longjmp(main_jb, 1); }
    cur_play = 1;
}

static void play_entry(void)
{
    lg("thread run\n");
    play_fn(play_arg);
    pthread_exit(NULL);
}

static void tramp(int sig)
{
    if (!_setjmp(play_jb))
        return;
    play_entry();
}

static void make_play_stack(void)
{
    stack_t ss, oss;
    struct sigaction sa, osa;
    sigset_t m, om;
    ss.ss_sp = malloc(8 << 20);
    ss.ss_size = 8 << 20;
    ss.ss_flags = 0;
    sigaltstack(&ss, &oss);
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = tramp;
    sa.sa_flags = SA_ONSTACK;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGUSR2, &sa, &osa);
    sigemptyset(&m); sigaddset(&m, SIGUSR2);
    sigprocmask(SIG_UNBLOCK, &m, &om);
    raise(SIGUSR2);
    sigprocmask(SIG_SETMASK, &om, NULL);
    sigaction(SIGUSR2, &osa, NULL);
    ss.ss_flags = SS_DISABLE;
    sigaltstack(&ss, NULL);
}

int usleep(useconds_t us)
{
    vsleep(0);
    if (cur_play) {
        /* playback sleeps: main runs if it is due before the playback wakes */
        unsigned long long wake = vclock + us;
        while (main_wake <= wake) {
            if (main_wake > vclock) vclock = main_wake;
            to_main();
        }
        if (vclock < wake) vclock = wake;
        return 0;
    }
    main_wake = vclock + us;
    if (play_state == 1) {
        to_play();          /* returns when main is due (the clock is past main_wake) */
    }
    if (vclock < main_wake) vclock = main_wake;
    return 0;
}

static void maybe_switch(void)
{
    if (cur_play && vclock >= main_wake)
        to_main();
}

int pthread_create(pthread_t *t, const pthread_attr_t *a, void *(*fn)(void *), void *arg)
{
    lg("thread create\n");
    play_fn = fn;
    play_arg = arg;
    make_play_stack();
    play_state = 1;
    *t = (pthread_t)0x1234;
    return 0;
}

void pthread_exit(void *r)
{
    void (*re)(void *) __attribute__((noreturn));
    if (cur_play) {
        lg("thread exit\n");
        play_state = 2;
        cur_play = 0;
        _longjmp(main_jb, 1);
    }
    re = dlsym(RTLD_NEXT, "pthread_exit");
    re(r);
}

int pthread_detach(pthread_t t)
{
    return 0;
}

int nanosleep(const struct timespec *req, struct timespec *rem)
{
    unsigned long long us = req->tv_sec * 1000000ULL + req->tv_nsec / 1000;
    if (rem) rem->tv_sec = rem->tv_nsec = 0;
    return usleep(us);
}

int gettimeofday(struct timeval *tv, struct timezone *tz)
{
    /* every call advances the clock by 10 us: the vendor playback loop polls the
       timer instead of sleeping */
    pthread_mutex_lock(&mu);
    vclock += 10;
    pthread_mutex_unlock(&mu);
    maybe_switch();
    tv->tv_sec = vclock / 1000000;
    tv->tv_usec = vclock % 1000000;
    return 0;
}

time_t time(time_t *t)
{
    time_t v = vclock / 1000000;
    if (t) *t = v;
    return v;
}

int open(const char *path, int flags, ...)
{
    va_list ap;
    int mode, fd;
    va_start(ap, flags);
    mode = va_arg(ap, int);
    va_end(ap);
    if (!strcmp(path, "/dev/fb0")) {
        char n[] = "fbXXXXXX";      /* in the run directory */
        fd = mkstemp(n);
        unlink(n);
        ftruncate(fd, W * H * 2);
        fb_fd = fd;
        lg("open %s flags=%#x -> %d\n", path, flags, fd);
        return fd;
    }
    if (!strcmp(path, "/dev/sound/dsp") || !strcmp(path, "/dev/dsp")) {
        fd = r_open("/dev/null", O_WRONLY);
        dsp_fd = fd;
        level = 0;
        level_t = vclock;
        lg("open %s flags=%#x\n", path, flags);
        return fd;
    }
    if (!strcmp(path, "/dev/mixer") || !strcmp(path, "/dev/sound/mixer")) {
        fd = r_open("/dev/null", O_RDWR);
        if (path[5] == 'm') mix_fd = fd; else mix2_fd = fd;
        lg("open %s flags=%#x\n", path, flags);
        return fd;
    }
    fd = r_open(path, flags & ~0x400000, mode);
    if (strncmp(path, "/proc", 5))
        lg("open %s flags=%#x -> %s\n", path, flags, fd < 0 ? "fail" : "ok");
    return fd;
}

int close(int fd)
{
    if (fd == dsp_fd) { lg("close dsp\n"); dsp_fd = -1; }
    else if (fd == fb_fd) { lg("close fb\n"); fb_fd = -1; }
    else if (fd == mix_fd) mix_fd = -1;
    else if (fd == mix2_fd) mix2_fd = -1;
    return r_close(fd);
}

ssize_t write(int fd, const void *buf, size_t n)
{
    if (fd == dsp_fd && fd >= 0) {
        size_t free_;
        pthread_mutex_lock(&mu);
        drain();
        free_ = BUFSZ - (size_t)level;
        if (n > free_) n = free_ & ~3u;
        level += n;
        fwrite(buf, 1, n, pcmf);
        pcm_hash = fnv(buf, n, pcm_hash);
        pcm_total += n;
        pthread_mutex_unlock(&mu);
        if (!n) { errno = EAGAIN; return -1; }
        return n;
    }
    return r_write(fd, buf, n);
}

static void crash(int sig, siginfo_t *si, void *uc_);
void *mmap(void *a, size_t len, int prot, int flags, int fd, off_t off)
{
    void *p;
    if (fd >= 0 && fd == fb_fd && getenv("MPH_FBGUARD")) {
        /* MPH_FBGUARD: an inaccessible page right after the frame buffer, so that writes
           past its end fault (changes the memory layout: diagnostics only) */
        struct sigaction sa;
        char *g = r_mmap(NULL, len + 8192, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        p = r_mmap(g, len, prot, flags | MAP_FIXED, fd, off);
        lg("fb guard page at %p\n", (void *)(((unsigned long)p + len + 4095) & ~4095ul));
        memset(&sa, 0, sizeof sa);
        sa.sa_sigaction = crash;
        sa.sa_flags = SA_SIGINFO;
        sigaction(SIGSEGV, &sa, NULL);
    } else
        p = r_mmap(a, len, prot, flags, fd, off);
    if (fd >= 0 && fd == fb_fd) {
        fb_mem = p;
        lg("mmap fb len=%u\n", (unsigned)len);
    }
    return p;
}

int munmap(void *a, size_t len)
{
    static int (*r_munmap)(void *, size_t);
    if (!r_munmap) r_munmap = dlsym(RTLD_NEXT, "munmap");
    if (a && a == fb_mem) {
        pthread_mutex_lock(&mu);
        check_frame();
        fb_mem = NULL;
        pthread_mutex_unlock(&mu);
        lg("munmap fb\n");
    }
    return r_munmap(a, len);
}

int ioctl(int fd, unsigned long req, ...)
{
    va_list ap;
    void *arg;
    va_start(ap, req);
    arg = va_arg(ap, void *);
    va_end(ap);
    if (fd >= 0 && fd == fb_fd) {
        if (req == FBIOGET_VSCREENINFO) {
            struct fb_var_screeninfo *v = arg;
            memset(v, 0, sizeof *v);
            v->xres = v->xres_virtual = W;
            v->yres = v->yres_virtual = H;
            v->bits_per_pixel = 16;
            v->red.offset = 11; v->red.length = 5;
            v->green.offset = 5; v->green.length = 6;
            v->blue.offset = 0; v->blue.length = 5;
            v->pixclock = 100000; v->left_margin = v->right_margin = 8;
            v->upper_margin = v->lower_margin = 4; v->hsync_len = 8; v->vsync_len = 2;
            return 0;
        }
        if (req == FBIOGET_FSCREENINFO) {
            struct fb_fix_screeninfo *f = arg;
            memset(f, 0, sizeof *f);
            strcpy(f->id, "mph-fb");
            f->smem_len = W * H * 2;
            f->type = FB_TYPE_PACKED_PIXELS;
            f->visual = FB_VISUAL_TRUECOLOR;
            f->line_length = W * 2;
            return 0;
        }
        lg("ioctl fb %#lx\n", req);
        return 0;
    }
    if (fd >= 0 && fd == dsp_fd) {
        int *ip = arg;
        pthread_mutex_lock(&mu);
        drain();
        switch (req) {
        case SNDCTL_DSP_SPEED: rate = *ip; lg("dsp speed %d\n", rate); break;
        case SNDCTL_DSP_CHANNELS: chans = *ip; lg("dsp channels %d\n", chans); break;
        case SNDCTL_DSP_STEREO: chans = *ip + 1; lg("dsp stereo %d\n", *ip); break;
        case SNDCTL_DSP_SETFMT: if (*ip != AFMT_QUERY) fmt = *ip; *ip = fmt; lg("dsp fmt %#x\n", fmt); break;
        case SNDCTL_DSP_GETFMTS: *ip = AFMT_S16_LE | AFMT_U8; break;
        case SNDCTL_DSP_GETBLKSIZE: *ip = 4096; break;
        case SNDCTL_DSP_GETOSPACE: {
            audio_buf_info *b = arg;
            b->fragstotal = 8; b->fragsize = 4096;
            b->bytes = BUFSZ - (int)level;
            b->fragments = b->bytes / 4096;
            break;
        }
        case SNDCTL_DSP_GETODELAY: *ip = (int)level; break;
        case SNDCTL_DSP_RESET: level = 0; lg("dsp reset\n"); break;
        case SNDCTL_DSP_SYNC: lg("dsp sync\n"); break;
        default: lg("ioctl dsp %#lx\n", req); break;
        }
        pthread_mutex_unlock(&mu);
        return 0;
    }
    if (fd >= 0 && (fd == mix_fd || fd == mix2_fd)) {
        int *ip = arg;
        if (req == SOUND_MIXER_READ_DEVMASK) *ip = SOUND_MASK_VOLUME | SOUND_MASK_PCM;
        else if (_IOC_DIR(req) & _IOC_WRITE) lg("mixer %s %#lx = %#x\n", fd == mix_fd ? "mixer" : "sound/mixer", req, *ip);
        else *ip = 0x3232;
        return 0;
    }
    return r_ioctl(fd, req, arg);
}

void exit(int c)
{
    static int once;
    Dl_info di;
    void *ra = __builtin_return_address(0);
    if (once++)
        _exit(c);
    if (dladdr(ra, &di) && di.dli_fname)
        lg("exit(%d) from %s+%#lx (%s)\n", c, strrchr(di.dli_fname, '/') + 1,
           (unsigned long)((char *)ra - (char *)di.dli_fbase), di.dli_sname ? di.dli_sname : "?");
    else
        lg("exit(%d) from %p\n", c, ra);
    mph_report();
    fflush(stdout);
    _exit(c);
}

#include <ucontext.h>
static void crash(int sig, siginfo_t *si, void *uc_)
{
    ucontext_t *uc = uc_;
    unsigned long pc = uc->uc_mcontext.pc, ra = uc->uc_mcontext.gregs[31];
    Dl_info di;
    lg("SIGNAL %d addr=%p\n", sig, si->si_addr);
    if (dladdr((void *)pc, &di) && di.dli_fname)
        lg("  pc %s+%#lx\n", strrchr(di.dli_fname, '/') + 1, pc - (unsigned long)di.dli_fbase);
    if (dladdr((void *)ra, &di) && di.dli_fname)
        lg("  ra %s+%#lx\n", strrchr(di.dli_fname, '/') + 1, ra - (unsigned long)di.dli_fbase);
    mph_report();
    fflush(stdout);
    _exit(128 + sig);
}

/* Watchdog, real-time SIGALRM every second: if the virtual clock has not moved for
   $MPH_STALL (default 20) seconds, log where the process is and end it. glibc's abort
   (after "free(): invalid pointer") hangs in LinuxThreads under qemu. MPH_WATCH=N also
   logs a sample every second after N seconds. */
static int watch_after = -1, stall_max = 20;
static void sample(int sig, siginfo_t *si, void *uc_)
{
    static unsigned long long last;
    static int still, secs;
    ucontext_t *uc = uc_;
    unsigned long pc = uc->uc_mcontext.pc, ra = uc->uc_mcontext.gregs[31];
    Dl_info d1, d2;
    int a, b, stall;
    secs++;
    still = vclock == last ? still + 1 : 0;
    last = vclock;
    stall = still >= stall_max;
    if (!stall && (watch_after < 0 || secs < watch_after))
        return;
    a = dladdr((void *)pc, &d1) && d1.dli_fname;
    b = dladdr((void *)ra, &d2) && d2.dli_fname;
    lg("%s pc %s+%#lx ra %s+%#lx\n", stall ? "STALL" : "SAMPLE", a ? strrchr(d1.dli_fname, '/') + 1 : "?",
       a ? pc - (unsigned long)d1.dli_fbase : pc, b ? strrchr(d2.dli_fname, '/') + 1 : "?",
       b ? ra - (unsigned long)d2.dli_fbase : ra);
    if (stall) {
        mph_report();
        fflush(stdout);
        _exit(124);
    }
}

void mph_watch(void)
{
    const char *s;
    struct sigaction sa;
    struct itimerval it;
    if ((s = getenv("MPH_WATCH"))) watch_after = atoi(s);
    if ((s = getenv("MPH_STALL"))) stall_max = atoi(s);
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = sample;
    sa.sa_flags = SA_SIGINFO | SA_RESTART;
    sigaction(SIGALRM, &sa, NULL);
    it.it_value.tv_sec = 1; it.it_value.tv_usec = 0;
    it.it_interval.tv_sec = 1; it.it_interval.tv_usec = 0;
    setitimer(ITIMER_REAL, &it, NULL);
}

/* free with glibc 2.3's pointer check done first, to log the caller of a bad free */
extern void __libc_free(void *);
extern void *__libc_malloc(size_t);
extern void *__libc_memalign(size_t, size_t);

/* large blocks, to say where a bad free points: a ring of the most recent ones, searched
   newest first (the newest block containing an address is the current one) */
#define NBIG 8192
static struct { char *p; size_t n; void *ra, *fra; int freed; } big[NBIG];
static unsigned nbig;              /* blocks noted so far; slot = index % NBIG */
#define BIG(k) big[(k) % NBIG]
#define FOR_BIG_NEWEST(k) for (k = nbig; k-- > (nbig > NBIG ? nbig - NBIG : 0); )
static void note_big(void *p, size_t n, void *ra)
{
    if (n < 4096 || !p) return;
    BIG(nbig).p = p; BIG(nbig).n = n; BIG(nbig).ra = ra; BIG(nbig).fra = NULL; BIG(nbig).freed = 0;
    nbig++;
}

static void freed_big(void *p, void *ra)
{
    unsigned k;
    FOR_BIG_NEWEST(k)
        if (BIG(k).p == p) {
            if (!BIG(k).freed) { BIG(k).freed = 1; BIG(k).fra = ra; }
            return;
        }
}

void *malloc(size_t n)
{
    void *p = __libc_malloc(n);
    note_big(p, n, __builtin_return_address(0));
    return p;
}

extern void *__libc_calloc(size_t, size_t);
extern void *__libc_realloc(void *, size_t);
void *calloc(size_t a, size_t n)
{
    void *p = __libc_calloc(a, n);
    note_big(p, a * n, __builtin_return_address(0));
    return p;
}

void *realloc(void *o, size_t n)
{
    void *p;
    if (o) freed_big(o, __builtin_return_address(0));
    p = __libc_realloc(o, n);
    note_big(p, n, __builtin_return_address(0));
    return p;
}

void *memalign(size_t a, size_t n)
{
    void *p = __libc_memalign(a, n);
    note_big(p, n, __builtin_return_address(0));
    return p;
}

static void where(void *p)
{
    unsigned k;
    Dl_info di;
    FOR_BIG_NEWEST(k)
        if (BIG(k).p && (char *)p >= BIG(k).p && (char *)p < BIG(k).p + BIG(k).n) {
            int x = dladdr(BIG(k).ra, &di) && di.dli_fname;
            lg("bad free: in %sblock %p+%#lx (size %#lx, allocated from %s+%#lx)\n",
               BIG(k).freed ? "freed " : "", BIG(k).p, (unsigned long)((char *)p - BIG(k).p), (unsigned long)BIG(k).n,
               x ? strrchr(di.dli_fname, '/') + 1 : "?",
               x ? (unsigned long)((char *)BIG(k).ra - (char *)di.dli_fbase) : 0ul);
            if (BIG(k).fra && dladdr(BIG(k).fra, &di) && di.dli_fname)
                lg("bad free: already freed from %s+%#lx\n", strrchr(di.dli_fname, '/') + 1,
                   (unsigned long)((char *)BIG(k).fra - (char *)di.dli_fbase));
            return;
        }
    if (nbig > NBIG)
        lg("bad free: no recent block contains it (only the last %d large blocks are kept)\n", NBIG);
}
void free(void *p)
{
    if (p) {
        size_t size = ((size_t *)p)[-1] & ~(size_t)7;
        /* a good free: mark it (a bad one is checked first, below) */
        if (!((uintptr_t)p > (uintptr_t)-size || ((uintptr_t)p & 7)))
            freed_big(p, __builtin_return_address(0));
    }
    if (p) {
        size_t size = ((size_t *)p)[-1] & ~(size_t)7;
        if ((uintptr_t)p > (uintptr_t)-size || ((uintptr_t)p & 7)) {
            void *ra = __builtin_return_address(0);
            Dl_info di;
            where(p);
            if (fb_mem && (unsigned char *)p >= fb_mem && (unsigned char *)p < fb_mem + W * H * 2)
                lg("bad free: frame buffer + %#lx\n", (unsigned long)((unsigned char *)p - fb_mem));
            else if (dladdr(p, &di) && di.dli_fname)
                lg("bad free: in %s+%#lx\n", strrchr(di.dli_fname, '/') + 1,
                   (unsigned long)((char *)p - (char *)di.dli_fbase));
            if (dladdr(ra, &di) && di.dli_fname)
                lg("bad free(%p) size %#lx from %s+%#lx\n", p, (unsigned long)size,
                   strrchr(di.dli_fname, '/') + 1, (unsigned long)((char *)ra - (char *)di.dli_fbase));
            else
                lg("bad free(%p) from %p\n", p, ra);
        }
    }
    __libc_free(p);
}

/* crash signals stay with the shim (mplayer's exit_sighandler would hide them) */
sighandler_t signal(int sig, sighandler_t h)
{
    static sighandler_t (*r_signal)(int, sighandler_t);
    if (!r_signal) r_signal = dlsym(RTLD_NEXT, "signal");
    if (sig == SIGSEGV || sig == SIGBUS || sig == SIGILL || sig == SIGFPE) {
        struct sigaction sa;
        memset(&sa, 0, sizeof sa);
        sa.sa_sigaction = crash;
        sa.sa_flags = SA_SIGINFO;
        sigaction(sig, &sa, NULL);
        return SIG_DFL;
    }
    return r_signal(sig, h);
}

void mph_report(void)
{
    pthread_mutex_lock(&mu);
    check_frame();
    lg("END frames=%d pcm_bytes=%llu pcm_hash=%08x\n", frames, pcm_total, pcm_hash);
    fflush(pcmf);
    pthread_mutex_unlock(&mu);
}
