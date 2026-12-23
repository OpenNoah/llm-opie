/*
 * tqcrypt.c: the first object of the vendor's cipher library (see tqcrypt.h): book-data
 * decryption, the checks of a registration picture (a 512-byte PNG tail holding the data
 * ID and a fingerprint of the data) and of an encyclopedia pack's keys.
 *
 * Reconstructed from the HandBookcase binary. The vendor built this library with GCC 3.3.1
 * -O2; built the same way, every function is identical but buildRecode.
 */
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "tqcrypt.h"
#include "tqtables.h"

struct TQPackKeys bdt;

int check_512png_tail256B(unsigned char *png)
{
    unsigned char sum = 0;
    unsigned int i, n;

    for (i = 0; i < 31; i++)
        sum += png[0x180 + i];
    sum = (sum * 2) % 256;
    if (png[0x19f] != sum)
        return 2;
    for (i = 0; i < 32; i++) {
        sum = ~png[0x100 + i];
        if (png[0x120 + i] != sum)
            return 2;
    }
    for (i = 0; i < 32; i++) {
        sum = png[0x140 + i] ^ png[0x101];
        if (png[0x160 + i] != sum)
            return 2;
    }
    /* the last non-zero byte of png[0x100..0x1df] (png[0x100] if none) */
    n = 0xdf;
    while (n > 0 && png[0x100 + n] == 0)
        n--;
    for (i = 0; i < 32; i++) {
        sum = png[0x180 + i] ^ png[0x100 + n];
        if (png[0x1a0 + i] != sum)
            return 2;
    }
    for (i = 0; i < 32; i++) {
        sum = png[0x120 + i] ^ png[0x1c0 + i];
        if (png[0x1e0 + i] != sum)
            return 2;
    }
    return 0;
}

int decrypt_one_tq(unsigned char *buf, unsigned long offset, unsigned long size)
{
    struct {
        char id[32];
        unsigned char crc[8];
        unsigned char key[32];
    } k;
    unsigned long idLen;
    unsigned long keyLen;
    unsigned long i, j, first;
    unsigned char x;

    keyLen = 0;
    idLen = 0;
    x = get_tq_encrypt_intXor(offset);
    first = get_tq_first_encrypt_leng(offset, size);
    for (i = 0; i < first; i++)
        buf[i] ^= x;
    if (!get_tq_id(k.id, buf, 32, size, &idLen))
        return 0;
    if (!getCrc(k.id, idLen, &k.crc[0], &k.crc[1], 16))
        return 0;
    if (i < size) {
        memset(k.key, 0, sizeof(k.key));
        if (!get_tq_decrypt_key_arry(buf, k.key, &keyLen, first, size, k.crc[0], k.crc[1]))
            return 0;
        while (i < size)
            for (j = 0; j < 8 && i < size; j++, i++)
                buf[i] ^= k.key[j];
    }
    return 1;
}

int noah_check_Data_And_512png(unsigned char *png, TQReadFunc read, void *ctx,
                               unsigned long size)
{
    char id[32];
    unsigned char copy[1024];
    unsigned long idLen = 0;
    int i;

    memset(copy, 0, sizeof(copy));
    for (i = 0; i < 512; i++)
        copy[i] = png[i];
    memset(id, 0, sizeof(id));
    if (!getDataID(id, &idLen, copy))
        return 4;
    return check_Data_And_512png(png, id, read, ctx, size);
}

int check_Data_And_512png(unsigned char *png, const char *id, TQReadFunc read, void *ctx,
                          unsigned long size)
{
    unsigned char data[512];
    unsigned char key[8];
    unsigned long got;
    unsigned long i, n, offset;

    got = 0;
    memset(key, 0, sizeof(key));
    if (!get_tq_regfile_encrypt_key(png, 0x200, key))
        return 1;
    for (i = 0; i < 32; i++)
        png[0x180 + i] ^= key[i & 7];
    n = strlen(id);
    for (i = 0; i < n; i++)
        if (png[0x180 + i] != id[i])
            return 4;
    /* four 128-byte samples of the data */
    for (i = 0; i < 4; i++) {
        switch (i) {
        case 0:
            offset = size / 5 >> 9 << 9;
            break;
        case 1:
            offset = size / 3 >> 9 << 9;
            break;
        case 2:
            offset = size / 7 >> 7 << 9;
            break;
        case 3:
            offset = size / 9 >> 6 << 9;
            break;
        }
        if (!read(ctx, offset, 0x80, data + i * 0x80, &got) || got != 0x80)
            return -1;
    }
    for (i = 0; i < 0x80; i++) {
        if (png[i] != (data[i] ^ data[0x80 + i]))
            return 3;
        if (png[0x80 + i] != (data[0x100 + i] ^ data[0x180 + i]))
            return 3;
    }
    return check_512png_tail256B(png);
}

