/*
 * libserialnum.so, libregisternum.so: the first 8 KB of the flash partition /dev/mtd1.
 *   0x0000  4096 bytes  registration data
 *   0x1000    16 bytes  serial number
 * Reading and writing are made from nandwrite.c of mtd-utils (C) 2000 Steven J. Hill, 2003 Thomas Gleixner, GPL 2.
 *
 * SERIAL_PAGE_2K: the older library, for flash with pages of 2 KB only.
 * SERIAL_DEVICE: the partition, for a test with another one.
 */
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/syscall.h>
#include <sys/types.h>

#include <mtd/mtd-user.h>

#include "np1x00_test_lib.h"
#include "serialnum.h"

#ifndef SERIAL_DEVICE
#define SERIAL_DEVICE   "/dev/mtd1"
#endif
#define SERIAL_SIZE     8192
#define SERIAL_OFFSET   4096

/* The kernels had other sizes of this structure, and the size is a part of the ioctl number. */
#ifdef SERIAL_PAGE_2K
#define PAGE_BUF        2048
#define OOB_BUF         64
#define ECC_BYTES       36
#else
#define PAGE_BUF        4096
#define OOB_BUF         128
#define ECC_BYTES       128
#endif

struct serial_oobinfo {
    uint32_t useecc;
    uint32_t eccbytes;
    uint32_t oobfree[8][2];
    uint32_t eccpos[ECC_BYTES];
};

struct serial_oobinfo_old {
    uint32_t useecc;
    uint32_t eccbytes;
    uint32_t oobfree[8][2];
    uint32_t eccpos[32];
};

/* Vendor bug: the ways to closeall leave the file open. */
#ifdef __mips__
#define CLOSE(fd)       close(fd)
#else
#define CLOSE(fd)       (close(fd), fd = -1)
#endif

#undef MEMSETOOBSEL
#undef MEMGETOOBSEL
#define MEMSETOOBSEL            _IOW('M', 9, struct serial_oobinfo)
#define MEMGETOOBSEL            _IOR('M', 10, struct serial_oobinfo)
#ifndef MTD_NANDECC_AUTOPLACE
#define MTD_NANDECC_AUTOPLACE   2
#endif

/* From the vendor's np1000_chk.h: active_key encrypted, and active_key */
static unsigned char encode_key[48 + 1] = {
    0xe9, 0xa6, 0x75, 0x73, 0x00, 0xba, 0x1e, 0xb6, 0xf8, 0x8b, 0x8b, 0xd2, 0xa6, 0xce, 0x8a, 0x47,
    0xd3, 0x95, 0x95, 0xff, 0x55, 0x41, 0x38, 0xf5, 0x94, 0x01, 0x89, 0xda, 0xdb, 0xaa, 0x01, 0x79,
    0xd4, 0xc2, 0x05, 0xcc, 0xf4, 0x55, 0x71, 0x13, 0xbd, 0x7f, 0x38, 0x59, 0x55, 0x4a, 0x3f, 0xaa, 0
};
static unsigned char active_key[48 + 1] = {
    0x2b, 0x39, 0xd9, 0x1b, 0x6b, 0x83, 0xe2, 0x06, 0x04, 0x43, 0x4a, 0x73, 0x74, 0xd4, 0x79, 0xe8,
    0xd5, 0x7d, 0x29, 0xb1, 0xf0, 0x34, 0x9b, 0x67, 0xe5, 0xcb, 0xd4, 0xf7, 0x81, 0x12, 0xb6, 0x2c,
    0x4b, 0x90, 0x47, 0x37, 0x94, 0xa9, 0x3d, 0x98, 0x6c, 0x87, 0x0d, 0x60, 0xdc, 0x06, 0x49, 0xb2, 0
};

#if defined(__mips__) && _MIPS_SIM == _ABIO32
#define __NR_np_3des_encode     (__NR_Linux + 321)
#define __NR_np_3des_decode     (__NR_Linux + 322)
#define NP_SYSCALL(nr, str, len, mode)  syscall(nr, str, len, mode)
#else
/* Only the vendor's kernel for MIPS has the calls; elsewhere these numbers may be other calls. */
#define NP_SYSCALL(nr, str, len, mode)  (errno = ENOSYS, -1)
#endif

static inline int np_3des_encode(char *str, int len, int mode)
{
    return NP_SYSCALL(__NR_np_3des_encode, str, len, mode);
}

