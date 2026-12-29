/*
 * Common NAND Flash operations for JZ4740.
 *
 * This software is free.
 *
 * Ingenic's file of the NAND programmer (published with usb-boot and in xburst-tools), as the vendor of the NP1500
 * changed it: progress texts, the checksum after writing, curr_page. "RE:" marks our notes.
 */
#include <stdio.h>
#include <string.h>

#include "np1x00_test_lib.h"
#include "jz4740_nand.h"
#include "crc32.h"

#define __nand_enable()         (REG_EMC_NFCSR |= EMC_NFCSR_NFE1 | EMC_NFCSR_NFCE1)
#define __nand_disable()        (REG_EMC_NFCSR &= ~(EMC_NFCSR_NFCE1))
#define __nand_ecc_rs_encoding()        (REG_EMC_NFECR = EMC_NFECR_ECCE | EMC_NFECR_ERST | EMC_NFECR_RS | EMC_NFECR_RS_ENCODING)
#define __nand_ecc_rs_decoding()        (REG_EMC_NFECR = EMC_NFECR_ECCE | EMC_NFECR_ERST | EMC_NFECR_RS | EMC_NFECR_RS_DECODING)
#define __nand_ecc_disable()    (REG_EMC_NFECR &= ~EMC_NFECR_ECCE)
#define __nand_ecc_encode_sync()        while (!(REG_EMC_NFINTS & EMC_NFINTS_ENCF))
#define __nand_ecc_decode_sync()        while (!(REG_EMC_NFINTS & EMC_NFINTS_DECF))

#define __nand_cmd(n)   (REG8(cmdport) = (n))
#define __nand_addr(n)  (REG8(addrport) = (n))
#define __nand_data8()  REG8(dataport)
#define __nand_data16() REG16(dataport)

#define CMD_READA       0x00
#define CMD_READC       0x50
#define CMD_ERASE_SETUP 0x60
#define CMD_ERASE       0xD0
#define CMD_READ_STATUS 0x70
#define CMD_CONFIRM     0x30
#define CMD_SEQIN       0x80
#define CMD_PGPROG      0x10
#define CMD_READID      0x90

#define ECC_BLOCK       512
#define ECC_POS         6
#define PAR_SIZE        9

static volatile unsigned char *gpiobase;
static volatile unsigned char *emcbase;
static volatile unsigned char *addrport;
static volatile unsigned char *dataport;
static volatile unsigned char *cmdport;

static int bus = 8, row = 3, pagesize = NAND_PAGE, oobsize = NAND_PAGE / 32, ppb = 128;
static u32 bad_block_pos = 0;   /* RE: unused */
static u8 data_buf[NAND_PAGE] = { 0 };
static u8 oob_buf[NAND_OOB_BUF] = { 0 };

static inline void __nand_sync(void)
{
    unsigned int timeout = 10000;
    while ((REG_GPIO_PXPIN(2) & 0x40000000) && timeout--);
    while (!(REG_GPIO_PXPIN(2) & 0x40000000));
}

static int read_oob(void *buf, u32 size, u32 pg);
static int nand_data_write8(char *buf, int count);
static int nand_data_write16(char *buf, int count);
static int nand_data_read8(char *buf, int count);
static int nand_data_read16(char *buf, int count);

static int (*write_proc)(char *, int) = NULL;
static int (*read_proc)(char *, int) = NULL;

unsigned int nand_query_4740(void)
{
    u16 vid, did;

    __nand_sync();
    __nand_cmd(CMD_READID);
    __nand_addr(0);

    vid = __nand_data8();
    did = __nand_data8();

    printf("vid= %d  did = %d  \n", vid, did);

    return (vid << 16) | did;
}

