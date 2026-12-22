/*
 * decode.c: the bit-stream readers of the dictionary formats (one of the
 * three helper units of libNETEngine_EC/_CE; libDictEngine has the same
 * functions, built at -O2). A DecodeContext buffers the file 128 bytes at a
 * time and hands out bits MSB first; the Read* functions decode Huffman
 * text, flagged integers and strings from it, the unzip_* functions do the
 * same over a byte array with a bit position.
 *
 * The bit tests are written as the vendor wrote them: (byte & (int)pow(2,
 * bit)) >> bit, with the double conversions that brings.
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "nethelp.h"

void ResetDecodeContext(struct DecodeContext *ctx)
{
    memset(ctx, 0, sizeof(struct DecodeContext));
}

/* Decodes Huffman-coded bytes from ctx into out (cleared first, size bytes)
   until the byte endch: returns the number of bytes, -110 at the end of the
   data, -101 when out is full. On the first call the buffer is filled and
   init(buf, ctx) sets up the context (without init: size 1024, bit 7). */
int ReadVar(DecodeInitFunc init, FILE *fp, struct HfmCode *table, unsigned int count,
            struct DecodeContext *ctx, char endch, char *out, unsigned int size)
{
    unsigned char cur;
    unsigned int code;
    int n;
    unsigned char ch;

    if (!ctx->inited) {
        ctx->avail = fread(ctx->buf, 1, sizeof(ctx->buf), fp);
        if (ctx->avail < 4)
            return -110;
        if (init)
            init(ctx->buf, ctx);
        else {
            ctx->reserved = 0;
            ctx->size = 1024;
            ctx->pos = 0;
            ctx->block = 0;
            ctx->bit = 7;
        }
        ctx->inited = 1;
    }
    code = 1;
    n = 0;
    cur = ctx->buf[ctx->pos];
    ch = ' ';
    memset(out, 0, size);
    while (ch != endch) {
        if (ctx->bit < 0) {
            ctx->bit = 7;
            if ((ctx->block << 7) + ctx->pos == ctx->size - 1)
                return -110;
            if (ctx->pos == ctx->avail - 1) {
                ctx->avail = fread(ctx->buf, 1, sizeof(ctx->buf), fp);
                if (ctx->avail == 0)
                    return -110;
                ctx->pos = 0;
                ctx->block++;
            }
            ctx->pos++;
            cur = ctx->buf[ctx->pos];
        }
        code = code * 2;
        code = code + (unsigned char)((cur & (int)pow(2.0, ctx->bit)) >> ctx->bit);
        ctx->bit--;
        if (Decode(table, count, code, (char *)&ch)) {
            code = 1;
            if (ch != endch) {
                if (size < strlen(out) + 2)
                    return -101;
                sprintf(out, "%s%c", out, ch);
                n++;
            }
        }
    }
    return n;
}

/* As ReadVar over an initialised context, with three tables: tables[sel]
   decodes first, and the switch characters in sw[from][to][0..3] change the
   table (0: switch, 1: switch back if the flag of the pair is set, 2: switch
   and set the flag of the reverse pair, 3: return to the previous table).
   Byte pairs decoded with the third table (lead byte >= 0x80) are converted
   through ReencodeChn(fp, reenc, ...). Returns the number of characters,
   -103 (context not set up), -110 (end of data), -101 (out full), -111 (a
   lead byte without its second byte) or -112 (ReencodeChn failed). */
