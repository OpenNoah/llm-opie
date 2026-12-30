/* The transitions between two pictures, drawn straight into the frame buffer.
   Every picture is 320 x 240 with 4 bytes a point. */

#include <fcntl.h>
#include <linux/fb.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>

#include "effects.h"

#define SCREEN_W 320
#define SCREEN_H 240
#define LINE (SCREEN_W * 4)

/* RE: a pointer as a number */
#ifdef _WIN64
#define PTRNUM long long
#else
#define PTRNUM long
#endif

struct fb_dev {
    int fd;
    int offset;
    PTRNUM mem;
    struct fb_fix_screeninfo fix;
    struct fb_var_screeninfo var;
    char name[20];
};

/* made by mktables.py */
extern short lr[], ll[], Wr[], Wl[];
extern int SizeOflr, SizeOfll, SizeOfWr, SizeOfWl;
extern int *table[];

int isPlaying;
int unused;                             /* not used, the name is ours */
unsigned char bmp_buf0[0x80001];
unsigned char bmp_buf1[0x80001];
unsigned char bmp_buf2[0x80001];        /* not used */

static int last_mode;
static int fb_opened;
static struct fb_dev fb;
static unsigned char screen[0x200001];

/* Vendor bug: the length of the frame buffer is not compared with the buffers. */
#ifdef __mips__
#define FB_LEN fb.fix.smem_len
#else
#define FB_LEN (fb.fix.smem_len < sizeof(bmp_buf0) ? fb.fix.smem_len : sizeof(bmp_buf0))
#endif

void mydelay(void)
{
    int i;

    for (i = 0; i < 1000; i++)
        ;
}

/* The functions without a caller in the program: names are ours. */

void mydelay1(void)
{
    int i;

    for (i = 0; i < 1000; i++)
        ;
}

void mydelay2(void)
{
    int i;

    for (i = 0; i < 1000; i++)
        ;
}

void mydelay3(void)
{
    int i;

    for (i = 0; i < 1000; i++)
        ;
}

void show_part(unsigned char *pic)
{
    int i, j;
    unsigned char *src, *dst;

    for (j = 0; j < 640 * 120; j += 640) {
        dst = (unsigned char *)(fb.mem + fb.offset + j + 80);
        src = pic + j;
        for (i = 0; i < 620; i++)
            *dst++ = *src++;
    }
}

/* column after column from the right */
void show_mod_20(unsigned char *pic, int w, int h, int x0, int y0)
{
    int i, j, n;
    unsigned char *src, *dst;

    for (i = LINE - 4; i >= 0; i -= 4) {
        src = pic + i;
        dst = (unsigned char *)(fb.mem + fb.offset + i);
        for (j = SCREEN_H; j > 0; j--) {
            if (!isPlaying)
                return;
            dst[0] = src[0];
            dst[1] = src[1];
            dst[1] = src[1];
            dst[2] = src[2];
            src += LINE;
            dst += LINE;
        }
        n = 160;
        while (--n) {
            if (!isPlaying)
                return;
            mydelay();
        }
    }
    isPlaying = 0;
}

/* column after column from the left */
void show_mod_19(unsigned char *pic, int w, int h, int x0, int y0)
{
    int i, j, n;
    unsigned char *src, *dst;

    for (i = 0; i < LINE; i += 4) {
        src = pic + i;
        dst = (unsigned char *)(fb.mem + fb.offset + i);
        for (j = SCREEN_H; j > 0; j--) {
            if (!isPlaying)
                return;
            dst[0] = src[0];
            dst[1] = src[1];
            if (!isPlaying)
                return;
            dst[1] = src[1];
            dst[2] = src[2];
            src += LINE;
            dst += LINE;
        }
        n = 160;
        while (--n) {
            if (!isPlaying)
                return;
            mydelay();
        }
    }
    isPlaying = 0;
}

