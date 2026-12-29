/*
 * libnp1000_test_lib.so: reads and writes the NAND flash past the kernel, by the registers of the JZ4740. Made from
 * Ingenic's NAND programmer for Linux. Vendor bug: the kernel's driver may work on the same flash at the same time,
 * and the five mappings stay after each call.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>

#include "np1x00_test_lib.h"
#include "jz4740_nand.h"
#include "crc32.h"

static volatile unsigned char *gpiobase;
static volatile unsigned char *emcbase;
static volatile unsigned char *addrport;
static volatile unsigned char *dataport;
static volatile unsigned char *cmdport;
static u32 bus = 8, row = 3, pagesize = NAND_PAGE, oobsize;
static u32 ppb = 128;
static u32 forced = 0;

static void hexdump(int cnt, unsigned char *data)
{
    int i;
    int run;
    int offset;

    offset = 0;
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

static void dumpbuf(u8 *p, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        if (i % 16 == 0)
            fprintf(stderr, "\n");
        fprintf(stderr, "%02x ", p[i]);
    }
    if (i % 16 == 0)
        fprintf(stderr, "\n");
    fprintf(stderr, "\n");
}

static int op_total, op_cur;
static void progress_init(const char *str, int total)
{
    int i;
    fprintf(stderr, "%s:", str);
    for (i = 0; i < 40; i++)
        fprintf(stderr, " ");
    op_total = total;
    op_cur = 0;
}

static void progress(int total, int current)
{
    static int percent, pointer;
    int v, i;
    current += 1;
    v = current * 100 / total;
    if (v != percent || total == current) {
        percent = v;
        pointer = current * 32 / total;
        for (i = 0; i < 40; i++)
            fprintf(stderr, "\b");
        fprintf(stderr, "[");
        for (i = 0; i < pointer; i++)
            fprintf(stderr, "#");
        for (i = 0; i < 32 - pointer; i++)
            fprintf(stderr, " ");
        fprintf(stderr, "] ");
        fprintf(stderr, "%3d %c", percent, '%');
    }
}

static void progress_fini(void)
{
    fprintf(stderr, "\n");
}

static u16 readbuf[NAND_PAGE];

static void op_notify(int r)
{
    switch (r) {
    case 0:
        progress(op_total, op_cur++);
        break;
    default:
        break;
    }
}

/* Never called */
static u32 NAND_query(void)
{
    u32 r;
    r = nand_query_4740();
    fprintf(stderr, "%04x\n", r);
    return r;
}

static int NAND_erase(int blk_num, int sblk)
{
    int i, j;
    u32 cur, rowaddr;

    cur = sblk * ppb;
    progress_init("Erase", blk_num);
    nand_erase_4740(blk_num, sblk, forced, op_notify);
    progress_fini();
    return 0;
}

/* Never called */
static int NAND_read(int blk_num, int sblk)
{
    u32 cur_page;
    char xxx_buf[350 * 2048] = { 0 };
    int i;
    i = nand_read_4740(xxx_buf, sblk, blk_num, NO_OOB, &cur_page);
    hexdump(blk_num * NAND_PAGE, xxx_buf);
    return i;
}

/* Never called */
static int NAND_read_bak(int blk_num, int sblk)
{
    u32 i, j, k, l, r;
    u32 cur, rowaddr, tmp, eccblock, *oobbuf;
    u8 *tmpbuf;

    cur = sblk * ppb;
    i = 0;
    while (i < blk_num) {
restart:
        for (j = 0; j < ppb; j++) {
            r = nand_read_page_4740(readbuf, cur + j);
            oobbuf = (u32 *)((unsigned long)readbuf + pagesize);
            switch (r) {
            case -2:
                fprintf(stderr, "Block[%d] Page[%d]:oob0:%08x", (cur + j) / ppb, cur + j, oobbuf[0]);
                dumpbuf((u8 *)readbuf, pagesize + oobsize);
                cur += ppb;
                goto restart;
            case -1:
                fprintf(stderr, "ECC Error: Block[%d] Page[%d]:oob1:%08x", (cur + j) / ppb, cur + j, oobbuf[1]);
                dumpbuf((u8 *)readbuf, pagesize + oobsize);
                break;
            }
        }
        cur += ppb;
        i++;
    }
    if (r == -1)
        return -1;
    else
        return 0;
}