int checkForSetup(const char *id, const char *serial, const char *code, unsigned char *png,
                  TQReadFunc read, void *ctx, unsigned long size)
{
    if (!checkRegCode(id, serial, code))
        return 5;
    return check_Data_And_512png(png, id, read, ctx, size);
}

int checkRegCode(const char *id, const char *serial, const char *code)
{
    char built[64];

    memset(built, 0, sizeof(built));
    if (!build_tq_regcode_prog(id, serial, built))
        return 0;
    return strcmp(built, code) == 0;
}

int checkNoahZip(TQReadFunc read, void *unused, unsigned long size, void *ctx)
{
    unsigned char head[64];
    unsigned long got = 0;
    unsigned char x = 0;
    unsigned int i;

    memset(head, 0, sizeof(head));
    if (!read(ctx, 0, 0x20, head, &got) || got != 0x20)
        return 0;
    if (strncmp((char *)head, tq_auth_tag, 19) != 0)
        return 0;
    /* the data length after the 32-byte header, little endian, unaligned */
    i = head[19] + (head[20] << 8) + (head[21] << 16) + (head[22] << 24) + 0x20;
    if (i != size)
        return 0;
    for (i = 0; i < 27; i++)
        x ^= head[i];
    if (x != head[i])
        return 0;
    for (i = 28; i < 32; i++)
        if (head[i] != 0xff)
            return 0;
    return 1;
}

int encyclopedical_decypt_index(void *ctx, TQReadFunc read, unsigned long *len,
                                unsigned char *buf)
{
    unsigned long n = 0;
    unsigned long j;

    memset(bdt.key, 0, sizeof(bdt.key));
    memset(bdt.keyB, 0, sizeof(bdt.keyB));
    bdt.indexLen = 0;
    bdt.textLen = 0;
    bdt.indexOffset = 0;
    bdt.textOffset = 0;
    memset(buf, 0, 0x20);
    if (!read(ctx, 0, 0x20, buf, &n) || n != 0x20)
        return 0;
    /* RE: the vendor reuses the length variable as the loop counter */
    for (n = 0; n < 8; n++)
        for (j = 0; j < 4; j++)
            bdt.key[n] ^= buf[n * 4 + j];
    bdt.indexOffset = buf[16] + (buf[17] << 8);
    memset(buf, 0, 0x20);
    if (!read(ctx, bdt.indexOffset, 0x20, buf, &n) || n != 0x20)
        return 0;
    bdt.indexOffset += buf[1] + (buf[2] << 8);
    memset(buf, 0, 0x60);
    if (!read(ctx, bdt.indexOffset, 0x60, buf, &n) || n != 0x60)
        return 0;
    memset(bdt.keyB, 0, sizeof(bdt.keyB));
    getEncyclopedicalEncyptKeyB(buf, bdt.keyB);
    DecyclopedicalEncypt(buf, 0x60, bdt.key);
    bdt.indexLen = buf[15] + (buf[16] << 8);
    if (bdt.indexLen == 0xffff)
        bdt.indexLen = 0x60;
    bdt.textOffset = (((buf[2] << 8) + buf[1]) << 8) + buf[0] + 0x40;
    bdt.textLen = buf[3] + (buf[4] << 8);
    n = buf[8] + (buf[9] << 8);
    if (n != 0xffff)
        bdt.textLen += n;
    n = buf[13] + (buf[14] << 8);
    if (n != 0xffff)
        bdt.textLen += n;
    *len = bdt.indexLen;
    if (bdt.indexLen == 0x60)
        return 1;
    if (read(ctx, bdt.indexOffset, bdt.indexLen, buf, &n) && n == bdt.indexLen) {
        DecyclopedicalEncypt(buf, n, bdt.key);
        return 1;
    }
    return 0;
}

