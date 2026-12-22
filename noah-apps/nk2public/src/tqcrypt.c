/*
 * tqcrypt.c: the first object of the vendor's cipher library (see tqcrypt.h): book-data
 * decryption, the checks of a registration picture (a 512-byte PNG tail holding the data
 * ID and a fingerprint of the data) and of an encyclopedia pack's keys.
 *
 * Reconstructed from the HandBookcase binary. The vendor built this library with GCC 3.3.1
 * (no such compiler here), so the code is not byte-identical; it was checked by
 * differential emulation against the vendor's functions.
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
    unsigned int i;
    int last;

    for (i = 0; i < 31; i++)
        sum += png[0x180 + i];
    if (png[0x19f] != (unsigned char)(sum * 2))
        return 2;
    for (i = 0; i < 32; i++)
        if (png[0x120 + i] != (unsigned char)~png[0x100 + i])
            return 2;
    for (i = 0; i < 32; i++)
        if (png[0x160 + i] != (png[0x140 + i] ^ png[0x101]))
            return 2;
    /* the last non-zero byte of png[0x100..0x1df] (png[0x100] if none) */
    last = 0xdf;
    while (last > 0 && png[0x100 + last] == 0)
        last--;
    for (i = 0; i < 32; i++)
        if (png[0x1a0 + i] != (png[0x180 + i] ^ png[0x100 + last]))
            return 2;
    for (i = 0; i < 32; i++)
        if (png[0x1e0 + i] != (png[0x120 + i] ^ png[0x1c0 + i]))
            return 2;
    return 0;
}

int decrypt_one_tq(char *data, unsigned long offset, unsigned long size)
{
    unsigned char *buf = (unsigned char *)data;
    unsigned long keyLen = 0;
    unsigned long idLen = 0;
    unsigned char x;
    unsigned long first;
    unsigned long i, j;
    char id[32];
    unsigned char crcHi, crcLo;
    unsigned char key[32];

    x = get_tq_encrypt_intXor(offset);
    first = get_tq_first_encrypt_leng(offset, size);
    for (i = 0; i < first; i++)
        buf[i] ^= x;
    if (!get_tq_id(id, data, 32, size, &idLen))
        return 0;
    if (!getCrc((unsigned char *)id, idLen, &crcHi, &crcLo, 16))
        return 0;
    if (i >= size)
        return 1;
    memset(key, 0, sizeof(key));
    if (!get_tq_decrypt_key_arry(buf, key, &keyLen, first, size, crcHi, crcLo))
        return 0;
    while (i < size) {
        for (j = 0; j < 8 && i < size; j++, i++)
            buf[i] ^= key[j];
    }
    return 1;
}

int noah_check_Data_And_512png(unsigned char *png, TQReadFunc read, void *ctx,
                               unsigned long size)
{
    unsigned long idLen = 0;
    unsigned char copy[1024];
    char id[32];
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
    unsigned char key[8];
    unsigned long got;
    unsigned long i, n, offset = 0;
    unsigned char data[512];

    memset(key, 0, sizeof(key));
    got = 0;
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
        if (i == 0)
            offset = size / 0xa00 * 0x200;
        else if (i == 1)
            offset = size / 0x600 * 0x200;
        else if (i == 2)
            offset = size / 0x380 * 0x200;
        else if (i == 3)
            offset = size / 0x240 * 0x200;
        if (!read(ctx, offset, 0x80, data + i * 0x80, &got))
            return -1;
        if (got != 0x80)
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
    if (head[19] + (head[20] << 8) + (head[21] << 16) + (head[22] << 24) + 0x20 != size)
        return 0;
    for (i = 0; i < 27; i++)
        x ^= head[i];
    if (x != head[27])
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

    memset(&bdt, 0, sizeof(bdt));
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
    bdt.textOffset = buf[0] + (buf[1] << 8) + (buf[2] << 16) + 0x40;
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
    if (!read(ctx, bdt.indexOffset, bdt.indexLen, buf, &n))
        return 0;
    if (n != bdt.indexLen)
        return 0;
    DecyclopedicalEncypt(buf, n, bdt.key);
    return 1;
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
    unsigned long i;

    memset(key, 0, sizeof(key));
    if (!get_tq_regfile_encrypt_key(png, 0x200, key))
        return 0;
    for (i = 0; i < 32; i++)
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
   two random ones). */
