/* libnp1000_test_lib.so: what bin/test and the library itself use. The names are the vendor's (debug data of the root fs build). */
#ifndef NP1X00_TEST_LIB_H
#define NP1X00_TEST_LIB_H

#include <stdio.h>

typedef struct upgrade_progress {
    int x;
    int y;
    int curr;
    int color;
} upgrade_progress_t;

typedef struct upgrade_para {
    FILE *fp;
    char *dev;
    upgrade_progress_t setup;
    upgrade_progress_t check;
    unsigned long sum;
    unsigned long off;
    unsigned long len;
    unsigned long total_size;
    unsigned long curr_size;
} upgrade_para_t;

#ifdef __cplusplus
extern "C" {
#endif

/* np1x00_test_export.c */
unsigned long filechecksum(char *file);
int readVoltageV(void);
int readVoltageStatus(void);            /* 1: USB cable in */
char *readBaseFrequency(void);
char *getProductVersion(void);
char *getTestVersion(void);
char *getKuVersion(void);
int readSdcState(void);                 /* 1: card in */
int getNandFlashChecksum(int no, unsigned long *oldsum, unsigned long *nowsum);
void getNorFlashChecksum(int no, unsigned long *oldsum, unsigned long *nowsum);

/* jz4740_read_raw_nand.c */
int jz4740_read_raw_nand(upgrade_para_t *para, unsigned long *checksum);
#ifndef TEST_LIB_ROOTFS
int jz4740_read_raw_nand_fornandboot(upgrade_para_t *para, unsigned long *checksum);
#endif
int jz4740_nandflash_write(upgrade_para_t *para);
int nor_write(upgrade_para_t *para);

/* Only the library of the root file system calls it: from the program. */
void draw_progress(upgrade_progress_t *progress, char percent);

#ifdef __cplusplus
}
#endif

#endif
