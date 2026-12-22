/*
 * speakword.c: libspeakword.so reconstruction (NP1501 word pronunciations).
 *
 * The sound file /opt/QtPalmtop/data/realmp3_Sound.bin holds XOR-keyed mp3
 * records sorted by name; /opt/QtPalmtop/data/longman_mp3_index.bin maps
 * Longman headwords to those names. Playback goes through libmadplayer
 * (PlayMP3_Buf); repeats run in a detached thread.
 *
 * The vendor library is C: the .bss objects are laid out in declaration
 * order, which g++ 4.1 does not do (it orders statics by first use). The
 * definition order below is not the vendor's file order; it is an order
 * that makes gcc's call-graph emit the functions in the vendor's address
 * order (gcc 4.1 emits callees before callers, walking the call graph from
 * the most recently created node).
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <sys/time.h>
#include "speakword.h"

#ifdef NOAH_HOST_ROOTFS
/* Host builds: the device's files are under $NOAH_ROOTFS (libqpe's
 * noahrootfs.h, which is C++; the paths here are ASCII, under /opt). */
static const char *noahHostPath(const char *p, char *buf, size_t size)
{
    const char *root = getenv("NOAH_ROOTFS");
    if (!root || !*root || p[0] != '/')
        return p;
    snprintf(buf, size, "%s%s", root, p);
    return buf;
}
#define NOAH_PATH_C(p) noahHostPath((p), (char[512]){ 0 }, 512)
#else
#define NOAH_PATH_C(p) p
#endif

/* libmadplayer (mp3wrap.c; it has no public header) */
int InitMp3(void);
int DestroyMp3(void);
int StopMp3(void);
int IsMp3OnIdle(void);
void register_callback(int index, void (*cb)(int));
int PlayMP3_Buf(unsigned char *data, unsigned int len, int start, int end, unsigned char key);

/* Exported by the vendor too, but only used here (the repeat thread). */
void _RepeatByMp3NameIndex_thread(int count);

static void NormalizeWord(char *dst, const char *src);
static int GetLongmanEntryOffset(int index);
static int ReadLongmanEntry(unsigned int index, char *out);
static int ReadLongmanHeadword(unsigned int index, int size, char *out);
static int ReadMp3NameByIndex(int index, char *out, int size);
static int FindHeadwordIndex(const char *word);
static void PlayFinished(int unused);
static int FindMp3Index(const char *name, int *pindex);
static bool OpenLongmanIndex(void);
static void EnsureInit(void);
static unsigned char ExistsByLongmanIndex(int index);

#define MP3_BUF_SIZE 0x32000

struct IndexHeader {
    int count;
    int entryOffset;
    unsigned int dataOffset;
} __attribute__((packed));

/* What ReadLongmanEntry gives (256 bytes). */
struct LongmanEntry {
    char head[0x80];
    char name[0x80];            /* of the mp3 */
};

struct SoundHeader {
    int count;
    int indexOffset;
    int keyOffset;
    int nameOffset;
    unsigned int dataOffset;
};

char *ptSpeakLmecEntry = NULL;

static unsigned char s_bStop = 1;
static int s_mode;
static unsigned char s_bInited;
static FILE *s_fpIndex;
static unsigned char s_bIndexOk;
static unsigned char s_buf[MP3_BUF_SIZE];
static FILE *s_fpSound;
static unsigned char s_bThreadPlaying;
static unsigned char s_bRepeating;
static int s_curIndex;
static int s_repeatMode;
static struct IndexHeader s_idxHdr;
static unsigned char s_bPlayDone;
static struct timeval s_tvStart;
static struct timeval s_tvEnd;
static int s_lastPlaytime;
static pthread_t s_thread;
static sem_t s_sem;
static struct SoundHeader s_sndHdr;
static unsigned int s_mp3Size;
static char s_key;
static char s_key2;
static char s_xorKey;

static int ReadMp3NameByIndex(int index, char *out, int size)
{
    int off = 0;
    char buf[128];
    unsigned short len;
    char *p;
    char *q;

    memset(buf, 0, sizeof(buf));
    fseek(s_fpSound, index * 3 + s_sndHdr.indexOffset, SEEK_SET);
    fread(&off, 1, 3, s_fpSound);
    off += s_sndHdr.nameOffset;
    fseek(s_fpSound, off, SEEK_SET);
    fread(buf, 1, sizeof(buf), s_fpSound);
    len = (unsigned char)buf[0] + ((unsigned char)buf[1] << 8);
    p = buf + 2;
    q = out;
    while (len--) {
        if (*p == '\t') {
            *q = 0;
            return 1;
        }
        *q++ = *p++;
    }
    return 1;
}