/* line after line from the bottom */
void show_mod_18(unsigned char *pic, int w, int h, int x0, int y0)
{
    int j, n;
    unsigned char *src, *dst;

    for (j = SCREEN_H - 1; j >= 0; j--) {
        src = pic + j * w * 4;
        dst = (unsigned char *)(fb.mem + fb.offset + j * LINE);
        for (n = LINE; n > 0; n--) {
            if (!isPlaying)
                return;
            *dst++ = *src++;
        }
        n = 160;
        while (--n) {
            if (!isPlaying)
                return;
            mydelay();
        }
    }
    isPlaying = 0;
}

/* line after line from the top */
void show_mod_17(unsigned char *pic, int w, int h, int x0, int y0)
{
    int j, n;
    unsigned char *src, *dst;

    for (j = 0; j < SCREEN_H; j++) {
        src = pic + j * w * 4;
        dst = (unsigned char *)(fb.mem + fb.offset + j * LINE);
        for (n = LINE; n > 0; n--) {
            if (!isPlaying)
                return;
            *dst++ = *src++;
        }
        n = 160;
        while (--n) {
            if (!isPlaying)
                return;
            mydelay();
        }
    }
    isPlaying = 0;
}

/* a ray that turns to the left */
void show_mod_16(unsigned char *pic, int w, int h, int x0, int y0)
{
    int i, x, y;
    unsigned char *src, *dst;

    for (i = 0; i < SizeOfWl * 2; i += 2) {
        if (!isPlaying)
            return;
        y = Wl[i + 1];
        x = Wl[i];
        dst = (unsigned char *)(fb.mem + fb.offset + (x + y * SCREEN_W) * 4);
        src = pic + (y * w + x) * 4;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[1] = src[1];
        dst[2] = src[2];
        mydelay();
    }
    isPlaying = 0;
}

/* a ray that turns to the right */
void show_mod_15(unsigned char *pic, int w, int h, int x0, int y0)
{
    int i, x, y;
    unsigned char *src, *dst;

    for (i = 0; i < SizeOfWr * 2; i += 2) {
        if (!isPlaying)
            return;
        y = Wr[i + 1];
        x = Wr[i];
        dst = (unsigned char *)(fb.mem + fb.offset + (x + y * SCREEN_W) * 4);
        src = pic + (y * w + x) * 4;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[1] = src[1];
        dst[2] = src[2];
        mydelay();
    }
    isPlaying = 0;
}

/* a turning line, from the lower left corner */
void show_mod_14(unsigned char *pic, int w, int h, int x0, int y0)
{
    int i, x, y;
    unsigned char *src, *dst;

    for (i = 0; i < SizeOfll * 2; i += 2) {
        if (!isPlaying)
            return;
        y = ll[i + 1];
        x = ll[i];
        dst = (unsigned char *)(fb.mem + fb.offset + (x + y * SCREEN_W) * 4);
        src = pic + (y * w + x) * 4;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[1] = src[1];
        dst[2] = src[2];
        mydelay();
    }
    isPlaying = 0;
}

/* a turning line, from the upper left corner */
void show_mod_13(unsigned char *pic, int w, int h, int x0, int y0)
{
    int i, x, y;
    unsigned char *src, *dst;

    for (i = 0; i < SizeOflr * 2; i += 2) {
        if (!isPlaying)
            return;
        y = lr[i + 1];
        x = lr[i];
        dst = (unsigned char *)(fb.mem + fb.offset + (x + y * SCREEN_W) * 4);
        src = pic + (y * w + x) * 4;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[1] = src[1];
        dst[2] = src[2];
        mydelay();
    }
    isPlaying = 0;
}

