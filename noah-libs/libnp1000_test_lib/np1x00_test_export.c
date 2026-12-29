/* libnp1000_test_lib.so: the values that the factory test program (bin/test) shows. The names are the vendor's. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/mman.h>

#include "np1x00_test_lib.h"
#include "crc32.h"

#define BUF_SIZE        (8 * 1024)
#define LINE_SIZE       150

unsigned long filechecksum(char *file)
{
    unsigned long kk, n;
    unsigned long k = 0;
    unsigned long val = 0;
    long ii = 0;
    unsigned char *p;
    FILE *fp;

    fp = NULL;
    fp = fopen(file, "rb");
    if (fp != NULL) {
        if (fseek(fp, 0, SEEK_END) == 0) {
            ii = ftell(fp);
            fseek(fp, 0, SEEK_SET);
        }
    } else {
        printf("\nfile open failure %d \n", ii);
        return -1;
    }
    kk = ii / (16 * 1024);
    p = malloc(16 * 1024);
    if (p == NULL) {
        printf("Out of memory!\n");
        exit(0);
    }
    memset(p, 0, 16 * 1024);
    for (n = 0; n < kk; n++) {
        fread(p, 1, 16 * 1024, fp);
        val = crc32(k, p, 16 * 1024);
        memset(p, 0, 16 * 1024);
        k = val;
    }
    free(p);
    p = NULL;

    kk = ii - kk * (16 * 1024);
    p = malloc(kk);
    if (p == NULL) {
        printf("Out of memory!\n");
        exit(0);
    }
    fread(p, 1, kk, fp);
    val = crc32(k, p, kk);
    free(p);
    p = NULL;
    fclose(fp);
    fp = NULL;
    return val;
}

static int getchecksumFromConfile(char *confilename, unsigned long *sum)
{
    static char line[LINE_SIZE];
    char s1[10];                /* unused */
    FILE *fp;

    fp = fopen(confilename, "rb");
    if (fp == NULL) {
        perror(confilename);
        return -2;
    }
    fgets(line, LINE_SIZE, fp);
    *sum = strtoul(line, NULL, 16);
    fclose(fp);
    return 0;
}

/* A UBI volume or another device with the image from its start. 1: read, but another checksum */
static int check_block_partition(upgrade_para_t *para, int oobflag, unsigned long *checksum)
{
    unsigned long val = 0;
    unsigned long k = 0;
    unsigned long kk = 0;
    unsigned long long curr_size = 0;
    int ret, i;
    int fd;
    char buf[BUF_SIZE];
    unsigned long pernum;
    unsigned long per;
    int len;                    /* unused */
    int wlen;                   /* unused */

    if (para->dev == NULL)
        return -1;
    printf("\n para->dev = %s\n", para->dev);
    fd = open(para->dev, O_RDONLY);
    if (fd < 0) {
        perror("open device file error!");
        return -1;
    }
    curr_size = para->curr_size;
    pernum = 0;
    per = -1;
    kk = para->len / BUF_SIZE;
    for (i = 0; i < kk; i++) {
        ret = read(fd, buf, BUF_SIZE);
        if (ret < 0) {
            perror("read file");
            close(fd);
            return -1;
        }
        k = crc32(val, buf, BUF_SIZE);
        val = k;
        curr_size += BUF_SIZE;
        pernum = curr_size * 100 / para->total_size;
        if (per != pernum) {
            printf("\n %d ", pernum);
            per = pernum;
#ifdef TEST_LIB_ROOTFS
            draw_progress(&para->check, pernum);
#endif
        }
    }
    kk = para->len - kk * BUF_SIZE;
    ret = read(fd, buf, kk);
    if (ret < 0) {
        perror("read file");
        close(fd);
        return -1;
    }
    k = crc32(val, buf, kk);
    curr_size += kk;
    pernum = curr_size * 100 / para->total_size;
    if (per != pernum) {
        printf("\n %d ", pernum);
        per = pernum;
#ifdef TEST_LIB_ROOTFS
        draw_progress(&para->check, pernum);
#endif
    }
    printf("checksum = 0x%x\n", k);
    printf("para->sum = 0x%x\n", para->sum);
    close(fd);
    *checksum = k;
    printf(" ######################   %x  ##############  \n", *checksum);
    if (para->sum == k)
        return 0;
    else
        return 1;
}

