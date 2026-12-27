/* The key of the films of AVTeach: made from the table input_key and the head of the film, then encrypted once with
 * XXTEA and four words from the head. */

#include <stdio.h>
#include <stdlib.h>

#include "videodecryptkey.h"
#include "input_key.h"

VIDEO_U32 GetVideoFileStartOffset(const char *file, VIDEO_U32 offset)
{
    return offset + 10240;
}

VIDEO_U32 GetVideoFileLength(const char *file, VIDEO_U32 offset)
{
    VIDEO_U32 length = 0;
    FILE *f = fopen(file, "rb");
    if (!f)
        return 0;
    /* One byte at a time into the lowest byte: little endian only */
    fseek(f, offset + 2048 + 7777, SEEK_SET);
    fread(&length, 1, 1, f);
    length <<= 8;
    fseek(f, offset + 2048 + 777, SEEK_SET);
    fread(&length, 1, 1, f);
    length <<= 8;
    fseek(f, offset + 2048 + 77, SEEK_SET);
    fread(&length, 1, 1, f);
    length <<= 8;
    fseek(f, offset + 2048 + 7, SEEK_SET);
    fread(&length, 1, 1, f);
    fclose(f);
    return length;
}

int GetDecryptKey_(const char *file, VIDEO_U32 offset, unsigned char *key)
{
    VIDEO_S32 k[4];
    unsigned char *head;
    int i;
    FILE *f = fopen(file, "rb");
    if (!f)
        return -1;
    head = (unsigned char *)malloc(8192);
    if (!head)
        return -1;              /* Vendor bug: f stays open */
    fseek(f, offset + 2048, SEEK_CUR);
    fread(head, 1, 8192, f);
    for (i = 0; i < 2048; i++)
        key[i] = head[2 * i + 1] ^ head[2 * i + 4096];
    for (i = 0; i < 4; i++)
        k[i] = (((((head[i * 7 + 7] << 8) + head[i * 7 + 77]) << 8) + head[i * 7 + 777]) << 8) + head[i * 7 + 7777];
    for (i = 2048; i < 16384; i++)
        key[i] = input_key[i];
    for (i = 0; i < 16384; i++)
        key[i + 16384] = input_key[16383 - i];
    for (i = 0; i < 2048; i++)
        key[i + 32768] = head[2 * i] ^ head[2 * i + 4096];
    for (i = 2048; i < 16384; i++)
        key[i + 32768] = input_key[18431 - i];
    for (i = 0; i < 16384; i++)
        key[i + 49152] = input_key[i];
    for (i = 4096; i < 12288; i++)
        key[i] ^= head[i - 4096];
    for (i = 20480; i < 28672; i++)
        key[i] += head[i - 20480];
    for (i = 0; i < 32768; i++)
        key[i + 32768] ^= key[i];
    free(head);
    fclose(f);
    return xxtea((VIDEO_S32 *)key, 16384, k);
}

int GetDecryptKey(const char *file, VIDEO_U32 offset, unsigned char *key)
{
    VIDEO_S32 k[4];
    char *head;
    int i;
    FILE *f = fopen(file, "rb");
    if (!f)
        return -1;
    head = (char *)malloc(8192);
    if (!head)
        return -1;              /* Vendor bug: f stays open */
    fseek(f, offset + 2048, SEEK_CUR);
    fread(head, 1, 8192, f);
    for (i = 0; i < 2048; i++)
        key[i] = head[2 * i + 1] ^ head[2 * i + 4096];
    for (i = 0; i < 4; i++)     /* signed bytes, unlike the other function */
        k[i] = (((((head[i * 7 + 7] << 8) + head[i * 7 + 77]) << 8) + head[i * 7 + 777]) << 8) + head[i * 7 + 7777];
    for (i = 2048; i < 16384; i++)
        key[i] = input_key[i];
    for (i = 0; i < 16384; i++)
        key[i + 16384] = input_key[16383 - i];
    for (i = 4096; i < 12288; i++)
        key[i] ^= head[i - 4096];
    for (i = 20480; i < 28672; i++)
        key[i] += head[i - 20480];
    free(head);
    fclose(f);
    return xxtea((VIDEO_S32 *)key, 8192, k);
}

/* Vendor: z << 12, the published algorithm has z << 4 */
#define MX ((((z >> 5) ^ (y << 2)) + ((y >> 3) ^ (z << 12))) ^ ((sum ^ y) + (k[(p & 3) ^ e] ^ z)))
#define DELTA 0x9e3779b9

VIDEO_S32 xxtea(VIDEO_S32 *v, VIDEO_S32 n, VIDEO_S32 *k)
{
    VIDEO_U32 z = v[n - 1], y = v[0], sum = 0, e;
    VIDEO_S32 p, q;
    if (n > 1) {
        q = 6 + 52 / n;
        while (q-- > 0) {
            sum += DELTA;
            e = (sum >> 2) & 3;
            for (p = 0; p < n - 1; p++) {
                y = v[p + 1];
                z = v[p] += MX;
            }
            y = v[0];
            z = v[n - 1] += MX;
        }
        return 0;
    } else if (n < -1) {
        n = -n;
        q = 6 + 52 / n;
        sum = q * DELTA;
        while (sum != 0) {
            e = (sum >> 2) & 3;
            for (p = n - 1; p > 0; p--) {
                z = v[p - 1];
                y = v[p] -= MX;
            }
            z = v[n - 1];
            y = v[0] -= MX;
            sum -= DELTA;
        }
        return 0;
    }
    return 1;
}