int SpeakwordGetLastPlaytime(void)
{
    if (s_lastPlaytime / 1000 > 5000)
        return 5000;
    return s_lastPlaytime / 1000;
}

void SpeakwordSetRepeat(int mode)
{
    s_repeatMode = mode;
}

bool SpeakwordIsPlaying(void)
{
    return s_bThreadPlaying || s_bRepeating || !s_bPlayDone;
}

static void NormalizeWord(char *dst, const char *src)
{
    while (*src != 0 && *src != ',') {
        unsigned char ch = *src;
        if (ch >= 'A' && ch <= 'Z') {
            *dst++ = ch + 32;
            src++;
        } else if (ch >= '1' && ch <= '9') {
            src++;
        } else if ((signed char)ch < 0) {
            *dst++ = *src++;
            *dst++ = *src++;
        } else {
            *dst++ = *src++;
        }
    }
}

void SpeakwordSetMode(int mode)
{
    s_mode = mode;
}

static int ReadLongmanHeadword(unsigned int index, int size, char *out)
{
    char buf[260];
    unsigned short len;
    int off;
    char *p;

    /* Vendor quirk: buf cleared twice; and the bound is > here but >= in
       ReadLongmanEntry. */
    memset(buf, 0, sizeof(buf));
    memset(buf, 0, sizeof(buf));
    if (index > s_idxHdr.count)
        return 0;
    off = GetLongmanEntryOffset(index);
    fseek(s_fpIndex, off, SEEK_SET);
    fread(buf, 1, sizeof(buf), s_fpIndex);
    len = (unsigned char)buf[0] + ((unsigned char)buf[1] << 8);
    p = buf + 2;
    while (len--) {
        if (*p == '\t') {
            *out = 0;
            return 1;
        }
        *out++ = *p++;
    }
    return 1;
}

static int GetLongmanEntryOffset(int index)
{
    int off = 0;
    fseek(s_fpIndex, s_idxHdr.entryOffset + index * 3, SEEK_SET);
    fread(&off, 1, 3, s_fpIndex);
    return s_idxHdr.dataOffset + off;
}