/* A UBI volume, by the vendor's tool ubicrcvol, which leaves its result in a file */
static int check_yaffs2_partition(upgrade_para_t *para, int oobflag, unsigned long *checksum)
{
    unsigned long sum = 0;
    char cmd[1024];

#ifdef __mips__
    system(cmd);                /* Vendor bug: runs what lies on the stack; memset() was meant to come first */
#endif
    memset(cmd, 0, 1024);
    sprintf(cmd, "/usr/sbin/ubicrcvol %s", para->dev);
    system(cmd);
    getchecksumFromConfile("/tmp/fschecksum", &sum);
    printf("----flash checksum is  %lx -------------\n", sum);
    *checksum = sum;
    printf(" ######################   %x  ##############  \n", *checksum);
    if (para->sum == sum)
        return 0;
    else
        return 1;
}

static volatile unsigned char *emcbase;

/* Never called. Vendor bug: the mapping (1 MB of NOR flash) stays. */
static int check_nor_flash(upgrade_para_t *para, unsigned long *checksum)
{
    int fd;
    unsigned long imglen, val = 0;
    long addr_offset;

    fd = open("/dev/mem", O_RDWR);
    if (fd <= 0) {
        fprintf(stderr, "ERR: can't open /dev/mem\n");
        return -1;
    }
    emcbase = mmap(0, 0x100000, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0x1fc00000);
    if (emcbase == 0 || emcbase == (unsigned char *)-1) {
        perror(" mmap failed:");
        return -1;
    }
    close(fd);
    addr_offset = 0;
    imglen = para->len;
    if (imglen == 0)
        return -1;
    if (addr_offset & 0xfff) {
        printf("offset is not 4k alige\n");
        return -1;
    }
    *checksum = crc32(val, (unsigned char *)emcbase, para->len);
    return 0;
}

int readVoltageV(void)
{
    int currentpower = 0;
    int fd;

    fd = open("/dev/jz-pw", O_RDONLY);
    if (fd < 0)
        return 0;
    ioctl(fd, 2, &currentpower);
    close(fd);
    return currentpower;
}

int readVoltageStatus(void)
{
    int r = 0;
    FILE *f = fopen("/proc/jz/udc", "r");
    char s[30];

    if (f) {
#ifdef __mips__
        fscanf(f, "%s", s);     /* Vendor bug: no limit; s is not set if the file is empty */
#else
        s[0] = 0;
        fscanf(f, "%29s", s);
#endif
        fclose(f);
        if (strstr(s, "INSERT"))
            r = 1;
        else
            r = 0;
    }
    return r;
}

/* In static memory */
char *readBaseFrequency(void)
{
    static char line[50];
    FILE *f = fopen("/proc/jz/cgm", "r");
    char *p = NULL;

    if (f) {
        while (fgets(line, 50, f)) {
            p = strstr(line, "PLL Freq       : ");
            if (p) {
                p += strlen("PLL Freq       : ");
                *(p + strlen(p) - 1) = '\0';
                break;
            }
        }
        fclose(f);
    }
    return p;
}

char *getProductVersion(void)
{
    return "V1.0";
}

char *getTestVersion(void)
{
    return "V1.0";
}

char *getKuVersion(void)
{
    return "V1.0";
}

int readSdcState(void)
{
    int r = 0;
    FILE *f = fopen("/proc/jz/mmc", "r");
    char s[30];

    if (f) {
#ifdef __mips__
        fscanf(f, "%s", s);     /* Vendor bug: as in readVoltageStatus() */
#else
        s[0] = 0;
        fscanf(f, "%29s", s);
#endif
        fclose(f);
        if (strstr(s, "INSERT"))
            r = 1;
        else
            r = 0;
    }
    return r;
}

/* A line of the file: "DEVICE = LENGTH,CHECKSUM", hexadecimal */
static int getImageLengthFromConfile(FILE *f, char *devicename, unsigned long *len, unsigned long *sum)
{
    static char line[LINE_SIZE];
    char temp[LINE_SIZE];
#ifdef __mips__
    char s1[10];
    char s2[10];
#else
    char s1[LINE_SIZE] = "";
    char s2[LINE_SIZE] = "";
#endif
    char *p, *q;

    if (devicename == NULL)
        return -1;
    p = NULL;
    while (fgets(line, LINE_SIZE, f)) {
        memset(temp, 0, LINE_SIZE);
        strcpy(temp, devicename);
        strcat(temp, " = ");
        p = strstr(line, temp);
        if (p) {
            p = p + strlen(temp) - 1;   /* at the space before the length */
            sscanf(p, "%[^,],%[^,]", s1, s2);   /* Vendor bug: s1 has no room for the space with 0x and 8 digits */
            *len = strtoul(s1, &q, 16);
            *sum = strtoul(s2, &q, 16);
            return 0;
        }
    }
    return -1;
}