static u32 woob[16];            /* unused */

static int NAND_program(upgrade_para_t *para, FILE *fn, unsigned long len, int sblk)
{
    int fd;
    struct stat filestat;       /* unused, like others below */
    u32 size, ecc_buf[32], i, j, k, l, blocks, pages, cur, rowaddr;
    u16 *context;
    u8 *tmpbuf;
    u32 eccblock;

    size = (len + NAND_PAGE - 1) & ~(NAND_PAGE - 1);
    pages = size / pagesize;
    fseek(para->fp, para->off, SEEK_SET);
    fd = fileno(fn);
    context = (u16 *)mmap(0, size, PROT_READ, MAP_SHARED, fd, 0);
    tmpbuf = (u8 *)context + para->off;
    blocks = (pages + ppb) / ppb;
    eccblock = pagesize / 256;
    fprintf(stderr, "Erase %d blocks from %d first.\n", blocks, sblk);
    NAND_erase(blocks, sblk);
    progress_init("Burning", pages);
    printf("--------------- sblk =  %d ,pages = %d  totalsize= %d ------\n", sblk, pages, size);
    /* Vendor bug: the third argument is a page, not a block (right only for block 0) */
    nand_program_4740(para, tmpbuf, sblk, pages, NULL, NO_OOB);
    progress_fini();
    return 0;
}

#ifndef TEST_LIB_ROOTFS
/*
 * The same for the boot loader: in its first block only the first 2 KB of each page count, because the CPU reads it
 * with that page size. After them the checksum takes the last page's 2 KB another 128 times. Vendor bugs:
 * nand_read_4740() writes a whole page, past buffer1 (into buffer2 behind it); only half of buffer is cleared.
 */
int jz4740_read_raw_nand_fornandboot(upgrade_para_t *para, unsigned long *checksum)
{
    int opt_c, fd, rev, sblk = 0, blk_num, flg = -1;
    long flash_addr_offset, file_addr_offset;
    unsigned long imglen;
    FILE *file_fp;
    u32 size, pages, val = 0, spage = 0, cur_page;

    imglen = para->len;
    flash_addr_offset = strtol(para->dev, NULL, 0);
    file_fp = para->fp;
    file_addr_offset = para->off;
    sblk = flash_addr_offset / (128 * NAND_PAGE);
    spage = sblk * ppb;
    cur_page = spage;
    if (pagesize != NAND_PAGE && pagesize != NAND_PAGE_OLD)
        pagesize = NAND_PAGE_OLD;
    oobsize = pagesize / 32;
    size = (imglen + NAND_PAGE - 1) & ~(NAND_PAGE - 1);
    pages = size / pagesize;
    fprintf(stderr, "Start block is: %d\n", sblk);
    fprintf(stderr, "nandflash parameters --------------------\n");
    fprintf(stderr, "BUS width:%d\nRow addr cycle: %d\nPage size: %d (bytes)\nOOB size: %d (bytes)\nPage per block: %d\n",
        bus, row, pagesize, oobsize, ppb);
    /* The register pages, uncached, and the three addresses of the NAND flash */
    fd = open("/dev/mem", O_RDWR);
    if (fd <= 0) {
        fprintf(stderr, "ERR: can't open /dev/mem\n");
        return -1;
    }
    gpiobase = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0x10010000);
    emcbase = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0x13010000);
    cmdport = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0x18008000);
    addrport = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0x18010000);
    dataport = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0x18000000);
    close(fd);
    if (gpiobase == 0 || gpiobase == (unsigned char *)-1 ||
        emcbase == 0 || emcbase == (unsigned char *)-1 ||
        cmdport == 0 || cmdport == (unsigned char *)-1 ||
        addrport == 0 || addrport == (unsigned char *)-1 ||
        dataport == 0 || dataport == (unsigned char *)-1) {
        perror(" mmap failed:");
        return -1;
    }
    nand_init_4740(bus, row, pagesize, ppb, (unsigned long)gpiobase, (unsigned long)emcbase, (unsigned long)addrport,
        (unsigned long)dataport, (unsigned long)cmdport);

    char buffer[NAND_PAGE] = { 0 };
