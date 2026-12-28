// NK2_NOH_FileIsType (see readnoh.h).

#include "readnoh.h"
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "yccfileread.h"
#include <qpe/noahrootfs.h>
#ifdef NOAH_HOST_PORT
#define fopen(file, mode) fopen(NOAH_PATH_C(file), mode)
#endif

void getInt(unsigned int *value, unsigned int *pos, unsigned int len, unsigned char *buf);
int noahReadDiy(void *fp, unsigned long offset, unsigned long len, unsigned char *buf, unsigned long *got);

int NK2_NOH_FileIsType(const char *file, tagDataPackInfo *info) {
    unsigned int n = 0;
    unsigned int start = 0;
    unsigned long len = 0;
    FILE *fp = fopen(file, "rb");
    if (!fp)
        return 0;
    char head[12] = { 0 };
    unsigned char buf[1024];
    fread(head, 8, 1, fp);
    if (strcmp(head, "Grarssl") != 0) {
        fclose(fp);
        return 0;
    }
    memset(info, 0, sizeof(tagDataPackInfo));
#ifdef __mips__
    memcpy(info->path, file, 20);   // RE: vendor: 20 bytes, whatever the length
#else
    strncpy(info->path, file, 20);
#endif
    n = 0;
    fseek(fp, 38, SEEK_SET);
    while (!feof(fp) && n < 18) {
        info->name[n] = fgetc(fp);
        if (info->name[n] == 0)
            break;
        n++;
    }
    info->type = 100;
    if (!yccFR.derypt_index(fp, (int (*)(void *, unsigned long, unsigned long, unsigned char *, unsigned int *))noahReadDiy, &len, buf)) {
        fclose(fp);
        return 0;
    }
    n = 44;
    getInt(&start, &n, 4, buf);
    if (start == 0xffffffff) {
        info->titleSize = 100;
        info->title = (char *)malloc(100);
#ifndef __mips__
        if (info->title)                // vendor: never set
            memset(info->title, 0, 100);
#endif
    } else {
        if (fseek(fp, start + 68, SEEK_SET)) {
            fclose(fp);
            return 0;
        }
        if (fread(&n, 1, 4, fp) != 4) {
            fclose(fp);
            return 0;
        }
        if (fseek(fp, n + 64 + start, SEEK_SET)) {
            fclose(fp);
            return 0;
        }
        if (fread(&n, 1, 4, fp) != 4) {
            fclose(fp);
            return 0;
        }
#ifndef __mips__
        if (n > 0x1000000) {            // vendor: no check
            fclose(fp);
            return 0;
        }
#endif
        info->titleSize = n;
        info->title = (char *)malloc(n + 1);
        if (fread(info->title, 1, n, fp) != n) {
            fclose(fp);
            return 0;
        }
    }
    fclose(fp);
    return 1;
}