static int getFlashChecksum(char *confilename, char *devicename, unsigned long *oldsum, unsigned long *nowsum, int part_type)
{
    int ret;
    unsigned long image_file_length = 0;
    FILE *fp;
    upgrade_para_t para;
    unsigned long len, sum;

    len = 0;
    sum = 0;
    fp = fopen(confilename, "rb");
    if (fp == NULL) {
        perror(confilename);
        return -2;
    }
    ret = getImageLengthFromConfile(fp, devicename, &len, &sum);
    fclose(fp);
    if (ret < 0) {
        *oldsum = 0;
        *nowsum = 0;
        return -1;
    }
    image_file_length = len;
    *oldsum = sum;

    para.sum = sum;
    para.dev = devicename;
    para.off = 0;
    para.len = image_file_length;
    para.curr_size = 0;
    para.total_size = image_file_length;

#ifndef TEST_LIB_ROOTFS
    printf(" +++++++++++++++++++++++++devicename: %s  image_len: %x, sum: %x\n", devicename, image_file_length, sum);
#endif
    if (part_type == 1) {               /* raw, by the address in the flash */
        para.dev = devicename;
#ifdef TEST_LIB_ROOTFS
        ret = jz4740_read_raw_nand(&para, nowsum);
#else
        ret = jz4740_read_raw_nand_fornandboot(&para, nowsum);
#endif
        if (ret < 0)
            *nowsum = 0;
        printf(" -----------------------nand flash - len: %x  checksum : %x \n", len, *nowsum);
    }
    if (part_type == 2) {
        para.dev = devicename;
        ret = jz4740_read_raw_nand(&para, nowsum);
        if (ret < 0)
            *nowsum = 0;
        printf(" -----------------------nand flash - len: %x  checksum : %x \n", len, *nowsum);
    }
    if (part_type == 3) {
        ret = check_yaffs2_partition(&para, 1, nowsum);
        if (ret < 0)
            *nowsum = 0;
        printf(" -----------------------nand flash - len: %x  checksum : %x \n", len, *nowsum);
    }
    if (part_type == 4) {               /* never used */
        ret = check_block_partition(&para, 1, nowsum);
        if (ret < 0)
            *nowsum = 0;
        printf(" -----------------------nand flash - len: %x  checksum : %x \n", len, *nowsum);
    }
    if (ret >= 0)
        return 0;
    else
        return -1;
}

/* oldsum: what the update wrote down; nowsum: what the flash holds */
int getNandFlashChecksum(int no, unsigned long *oldsum, unsigned long *nowsum)
{
    char *confilename = "/Settings/.np1x00_checksum.conf";
    char *devicename;
    int part_type;

#ifndef TEST_LIB_ROOTFS
    printf("************start check parttion is %d***********\n", no);
#endif
    if (no == 3) {
        *oldsum = 0;
        *nowsum = 0;
        return 0;
    }
    switch (no) {
    case 0: devicename = "0"; part_type = 1; break;
    case 1: devicename = " "; *oldsum = 0; *nowsum = 0; return 0;
    case 2: devicename = "0x400000"; part_type = 2; break;
    case 3: devicename = "/dev/ubi0_0"; part_type = 3; break;
    case 4: devicename = "/dev/ubi0_1"; part_type = 3; break;
    case 5: devicename = "/dev/ubi0_2"; part_type = 3; break;
    case 6: devicename = "/dev/ubi0_3"; part_type = 3; break;
    case 7: devicename = "/dev/ubi0_4"; part_type = 3; break;
#ifdef TEST_LIB_ROOTFS
    case 8: devicename = "/dev/ubi0_5"; part_type = 3; break;
#else
    case 8: devicename = "/dev/ubi0_6"; part_type = 3; break;
#endif
    default: return -1;
    }
    return getFlashChecksum(confilename, devicename, oldsum, nowsum, part_type);
}

int getNorFlashChecksum(int no, unsigned long *oldsum, unsigned long *nowsum)
{
    /* Vendor bug: does nothing, and returns no value */
#ifndef __mips__
    *oldsum = *nowsum = 0;
    return -1;
#endif
}