int buildRecode(const char *id, const char *list, unsigned char *code)
{
    char digits[32];
    char idBits[40];
    char bits[1024][20];
    unsigned char hex[10] = { 0 };
    char *a, *b;
    unsigned long count = 0;
    unsigned long i, j, k, n, len, end, v, x1, x2, sh;
    int pos;
    char c;

    if (id == 0 || list == 0)
        return 0;
    n = strlen(id);
    if (n != 12)
        return 0;
    do {
        n--;
        if ((unsigned char)(id[n] - '0') > 9)
            return 0;
    } while (n != 0);
    if (strlen(list) < 6)
        return 0;
    i = 0;
    if (list[0] != 0) {
        do {
            c = list[i];
            len = 0;
            if (c != 0 && c != '-') {
                do {
                    i++;
                    if ((unsigned char)(c - '0') > 9)
                        return 0;
                    c = list[i];
                    len++;
                } while (c != 0 && c != '-');
                if (len > 6)
                    return 0;
            }
            count++;
            if (list[i] == '-')
                i++;
        } while (list[i] != 0);
        if (count > 0x400)
            return 0;
    }

    /* the id in base 16, least significant digit first */
    n = strlen(id);
    for (i = 0; i < 32; i++)
        digits[i] = 0;
    for (i = 0; i < n; i++)
        digits[i] = id[i] - '0';
    k = 0;
    for (;;) {
        i = 0;
        if (n != 0)
            while (digits[i] == 0 && ++i < n)
                ;
        if (i == n)
            break;
        hex[k++] = divi(digits, n);
    }
    /* ... as 40 binary digits, each hex digit right-aligned in its 4 */
    memset(idBits, '0', sizeof(idBits));
    for (i = 0; i < 10; i++) {
        v = hex[i];
        pos = 39 - i * 4;
        if (v != 0) {
            do {
                idBits[pos--] = '0' + (v & 1);
                v >>= 1;
            } while (v != 0);
            hex[i] = 0;
        }
    }
    /* the numbers as 20 binary digits each */
    memset(bits, '0', sizeof(bits));
    count = 0;
    j = 0;
    if (list[0] != 0) {
        do {
            char num[8] = { 0 };

            c = list[j];
            k = 0;
            if (c != 0 && c != '-') {
                do {
                    j++;
                    num[k++] = c;
                    c = list[j];
                } while (c != 0 && c != '-');
            }
            v = strtol(num, 0, 10);
            pos = 19;
            while (v != 0) {
                bits[count][pos--] = '0' + (v & 1);
                v >>= 1;
            }
            count++;
            c = 0;
            if (list[j] != 0) {
                j++;
                c = list[j];
            }
        } while (c != 0);
    }
    len = count * 20 + 41;
    a = malloc(len);
    b = malloc(len);
    memset(a, 0, len);
    memset(b, 0, len);
    /* a: the first halves of all numbers, then the second halves */
    k = 0;
    if (count != 0) {
        for (i = 0; i < count; i++)
            for (j = 0; j < 10; j++)
                a[k++] = bits[i][j];
        for (i = 0; i < count; i++)
            for (j = 10; j < 20; j++)
                a[k++] = bits[i][j];
    }
    /* b: a with the id's bits spliced in after 1/3, 1/2 and 5/7 of it and at the end */
    n = strlen(a);
    j = 0;
    k = 0;
    for (; j < n / 3; j++)
        b[k++] = a[j];
    for (i = 0; i < 8; i++)
        b[k++] = idBits[i];
    n = strlen(a);
    for (; j < n / 2; j++)
        b[k++] = a[j];
    for (i = 8; i < 15; i++)
        b[k++] = idBits[i];
    n = strlen(a);
    for (; j < n / 7 * 5; j++)
        b[k++] = a[j];
    for (i = 15; i < 28; i++)
        b[k++] = idBits[i];
    n = strlen(a);
    for (; j < n; j++)
        b[k++] = a[j];
    for (i = 28; i < 40; i++)
        b[k++] = idBits[i];
    /* xor every byte but the two at 16 and the last with those two */
    x1 = 0;
    for (i = 16; i < 24; i++)
        x1 = (x1 + ((b[i] - '0') << (23 - i))) & 0xff;
    n = strlen(b);
    x2 = 0;
    for (i = n - 8, sh = 8; i < n; i++) {
        sh--;
        x2 = (x2 + ((b[i] - '0') << sh)) & 0xff;
    }
    n = strlen(b);
    i = 0;
    if (n != 8) {
        do {
            end = 32;
            if (i != 16) {
                if (n - i < 16)
                    break;
                end = i + 8;
                v = 0;
                for (j = i, sh = 7; j < end; j++, sh--) {
                    c = b[j];
                    b[j] = '0';
                    v = (v + ((c - '0') << sh)) & 0xff;
                }
                pos = i + 7;
                for (v ^= x1 ^ x2; v != 0; v >>= 1)
                    b[pos--] = '0' + (v & 1);
            }
            i = end;
        } while (end < n - 8);
    }
    for (i = 17; i < 26; i++)
        b[i] = (b[i] + 1) % 2 + '0';
    for (i = 40; i < 46; i++)
        b[i] = (b[i] + 1) % 2 + '0';
    /* 5 bits per character, a '-' after every four */
    n = strlen(b);
    k = 0;
    memset(code, 0, n / 5 + n / 20 + 6);
    i = 0;
    if (n != 0) {
        do {
            if (k % 5 == 4)
                code[k++] = '-';
            end = i + 5;
            v = 0;
            for (sh = 4; i < end; i++, sh--)
                v = (v + ((b[i] - '0') << sh)) & 0xff;
            code[k++] = tq_regalpha[v];
            i = end;
        } while (end < n);
    }
    n = strlen((char *)code);
    code[n] = '-';
    v = code[0] ^ code[1];
    for (i = 2; i < n; i++)
        if (code[i] != '-')
            v ^= code[i];
    code[n + 1] = tq_regalpha[v & 0x1f];
    v = (code[0] + code[1]) & 0xff;
    for (i = 2; i < n; i++)
        if (code[i] != '-')
            v = (code[i] + v) & 0xff;
    code[n + 2] = tq_regalpha[v & 0x1f];
    srand(time(0));
    code[n + 3] = tq_regalpha[rand() & 0x1f];
    code[n + 4] = tq_regalpha[rand() & 0x1f];
    free(a);
    free(b);
    return 1;
}

int encrypt_tq(unsigned long offset, unsigned long size, unsigned char *buf)
{
    unsigned long keyLen = 0;
    unsigned long idLen = 0;
    char id[32];
    unsigned char crcHi, crcLo;
    unsigned char x;
    unsigned long first;
    unsigned long i, j;
    unsigned char key[32];

    if (!get_tq_id(id, (char *)buf, 32, size, &idLen))
        return 0;
    x = get_tq_encrypt_intXor(offset);
    first = get_tq_first_encrypt_leng(offset, size);
    if (!getCrc((unsigned char *)id, idLen, &crcHi, &crcLo, 16))
        return 0;
    for (i = 0; i < first; i++)
        buf[i] ^= x;
    if (i < size) {
        memset(key, 0, sizeof(key));
        if (!get_tq_encrypt_key_arry(buf, key, &keyLen, first, size, crcHi, crcLo))
            return 0;
        i += keyLen;
        while (i < size) {
            for (j = 0; j < 8 && i < size; j++, i++)
                buf[i] ^= key[j];
        }
    }
    return 1;
}