/* the middle of the picture grows */
void show_mod_5(unsigned char *pic, int w, int h, int x0, int y0)
{
    int x = 0, y = 0, j, m;
    unsigned int n;
    unsigned char *src, *dst, *s, *d;

    while (x <= w) {
        for (j = 0; j <= y; j++) {
            if (!isPlaying)
                return;
            src = pic + (w * ((h - y) / 2) + (w - x) / 2 + j * w) * 4;
            dst = (unsigned char *)(fb.mem + fb.offset + (SCREEN_W * ((h - y) / 2) + (w - x) / 2 + j * SCREEN_W) * 4);
            n = x * 4;
            d = dst;
            s = src;
            while (n--) {
                if (!isPlaying)
                    return;
                *d++ = *s++;
            }
        }
        if (y >= h && x >= w)
            break;
        if (y < h) {
            m = y + 3;
            if (h < m)
                m = h;
            y = m;
        }
        if (x < w) {
            m = x + 4;
            if (w < m)
                m = w;
            x = m;
        }
    }
    isPlaying = 0;
}

/* the picture comes in from the right */
void show_mod_1(unsigned char *pic, int w, int h, int x0, int y0)
{
    int x, j;
    unsigned int n;
    unsigned char *src, *dst, *s, *d;

    for (x = w - 5; x >= 0; x -= 5) {
        for (j = 0; j < h; j++) {
            if (!isPlaying)
                return;
            src = pic + j * w * 4;
            dst = (unsigned char *)(fb.mem + fb.offset + (j * SCREEN_W + x) * 4);
            n = (w - x) * 4;
            d = dst;
            s = src;
            while (n--) {
                if (!isPlaying)
                    return;
                *d++ = *s++;
            }
        }
    }
    isPlaying = 0;
}

/* the picture comes in from the left */
void show_mod_2(unsigned char *pic, int w, int h, int x0, int y0)
{
    int x = 0, j, m;
    unsigned int n;
    unsigned char *src, *dst;

    while (x <= w) {
        for (j = 0; j < h; j++) {
            if (!isPlaying)
                return;
            src = pic + (j * w + w - x) * 4;
            dst = (unsigned char *)(fb.mem + fb.offset + ((y0 + j) * SCREEN_W + x0) * 4);
            n = x * 4;
            while (n--) {
                if (!isPlaying)
                    return;
                *dst++ = *src++;
            }
        }
        if (x == w)
            break;
        m = x + 3;
        if (w < m)
            m = w;
        x = m;
    }
    isPlaying = 0;
}

/* the picture comes in from the bottom */
void show_mod_3(unsigned char *pic, int w, int h, int x0, int y0)
{
    int y, j;
    unsigned int n;
    unsigned char *src, *dst;

    for (y = h - 3; y >= 0; y -= 3) {
        dst = (unsigned char *)(fb.mem + fb.offset + (y * SCREEN_W + x0) * 4);
        for (j = 0; j <= h - y; j++) {
            if (!isPlaying)
                return;
            src = pic + j * w * 4;
            n = w * 4;
            while (n--) {
                if (!isPlaying)
                    return;
                *dst++ = *src++;
            }
        }
    }
    isPlaying = 0;
}

/* the picture comes in from the top */
void show_mod_4(unsigned char *pic, int w, int h, int x0, int y0)
{
    int y = 0, j, m;
    unsigned int i, n;
    unsigned char *src, *dst;

    while (y <= h) {
        for (j = 0; j <= y; j++) {
            if (!isPlaying)
                return;
            src = pic + w * 4 * (h - y + j);
            dst = (unsigned char *)(fb.mem + fb.offset + (j * SCREEN_W + x0) * 4);
            n = w * 4;
            while (n--) {
                if (!isPlaying)
                    return;
                *dst++ = *src++;
            }
        }
        if (y == h)
            break;
        m = y + 3;
        if (h < m)
            m = h;
        y = m;
    }
    isPlaying = 0;
}

/* the whole picture at once */
void show_mod_0(unsigned char *pic, int w, int h, int x0, int y0)
{
    int j;
    unsigned int n;
    unsigned char *src, *dst, *s, *d;

    for (j = 0; j < h; j++) {
        if (!isPlaying)
            return;
        src = pic + j * w * 4;
        dst = (unsigned char *)(fb.mem + fb.offset + (j * SCREEN_W + x0) * 4);
        n = w * 4;
        d = dst;
        s = src;
        while (n--) {
            if (!isPlaying)
                return;
            *d++ = *s++;
        }
    }
}

