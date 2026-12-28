/* Finds the questions of a textbook in a question pack (a CReadZip file): by their text or by isbn, page and number. */

#include <iostream>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/vfs.h>
#include <unistd.h>
#include <qpe/noahrootfs.h>

#include "precise.h"
#include "readzip.h"
#include "tqcrypt.h"

/* The numbers in the files have 32 bits; the vendor's type is long (it stands in the texts of the asserts). */
#ifdef __LP64__
#define LONG32 int
#else
#define LONG32 long
#endif

/* The check at the start: the kernel's call 4322 has to turn the first table into the second.
 * Compared through a pointer, as with check_expect[i] gcc puts the table into .rodata. */
static char check_src[] =
    "\xe9\xa6\x75\x73\x00\xba\x1e\xb6\xf8\x8b\x8b\xd2"
    "\xa6\xce\x8a\x47\xd3\x95\x95\xff\x55\x41\x38\xf5"
    "\x94\x01\x89\xda\xdb\xaa\x01\x79\xd4\xc2\x05\xcc"
    "\xf4\x55\x71\x13\xbd\x7f\x38\x59\x55\x4a\x3f\xaa";
static char check_expect[] =
    "\x2b\x39\xd9\x1b\x6b\x83\xe2\x06\x04\x43\x4a\x73"
    "\x74\xd4\x79\xe8\xd5\x7d\x29\xb1\xf0\x34\x9b\x67"
    "\xe5\xcb\xd4\xf7\x81\x12\xb6\x2c\x4b\x90\x47\x37"
    "\x94\xa9\x3d\x98\x6c\x87\x0d\x60\xdc\x06\x49\xb2";

/* By the kind of search, 2: text, 3: book, page and number */
static const char *const index_names[] = { "topic.math/sort_body.index", "topic.math/sort_isbn.index" };
static const LONG32 index_words[] = { 2, 3 };
static const char data_name[] = "topic.math/data";
static const char *const begin_tags[] = { "<qb><![CDATA[", "<ss>" };
static const char *const end_tags[] = { "]]>", "</ss>" };
static const char *const source_names[] = { "isbn=\"", "pn=\"", "qn=\"" };

static long CheckIfBodyMatched(const char *body, char *data, LONG32 type, LONG32 number);

/* #line: the vendor's line numbers of the asserts */
/* Binary search; the first or the last question that fits, -1: none */
static long FindIndex(FILE *file, const LONG32 *index, const char *body, LONG32 type, LONG32 &count, LONG32 base,
    bool first)
{
    long low = 0, result = -1;
    char *data = new char[8193];
#line 207
    assert(data != NULL);
    long high = count - 1;
    while (low <= high) {
        long mid = (low + high) / 2;
        const LONG32 *entry = index + mid * index_words[type - 2];
        long offset = entry[0];
        long size = entry[1];
        if (size > 8192) {
            delete[] data;
            data = new char[size + 1];
#line 231
            assert(data != NULL);
        }
        offset += base;
        fseek(file, offset, SEEK_SET);
        fread(data, 1, size, file);
        data[size] = 0;
        if (decrypt_one_tq((unsigned char *)data, offset - base, size) != 1)
            break;
        long r;
        if (type == 2)
            r = CheckIfBodyMatched(body, data, 2, 0);
        else
            r = CheckIfBodyMatched(body, data, type, entry[2]);
        if (r < 0) {
            high = mid - 1;
        } else if (r > 0) {
            low = mid + 1;
        } else {
            result = mid;
            if (first)
                high = mid - 1;
            else
                low = mid + 1;
        }
    }
    delete[] data;
    return result;
}

static const char math_begin[] = "<img src=\"mathml=<math>";
static const char math_end[] = "</math>";
static const char source_tag[] = "<source";