static inline int np_3des_decode(char *str, int len, int mode)
{
    return NP_SYSCALL(__NR_np_3des_decode, str, len, mode);
}

int chk(int len, char *buf, char *buf2)
{
    int i;
    for (i = 0; i < len; i++) {
        if (buf[i] != buf2[i]) {
            printf("cmp bad\n");
            return 1;
        }
    }
    printf("cmp ok\n");
    return 0;
}

/* len: up to 48 */
int check_keys(int len)
{
    unsigned char cmp_key[48 + 8];

    memcpy(cmp_key, encode_key, len);
    if (np_3des_decode((char *)cmp_key, len, 0)) {
        printf("decode bad\n");
        return 2;
    }
    return chk(len, (char *)cmp_key, (char *)active_key);
}

/* Prints the two keys as C source */
void create_keys(int len)
{
    int i;
    int ret;
    unsigned char cmp_key[48 + 8];

    memcpy(cmp_key, active_key, len);
    printf("unsigned char source_is[%d+1]={ ", len);
    for (i = 0; i < len; i++)
        printf("0x%02x,", active_key[i]);
    printf("0x0 };\n");

    ret = np_3des_encode((char *)cmp_key, len, 0);
    if (ret)
        printf("error 1\n");
    printf("unsigned char encoded_is[%d+1]={ ", len);
    for (i = 0; i < len; i++)
        printf("0x%02x,", cmp_key[i]);
    printf("0x0 };\n");

    ret = np_3des_decode((char *)cmp_key, len, 0);
    if (ret)
        printf("error 2\n");
    printf("unsigned char decoded_is[%d+1]={ ", len);
    for (i = 0; i < len; i++)
        printf("0x%02x,", cmp_key[i]);
    printf("0x0 };\n");
}

#include "crc32.c"      /* ../libnp1000_test_lib: the table stands in this unit */

int serial_buffer_index = 0;            /* unused */
char *p_serial_inbuf = NULL;
char serial_inbuf[SERIAL_SIZE];
int registernumlen = REGISTERNUM_SIZE;
int serialnumlen = SERIALNUM_SIZE;

/*
 * Writes serial_inbuf from the start of the partition and reads it back for the checksum. Bad blocks are left out.
 * The block must have been erased. Vendor bug: para->sum is never set, so the result says nothing.
 */