int nand_init_4740(int bus_width, int row_cycle, int page_size, int page_per_block,
    unsigned long gbase, unsigned long ebase, unsigned long aport, unsigned long dport, unsigned long cport)
{
    bus = bus_width;
    row = row_cycle;
    pagesize = page_size;
    oobsize = pagesize / 32;
    ppb = page_per_block;

    gpiobase = (unsigned char *)gbase;
    emcbase = (unsigned char *)ebase;
    addrport = (unsigned char *)aport;
    dataport = (unsigned char *)dport;
    cmdport = (unsigned char *)cport;

    /* Initialize NAND Flash Pins */
    __gpio_as_nand();

    REG_EMC_SMCR1 = 0x0d453400;

    /* Enable NAND flash controller */
    __nand_enable();

    if (bus == 8) {
        write_proc = nand_data_write8;
        read_proc = nand_data_read8;
    } else {
        write_proc = nand_data_write16;
        read_proc = nand_data_read16;
    }
    return 0;
}

int nand_fini_4740(void)
{
    __nand_disable();
    return 0;
}

/*
 * Read oob <pagenum> pages from <startpage> page.
 * Don't skip bad block.
 * Don't use HW ECC.
 */
int nand_read_oob_4740(void *buf, u32 startpage, u32 pagenum)
{
    u32 cnt, cur_page;
    u8 *tmpbuf;

    tmpbuf = (u8 *)buf;

    cur_page = startpage;
    cnt = 0;
    while (cnt < pagenum) {
        read_oob((void *)tmpbuf, oobsize, cur_page);

        tmpbuf += oobsize;
        cur_page++;
        cnt++;
    }

    return 0;
}

static int nand_check_block(u32 block)
{
    u32 pg;

    pg = (block + 1) * ppb - 1;         /* RE: the mark is in the block's last page */

    read_oob(oob_buf, oobsize, pg);
    if (oob_buf[0] != 0xff || oob_buf[1] != 0xff)
        return 1;

    return 0;
}

/*
 * Read data <pagenum> pages from <startpage> page.
 * Don't skip bad block.
 * Don't use HW ECC.
 */
int nand_read_raw_4740(void *buf, u32 startpage, u32 pagenum)
{
    u32 cnt, j;
    u32 cur_page, rowaddr;
    u8 *tmpbuf;

    tmpbuf = (u8 *)buf;

    cur_page = startpage;
    cnt = 0;
    while (cnt < pagenum) {
        __nand_sync();
        __nand_cmd(CMD_READA);
        __nand_addr(0);
        if (pagesize == NAND_PAGE)
            __nand_addr(0);

        rowaddr = cur_page;
        for (j = 0; j < row; j++) {
            __nand_addr(rowaddr & 0xff);
            rowaddr >>= 8;
        }

        if (pagesize == NAND_PAGE)
            __nand_cmd(CMD_CONFIRM);

        __nand_sync();
        read_proc(tmpbuf, pagesize);

        tmpbuf += pagesize;
        cur_page++;
        cnt++;
    }

    return 0;
}

int nand_erase_4740(int blk_num, int sblk, int force, void (*notify)(int))
{
    int i, j;
    u32 cur, rowaddr;

    printf("\n------- nand_erase_4740  sblk =  %d ,  block_count = %d \n", sblk, blk_num);
    cur = sblk * ppb;
    for (i = 0; i < blk_num; i++) {
        rowaddr = cur;

        if (!force) {   /* if set, erase anything */
            __nand_sync();
            /* test Badflag. */
            __nand_cmd(CMD_READA);

            __nand_addr(0);
            if (pagesize == NAND_PAGE)
                __nand_addr(0);

            rowaddr = cur + ppb - 1;
            for (j = 0; j < row; j++) {
                __nand_addr(rowaddr & 0xff);
                rowaddr >>= 8;
            }

            if (pagesize == NAND_PAGE)
                __nand_cmd(CMD_CONFIRM);

            __nand_sync();

            read_proc(data_buf, pagesize);
            read_proc(oob_buf, oobsize);

            if (oob_buf[0] != 0xff) {   /* Bad block, skip */
                cur += ppb;
                if (notify)
                    notify(-2);
                continue;
            }
            rowaddr = cur;
        }

        __nand_cmd(CMD_ERASE_SETUP);

        for (j = 0; j < row; j++) {
            __nand_addr(rowaddr & 0xff);
            rowaddr >>= 8;
        }
        __nand_cmd(CMD_ERASE);

        __nand_sync();

        __nand_cmd(CMD_READ_STATUS);

        if (__nand_data8() & 0x01) {    /* erase error */
            if (notify)
                notify(-1);
        } else {
            if (notify)
                notify(0);
        }
        cur += ppb;
    }

    return 0;
}