static int FindHeadwordIndex(const char *word)
{
    unsigned int hi;
    unsigned int lo;
    int mid;
    short r;
    char entry[128] = "";
    char norm[128] = "";
    char key[128] = "";

    memset(key, 0, sizeof(key));
    NormalizeWord(key, word);
    lo = 0;
    hi = s_idxHdr.count;
    while (lo <= hi) {
        mid = (lo + hi) / 2;
        memset(entry, 0, sizeof(entry));
        if (!ReadLongmanHeadword(mid, 128, entry)) {
            mid = -1;
            goto out;
        }
        memset(norm, 0, sizeof(norm));
        NormalizeWord(norm, entry);
        r = strcmp(key, norm);
        if (r == 0) {
            /* Back to the first of equal headwords. Vendor quirk: when the match
               reaches entry 0 this returns -1 (not found) instead of 0. */
            while (--mid != -1) {
                memset(entry, 0, sizeof(entry));
                if (!ReadLongmanHeadword(mid, 128, entry)) {
                    mid = -1;
                    goto out;
                }
                memset(norm, 0, sizeof(norm));
                NormalizeWord(norm, entry);
                r = strcmp(key, norm);
                if (r != 0) {
                    mid++;
                    goto out;
                }
            }
            goto out;
        }
        if (r < 0) {
            if (mid == 0) {
                mid = -1;
                goto out;
            }
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    mid = -1;
out:
    return mid;
}

static int ReadLongmanEntry(unsigned int index, char *out)
{
    char buf[260];
    unsigned short len;
    char *p;
    int i;
    int off;
    struct LongmanEntry *e = (struct LongmanEntry *)out;

    memset(buf, 0, sizeof(buf));
    memset(buf, 0, sizeof(buf));   /* Vendor quirk: cleared twice */
    if (index >= s_idxHdr.count)
        return 0;
    off = GetLongmanEntryOffset(index);
    fseek(s_fpIndex, off, SEEK_SET);
    fread(buf, 1, sizeof(buf), s_fpIndex);
    len = (unsigned char)buf[0];
    if (len > 258)
        return 0;
    p = buf + 2;
    i = 0;
    while (len--) {
        if (*p == '\t') {
            e->head[i] = 0;
            p++;
            break;
        }
        e->head[i++] = *p++;
    }
#ifndef __mips__
    if (len == 0xffff)
        return 0;
#endif
    i = 0;
    /* Vendor quirk: if the first loop runs out, len has wrapped to 0xffff and
       this loop runs until a newline (reading past buf, writing past out). */
    while (len--) {
        if (*p == '\n') {
            e->name[i] = 0;
            break;
        }
        e->name[i++] = *p++;
    }
    return 1;
}

static void PlayFinished(int unused)
{
    gettimeofday(&s_tvEnd, NULL);
    s_lastPlaytime = (int)(s_tvEnd.tv_sec * 1000000.0 - s_tvStart.tv_sec * 1000000.0
                           + s_tvEnd.tv_usec - s_tvStart.tv_usec);
    s_bPlayDone = 1;
}

void SpeakwordStop(void)
{
    if (s_bInited) {
        s_bStop = 1;
        while (s_bThreadPlaying || !s_bPlayDone)
            usleep(200000);
        if (!IsMp3OnIdle())
            StopMp3();
    }
}

/* Not identical: 9 lines, one register copy and the loop's start. */
static int FindMp3Index(const char *name, int *pindex)
{
    char entry[128];
    char key[128];
    unsigned int lo, hi;
    int mid;
    short r;
    int ret;

    memset(entry, 0, sizeof(entry));
    memset(key, 0, sizeof(key));
    memcpy(key, name, strlen(name));
    if (*name == 0)
        return 0;
    lo = 0;
    hi = s_sndHdr.count;
    mid = 0;
    for (;;) {
        if (lo >= hi)
            break;
        mid = (lo + hi) / 2;
        memset(entry, 0, sizeof(entry));
        if (!ReadMp3NameByIndex(mid, entry, 128))
            return 0;
        r = strcmp(entry, key);
        if (r == 0) {
            for (;;) {
                if (mid == 0)
                    break;
                memset(entry, 0, sizeof(entry));
                ReadMp3NameByIndex(mid - 1, entry, 128);
                r = strcmp(entry, key);
                if (r != 0)
                    break;
                mid--;
            }
            ret = 1;
            goto out;
        } else if (r < 0) {
            if (lo < mid) {
                lo = mid;
            } else {
                if (mid != s_sndHdr.count - 1)
                    mid++;
                break;
            }
        } else {
            if (mid < hi)
                hi = mid;
            else
                break;
        }
    }
    ret = 0;
out:
    *pindex = mid;
    return ret;
}

int SpeakwordExistsByMp3Name(const char *name)
{
    int index = 0;
    return FindMp3Index(name, &index);
}

static bool OpenLongmanIndex(void)
{
    if (s_fpIndex == NULL) {
        s_fpIndex = fopen(NOAH_PATH_C("/opt/QtPalmtop/data/longman_mp3_index.bin"), "rb");
        if (s_fpIndex == NULL)
            return false;
    }
    fseek(s_fpIndex, 0x5d, SEEK_SET);
    fread(&s_idxHdr.count, 1, 3, s_fpIndex);
    fseek(s_fpIndex, 0x83, SEEK_SET);
    fread(&s_idxHdr.entryOffset, 1, 3, s_fpIndex);
    s_idxHdr.entryOffset += 0x40;
    fseek(s_fpIndex, 0x98, SEEK_SET);
    fread(&s_idxHdr.dataOffset, 1, 4, s_fpIndex);
    s_idxHdr.dataOffset += 0x40;
    return true;
}

int Speakword_Init(const char *dir)
{
    char path[256];

    /* Vendor quirk: dir is ignored. */
    if (s_bInited)
        return 1;
    strcpy(path, "/opt/QtPalmtop/data/");
    strcat(path, "realmp3_Sound.bin");
    if (access(NOAH_PATH_C(path), F_OK) != 0)
        return 0;
    if (s_fpSound == NULL) {
        s_fpSound = fopen(NOAH_PATH_C(path), "rb");
        if (s_fpSound == NULL)
            return 0;
    }
    fseek(s_fpSound, 0x5d, SEEK_SET);
    fread(&s_sndHdr.count, 1, 3, s_fpSound);
    fseek(s_fpSound, 0x83, SEEK_SET);
    fread(&s_sndHdr.indexOffset, 1, 3, s_fpSound);
    s_sndHdr.indexOffset += 0x40;
    fseek(s_fpSound, 0x98, SEEK_SET);
    fread(&s_sndHdr.nameOffset, 1, 4, s_fpSound);
    s_sndHdr.nameOffset += 0x40;
    fseek(s_fpSound, 0x9c, SEEK_SET);
    fread(&s_sndHdr.keyOffset, 1, 4, s_fpSound);
    s_sndHdr.keyOffset += 0x40;
    fseek(s_fpSound, 0xa0, SEEK_SET);
    fread(&s_sndHdr.dataOffset, 1, 4, s_fpSound);
    s_sndHdr.dataOffset += 0x40;
    fseek(s_fpSound, s_sndHdr.keyOffset + 2, SEEK_SET);
    fread(&s_key, 1, 1, s_fpSound);

    s_bIndexOk = OpenLongmanIndex();
    if (!InitMp3()) {
        DestroyMp3();
        return 0;
    }
    sem_init(&s_sem, 0, 1);
    s_bInited = 1;
    s_bPlayDone = 1;
    return 1;
}

void Speakword_Final(void)
{
    if (!s_bInited)
        return;
    if (!IsMp3OnIdle())
        StopMp3();
    DestroyMp3();
    sem_destroy(&s_sem);
    if (ptSpeakLmecEntry) {
        free(ptSpeakLmecEntry);
        ptSpeakLmecEntry = 0;
    }
    if (s_fpSound) {
        fclose(s_fpSound);
        s_fpSound = 0;
    }
    s_bInited = 0;
    if (s_fpIndex) {
        fclose(s_fpIndex);
        s_fpIndex = 0;
    }
    s_bIndexOk = 0;
}

bool SpeakwordByMp3Name(const char *name)
{
    int index = 0;

    EnsureInit();
    if (FindMp3Index(name, &index)) {
        s_curIndex = index;
        return SpeakwordByMp3NameIndex(index);
    }
    return 0;
}

static void EnsureInit(void)
{
    if (!s_bInited)
        s_bInited = Speakword_Init("");
}

static unsigned char ExistsByLongmanIndex(int index)
{
    EnsureInit();
    if (!s_bIndexOk)
        return 0;
    if (ptSpeakLmecEntry) {
        free(ptSpeakLmecEntry);
        ptSpeakLmecEntry = 0;
    }
    ptSpeakLmecEntry = (char *)malloc(256);
    memset(ptSpeakLmecEntry, 0, 256);
    if (ReadLongmanEntry(index, ptSpeakLmecEntry))
        return SpeakwordExistsByMp3Name(ptSpeakLmecEntry + 0x80);
    return 0;
}

/* Not identical: one register. */
unsigned char SpeakwordExistsByHeadword(const char *word)
{
    int index;

    EnsureInit();
    if (!s_bIndexOk)
        return 0;
    index = FindHeadwordIndex(word);
    if (index == -1)
        return 0;
    return ExistsByLongmanIndex(index);
}

void _RepeatByMp3NameIndex_thread(int count)
{
    int index = s_curIndex;

    sem_wait(&s_sem);
    s_bThreadPlaying = 1;
    while (!s_bStop && (count > 0 || count == -1)) {
        while (!s_bPlayDone && !s_bStop)
            usleep(200000);
        usleep(200000);
        if (s_repeatMode == 1)
            usleep(SpeakwordGetLastPlaytime() * 1000);
        if (!s_bStop)
            SpeakwordByMp3NameIndex(index);
        if (count > 0)
            count--;
    }
    s_bThreadPlaying = 0;
    sem_post(&s_sem);
}

int SpeakwordRepeatByHeadword(const char *word, int count)
{
    int index;

    EnsureInit();
    index = FindHeadwordIndex(word);
    if (index != -1)
        return SpeakwordRepeatByLongmanIndex(index, count);
    /* Vendor quirk: no return value when the word is not found (v0 still
       holds the index, -1) */
#if __GNUC__ > 4 || defined(__clang__)
    return index;
#endif
}

/* Not identical: the order of two instructions at the end. */
bool SpeakwordRepeatByMp3Name(const char *name, int count)
{
    int err;

    s_bRepeating = 1;
    if (count <= 0 && count != -1) {
out:
        s_bRepeating = 0;
        return true;
    }
    SpeakwordStop();
    while (!s_bPlayDone || s_bThreadPlaying)
        usleep(200000);
    if (SpeakwordByMp3Name(name)) {
        s_bRepeating = 1;
        if (count > 0)
            count--;
        if (count <= 0 && count != -1)
            goto out;
        s_bThreadPlaying = 1;
        s_bStop = 0;
        err = pthread_create(&s_thread, NULL, (void *(*)(void *))_RepeatByMp3NameIndex_thread,
                             (void *)count);
        pthread_detach(s_thread);
        if (err != 0) {
            s_bThreadPlaying = 0;
            s_bRepeating = 0;
            return true;
        }
        s_bRepeating = 0;
        return true;
    }
    /* Vendor quirk: no return value when SpeakwordByMp3Name fails (v0 still
       holds its false). */
#if __GNUC__ > 4 || defined(__clang__)
    return false;
#endif
}

/* Vendor quirk: count is ignored; this plays once, like SpeakwordByLongmanIndex. */
unsigned char SpeakwordRepeatByLongmanIndex(int index, int count)
{
    if (ptSpeakLmecEntry) {
        free(ptSpeakLmecEntry);
        ptSpeakLmecEntry = 0;
    }
    ptSpeakLmecEntry = (char *)malloc(256);
    memset(ptSpeakLmecEntry, 0, 256);
    EnsureInit();
    if (ReadLongmanEntry(index, ptSpeakLmecEntry))
        return SpeakwordByMp3Name(ptSpeakLmecEntry + 0x80);
    if (ptSpeakLmecEntry) {
        free(ptSpeakLmecEntry);
        ptSpeakLmecEntry = 0;
    }
    return 0;
}

bool SpeakwordByMp3NameIndex(int index)
{
    memset(s_buf, 0, MP3_BUF_SIZE);
    unsigned int size = 0;
    int off = 0;
    unsigned char addr[4];
    char rec[128];
    unsigned short len;
    char *p;
    int pos, n, cnt, i;
    unsigned int total;

    memset(rec, 0, sizeof(rec));
    fseek(s_fpSound, index * 3 + s_sndHdr.indexOffset, SEEK_SET);
    fread(&off, 1, 3, s_fpSound);
    off += s_sndHdr.nameOffset;
    fseek(s_fpSound, off, SEEK_SET);
    fread(rec, 1, sizeof(rec), s_fpSound);
    len = (unsigned char)rec[0] + ((unsigned char)rec[1] << 8);
    p = rec + 2;
    while (len--) {
        if (*p++ == '\t')
            break;
    }
    memset(addr, 0, sizeof(addr));
    for (i = 0; i < 4; i++)
        addr[i] = *p++;
    pos = addr[0] + (addr[1] << 8) + (addr[2] << 16) + (addr[3] << 24) + s_sndHdr.dataOffset;
    fseek(s_fpSound, pos, SEEK_SET);
    fread(&size, 1, 4, s_fpSound);
    s_mp3Size = size;
    if (size >= MP3_BUF_SIZE)
        return false;
    fseek(s_fpSound, pos + 5, SEEK_SET);
    fread(&s_key2, 1, 1, s_fpSound);
    s_xorKey = s_key ^ s_key2;
    fseek(s_fpSound, pos + 6, SEEK_SET);
    n = fread(s_buf, 1, s_mp3Size - 2, s_fpSound);
    total = s_mp3Size;
    if (n != total - 2)
        return false;
    /* Vendor quirk: meant as a multiple of 4; (n << 2) >> 2 is just n, so the
       4-byte loop may run up to 3 bytes past n (inside s_buf). */
    cnt = (n << 2) >> 2;
    for (i = 0; i < cnt; i += 4) {
        s_buf[i] ^= s_xorKey;
        s_buf[i + 1] ^= s_xorKey;
        s_buf[i + 2] ^= s_xorKey;
        s_buf[i + 3] ^= s_xorKey;
    }
    for (i = cnt; i < n; i++)
        s_buf[i] ^= s_xorKey;
    if (total == 0)
        return false;
    if (!IsMp3OnIdle())
        StopMp3();
    register_callback(0, PlayFinished);
    gettimeofday(&s_tvStart, NULL);
    s_bPlayDone = 0;
    PlayMP3_Buf(s_buf, total, 0, 9999, 0);
    return true;
}

int SpeakwordByHeadword(const char *word)
{
    int index;
    int ret = 0;

    EnsureInit();
    index = FindHeadwordIndex(word);
    if (index != -1)
        ret = SpeakwordByLongmanIndex(index);
    return ret;
}

unsigned char SpeakwordByLongmanIndex(int index)
{
    if (ptSpeakLmecEntry) {
        free(ptSpeakLmecEntry);
        ptSpeakLmecEntry = 0;
    }
    ptSpeakLmecEntry = (char *)malloc(256);
    memset(ptSpeakLmecEntry, 0, 256);
    EnsureInit();
    if (ReadLongmanEntry(index, ptSpeakLmecEntry))
        return SpeakwordByMp3Name(ptSpeakLmecEntry + 0x80);
    if (ptSpeakLmecEntry) {
        free(ptSpeakLmecEntry);
        ptSpeakLmecEntry = 0;
    }
    return 0;
}