static int write_flash(upgrade_para_t *para, int writeoob)
{
    int mtdoffset;
    int quiet;
    int blockalign;
    int fd;
    int pagelen;
    int i;
    int baderaseblock;
    int blockstart;
    unsigned long imglen;
    unsigned long checksum;
    unsigned long val;
    int ret;
    int readlen;
    int oobinfochanged;
    int unused;
    char pernum;
    char tmpper;
    struct serial_oobinfo autoplace_oobinfo = { .useecc = MTD_NANDECC_AUTOPLACE };
#ifndef SERIAL_PAGE_2K
    struct serial_oobinfo_old autoplace_oobinfo_old = { .useecc = MTD_NANDECC_AUTOPLACE };      /* unused */
#endif
    unsigned char writebuf[PAGE_BUF];
    unsigned char oobbuf[OOB_BUF];
    struct mtd_info_user meminfo;
    struct mtd_oob_buf oob;
    loff_t offs;
    struct serial_oobinfo old_oobinfo;
#ifndef SERIAL_PAGE_2K
    struct serial_oobinfo_old old_oobinfo_old;          /* unused */
#endif

    mtdoffset = 0;
    quiet = 1;
    blockalign = 1;
    blockstart = -1;
    imglen = 0;
    checksum = 0;
    val = 0;
    oobinfochanged = 0;
    unused = 0;

    if ((fd = open(para->dev, O_RDWR)) == -1) {
        perror("open flash");
        return -1;
    }
    if (ioctl(fd, MEMGETINFO, &meminfo) != 0) {
        perror("MEMGETINFO");
        close(fd);
        return -1;
    }
    meminfo.erasesize *= blockalign;

    if (!(meminfo.oobsize == 16 && meminfo.writesize == 512) &&
        !(meminfo.oobsize == 8 && meminfo.writesize == 256) &&
#ifndef SERIAL_PAGE_2K
        !(meminfo.oobsize == 128 && meminfo.writesize == 4096) &&
#endif
        !(meminfo.oobsize == 64 && meminfo.writesize == 2048)) {
        fprintf(stderr, "Unknown flash (not normal NAND)\n");
        close(fd);
        return -1;
    }

#ifdef SERIAL_PAGE_2K
    if (ioctl(fd, MEMGETOOBSEL, &old_oobinfo) != 0) {
        perror("MEMGETOOBSEL");
        close(fd);
        return -1;
    }
    if (old_oobinfo.useecc != MTD_NANDECC_AUTOPLACE) {
        if (ioctl(fd, MEMSETOOBSEL, &autoplace_oobinfo) != 0) {
            perror("MEMSETOOBSEL");
            close(fd);
            return -1;
        }
        oobinfochanged = 1;
    }
    oob.length = meminfo.oobsize;
#else
    if (meminfo.writesize == 4096)
        oob.length = 128;
    else
        oob.length = 64;
#endif
    oob.ptr = oobbuf;

    imglen = para->len;
    pagelen = meminfo.writesize + ((writeoob == 1) ? meminfo.oobsize : 0);
    p_serial_inbuf = serial_inbuf;
    if ((imglen % pagelen) != 0) {
        perror("Input file is not page aligned");
        goto closeall;
    }
    if (((imglen / pagelen) * meminfo.writesize) > (meminfo.size - mtdoffset)) {
        fprintf(stderr, "Image %lu bytes, NAND page %d bytes, OOB area %u bytes, device size %u bytes\n",
                imglen, pagelen, meminfo.writesize, meminfo.size);
        perror("Input file does not fit into device");
        goto closeall;
    }

    tmpper = -1;
    while (imglen && (mtdoffset < meminfo.size)) {
        pernum = ((unsigned long long)para->curr_size + (unsigned long long)para->len - imglen) * 100 / para->total_size;
        if (pernum != tmpper) {
            printf("pernum = %d%%\n", pernum);
            tmpper = pernum;
        }
        while (blockstart != (mtdoffset & (~meminfo.erasesize + 1))) {
            blockstart = mtdoffset & (~meminfo.erasesize + 1);
            offs = blockstart;
            baderaseblock = 0;
            if (!quiet)
                fprintf(stdout, "Writing data to block %x\n", blockstart);
            do {
                if ((ret = ioctl(fd, MEMGETBADBLOCK, &offs)) < 0) {
                    perror("ioctl(MEMGETBADBLOCK)");
                    goto closeall;
                }
                if (ret == 1) {
                    baderaseblock = 1;
                    if (!quiet)
                        fprintf(stderr, "Bad block at %x, %u block(s) from %x will be skipped\n",
                                (int)offs, blockalign, blockstart);
                }
                if (baderaseblock)
                    mtdoffset = blockstart + meminfo.erasesize;
                offs += meminfo.erasesize / blockalign;
            } while (offs < blockstart + meminfo.erasesize);
        }
        readlen = meminfo.writesize;
        memcpy(writebuf, p_serial_inbuf, readlen);
        p_serial_inbuf += readlen;
        if (writeoob) {
            oob.start = mtdoffset;
            if (ioctl(fd, MEMWRITEOOB, &oob) != 0) {
                perror("ioctl(MEMWRITEOOB)");
                goto closeall;
            }
            imglen -= meminfo.oobsize;
        }
        if (pwrite(fd, writebuf, meminfo.writesize, mtdoffset) != meminfo.writesize) {
            perror("pwrite");
            goto closeall;
        }
        imglen -= readlen;
        mtdoffset += meminfo.writesize;
    }
    CLOSE(fd);
    if (imglen != 0) {
        perror("Data did not fit into device, due to bad blocks\n");
        goto closeall;
    }

    memset(writebuf, 0, sizeof(writebuf));
    mtdoffset = 0;
    if ((fd = open(para->dev, O_RDWR)) == -1) {
        perror("open flash");
        goto closeall;
    }
    imglen = para->len;
    tmpper = -1;
    while (imglen && (mtdoffset < meminfo.size)) {
        pernum = ((unsigned long long)para->curr_size + (unsigned long long)para->len - imglen) * 100 / para->total_size;
        if (pernum != tmpper) {
            printf("pernum = %d%%\n", pernum);
            tmpper = pernum;
        }
        /* Vendor bug: blockstart is still the last block, so a bad first block is read here, not left out. */
        while (blockstart != (mtdoffset & (~meminfo.erasesize + 1))) {
            blockstart = mtdoffset & (~meminfo.erasesize + 1);
            offs = blockstart;
            baderaseblock = 0;
            if (!quiet)
                fprintf(stdout, "Writing data to block %x\n", blockstart);
            do {
                if ((ret = ioctl(fd, MEMGETBADBLOCK, &offs)) < 0) {
                    perror("ioctl(MEMGETBADBLOCK)");
                    goto closeall;
                }
                if (ret == 1) {
                    baderaseblock = 1;
                    if (!quiet)
                        fprintf(stderr, "Bad block at %x, %u block(s) from %x will be skipped\n",
                                (int)offs, blockalign, blockstart);
                }
                if (baderaseblock)
                    mtdoffset = blockstart + meminfo.erasesize;
                offs += meminfo.erasesize / blockalign;
            } while (offs < blockstart + meminfo.erasesize);
        }
        readlen = meminfo.writesize;
        if (pread(fd, writebuf, meminfo.writesize, mtdoffset) != meminfo.writesize) {
            perror("pwrite");
            goto closeall;
        }
        imglen -= readlen;
        checksum = crc32(val, writebuf, meminfo.writesize);
        val = checksum;
        if (writeoob) {
            oob.start = mtdoffset;
            if (ioctl(fd, MEMREADOOB, &oob) != 0) {
                perror("ioctl(MEMWRITEOOB)");
                goto closeall;
            }
            oob.ptr[0] = 0xff;
            oob.ptr[1] = 0xff;
            for (i = 28; i < OOB_BUF; i++)
                oob.ptr[i] = 0xff;
            checksum = crc32(val, oob.ptr, meminfo.oobsize);
            val = checksum;
            imglen -= meminfo.oobsize;
        }
        mtdoffset += meminfo.writesize;
    }
    printf("checksum = 0x%02x\n", (unsigned int)checksum);
    CLOSE(fd);

closeall:
    if (oobinfochanged) {
        if (ioctl(fd, MEMSETOOBSEL, &old_oobinfo) != 0) {
            perror("MEMSETOOBSEL");     /* Vendor bug: always so, the file is closed by now */
            close(fd);
            return -1;
        }
    }
#ifndef __mips__
    if (fd != -1)
        close(fd);
#endif
    if (para->sum == checksum)
        return 0;
    else
        return -1;
}