static int read_oob(void *buf, u32 size, u32 pg)
{
    u32 i, coladdr, rowaddr;

    if (pagesize == 512)
        coladdr = 0;
    else
        coladdr = pagesize;

    if (pagesize == 512)
        /* Send READOOB command */
        __nand_cmd(CMD_READC);
    else
        /* Send READ0 command */
        __nand_cmd(CMD_READA);

    /* Send column address */
    __nand_addr(coladdr & 0xff);
    if (pagesize != 512)
        __nand_addr(coladdr >> 8);

    /* Send page address */
    rowaddr = pg;
    for (i = 0; i < row; i++) {
        __nand_addr(rowaddr & 0xff);
        rowaddr >>= 8;
    }

    /* Send READSTART command for 2048 ps NAND */
    if (pagesize != 512)
        __nand_cmd(CMD_CONFIRM);

    /* Wait for device ready */
    __nand_sync();

    /* Read oob data */
    read_proc(buf, size);

    return 0;
}

/* Correct 1~9-bit errors in 512-bytes data */
void rs_correct(unsigned char *dat, int idx, int mask)
{
    int i, j;
    unsigned short d, d1, dm;

    i = (idx * 9) >> 3;
    j = (idx * 9) & 0x7;

    i = (j == 0) ? (i - 1) : i;
    j = (j == 0) ? 7 : (j - 1);

    if (i > 512)
        return;

    if (i == 512)
        d = dat[i - 1];
    else
        d = (dat[i] << 8) | dat[i - 1];

    d1 = (d >> j) & 0x1ff;
    d1 ^= mask;

    dm = ~(0x1ff << j);
    d = (d & dm) | (d1 << j);

    dat[i - 1] = d & 0xff;
    if (i < 512)
        dat[i] = (d >> 8) & 0xff;
}

/*
 * Read data <pagenum> pages from <startpage> page.
 * Skip bad block if detected.
 * HW ECC is used.
 *
 * RE: startpage is not used, the reading starts at *curr_page. Vendor bug: an error that cannot be corrected gives
 * only a text, the return value is 0.
 */