/* a circle that grows */
void show_mod_7(unsigned char *pic, int w, int h, int x0, int y0)
{
    int i, j, k, x, y, lines;
    unsigned int n;
    int *c;
    unsigned char *src, *dst, *s, *d;

    for (k = 0; k < 10; k++) {
        c = table[k];
        lines = c[0] * 2;
        y = c[1];
        for (j = 0; j < lines; j++) {
            if (!isPlaying)
                return;
            x = c[3 + j * 2];
            n = (c[4 + j * 2] - x) * 4;
            src = pic + (x + (y + j) * w) * 4;
            dst = (unsigned char *)(fb.mem + fb.offset + (x + (y + j) * SCREEN_W) * 4);
            s = src;
            d = dst;
            while (n--) {
                if (!isPlaying)
                    return;
                *d++ = *s++;
            }
            i = 20;
            while (--i) {
                if (!isPlaying)
                    return;
                mydelay();
            }
        }
    }
    show_mod_0(pic, w, h, x0, y0);
    isPlaying = 0;
}

void SaveScreen(void)
{
    int i;
    unsigned char *src = (unsigned char *)(fb.mem + fb.offset);

    for (i = 0; i <= LINE * 243; i++)
        screen[i] = src[i];
}

void ReloadScreen(void)
{
    int i;
    unsigned char *dst = (unsigned char *)(fb.mem + fb.offset);

    for (i = 0; i <= LINE * SCREEN_H; i++)
        dst[i] = screen[i];
}

void fb_memset(void *mem, int c, size_t n)
{
    memset(mem, c, n);
}

int fb_get_bpp(struct fb_dev *dev)
{
    if (dev->fd <= 0) {
        printf("fb device not open, open it first\n");
        return 0;
    }
    return dev->var.bits_per_pixel;
}

/* the old picture shrinks to its middle */
void show_mod_6(unsigned char *pic, int w, int h, int x0, int y0)
{
    int y, x, j, cw, ch;
    unsigned int n;
    unsigned char *src, *dst;

    memcpy(bmp_buf1, (void *)(fb.mem + fb.offset), FB_LEN);
    for (x = 0, y = 0; x <= w; x += 4, y += 3) {
        cw = w - x;
        ch = h - y;
        memcpy(bmp_buf0, pic, w * 4 * h);
        for (j = 0; j <= ch; j++) {
            if (!isPlaying)
                return;
            dst = bmp_buf0 + (w * (y / 2) + x / 2 + j * w) * 4;
            src = bmp_buf1 + (w * (y / 2) + x / 2 + j * w) * 4;
            n = cw * 4;
            while (n--) {
                if (!isPlaying)
                    return;
                *dst++ = *src++;
            }
        }
        memcpy((void *)(fb.offset + fb.mem), bmp_buf0, FB_LEN);
    }
    show_mod_0(pic, w, h, x0, y0);
    isPlaying = 0;
}

/* the old picture shrinks to a circle */
void show_mod_8(unsigned char *pic, int w, int h, int x0, int y0)
{
    int i, j, k, x, y, lines;
    unsigned int n;
    int *c;
    unsigned char *src, *dst;

    memcpy(bmp_buf1, (void *)(fb.mem + fb.offset), FB_LEN);
    for (k = 9; k >= 0; k--) {
        memcpy(bmp_buf0, pic, w * 4 * h);
        c = table[k];
        lines = c[0] * 2;
        y = c[1];
        for (j = 0; j < lines; j++) {
            if (!isPlaying)
                return;
            x = c[3 + j * 2];
            n = (c[4 + j * 2] - x) * 4;
            dst = bmp_buf0 + (x + (y + j) * w) * 4;
            src = bmp_buf1 + (x + (y + j) * w) * 4;
            while (n--) {
                if (!isPlaying)
                    return;
                *dst++ = *src++;
            }
            i = 20;
            while (--i) {
                if (!isPlaying)
                    return;
                mydelay();
            }
        }
        memcpy((void *)(fb.offset + fb.mem), bmp_buf0, FB_LEN);
    }
    show_mod_0(pic, w, h, x0, y0);
    isPlaying = 0;
}