#ifdef __mips__
    char buffer1[2048] = { 0 };
#else
    char buffer1[NAND_PAGE] = { 0 };
#endif
    char buffer2[2048] = { 0 };
    int i;
    for (i = 0; i < 128; i++) {
        memset(buffer, 0, 2048);
        rev = nand_read_4740(buffer1, spage + i, 1, NO_OOB, &cur_page);
        spage = cur_page;
        *checksum = crc32(val, buffer1, 2048);
        val = *checksum;
        imglen -= NAND_PAGE;
    }
    printf("val1 = 0x%x---------by jerry\n", val);
    for (i = 0; i < 128; i++) {
        *checksum = crc32(val, buffer1, 2048);
        val = *checksum;
    }
    for (i = 128; i < pages; i++) {
        memset(buffer, 0, sizeof(buffer));
        rev = nand_read_4740(buffer, spage + i, 1, NO_OOB, &cur_page);
        spage = cur_page;
        *checksum = crc32(val, buffer, NAND_PAGE);
        val = *checksum;
        imglen -= NAND_PAGE;
        if (imglen <= NAND_PAGE) {
            rev = nand_read_4740(buffer, spage + i + 1, 1, NO_OOB, &cur_page);
            spage = cur_page;
            *checksum = crc32(val, buffer, imglen);
            val = *checksum;
            break;
        }
    }
    nand_fini_4740();
    return rev;
}
#endif

/* para->dev: the address in the flash as text. The checksum of para->len bytes from there */
int jz4740_read_raw_nand(upgrade_para_t *para, unsigned long *checksum)
{
    int opt_c, fd, rev, sblk = 0, blk_num, flg = -1;
    long flash_addr_offset, file_addr_offset;
    unsigned long imglen;
    FILE *file_fp;
    u32 size, pages, val = 0, spage = 0, cur_page;

    imglen = para->len;
    flash_addr_offset = strtol(para->dev, NULL, 0);
    file_fp = para->fp;
    file_addr_offset = para->off;
    sblk = flash_addr_offset / (128 * NAND_PAGE);
    spage = sblk * ppb;
    cur_page = spage;
    if (pagesize != NAND_PAGE && pagesize != NAND_PAGE_OLD)
        pagesize = NAND_PAGE_OLD;
    oobsize = pagesize / 32;
    size = (imglen + NAND_PAGE - 1) & ~(NAND_PAGE - 1);
    pages = size / pagesize;
    fprintf(stderr, "Start block is: %d\n", sblk);
    fprintf(stderr, "nandflash parameters --------------------\n");
    fprintf(stderr, "BUS width:%d\nRow addr cycle: %d\nPage size: %d (bytes)\nOOB size: %d (bytes)\nPage per block: %d\n",
        bus, row, pagesize, oobsize, ppb);
    /* The register pages, uncached, and the three addresses of the NAND flash */
    fd = open("/dev/mem", O_RDWR);
    if (fd <= 0) {
        fprintf(stderr, "ERR: can't open /dev/mem\n");
        return -1;
    }
    gpiobase = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0x10010000);
    emcbase = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0x13010000);
    cmdport = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0x18008000);
    addrport = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0x18010000);
    dataport = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0x18000000);
    close(fd);
    if (gpiobase == 0 || gpiobase == (unsigned char *)-1 ||
        emcbase == 0 || emcbase == (unsigned char *)-1 ||
        cmdport == 0 || cmdport == (unsigned char *)-1 ||
        addrport == 0 || addrport == (unsigned char *)-1 ||
        dataport == 0 || dataport == (unsigned char *)-1) {
        perror(" mmap failed:");
        return -1;
    }
    nand_init_4740(bus, row, pagesize, ppb, (unsigned long)gpiobase, (unsigned long)emcbase, (unsigned long)addrport,
        (unsigned long)dataport, (unsigned long)cmdport);

    char buffer[NAND_PAGE] = { 0 };
    int i;
    for (i = 0; i < pages; i++) {
        memset(buffer, 0, sizeof(buffer));
        rev = nand_read_4740(buffer, spage + i, 1, NO_OOB, &cur_page);
        spage = cur_page;
        *checksum = crc32(val, buffer, NAND_PAGE);
        val = *checksum;
        imglen -= NAND_PAGE;
        if (imglen <= NAND_PAGE) {
            rev = nand_read_4740(buffer, spage + i + 1, 1, NO_OOB, &cur_page);
            spage = cur_page;
            *checksum = crc32(val, buffer, imglen);
            val = *checksum;
            break;
        }
    }
    nand_fini_4740();
    return rev;
}