int nand_read_4740(void *buf, u32 startpage, u32 pagenum, int option, u32 *curr_page)
{
    u32 j, k;
    u32 cur_page, cur_blk, cnt, rowaddr, ecccnt;
    u8 *tmpbuf, *p;
    ecccnt = pagesize / ECC_BLOCK;

    cur_page = *curr_page;
    cnt = 0;
    while (cnt < pagenum) {
        /* If this is the first page of the block, check for bad. */
        if ((cur_page % ppb) == 0) {
            cur_blk = cur_page / ppb;
            printf("cur block %d\n", cur_blk);
            if (nand_check_block(cur_blk)) {
                printf("skip bad block %d\n", cur_blk);
                cur_page += ppb;        /* Bad block, set to next block */
                continue;
            }
        }

        /* read oob first */
        read_oob(oob_buf, oobsize, cur_page);

        /* read page data */
        __nand_cmd(CMD_READA);

        __nand_addr(0);
        if (pagesize == NAND_PAGE)
            __nand_addr(0);

        rowaddr = cur_page;
        for (j = 0; j < row; j++) {
            __nand_addr(rowaddr & 0xff);
            rowaddr >>= 8;
        }

        if (pagesize == NAND_PAGE)
            __nand_cmd(CMD_CONFIRM);

        __nand_sync();

        tmpbuf = data_buf;

        for (j = 0; j < ecccnt; j++) {
            volatile u8 *paraddr = (volatile u8 *)EMC_NFPAR0;
            u32 stat;

            /* Enable RS decoding */
            REG_EMC_NFINTS = 0x0;
            __nand_ecc_rs_decoding();

            read_proc((char *)tmpbuf, ECC_BLOCK);

            /* Set PAR values */
            for (k = 0; k < PAR_SIZE; k++)
                *paraddr++ = oob_buf[ECC_POS + j * PAR_SIZE + k];

            /* Set PRDY */
            REG_EMC_NFECR |= EMC_NFECR_PRDY;

            /* Wait for completion */
            __nand_ecc_decode_sync();
            __nand_ecc_disable();

            /* Check decoding */
            stat = REG_EMC_NFINTS;

            if (stat & EMC_NFINTS_ERR) {
                /* Error occurred */
                if (stat & EMC_NFINTS_UNCOR) {
                    printf("Uncorrectable error occurred\n");
                } else {
                    printf("correctable error occurred\n");
                    u32 errcnt = (stat & EMC_NFINTS_ERRCNT_MASK) >> EMC_NFINTS_ERRCNT_BIT;
                    switch (errcnt) {
                    case 4:
                        rs_correct(tmpbuf, (REG_EMC_NFERR3 & EMC_NFERR_INDEX_MASK) >> EMC_NFERR_INDEX_BIT, (REG_EMC_NFERR3 & EMC_NFERR_MASK_MASK) >> EMC_NFERR_MASK_BIT);
                        /* FALL-THROUGH */
                    case 3:
                        rs_correct(tmpbuf, (REG_EMC_NFERR2 & EMC_NFERR_INDEX_MASK) >> EMC_NFERR_INDEX_BIT, (REG_EMC_NFERR2 & EMC_NFERR_MASK_MASK) >> EMC_NFERR_MASK_BIT);
                        /* FALL-THROUGH */
                    case 2:
                        rs_correct(tmpbuf, (REG_EMC_NFERR1 & EMC_NFERR_INDEX_MASK) >> EMC_NFERR_INDEX_BIT, (REG_EMC_NFERR1 & EMC_NFERR_MASK_MASK) >> EMC_NFERR_MASK_BIT);
                        /* FALL-THROUGH */
                    case 1:
                        rs_correct(tmpbuf, (REG_EMC_NFERR0 & EMC_NFERR_INDEX_MASK) >> EMC_NFERR_INDEX_BIT, (REG_EMC_NFERR0 & EMC_NFERR_MASK_MASK) >> EMC_NFERR_MASK_BIT);
                        break;
                    default:
                        break;
                    }
                }
            }

            /* increment pointer */
            tmpbuf += ECC_BLOCK;
        }

        switch (option) {
        case OOB_ECC:
            tmpbuf = (u8 *)((unsigned long)buf + (pagesize + oobsize) * cnt);
            p = data_buf;
            for (j = 0; j < pagesize; j++)
                tmpbuf[j] = p[j];
            for (j = 0; j < oobsize; j++)
                tmpbuf[pagesize + j] = oob_buf[j];
            break;
        case OOB_NO_ECC:
            break;
        case NO_OOB:
            tmpbuf = (u8 *)((unsigned long)buf + pagesize * cnt);
            p = data_buf;
            for (j = 0; j < pagesize; j++)
                tmpbuf[j] = p[j];
            break;
        }

        cur_page++;
        cnt++;
    }
    *curr_page = cur_page;
    return 0;
}

char boot_buf[900 * 1024] = { 0 };