int encyclopedical_decypt_hfm(void *ctx, TQReadFunc read, void *unused, unsigned char *buf)
{
    unsigned long n = 0;

    if (!read(ctx, bdt.textOffset, bdt.textLen, buf, &n))
        return 0;
    if (n != bdt.textLen)
        return 0;
    DecyclopedicalEncypt(buf, n, bdt.keyB);
    return 1;
}

int getDataID(char *id, unsigned long *len, unsigned char *png)
{
    unsigned char key[9];
    unsigned long i = 0;

    memset(key, 0, sizeof(key));
    if (!get_tq_regfile_encrypt_key(png, 0x200, key))
        return 0;
    for (; i < 32; i++)
        png[0x180 + i] ^= key[i & 7];
    *len = png[0x1c7];
    if (*len >= 32)
        return 0;
    for (i = 0; i < *len; i++)
        id[i] = png[0x180 + i];
    return 1;
}

/* Builds the registration code of the 12-digit id for the "-"-separated number list
   (at most 1024 numbers of up to 6 digits): "XXXX-XXXX-...-CCRR" (two check characters,
   two random ones).
   RE: same instructions as the vendor's but for the choice of a few registers. */
int buildRecode(const char *id, const char *list, char *code)
{
    char digits[32];
    char idBits[40];
    char bits[1024][20];
    char num[8];
    unsigned char hex[10];
    char *a, *b;
    unsigned long count = 0;
    unsigned long i, j, k, n;
    unsigned char x, x1, x2;

    if (id == 0 || list == 0)
        return 0;
    n = strlen(id);
    if (n != 12)
        return 0;
    while (n != 0) {
        n--;
        if (id[n] < '0' || id[n] > '9')
            return 0;
    }
    if (strlen(list) < 6)
        return 0;
    i = 0;
    while (list[i] != 0) {
        n = 0;
        while (list[i] != 0 && list[i] != '-') {
            if (list[i] < '0' || list[i] > '9')
                return 0;
            i++;
            n++;
        }
        if (n > 6)
            return 0;
        count++;
        if (list[i] == '-')
            i++;
    }
    if (count > 1024)
        return 0;

    /* the id in base 16, least significant digit first */
    n = strlen(id);
    memset(digits, 0, sizeof(digits));
    for (i = 0; i < n; i++)
        digits[i] = id[i] - '0';
    memset(hex, 0, sizeof(hex));
    k = 0;
    for (;;) {
        for (i = 0; i < n && digits[i] == 0; i++)
            ;
        if (i == n)
            break;
        hex[k++] = divi(digits, n);
    }
    /* ... as 40 binary digits, each hex digit right-aligned in its 4 */
    memset(idBits, '0', sizeof(idBits));
    for (k = 0; k < 10; k++) {
        i = 39 - k * 4;
        while (hex[k] != 0) {
            idBits[i--] = hex[k] % 2 + '0';
            hex[k] /= 2;
        }
    }
    /* the numbers as 20 binary digits each */
    memset(bits, '0', sizeof(bits));
    count = 0;
    i = 0;
    while (list[i] != 0) {
        memset(num, 0, sizeof(num));
        k = 0;
        while (list[i] != 0 && list[i] != '-')
            num[k++] = list[i++];
        n = strtol(num, 0, 10);
        k = 19;
        while (n != 0) {
            bits[count][k--] = n % 2 + '0';
            n /= 2;
        }
        count++;
        if (list[i] != 0)
            i++;
    }
    n = count * 20;
    n += 41;
    a = malloc(n);
    b = malloc(n);
    memset(a, 0, n);
    memset(b, 0, n);
    /* a: the first halves of all numbers, then the second halves */
    k = 0;
    for (i = 0; i < count; i++)
        for (j = 0; j < 10; j++)
            a[k++] = bits[i][j];
    for (i = 0; i < count; i++)
        for (j = 10; j < 20; j++)
            a[k++] = bits[i][j];
    /* b: a with the id's bits spliced in after 1/3, 1/2 and 5/7 of it and at the end */
    k = 0;
    j = 0;
    n = strlen(a) / 3;
    for (; k < n; k++)
        b[j++] = a[k];
    for (i = 0; i < 8; i++)
        b[j++] = idBits[i];
    n = strlen(a) / 2;
    for (; k < n; k++)
        b[j++] = a[k];
    for (i = 8; i < 15; i++)
        b[j++] = idBits[i];
    n = strlen(a) / 7 * 5;
    for (; k < n; k++)
        b[j++] = a[k];
    for (i = 15; i < 28; i++)
        b[j++] = idBits[i];
    n = strlen(a);
    for (; k < n; k++)
        b[j++] = a[k];
    for (i = 28; i < 40; i++)
        b[j++] = idBits[i];
    /* xor every byte but the two at 16 and the last with those two */
    x1 = 0;
    for (i = 16; i < 24; i++)
        x1 += (b[i] - '0') << (23 - i);
    x2 = 0;
    n = strlen(b);
    for (i = n - 8; i < n; i++)
        x2 += (b[i] - '0') << (n - 1 - i);
    n = strlen(b);
    for (i = 0; i < n - 8; i += 8) {
        if (i == 16) {
            i = 24;
            continue;
        }
        if (n - i < 16)
            break;
        x = 0;
        for (k = i; k < i + 8; k++) {
            x += (b[k] - '0') << (i + 7 - k);
            b[k] = '0';
        }
        x ^= x1 ^ x2;
        k = i + 7;
        while (x != 0) {
            b[k--] = x % 2 + '0';
            x /= 2;
        }
    }
    for (i = 17; i < 26; i++)
        b[i] = (b[i] + 1) % 2 + '0';
    for (i = 40; i < 46; i++)
        b[i] = (b[i] + 1) % 2 + '0';
    /* 5 bits per character, a '-' after every four */
    n = strlen(b);
    memset(code, 0, n / 5 + n / 20 + 6);
    k = 0;
    for (i = 0; i < n; i += 5) {
        if (k % 5 == 4)
            code[k++] = '-';
        x = 0;
        for (j = i; j < i + 5; j++)
            x += (b[j] - '0') << (i + 4 - j);
        code[k++] = tq_regalpha[x];
    }
    n = strlen(code);
    code[n] = '-';
    x = code[0] ^ code[1];
    for (k = 2; k < n; k++)
        if (code[k] != '-')
            x ^= code[k];
    code[n + 1] = tq_regalpha[x % 32];
    x = code[0] + code[1];
    for (k = 2; k < n; k++)
        if (code[k] != '-')
            x += code[k];
    code[n + 2] = tq_regalpha[x % 32];
    srand(time(0));
    code[n + 3] = tq_regalpha[rand() & 0x1f];
    code[n + 4] = tq_regalpha[rand() & 0x1f];
    free(a);
    free(b);
    return 1;
}

int encrypt_tq(unsigned long offset, unsigned long size, unsigned char *buf)
{
    struct {
        char id[32];
        unsigned char crc[8];
        unsigned char key[32];
    } k;
    unsigned long idLen;
    unsigned long keyLen;
    unsigned long i, j, first;
    unsigned char x;

    keyLen = 0;
    idLen = 0;
    if (!get_tq_id(k.id, buf, 32, size, &idLen))
        return 0;
    x = get_tq_encrypt_intXor(offset);
    first = get_tq_first_encrypt_leng(offset, size);
    if (!getCrc(k.id, idLen, &k.crc[0], &k.crc[1], 16))
        return 0;
    for (i = 0; i < first; i++)
        buf[i] ^= x;
    if (i < size) {
        memset(k.key, 0, sizeof(k.key));
        if (!get_tq_encrypt_key_arry(buf, k.key, &keyLen, first, size, k.crc[0], k.crc[1]))
            return 0;
        i += keyLen;
        while (i < size)
            for (j = 0; j < 8 && i < size; j++, i++)
                buf[i] ^= k.key[j];
    }
    return 1;
}