/* Reads the start of the partition into serial_inbuf. The result says nothing, as above. */
static int read_flash(upgrade_para_t *para, int readoob)
{
    int mtdoffset;
    int quiet;
    int blockalign;
    int fd;
    int pagelen;
    int i;
    int baderaseblock;
    int blockstart;
    unsigned long imglen;
    unsigned long checksum;
    unsigned long val;
    int ret;
    int readlen;
    int oobinfochanged;
    int unused;
    char pernum;
    char tmpper;
    struct serial_oobinfo autoplace_oobinfo = { .useecc = MTD_NANDECC_AUTOPLACE };
    unsigned char writebuf[PAGE_BUF];
    unsigned char oobbuf[OOB_BUF];
    struct mtd_info_user meminfo;
    struct mtd_oob_buf oob;
    loff_t offs;
    struct serial_oobinfo old_oobinfo;

    mtdoffset = 0;
    quiet = 1;
    blockalign = 1;
    blockstart = -1;
    imglen = 0;
    checksum = 0;
    val = 0;
    oobinfochanged = 0;
    unused = 0;

    if ((fd = open(para->dev, O_RDWR)) == -1) {
        perror("open flash");
        return -1;
    }
    if (ioctl(fd, MEMGETINFO, &meminfo) != 0) {
        perror("MEMGETINFO");
        close(fd);
        return -1;
    }
    meminfo.erasesize *= blockalign;

    if (!(meminfo.oobsize == 16 && meminfo.writesize == 512) &&
        !(meminfo.oobsize == 8 && meminfo.writesize == 256) &&
#ifndef SERIAL_PAGE_2K
        !(meminfo.oobsize == 128 && meminfo.writesize == 4096) &&
#endif
        !(meminfo.oobsize == 64 && meminfo.writesize == 2048)) {
        fprintf(stderr, "Unknown flash (not normal NAND)\n");
        close(fd);
        return -1;
    }

#ifdef SERIAL_PAGE_2K
    if (ioctl(fd, MEMGETOOBSEL, &old_oobinfo) != 0) {
        perror("MEMGETOOBSEL");
        close(fd);
        return -1;
    }
    if (old_oobinfo.useecc != MTD_NANDECC_AUTOPLACE) {
        if (ioctl(fd, MEMSETOOBSEL, &autoplace_oobinfo) != 0) {
            perror("MEMSETOOBSEL");
            close(fd);
            return -1;
        }
        oobinfochanged = 1;
    }
    oob.length = meminfo.oobsize;
#else
    if (meminfo.writesize == 4096)
        oob.length = 128;
    else
        oob.length = 64;
#endif
    oob.ptr = oobbuf;

    imglen = para->len;
    pagelen = meminfo.writesize + ((readoob == 1) ? meminfo.oobsize : 0);
    p_serial_inbuf = serial_inbuf;
    if ((imglen % pagelen) != 0) {
        perror("Input file is not page aligned");
        goto closeall;
    }
    if (((imglen / pagelen) * meminfo.writesize) > (meminfo.size - mtdoffset)) {
        fprintf(stderr, "Image %lu bytes, NAND page %d bytes, OOB area %u bytes, device size %u bytes\n",
                imglen, pagelen, meminfo.writesize, meminfo.size);
        perror("Input file does not fit into device");
        goto closeall;
    }

    tmpper = -1;
    memset(writebuf, 0, sizeof(writebuf));
    mtdoffset = 0;
#ifndef __mips__
    close(fd);          /* Vendor bug: each call leaves one file open */
#endif
    if ((fd = open(para->dev, O_RDWR)) == -1) {
        perror("open flash");
        goto closeall;
    }
    imglen = para->len;
    tmpper = -1;
    while (imglen && (mtdoffset < meminfo.size)) {
        pernum = ((unsigned long long)para->curr_size + (unsigned long long)para->len - imglen) * 100 / para->total_size;
        if (pernum != tmpper) {
            printf("pernum = %d%%\n", pernum);
            tmpper = pernum;
        }
        while (blockstart != (mtdoffset & (~meminfo.erasesize + 1))) {
            blockstart = mtdoffset & (~meminfo.erasesize + 1);
            offs = blockstart;
            baderaseblock = 0;
            if (!quiet)
                fprintf(stdout, "Writing data to block %x\n", blockstart);
            do {
                if ((ret = ioctl(fd, MEMGETBADBLOCK, &offs)) < 0) {
                    perror("ioctl(MEMGETBADBLOCK)");
                    goto closeall;
                }
                if (ret == 1) {
                    baderaseblock = 1;
                    if (!quiet)
                        fprintf(stderr, "Bad block at %x, %u block(s) from %x will be skipped\n",
                                (int)offs, blockalign, blockstart);
                }
                if (baderaseblock)
                    mtdoffset = blockstart + meminfo.erasesize;
                offs += meminfo.erasesize / blockalign;
            } while (offs < blockstart + meminfo.erasesize);
        }
        readlen = meminfo.writesize;
        if (pread(fd, writebuf, meminfo.writesize, mtdoffset) != meminfo.writesize) {
            perror("pwrite");
            goto closeall;
        }
        imglen -= readlen;
        memcpy(p_serial_inbuf, writebuf, readlen);
        p_serial_inbuf += readlen;
        checksum = crc32(val, writebuf, meminfo.writesize);
        val = checksum;
        if (readoob) {
            oob.start = mtdoffset;
            if (ioctl(fd, MEMREADOOB, &oob) != 0) {
                perror("ioctl(MEMWRITEOOB)");
                goto closeall;
            }
            oob.ptr[0] = 0xff;
            oob.ptr[1] = 0xff;
            for (i = 28; i < OOB_BUF; i++)
                oob.ptr[i] = 0xff;
            checksum = crc32(val, oob.ptr, meminfo.oobsize);
            val = checksum;
            imglen -= meminfo.oobsize;
        }
        mtdoffset += meminfo.writesize;
    }
    printf("checksum = 0x%02x\n", (unsigned int)checksum);
    CLOSE(fd);

closeall:
    if (oobinfochanged) {
        if (ioctl(fd, MEMSETOOBSEL, &old_oobinfo) != 0) {
            perror("MEMSETOOBSEL");     /* Vendor bug: always so, the file is closed by now */
            close(fd);
            return -1;
        }
    }
#ifndef __mips__
    if (fd != -1)
        close(fd);
#endif
    if (para->sum == checksum)
        return 0;
    else
        return -1;
}