/* RE: spage is a page. 0: the checksum of what was written is right */
int nand_program_4740(struct upgrade_para *para, void *context, int spage, int pages, void (*notify)(int), int option)
{
    u32 i, j, cur, rowaddr, cur_page;
    u8 *tmpbuf;
    u32 ecccnt;
    u8 ecc_buf[NAND_OOB_BUF / 2];

    tmpbuf = (u8 *)context;
    ecccnt = pagesize / ECC_BLOCK;

    unsigned long imglen, dist_sum, val = 0;
    char pernum, tmpper = -1;

    i = 0;
    cur = spage;

    imglen = para->len;
    printf(" ---------curr_size = %d ----imglen = %d --totallen  = %u\n", para->curr_size, imglen, para->total_size);
    tmpper = -1;

    while (i < pages) {
        pernum = ((unsigned long long)para->curr_size + (unsigned long long)para->len - imglen) * 100 / para->total_size;
        if (pernum != tmpper) {
            printf("----pernum = %d%%\n", pernum);
            tmpper = pernum;
        }

        if ((cur % ppb) == 0) {         /* First page of block, test BAD. */
            read_oob(oob_buf, oobsize, cur);
            if (oob_buf[0] != 0xff) {
                printf("\n Bad block,skip!");
                cur += ppb;             /* Bad block, set to next block */
                if (notify)
                    notify(-2);
                continue;
            }
            rowaddr = cur;
        }

        __nand_cmd(CMD_SEQIN);

        __nand_addr(0);
        if (pagesize == NAND_PAGE)
            __nand_addr(0);
        rowaddr = cur;
        for (j = 0; j < row; j++) {
            __nand_addr(rowaddr & 0xff);
            rowaddr >>= 8;
        }

        switch (option) {
        case OOB_ECC:
            write_proc(tmpbuf, pagesize);
            tmpbuf += pagesize;
            write_proc(tmpbuf, oobsize);
            tmpbuf += oobsize;
            break;
        case OOB_NO_ECC:
            break;
        case NO_OOB:
            /* write out data */
            for (j = 0; j < ecccnt; j++) {
                volatile u8 *paraddr = (volatile u8 *)EMC_NFPAR0;
                int k;

                __nand_ecc_rs_encoding();
                write_proc((char *)tmpbuf, ECC_BLOCK);
                __nand_ecc_encode_sync();
                __nand_ecc_disable();

                /* Read PAR values */
                for (k = 0; k < PAR_SIZE; k++)
                    ecc_buf[j * PAR_SIZE + k] = *paraddr++;

                tmpbuf += ECC_BLOCK;
                imglen -= ECC_BLOCK;
            }

            /* write out oob */
            for (j = 0; j < oobsize; j++)
                oob_buf[j] = 0xff;
            for (j = 0; j < ecccnt * PAR_SIZE; j++)
                oob_buf[ECC_POS + j] = ecc_buf[j];
            oob_buf[2] = 0;
            oob_buf[3] = 0;
            oob_buf[4] = 0;

            write_proc(oob_buf, oobsize);
            break;
        }

        /* send program confirm command */
        __nand_cmd(CMD_PGPROG);
        __nand_sync();

        __nand_cmd(CMD_READ_STATUS);

        if (__nand_data8() & 0x01) {    /* page program error */
            if (notify)
                notify(-1);
            printf("\n Program error!");
        } else {
            if (notify)
                notify(0);
        }
        i++;
        cur++;
    }

    /* Vendor bugs: cur_page is not set, so this reads from an arbitrary page; and boot_buf has 900 KB. */
#ifndef __mips__
    if (pages * pagesize > sizeof(boot_buf) || para->len > sizeof(boot_buf))
        return -1;
    cur_page = spage;
#endif
    nand_read_4740(boot_buf, 0, pages, NO_OOB, &cur_page);
    dist_sum = crc32(val, boot_buf, para->len);
    printf("dist_sum = 0x%x\n", dist_sum);
    printf("----------------------------------- u-boot end--------------------\n");
    if (para->sum == dist_sum)
        return 0;
    else
        return -1;
}

static int nand_data_write8(char *buf, int count)
{
    int i;
    u8 *p = (u8 *)buf;
    for (i = 0; i < count; i++)
        __nand_data8() = *p++;
    return 0;
}

static int nand_data_write16(char *buf, int count)
{
    int i;
    u16 *p = (u16 *)buf;
    for (i = 0; i < count / 2; i++)
        __nand_data16() = *p++;
    return 0;
}

static int nand_data_read8(char *buf, int count)
{
    int i;
    u8 *p = (u8 *)buf;
    for (i = 0; i < count; i++)
        *p++ = __nand_data8();
    return 0;
}

static int nand_data_read16(char *buf, int count)
{
    int i;
    u16 *p = (u16 *)buf;
    for (i = 0; i < count / 2; i++)
        *p++ = __nand_data16();
    return 0;
}

/* RE: the older way without the ECC hardware; nothing of it is left */
u32 nand_read_page_4740(void *context, u32 pg)
{
    static u16 readbuf[1024];
    static u32 oobbuf[32];
    u32 r = 0, j, k, l, ecc_buf[32], *stored_ecc, ecc_bit;
    u32 rowaddr, tmp, eccblock;
    u8 *tmpbuf, *p;

    return r;
}