void show_one_bmp(unsigned char *pic, int w, int h, int x0, int y0, int mode)
{
    switch (mode) {
    case 0:
        show_mod_17(pic, w, h, x0, y0);
        break;
    case 1:
        show_mod_18(pic, w, h, x0, y0);
        break;
    case 2:
        show_mod_19(pic, w, h, x0, y0);
        break;
    case 3:
        show_mod_20(pic, w, h, x0, y0);
        break;
    case 4:
        show_mod_13(pic, w, h, x0, y0);
        break;
    case 5:
        show_mod_5(pic, w, h, x0, y0);
        break;
    case 6:
        show_mod_6(pic, w, h, x0, y0);
        break;
    case 7:
        show_mod_7(pic, w, h, x0, y0);
        break;
    case 8:
        show_mod_8(pic, w, h, x0, y0);
        break;
    case 9:
        show_mod_14(pic, w, h, x0, y0);
        break;
    case 10:
        show_mod_15(pic, w, h, x0, y0);
        break;
    case 11:
        show_mod_16(pic, w, h, x0, y0);
        break;
    }
}

/* shows the picture with a transition other than the last one */
void show_aaa(unsigned char *pic)
{
    time_t now;
    int mode;

    time(&now);
    srand(now);
    mode = rand() % 12;
    if (mode == last_mode)
        mode = last_mode = (mode + 1) % 12;
    else
        last_mode = mode;
    isPlaying = 1;
    show_one_bmp(pic, SCREEN_W, SCREEN_H, 0, 0, mode);
    isPlaying = 0;
}

/* the picture comes in from the upper left corner */
void show_mod_9(unsigned char *pic, int w, int h, int x0, int y0)
{
    int y, x, j;
    unsigned int i, n;
    unsigned char *src, *dst;

    memcpy(bmp_buf1, (void *)(fb.mem + fb.offset), FB_LEN);
    for (x = 4, y = 3; x <= w; x += 4, y += 3) {
        memcpy(bmp_buf0, pic, w * 4 * h);
        for (j = 0; j < y; j++) {
            if (!isPlaying)
                return;
            dst = bmp_buf1 + (j * SCREEN_W) * 4;
            src = bmp_buf0 + (w * (h - y) + w - x + j * w) * 4;
            n = x * 4;
            for (i = 0; i < n; i++)
                *dst++ = *src++;
        }
        memcpy((void *)(fb.offset + fb.mem), bmp_buf1, FB_LEN);
    }
    isPlaying = 0;
}

/* the picture comes in from the lower right corner */
void show_mod_10(unsigned char *pic, int w, int h, int x0, int y0)
{
    int y, x, j;
    unsigned int i, n;
    unsigned char *src, *dst;

    memcpy(bmp_buf1, (void *)(fb.mem + fb.offset), FB_LEN);
    for (x = 4, y = 3; x <= w; x += 4, y += 3) {
        memcpy(bmp_buf0, pic, w * 4 * h);
        for (j = 0; j < y; j++) {
            if (!isPlaying)
                return;
            dst = bmp_buf1 + ((h - y + j) * SCREEN_W + w - x) * 4;
            src = bmp_buf0 + ((h - y) * w + j * w) * 4;
            n = x * 4;
            for (i = 0; i < n; i++)
                *dst++ = *src++;
        }
        memcpy((void *)(fb.offset + fb.mem), bmp_buf1, FB_LEN);
    }
    isPlaying = 0;
}