int ReadVarEX(FILE *fp, struct DecodeContext *ctx, struct HfmTable *t0, struct HfmTable *t1,
              struct HfmTable *t2, int sel, char sw[][3][4], unsigned int reenc, char endch,
              char *out, unsigned int size)
{
    unsigned char cur;
    unsigned int code;
    int n;
    struct HfmTable *table;
    struct HfmTable *prev;
    unsigned char lead;
    unsigned short w;
    unsigned int i;
    unsigned int j;
    unsigned char switched;
    unsigned char ch;
    struct HfmTable *tables[3];
    unsigned char flags[3][3];
    unsigned char chn[2];

    if (ctx == NULL || !ctx->inited)
        return -103;
    memset(out, 0, size);
    code = 1;
    n = 0;
    cur = ctx->buf[ctx->pos];
    lead = 0;
    w = 0;
    ch = ' ';
    tables[0] = t0;
    tables[1] = t1;
    tables[2] = t2;
    table = tables[sel];
    prev = NULL;
    memset(flags, 0, 3);    /* sic: only the first row */
    while (ch != endch) {
        if (ctx->bit < 0) {
            ctx->bit = 7;
            if ((ctx->block << 7) + ctx->pos > ctx->size - 1)
                return -110;
            if (ctx->pos == ctx->avail - 1) {
                ctx->avail = fread(ctx->buf, 1, sizeof(ctx->buf), fp);
                if (ctx->avail == 0)
                    return -110;
                ctx->pos = 0;
                ctx->block++;
            }
            ctx->pos++;
            cur = ctx->buf[ctx->pos];
        }
        code = code * 2;
        code = code + (unsigned char)((cur & (int)pow(2.0, ctx->bit)) >> ctx->bit);
        ctx->bit--;
        if (Decode(table->codes, table->count, code, (char *)&ch)) {
            code = 1;
            switched = 0;
            for (i = 0; i < 3; i++) {
                if (tables[i] == table) {
                    for (j = 0; j < 3; j++) {
                        if (j == i)
                            continue;
                        if (sw[i][j][0] && sw[i][j][0] == ch) {
                            prev = table;
                            table = tables[j];
                            switched = 1;
                        } else if (sw[i][j][1] && sw[i][j][1] == ch && flags[i][j]) {
                            prev = table;
                            table = tables[j];
                            switched = 1;
                            flags[i][j] = 0;
                        } else if (sw[i][j][2] && sw[i][j][2] == ch) {
                            prev = table;
                            table = tables[j];
                            switched = 1;
                            flags[j][i] = 1;
                        } else if (sw[i][j][3] && sw[i][j][3] == ch) {
                            table = prev;
                            prev = tables[i];
                        }
                        if (switched)
                            break;
                    }
                    break;
                }
            }
            if (ch != endch) {
                if ((char)ch < 0 && tables[2] == table) {
                    if (!lead)
                        lead = ch;
                    else {
                        w = (unsigned short)(lead << 8) + ch;
                        if (ReencodeChn(fp, reenc, w, chn, 2) == 2) {
                            if (size < strlen(out) + 3)
                                return -101;
                            sprintf(out, "%s%c%c", out, chn[0], chn[1]);
                            lead = 0;
                        } else
                            return -112;
                    }
                } else {
                    if (lead)
                        return -111;
                    if (size < strlen(out) + 2)
                        return -101;
                    sprintf(out, "%s%c", out, ch);
                }
                n++;
            }
        }
    }
    return n;
}

/* Reads the conversion of the GBK code code from the table at offset base of
   fp (a row-length byte, then 2-byte entries by (lead - 0x80, trail - 0x80))
   into out: returns the bytes read, 0 on failure. The file position is
   restored. */
int ReencodeChn(FILE *fp, unsigned int base, unsigned short code, unsigned char *out, unsigned int size)
{
    long pos;
    int ret;
    unsigned int off;
    int nread;
    unsigned char rowlen;

    pos = ftell(fp);
    if (pos == -1)
        return 0;
    ret = fseek(fp, base, SEEK_SET);
    if (ret)
        return 0;
    if (fread(&rowlen, 1, 1, fp) != 1)
        return 0;
    off = (((code - 0x8080) & 0xff) + (((code - 0x8080) & 0xff00) >> 8) * rowlen) * 2;
    ret = fseek(fp, off, SEEK_CUR);
    if (ret)
        return 0;
    memset(out, 0, size);
    nread = fread(out, 1, size, fp);
    ret = fseek(fp, pos, SEEK_SET);
    if (ret)
        return 0;
    return nread;
}

/* Reads a flag bit and an nbits-bit integer MSB first into out (size bytes,
   cleared first; the integer is stored big-endian in the last
   ceil(nbits / 8) bytes). Returns 0 when the flag is clear, else the number
   of bytes stored (and sets *flag when it is not NULL and bytes were
   stored); -110 at the end of the data. */