static void hexdump(int cnt, unsigned char *data)
{
    int i;
    int run;
    int offset = 0;

    while (cnt) {
        printf("%04X : ", offset);
        if (cnt >= 16)
            run = 16;
        else
            run = cnt;
        cnt -= run;
        for (i = 0; i < run; i++)
            printf("%02X ", (unsigned int)data[i]);
        printf(": ");
        for (i = 0; i < run; i++)
            printf("%c", isprint(data[i]) ? data[i] : '.');
        printf("\n");
        data += 16;
        offset += run;
    }
}

void test(void)
{
    upgrade_para_t para;

    para.dev = SERIAL_DEVICE;
    para.off = 0;
    para.len = SERIAL_SIZE;
    para.curr_size = 0;
    para.total_size = SERIAL_SIZE;
    memset(serial_inbuf, 0x55, SERIAL_SIZE);
    write_flash(&para, 0);
    printf("-----------test  read data !-------------- \n");
    memset(serial_inbuf, 0, SERIAL_SIZE);
    read_flash(&para, 0);
    hexdump(128, (unsigned char *)serial_inbuf);
    memset(serial_inbuf, 0, SERIAL_SIZE);
    read_flash(&para, 0);
    hexdump(128, (unsigned char *)serial_inbuf);
}

static void write_buffer(void)
{
    upgrade_para_t para;

    para.dev = SERIAL_DEVICE;
    para.off = 0;
    para.len = SERIAL_SIZE;
    para.curr_size = 0;
    para.total_size = SERIAL_SIZE;
    write_flash(&para, 0);
}