/* the picture comes in from the lower left corner */
void show_mod_11(unsigned char *pic, int w, int h, int x0, int y0)
{
    int y, x, j;
    unsigned int n;
    unsigned char *src, *dst, *s, *d;

    memcpy(bmp_buf1, (void *)(fb.mem + fb.offset), FB_LEN);
    for (x = 4, y = 3; x <= w; x += 4, y += 3) {
        memcpy(bmp_buf0, pic, w * 4 * h);
        for (j = 0; j < y; j++) {
            if (!isPlaying)
                return;
            src = bmp_buf0 + (j * w + w - x) * 4;
            dst = bmp_buf1 + ((h - y + j) * SCREEN_W) * 4;
            s = src;
            d = dst;
            n = x * 4;
            while (n--) {
                if (!isPlaying)
                    return;
                *d++ = *s++;
            }
        }
        memcpy((void *)(fb.offset + fb.mem), bmp_buf1, FB_LEN);
    }
    isPlaying = 0;
}

/* the picture comes in from the upper right corner */
void show_mod_12(unsigned char *pic, int w, int h, int x0, int y0)
{
    int y, x, j;
    unsigned int i, n;
    unsigned char *src, *dst;

    memcpy(bmp_buf1, (void *)(fb.mem + fb.offset), FB_LEN);
    for (x = 8, y = 6; x <= w; x += 8, y += 6) {
        memcpy(bmp_buf0, pic, w * 4 * h);
        for (j = 0; j < y; j++) {
            if (!isPlaying)
                return;
            dst = bmp_buf1 + (j * SCREEN_W + w - x) * 4;
            src = bmp_buf0 + ((h - y + j) * w) * 4;
            n = x * 4;
            for (i = 0; i < n; i++)
                *dst++ = *src++;
        }
        memcpy((void *)(fb.offset + fb.mem), bmp_buf1, FB_LEN);
        usleep(50000);
    }
    isPlaying = 0;
}

/* puts the contents of a file on the screen */
void show_file(const char *name)
{
    unsigned char *dst = (unsigned char *)(fb.mem + fb.offset);
    FILE *f = fopen(name, "r");

#ifndef __mips__                        /* Vendor bug: not checked */
    if (!f)
        return;
#endif
    fread(dst, 1, fb.fix.smem_len, f);
    fclose(f);
}

int fb_close(struct fb_dev *dev)
{
    int r = close(dev->fd);

    dev->fd = -1;
    return r;
}

void close_myfb(void)
{
    fb_close(&fb);
}

void StopShowImage(int reload)
{
    isPlaying = 0;
    if (reload)
        ReloadScreen();
    close_myfb();
}

int fb_open(struct fb_dev *dev)
{
    if ((dev->fd = open(dev->name, O_RDWR)) < 0) {
        printf("Error opening %s: %m. Check kernel config\n", dev->name);
        return 0;
    }
    if (ioctl(dev->fd, FBIOGET_VSCREENINFO, &dev->var) == -1) {
        printf("ioctl FBIOGET_VSCREENINFO\n");
        return 0;
    }
    if (ioctl(dev->fd, FBIOGET_FSCREENINFO, &dev->fix) == -1) {
        printf("ioctl FBIOGET_FSCREENINFO\n");
        return 0;
    }
    dev->offset = dev->fix.smem_start & 0xfff;
    dev->mem = (PTRNUM)mmap(NULL, dev->offset + dev->fix.smem_len, PROT_READ | PROT_WRITE, MAP_SHARED, dev->fd, 0);
    if ((void *)dev->mem == MAP_FAILED) {
        printf("mmap error! mem:%d offset:%d\n", (int)dev->mem, dev->offset);
        return 0;
    }
    return 1;
}

/* 1 if it did not work */
int init_myfb(int on)
{
    memset(&fb, 0, sizeof(fb));
    strcpy(fb.name, "/dev/fb0");
    if (!fb_open(&fb)) {
        printf("open frame buffer error\n");
        return 1;
    }
    return 0;
}

void fb_init(struct fb_dev *dev)
{
    memset(dev, 0, sizeof(*dev));
    strcpy(dev->name, "/dev/fb0");
    if (!fb_open(dev)) {
        fb_opened = 0;
        return;
    }
    fb_opened = 1;
}