int ReadFlaggedINT(FILE *fp, struct DecodeContext *ctx, unsigned int nbits, unsigned char *out,
                   unsigned int size, unsigned char *flag)
{
    unsigned char b;
    unsigned int i;
    unsigned int n;
    unsigned int nbytes;
    unsigned char acc;
    unsigned char cur;
    unsigned char ch;
    unsigned int r;

    cur = ctx->buf[ctx->pos];
    ch = ' ';
    nbytes = (unsigned int)ceil(nbits / 8.0);
    memset(out, 0, size);
    acc = 0;
    i = 0;
    n = 0;
    r = nbits & 7;
    while (i < nbits + 1) {
        if (ctx->bit < 0) {
            ctx->bit = 7;
            if ((ctx->block << 7) + ctx->pos == ctx->size - 1)
                return -110;
            if (ctx->pos == ctx->avail - 1) {
                ctx->avail = fread(ctx->buf, 1, sizeof(ctx->buf), fp);
                if (ctx->avail == 0)
                    return -110;
                ctx->pos = 0;
                ctx->block++;
            }
            ctx->pos++;
            cur = ctx->buf[ctx->pos];
        }
        acc = acc * 2;
        acc = (unsigned char)((cur & (int)pow(2.0, ctx->bit)) >> ctx->bit) + acc;
        ctx->bit--;
        i++;
        if (i == 1) {
            if (!acc)
                return 0;
            acc = 0;
        } else if ((int)i - (int)r > 0 && ((i - r - 1) & 7) == 0) {
            b = (unsigned char)((unsigned char)(unsigned int)pow(2.0, i) - 1) & acc;
            memcpy(out + (nbytes - n) - 1, &b, 1);
            n++;
            acc = 0;
        }
    }
    if (flag && n)
        *flag = 1;
    return n;
}

/* Reads an nbits-bit integer MSB first into out, big-endian in the last
   bytes of a buffer of size bytes (the first ceil(nbits / 8) bytes are
   cleared). Returns the number of bytes stored, -110 at the end of the
   data. */
int ReadINT(FILE *fp, struct DecodeContext *ctx, unsigned int nbits, unsigned char *out,
            unsigned int size)
{
    unsigned char b;
    unsigned int i;
    unsigned int n;
    unsigned int nbytes;
    unsigned char acc;
    unsigned char cur;
    unsigned char ch;
    unsigned int r;

    cur = ctx->buf[ctx->pos];
    ch = ' ';
    nbytes = (unsigned int)ceil(nbits / 8.0);
    memset(out, 0, nbytes);
    acc = 0;
    i = 0;
    n = 0;
    r = nbits & 7;
    while (i < nbits) {
        if (ctx->bit < 0) {
            ctx->bit = 7;
            if ((ctx->block << 7) + ctx->pos == ctx->size - 1)
                return -110;
            if (ctx->pos == ctx->avail - 1) {
                ctx->avail = fread(ctx->buf, 1, sizeof(ctx->buf), fp);
                if (ctx->avail == 0)
                    return -110;
                ctx->pos = 0;
                ctx->block++;
            }
            ctx->pos++;
            cur = ctx->buf[ctx->pos];
        }
        acc = acc * 2;
        acc = (unsigned char)((cur & (int)pow(2.0, ctx->bit)) >> ctx->bit) + acc;
        i++;
        if ((int)(i - r) >= 0 && ((i - r) & 7) == 0) {
            b = (unsigned char)((unsigned char)(unsigned int)pow(2.0, i) - 1) & acc;
            memcpy(out + (size - n) - 1, &b, 1);
            n++;
            acc = 0;
        }
        ctx->bit--;
    }
    return n;
}

/* Reads bytes from fp into out (size bytes, cleared first) until endch:
   returns the offset of endch, 0 when it is not found. The vendor writes the
   terminating NUL at twice the offset within the last chunk (kept). */
int ReadStr(FILE *fp, char endch, char *out, unsigned int size)
{
    unsigned int nread;
    unsigned int total;
    unsigned int i;

    total = 0;
    memset(out, 0, size);
    while (total < size) {
        nread = fread(out + total, 1, (size - total > 0x80) ? 0x80 : (size - total), fp);
        if (nread == 0) {
            puts("fread error.");
            return 0;
        }
        for (i = 0; i < nread; i++) {
            if (out[total + i] == endch) {
                total = total + i;
                out[total + i] = 0;     /* sic: total already includes i */
                return total;
            }
        }
        total = total + nread;
    }
    return 0;
}