static void read_buffer(void)
{
    upgrade_para_t para;

    para.dev = SERIAL_DEVICE;
    para.off = 0;
    para.len = SERIAL_SIZE;
    para.curr_size = 0;
    para.total_size = SERIAL_SIZE;
    memset(serial_inbuf, 0, SERIAL_SIZE);
#ifndef __mips__
    p_serial_inbuf = NULL;
#endif
    read_flash(&para, 0);
}

/*
 * Vendor bugs in the set functions: if reading fails, the other number is lost, as the empty buffer is written all the
 * same; if erasing or writing fails, both are lost, and the result is still 0. The number itself is not checked.
 * Off MIPS nothing is written after a failed read, and the result is -1.
 */
#ifdef __mips__
#define CHECK_READ()
#else
#define CHECK_READ()    do { if (p_serial_inbuf != serial_inbuf + SERIAL_SIZE) return -1; } while (0)
#endif

int setserialnum(const char *serial)
{
    char buf[SERIALNUM_SIZE] = { 0 };

#ifdef __mips__
    memcpy(buf, serial, SERIALNUM_SIZE);        /* Vendor bug: the callers' texts have 13 bytes */
#else
    strncpy(buf, serial, SERIALNUM_SIZE);
#endif
    read_buffer();
    CHECK_READ();
    memcpy(serial_inbuf + SERIAL_OFFSET, buf, SERIALNUM_SIZE);
    system(" /usr/sbin/flash_erase " SERIAL_DEVICE " ");        /* the first block */
    write_buffer();
    return 0;
}

int getserialnum(char *serial)
{
    char buf[SERIALNUM_SIZE] = { 0 };

    read_buffer();
    memcpy(buf, serial_inbuf + SERIAL_OFFSET, SERIALNUM_SIZE);
    memcpy(serial, buf, SERIALNUM_SIZE);
    CHECK_READ();
    return 0;
}

int setregisternum(const char *data)
{
    char buf[REGISTERNUM_SIZE + 32] = { 0 };

    memcpy(buf, data, REGISTERNUM_SIZE);
    read_buffer();
    CHECK_READ();
    memcpy(serial_inbuf, buf, REGISTERNUM_SIZE);
    system(" /usr/sbin/flash_erase " SERIAL_DEVICE " ");
    write_buffer();
    return 0;
}

int getregisternum(char *data)
{
    read_buffer();
    memcpy(data, serial_inbuf, REGISTERNUM_SIZE);
    CHECK_READ();
    return 0;
}
