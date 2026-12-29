/*
 * extfun: started by the vendor's g_file_storage.ko when the PC reads a certain sector of the USB disk three times running.
 * Environment:
 *   TYPE=SERIAL_WRITE  (sector 3)  SERIAL=::NP1X00::<12 digits>: writes the serial number into the flash
 *   TYPE=SERIAL_READ   (sector 4)  writes the serial number to /proc/jz/ext, for the module
 *   TYPE=EXTFUN0..2                nothing (the module only counts sectors 5 to 7 and does not start extfun)
 * The mark is the only check: not the digits, and not who asks.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#include "serialnum.h"

#define MARK            "::NP1X00::"

/* The vendor had no <ctype.h>: the call stays a call. */
int isprint(int c);

/* get/setserialnum() work on 16 bytes. Vendor bug: with 13, 3 bytes of the stack go along. */
#ifdef __mips__
#define NUMBER_BUF      13
#else
#define NUMBER_BUF      (SERIALNUM_SIZE + 1)
#endif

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

int read_serial(void)
{
    char unused[512];
    char number[NUMBER_BUF] = { 0 };
    FILE *fp;

    getserialnum(number);
    fp = fopen("/proc/jz/ext", "w");
    if (fp) {
        fprintf(fp, MARK "%s", number);
        fclose(fp);
    }
    printf("==== %s=== \n", number);
    return 0;
}

int write_serial(char *serial)
{
    char buf[50];
    char number[NUMBER_BUF] = { 0 };
    char *p = NULL;
    char *unused = NULL;

#ifdef __mips__
    memcpy(buf, serial, 25);            /* Vendor bug: no final 0, and SERIAL may be shorter */
#else
    strncpy(buf, serial, 25);
    buf[25] = 0;
#endif
    p = strstr(buf, MARK);
    if (p) {
        system("echo 2222222222 > /tmp/bbb.txt ");
        p += 10;
        memcpy(number, p, 12);
        setserialnum(number);
    }
    hexdump(12, (unsigned char *)number);
    return 0;
}

/* Never called: the number from byte 1536 of a UBI volume */
static int read_ubi_serial(void)
{
    int fd;
    char *p;
    char *q;
    char head[512];
    char buf[2048];

    fd = open("/dev/ubi0_5", O_RDONLY, 0666);
    printf("^^^^^^^^^^^^^^^  %d \n", fd);
    if (fd < 0) {
#ifdef __mips__
        printf("unable to create %s \n");
#else
        printf("unable to create %s \n", "/dev/ubi0_5");
#endif
        return 0;
    }
    printf("1111111111111111111111111 \n");
    read(fd, buf, 2048);
    hexdump(2048, (unsigned char *)buf);
    if (lseek(fd, 1536, SEEK_SET) != 1536) {
        printf("-----seek failed  \n");
        return 0;
    }
    if (read(fd, head, 512) < 0) {
        printf("----read failed  \n");
        return 0;
    }

    char cmd[100] = { 0 };
    p = NULL;
    q = NULL;
    char number[NUMBER_BUF] = { 0 };

    memcpy(cmd, head, 60);
    p = strstr(cmd, MARK);
    if (p) {
        p += 10;
        memcpy(number, p, 12);
        setserialnum(number);
        memset(cmd, 0, 100);
        q = cmd;
        p = number;
        strcat(q, "echo  ");
        strcat(q, p);                   /* Vendor bug: 12 bytes of the volume go to the shell unchecked */
        strcat(q, " >> /tmp/no.txt ");
        system(q);
    }
    hexdump(12, (unsigned char *)number);
    printf("222222222222222222222222222 \n ");
    close(fd);
    return 0;
}

int main(void)
{
    char *type = NULL;
    char *serial = NULL;
    char unused[50] = { 0 };

    type = getenv("TYPE");
    if (type == NULL)
        return 0;
    if (strcmp(type, "SERIAL_WRITE") == 0) {
        serial = getenv("SERIAL");
        if (serial)
            write_serial(serial);
    } else if (strcmp(type, "SERIAL_READ") == 0) {
        read_serial();
    } else if (strcmp(type, "EXTFUN0") == 0) {
    } else if (strcmp(type, "EXTFUN1") == 0) {
    } else if (strcmp(type, "EXTFUN2") == 0) {
    }
    return 0;
}