/* As ReadFlaggedINT, but the first bit only goes to *flag (when flag is not
   NULL), and the integer is read for every flag value (nbits + 1 bits in
   all). Returns the number of bytes stored, -110 at the end of the data. */
int ReadFlagAndINT(FILE *fp, struct DecodeContext *ctx, unsigned int nbits, unsigned char *flag,
                   unsigned int size, unsigned char *out)
{
    unsigned char b;
    unsigned int i;
    unsigned int n;
    unsigned int nbytes;
    unsigned char acc;
    unsigned char cur;
    unsigned char ch;
    unsigned int r;

    cur = ctx->buf[ctx->pos];
    ch = ' ';
    nbytes = (unsigned int)ceil(nbits / 8.0);
    memset(out, 0, size);
    acc = 0;
    i = 0;
    n = 0;
    r = nbits & 7;
    while (i <= nbits) {
        if (ctx->bit < 0) {
            ctx->bit = 7;
            if ((ctx->block << 7) + ctx->pos == ctx->size - 1)
                return -110;
            if (ctx->pos == ctx->avail - 1) {
                ctx->avail = fread(ctx->buf, 1, sizeof(ctx->buf), fp);
                if (ctx->avail == 0)
                    return -110;
                ctx->pos = 0;
                ctx->block++;
            }
            ctx->pos++;
            cur = ctx->buf[ctx->pos];
        }
        acc = acc * 2;
        /* Residual: the vendor loads cur with lbu, gcc gives lb here (it narrows the
           AND to char). Only the low 8 bits of the AND are kept (sll/sra 24 follow),
           and they do not depend on how cur is extended: same result. */
        acc = (unsigned char)((unsigned char)(char)((char)pow(2.0, ctx->bit) & cur) >> ctx->bit) + acc;
        ctx->bit--;
        i++;
        if (i == 1) {
            if (flag)
                *flag = (acc == 1);
            acc = 0;
        } else if ((int)i - (int)r > 0 && ((i - r - 1) & 7) == 0) {
            b = (unsigned char)((unsigned char)(unsigned int)pow(2.0, i) - 1) & acc;
            memcpy(out + (nbytes - n) - 1, &b, 1);
            n++;
            acc = 0;
        }
    }
    return n;
}

/* Reverses the first n bytes of buf (bufsize bytes). 1: done, 0: invalid
   arguments. */
int ReverseBytes(unsigned int bufsize, void *buf, unsigned int n)
{
    unsigned char tmp;
    unsigned int i;

    if (buf == NULL || n > bufsize) {
        puts("invalid arguments");
        return 0;
    }
    for (i = 0; i < n >> 1; i++) {
        tmp = ((unsigned char *)buf)[i];
        ((unsigned char *)buf)[i] = ((unsigned char *)buf)[n - i - 1];
        ((unsigned char *)buf)[n - i - 1] = tmp;
    }
    return 1;
}

/* *value = the 24-bit little-endian number at p. 1, or 0 when p is NULL. */
int ReadInt24LE(const unsigned char *p, uint32_t *value)
{
    if (p == NULL)
        return 0;
    *value = p[0] + (p[1] << 8) + (p[2] << 16);
    return 1;
}

/* Loads a Huffman table: at offset of fp a 5-byte header (24-bit offset of
   the table from 0x40, 16-bit size), the table itself into a new buffer
   (*table, *size bytes). 1: loaded, 0: failure. */
int LoadHfmCodeTable(FILE *fp, unsigned int offset, struct HfmCode **table, unsigned short *size)
{
    int ret;
    int nread;
    struct HfmTableHeader hdr;
    uint32_t off;

    ret = 0;
    nread = 0;
    off = 0;
    if (fp == NULL || table == NULL || size == NULL)
        return 0;
    ret = fseek(fp, offset, SEEK_SET);
    if (ret) {
        perror("load_hfmcode");
        return 0;
    }
    memset(&hdr, 0, sizeof(hdr));
    nread = fread(&hdr, 1, sizeof(hdr), fp);
    if (nread != 5) {
        printf("load_hfmcode:fread returns %d, should be%d\n", nread, 5);
        return 0;
    }
    ReadInt24LE((unsigned char *)&hdr, &off);
    *size = hdr.size;
    off += 0x40;
    ret = fseek(fp, off, SEEK_SET);
    if (ret) {
        perror("load_hfmcode");
        return 0;
    }
    *table = malloc(*size);
    nread = fread(*table, 1, *size, fp);
    if (*size != nread) {
        printf("load_hfmcode:fread returns %d, should be%d\n", nread, *size);
        return 0;
    }
    return 1;
}