/* Compares body with the question in data as strcasecmp() does. data is overwritten with the text compared. */
static long CheckIfBodyMatched(const char *body, char *data, LONG32 type, LONG32 number)
{
    long length = strlen(body);
    long n = 0;
    char *ps = strstr(data, begin_tags[type - 2]);
#line 300
    assert(ps != 0);
    ps += strlen(begin_tags[type - 2]);
    char *pe = strstr(ps, end_tags[type - 2]);
#line 305
    assert(pe != 0);
    if (type == 2) {
        char c = *ps;
        while (n < length && c && ps < pe) {
            if (c == '<') {
                char *p = ps;
                if (strncmp(ps, math_begin, sizeof(math_begin) - 1) == 0) {
                    /* Of the picture of a formula only the MathML counts */
                    p += 17;                    /* "<math>" is wanted too */
                    char *pme = strstr(p, math_end) + sizeof(math_end) - 1;
#line 324
                    assert(pme != NULL);        /* Vendor bug: never NULL here */
                    while (p < pme)
                        data[n++] = *p++;
                }
                ps = strchr(p, '>');
#line 332
                assert(ps != NULL);
            } else {
                data[n++] = c;
            }
            ps++;
            c = *ps;
        }
        data[n] = 0;
    } else {
        for (long i = 0; i < number; i++) {
            ps = strstr(ps, source_tag);
#line 344
            assert(ps != 0);
            ps += sizeof(source_tag) - 1;
        }
        for (int i = 0; i < 3; i++) {
            ps = strstr(ps, source_names[i]);
#line 352
            assert(ps != NULL);
            ps += strlen(source_names[i]);
            while (*ps != '"')
                data[n++] = *ps++;
            data[n++] = ' ';
        }
        data[--n] = 0;
    }
    return strcasecmp(body, data);
}

static inline void warn_exit(int code)
{
    puts("WARING!!!");
    puts("NO COPYRIGTH BY NOAH (www.noahedu.com) FROM 2007 TO 2010");
    puts("PLEASE CALL FANYOOU,A SKYPE ACCOUNT,YOU WILL GET SOME HELP.");
    puts("BY FANYOOU@126.COM SKYPE:FANYOOU");
    puts("2007-07-18");
    exit(code);
}

long EASKSearchFirstQuestion(char *file, const char *body, long type, long *offsets, long *sizes, long max, long *error)
{
#ifdef __mips__
    char buf[56];
    int code;
    memcpy(buf, check_src, 48);
    if (syscall(4322, buf, 48, 0) != 0) {
        puts("decode bad");
        code = 2;
        goto bad;
    }
    const char *expect;
    expect = check_expect;
    int k;
    for (k = 0; k < 48; k++)
        if (buf[k] != expect[k])
            break;
    if (k < 48) {
        puts("cmp bad");
        code = 1;
        goto bad;
    }
    puts("cmp ok");
    goto good;
bad:
    warn_exit(code);
good:
#endif
#ifndef __mips__
    *error = 0;
#endif

    LONG32 count = 0;
    int data_offset = 0, data_size = 0;
    CReadZip zip(file);
    if (zip.init()) {
        if (type != 2 && type != 3) {
            *error = 10006;
            return 0;
        }
        int offset = 0, size = 0;
        if (zip.search_file(index_names[type - 2], &offset, &size) != 0) {
            *error = 10002;
            return 0;
        }
        FILE *f = fopen(zip.zipFileName(), "rb");
        if (!f) {
            *error = 10002;
            return 0;
        }
        fseek(f, offset, SEEK_SET);
        fread(&count, 1, 4, f);
        LONG32 words = index_words[type - 2];
        int bytes = (words * count) * sizeof(LONG32);
        if (bytes + 4 != size) {
            fclose(f);
            *error = 10002;
            return 0;
        }
        LONG32 *index = (LONG32 *)new char[bytes];
        fread(index, 1, bytes, f);
        fclose(f);
        if (!index) {
            *error = 10002;
            return 0;
        }
        long n = 0;
        /* Vendor bug: *error is not set if the pack has no such file or cannot be opened */
        if (zip.search_file(data_name, &data_offset, &data_size) == 0) {
            LONG32 base = data_offset;
            long first = -1, found = 0;
            f = fopen(file, "rb");
#ifndef __mips__
            if (!f)
                *error = 10002;
#endif
            if (f) {
                first = FindIndex(f, index, body, type, count, base, true);
                if (first >= 0) {
                    if (type == 2) {
                        long last = FindIndex(f, index, body, 2, count, base, false);
                        found = last - first + 1;
                    } else {
                        found = 1;
                    }
                }
                fclose(f);
            }
            n = found > max ? max : found;
            const LONG32 *entry = index + first * words;
            for (long i = 0; i < n; i++) {
                const LONG32 *question = entry + i * words;
                offsets[i] = data_offset + question[0];
                sizes[i] = question[1];
            }
        }
#ifndef __mips__
        if (data_size == 0)
            *error = 10002;
#endif
        delete[] (char *)index;
        return n;
    } else {
        *error = 10001;
        return 0;
    }
}

/* Bytes; -1: error. Vendor: 32 bits only, wrong from 2 GB on. */
long GetDiskFreeSize(const char *path)
{
    struct statfs st;
    if (statfs(NOAH_PATH_C(path), &st) != 0)
        return -1;
    return st.f_bsize * st.f_bfree;
}