/* Vendor bug: always writes from block 0 on, whatever para->dev says. */
int jz4740_nandflash_write(upgrade_para_t *para)
{
    int opt_c, fd, rev, sblk = 0, blk_num, flg = -1;
    long flash_addr_offset, file_addr_offset;
    unsigned long imglen;
    FILE *file_fp;

    imglen = para->len;
    flash_addr_offset = strtol(para->dev, NULL, 0);
    file_fp = para->fp;
    file_addr_offset = para->off;
    if (pagesize != NAND_PAGE && pagesize != NAND_PAGE_OLD)
        pagesize = NAND_PAGE_OLD;
    oobsize = pagesize / 32;
    fprintf(stderr, "Start block is: %d\n", sblk);
    fprintf(stderr, "nandflash parameters --------------------\n");
    fprintf(stderr, "BUS width:%d\nRow addr cycle: %d\nPage size: %d (bytes)\nOOB size: %d (bytes)\nPage per block: %d\n",
        bus, row, pagesize, oobsize, ppb);
    /* The register pages, uncached, and the three addresses of the NAND flash */
    fd = open("/dev/mem", O_RDWR);
    if (fd <= 0) {
        fprintf(stderr, "ERR: can't open /dev/mem\n");
        return -1;
    }
    gpiobase = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0x10010000);
    emcbase = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0x13010000);
    cmdport = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0x18008000);
    addrport = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0x18010000);
    dataport = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0x18000000);
    close(fd);
    if (gpiobase == 0 || gpiobase == (unsigned char *)-1 ||
        emcbase == 0 || emcbase == (unsigned char *)-1 ||
        cmdport == 0 || cmdport == (unsigned char *)-1 ||
        addrport == 0 || addrport == (unsigned char *)-1 ||
        dataport == 0 || dataport == (unsigned char *)-1) {
        perror(" mmap failed:");
        return -1;
    }
    nand_init_4740(bus, row, pagesize, ppb, (unsigned long)gpiobase, (unsigned long)emcbase, (unsigned long)addrport,
        (unsigned long)dataport, (unsigned long)cmdport);
    rev = NAND_program(para, file_fp, imglen, sblk);
    nand_fini_4740();
    return rev;
}

/* By its name for the NOR flash */
int nor_write(upgrade_para_t *para)
{
#ifdef __mips__
    jz4740_nandflash_write(para);       /* Vendor bug: no return value */
#else
    return jz4740_nandflash_write(para);
#endif
}