/* fseek to offset and fread n items of size bytes into buf: 0 on success,
   1 (fp or buf NULL), 2 (fseek failed), 3 (short read). */
int SeedAndRead(FILE *fp, unsigned int offset, size_t size, size_t n, void *buf)
{
    int ret;
    int nread;

    if (fp == NULL || buf == NULL)
        return 1;
    ret = fseek(fp, offset, SEEK_SET);
    if (ret) {
        perror("SeedAndRead");
        return 2;
    }
    nread = fread(buf, size, n, fp);
    if (nread != n) {
        printf("SeedAndRead:fread returns %d, should be %d\n", nread, n);
        return 3;
    }
    return 0;
}

/* Decodes one byte of canonical Huffman code from data at bit *bitpos
   (MSB first; *bitpos advances). table: struct HfmNode entries, one per
   code length (first code, offset of its symbols), followed by the
   symbols. */
char unzip_byte(unsigned char *table, unsigned char *data, unsigned int *bitpos)
{
    char c;
    int k;
    unsigned int code;
    unsigned int idx;
    struct HfmNode node;

    k = 0;
    code = (data[*bitpos >> 3] >> (~*bitpos & 7)) & 1;
    (*bitpos)++;
    memcpy(&node, table, 4);
    memcpy(&node.offset, table + 4, 2);
    while (code < node.first) {
        code = code * 2 + ((data[*bitpos >> 3] >> (~*bitpos & 7)) & 1);
        (*bitpos)++;
        k++;
        memcpy(&node, table + k * 6, 4);
        memcpy(&node.offset, table + k * 6 + 4, 2);
    }
    idx = node.offset + code - node.first;
    c = table[idx];
    return c;
}

/* Decodes bytes into out until endch (not stored; 1) or a newline (stored;
   1), at most max bytes (0). */
int unzip_string(unsigned char *table, unsigned char *data, unsigned int *bitpos, char endch,
                 unsigned int max, char *out)
{
    char c;
    unsigned int n;

    n = 0;
    do {
        c = unzip_byte(table, data, bitpos);
        n++;
        if (endch == c)
            goto found;
        *out++ = c;
        if (c == '\n')
            return 1;
    } while (n < max);
    goto fail;
found:
    return 1;
fail:
    return 0;
}

/* *(out) = the next nbits bits of data at *bitpos as a number (size bytes
   of it copied). Returns 1. */
int unzip_bits(unsigned char *data, unsigned int *bitpos, unsigned int nbits, unsigned int size,
               void *out)
{
    unsigned int i = 0;
    int v = 0;

    for (; i < nbits; i++) {
        v = v * 2;
        v = ((data[*bitpos >> 3] >> (~*bitpos & 7)) & 1) + v;
        (*bitpos)++;
    }
    memcpy(out, &v, size);
    return 1;
}

/* Decodes text with two tables (t1 first), the byte sw switching between
   them, into out until endch: 1, or 0 (with a message) after max bytes. */
int unzip_mixedstring(unsigned char *t1, unsigned char *t2, char sw, unsigned char *data,
                      unsigned int *bitpos, char endch, unsigned int max, char *out)
{
    char c;
    unsigned int n;
    unsigned char *table;

    n = 0;
    table = t1;
    do {
        c = unzip_byte(table, data, bitpos);
        n++;
        if (sw == c) {
            if (table == t1)
                table = t2;
            else
                table = t1;
        } else {
            if (c == endch)
                return 1;
            *out++ = c;
        }
    } while (n < max);
    printf("====leon:unzip_mixedstring failed, readed:%d,last=%02x\n", n, (unsigned char)c);
    return 0;
}
