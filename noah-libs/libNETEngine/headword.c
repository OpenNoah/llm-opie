/*
 * headword.c: headword normalisation and comparison, shared by
 * libNETEngine_EC.so and libNETEngine_CE.so (the same code is in both, and
 * libDictEngine.so exports the same functions). Reconstructed from the
 * vendor libraries; see nethelp.h.
 */
/* locale.h and pthread.h are not needed: gcc 4.1 orders a function's variables
   by a hash of their declaration numbers, so the headers change the register
   allocation at -O2 (libDictEngine). With these PreprocHeadword has the
   vendor's frame and spills; some other sets do the same, so the vendor's
   own list is not known. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>
#include <pthread.h>
#include <pcre.h>

#include "nethelp.h"

static void LowerString(char *s);

/* The sort option: a set of SORT_* bits (nethelp.h) that picks how
   PreprocHeadword normalises a headword. */
static unsigned int sort_option = 1;

void SetSortHeadWordOption(unsigned int option)
{
    sort_option = option;
}

unsigned int GetSortHeadWordOption(void)
{
    return sort_option;
}

/* PreprocHeadword's tables (.rodata). A mapping is a pair of tables: the
   byte after a lead byte is looked up in the key table and replaced by the
   byte at the same index of the value table. Brace lists, as the vendor
   wrote them: strlen of them is called at run time, not folded. */

/* Option 0x100: bytes dropped, and the 0xa2/0xa6/0xa8 mappings. */
static const char skip_100[] = {
    0x02, 0x04, 0x05, 0x08, '!', '"', '$', '&', '\'', '(', ')', '*', '+', ',', '-', '.',
    '/', ':', '?', '[', '\\', ']', 0
};
static const char a2_value_100[10] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
static const unsigned char a2_key_100[] = { 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 0 };
static const char a6_value_100[] = { 'a', 'b', 'r', 'k', 'u', 'v', 0 };
static const unsigned char a6_key_100[] = { 0xc1, 0xc2, 0xc3, 0xca, 0xcc, 0xcd, 0 };
static const char a8_value_100[] = { 'a', 'e', 'e', 'u', 'e', 0 };
static const unsigned char a8_key_100[] = { 0xa4, 0xa6, 0xa8, 0xb9, 0xba, 0 };
/* Option 0x40: two-byte sequences, the 0xa2/0xa8 mappings and the bytes
   dropped. */
static const unsigned char pair_a3_40[] = { 0xa3, 0xac, 0xad, 0 };
static const unsigned char pair_a1_40[] = { 0xa1, 0xa4, 0 };
static const char a8_value_40[] = { 'a', 'e', 'e', 'e', 0 };
static const unsigned char a8_key_40[] = { 0xa4, 0xa6, 0xa8, 0xba, 0 };
static const char a2_value_40[] = { 'a', 'c', ' ', 0x01, 0x02, 0x03, 0x04, 0x05, 0 };  /* only its length is used */
static const char a2_key_40[] = { 'C', 'L', 0x81, 'r', 's', 't', 'u', 'v', 0 };
static const char skip_40[] = {
    0x02, 0x04, 0x05, 0x08, '&', '\'', '(', ')', '*', '-', '.', '/', ';', '<', '>', '\\', 0
};
/* Option 0x80: the control-code mapping and the bytes dropped. */
static const char code_value_80[] = { ' ', 'a', 'a', 'e', 'e', 'e', 'i', 'o', 'n', 0 };
static const char code_key_80[] = { 0x13, 0x15, 0x16, 0x18, 0x1a, 0x1d, 0x19, 0x14, 0x1b, 0 };
static const char skip_80[] = { '\'', '(', ')', '/', '.', '-', '\\', '<', '>', 0 };
/* Not used: key tables that go with the local tables a6_value and a5_value
   of PreprocHeadword. */
static const unsigned char unused_key_13[] = {
    0xc1, 0xc2, 0xc3, 0xc4, 0xc5, 0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xcb, 0xcc, 0xcd, 0
};
static const char unused_key_53[] = "@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrst";

/* Normalises headword s in place for sorting, as the sort option says. Each
   of the options 0x100, 0x40, 0x200, 0x80, 1, 2 and 4 (tested in that order;
   the first set one applies) selects a dictionary's rules; with none of
   them only the common steps run. Common steps (none of 4, 0x40, 0x80,
   0x100, 0x200 set): cut at the first ',' unless 0x20, lower-case unless 8;
   and, unless 4, 0x40, 0x80 or 0x200 (or 0x100), map control codes 0x13..0x1f
   to letters.
   Residual in libDictEngine (-O2; identical in libNETEngine), 30 lines: the
   operand order of five addu and three branches, and two registers exchanged in
   the loop that trims trailing spaces. Checked by reading: the instructions are
   the same otherwise, one for one. */
void PreprocHeadword(char *s)
{
    char code_value[13] = { ' ', 'o', 'a', 'a', 'c', 'e', 'i', 'e', 'n', ' ', 'e', 'a', 'i' };
                                                /* for codes 0x13..0x1f */
    int i;
    int j;
    int k;
    int len;
    char c;
    char next;
    char next2;
    unsigned char in;
    unsigned char done;
    unsigned char again;
    int depth = 0;
    unsigned char same;
    int start = 0;
    char lead_a5[2] = { 0xa5, 0 };
    char a5_value[54] = "eAeeeeeGaIccciiiiinnnoooooostuuuuubcdefaaaaaaaanpqlsz";  /* for '@'..'t' */
    char lead_a6[2] = { 0xa6, 0 };              /* not used */
    char a6_value[14] = "abr\xc4\xc5\xc6\xc7\xc8\xc9k\xcbuv";   /* not used */

    if (!(sort_option & 4) && !(sort_option & 0x40) && !(sort_option & 0x80) &&
        !(sort_option & 0x100) && !(sort_option & 0x200)) {
        if (!(sort_option & 0x20)) {
            len = strlen(s);
            for (i = 0; i < len; i++) {
                if (s[i] == ',') {
                    s[i] = 0;
                    break;
                }
            }
        }
        if (!(sort_option & 8)) {
            len = strlen(s);
            for (i = 0; i < len; i++)
                s[i] = tolower(s[i]);
        }
    }

    if (sort_option & 0x100) {
        int i = 0;
        int out = 0;
        int k = 0;
        int len = strlen(s);
        int n_a8 = strlen(a8_value_100);
        int n_a6 = strlen(a6_value_100);
        int n_a2 = 10;
        int n_skip = strlen(skip_100);

        for (i = 0; i < len; i++) {
            if (s[i] > 1 && s[i] < ']') {
                for (k = 0; k < n_skip; k++)
                    if (skip_100[k] == s[i])
                        goto next_100;
            }
            if (s[i] == (char)0xa2) {
                for (k = 0; k < n_a2; k++) {
                    if (a2_key_100[k] == (unsigned char)s[i + 1]) {
                        s[out] = a2_value_100[k];
                        out++;
                        i++;
                        goto next_100;
                    }
                }
            }
            if (s[i] == (char)0xa6) {
                for (k = 0; k < n_a6; k++) {
                    if (a6_key_100[k] == (unsigned char)s[i + 1]) {
                        s[out] = a6_value_100[k];
                        out++;
                        i++;
                        goto next_100;
                    }
                }
            }
            if (s[i] == (char)0xa8) {
                for (k = 0; k < n_a8; k++) {
                    if (a8_key_100[k] == (unsigned char)s[i + 1]) {
                        s[out] = a8_value_100[k];
                        out++;
                        i++;
                        goto next_100;
                    }
                }
            }
            s[out] = tolower(s[i]);
            out++;
        next_100:
            ;
        }
        s[out] = 0;
    } else {
        if (sort_option & 0x40) {
            int i = 0;
            int out = 0;
            int k = 0;
            int len = strlen(s);
            int n_a8 = strlen(a8_value_40);
            int n_a2 = strlen(a2_value_40);
            int n_skip = strlen(skip_40);

            for (i = 0; i < len; i++) {
                if (s[i] == ',')
                    break;
                if (s[i] > 1 && s[i] < ']') {
                    for (k = 0; k < n_skip; k++)
                        if (skip_40[k] == s[i])
                            goto next_40;
                }
                if (pair_a1_40[0] == (unsigned char)s[i]) {
                    if (pair_a1_40[1] == (unsigned char)s[i + 1]) {
                        i++;
                        continue;
                    }
                } else if (pair_a3_40[0] == (unsigned char)s[i]) {
                    if (pair_a3_40[1] == (unsigned char)s[i + 1]) {
                        i++;
                        break;
                    }
                    if (pair_a3_40[2] == (unsigned char)s[i + 1]) {
                        i++;
                        continue;
                    }
                } else if (s[i] == (char)0xa2) {
                    for (k = 0; k < n_a2; k++) {
                        if (a2_key_40[k] == s[i + 1]) {
                            i++;
                            goto next_40;
                        }
                    }
                } else if (s[i] == (char)0xa8) {
                    for (k = 0; k < n_a8; k++) {
                        if (a8_key_40[k] == (unsigned char)s[i + 1]) {
                            s[out] = a8_value_40[k];
                            out++;
                            i++;
                            goto next_40;
                        }
                    }
                }
                s[out] = tolower(s[i]);
                out++;
            next_40:
                ;
            }
            s[out] = 0;
        } else if (sort_option & 0x200) {
            int i;
            int out;
            int len = strlen(s);
            unsigned char c;

            for (i = 0, out = 0; i < len; i++) {
                c = s[i];
                if ((c >= '0' && c <= '9') || c == 0x1c || c == '!' || c == '&' || c == '\'' ||
                    c == '(' || c == ')' || c == '+' || c == '-' || c == '.' || c == '/' ||
                    (c == ' ' && s[i + 1] == (char)0xa2 && s[i + 2] == (char)0x81))
                    continue;
                if (c == ',') {
                    s[out] = 0;
                    out++;
                    break;
                }
                if (c >= 'A' && c <= 'Z') {
                    s[out] = s[i] + ' ';
                    out++;
                } else if (c == 0xa5) {
                    c = s[i + 1];
                    if (c == 'g' || c == 'i') {
                        s[out] = 'a';
                        out++;
                    } else if (c == 'B' || c == 'C' || c == 'D') {
                        s[out] = 'e';
                        out++;
                    } else if (c == 'L') {
                        s[out] = 'c';
                        out++;
                    } else if (c == 'W' || c == 'Y') {
                        s[out] = 'o';
                        out++;
                    } else if (c == 'R') {
                        s[out] = 'n';
                        out++;
                    }
                    i++;
                } else if (c == 0xa2) {
                    c = s[i + 1];
                    i++;
                } else if (c > 0x80) {
                    i++;
                } else {
                    s[out] = s[i];
                    out++;
                }
            }
            memset(s + out, 0, len - out);
        } else if (sort_option & 0x80) {
            int i = 0;
            int out = 0;
            int k = 0;
            int len = strlen(s);
            int n_code = strlen(code_key_80);
            int n_skip = strlen(skip_80);

            for (i = 0; i < len; i++) {
                if (s[i] == ',')
                    break;
                if (s[i] == 0x1c)
                    continue;
                if (s[i] > 0x12 && s[i] < 0x1e) {
                    for (k = 0; k < n_code; k++) {
                        if (code_key_80[k] == s[i]) {
                            s[out] = code_value_80[k];
                            out++;
                            goto next_80;
                        }
                    }
                }
                if (s[i] > '&' && s[i] < ']') {
                    for (k = 0; k < n_skip; k++)
                        if (skip_80[k] == s[i])
                            goto next_80;
                }
                s[out] = tolower(s[i]);
                out++;
            next_80:
                ;
            }
            s[out] = 0;
        } else if (sort_option & 1) {
            len = strlen(s);
            for (i = 0, j = 0; i < len; i++, j++) {
                c = s[i];
                s[j] = c;
                switch (c) {
                case '\'':
                case '-':
                case '.':
                case '/':
                    if (sort_option & 0x20)
                        break;
                    /* fall through */
                case 0x1c:
                    j--;
                    break;
                default:
                    if (c > 10 && c < 19)
                        j--;
                }
            }
            s[j] = 0;
        } else if (sort_option & 2) {
            len = strlen(s);
            for (i = 0, j = 0; i < len; i++, j++) {
                c = s[i];
                s[j] = c;
                switch (c) {
                case '\'':
                case '-':
                case '.':
                case '/':
                    s[j] = ' ';
                    break;
                }
            }
            s[j] = 0;
        } else if (sort_option & 4) {
            /* 0xa5 followed by '@'..'t' becomes '`' and a letter. */
            len = strlen(s);
            for (i = 0; i < len - 1; i++) {
                c = s[i];
                next = s[i + 1];
                if (c == lead_a5[0] && (next >= '@' && next <= 't')) {
                    s[i] = '`';
                    s[i + 1] = a5_value[next - '@'];
                }
            }
            for (i = 0; i < len - 1; i++) {     /* does nothing */
                c = s[i];
                next = s[i + 1];
            }
            if (!(sort_option & 8)) {
                len = strlen(s);
                for (i = 0; i < len; i++)
                    s[i] = tolower(s[i]);
            }

            /* Drop from a 0x02 followed by a byte above 0xa0 up to the
               next 0x02. */
            len = strlen(s);
            in = 0;
            k = 0;
            for (i = 0, j = 0; i < len; i++, j++) {
                c = s[i];
                if (i < len - 1)
                    next = s[i + 1];
                else
                    next = 0;
                s[j] = c;
                if (!in) {
                    if (c == 2 && (unsigned char)next > 0xa0) {
                        in = 1;
                        k++;
                    }
                } else {
                    k++;
                    if (c == 2) {
                        j = j - k;
                        in = 0;
                        k = 0;
                    }
                }
            }
            s[j] = 0;

            /* Drop " (...)", nested parentheses included (len is not
               updated: the old length is used). */
            depth = 0;
            in = 0;
            k = 0;
            for (i = 0, j = 0; i < len; i++, j++) {
                c = s[i];
                if (i < len - 1)
                    next = s[i + 1];
                else
                    next = 0;
                s[j] = c;
                if (!in) {
                    if (c == ' ' && next == '(') {
                        in = 1;
                        k++;
                    }
                } else {
                    k++;
                    if (c == '(') {
                        depth++;
                    } else if (c == ')') {
                        depth--;
                        if (depth == 0) {
                            j = j - k;
                            in = 0;
                            k = 0;
                        }
                    }
                }
            }
            s[j] = 0;

            /* Drop "(...)". */
            len = strlen(s);
            depth = 0;
            in = 0;
            k = 0;
            for (i = 0, j = 0; i < len; i++, j++) {
                c = s[i];
                s[j] = c;
                if (!in) {
                    if (c == '(') {
                        in = 1;
                        depth++;
                        k++;
                    }
                } else {
                    k++;
                    if (c == '(') {
                        depth++;
                    } else if (c == ')') {
                        depth--;
                        if (depth == 0) {
                            j = j - k;
                            in = 0;
                            k = 0;
                        }
                    }
                }
            }
            s[j] = 0;

            /* Remove the first "\...\" (keeping a repeated prefix), one
               pair per pass. */
            again = 1;
            while (again) {
                len = strlen(s);
                if (len <= 0)
                    break;
                in = 0;
                done = 0;
                same = 1;
                k = 0;
                for (i = 0, j = 0; i < len; i++, j++) {
                    c = s[i];
                    s[j] = c;
                    if (!done) {
                        if (!in) {
                            if (c == '\\') {
                                start = i;
                                in = 1;
                                k++;
                            }
                        } else {
                            k++;
                            if (c == '\\') {
                                if (same && start < k - 2) {
                                    j = j - k + 1;
                                    memcpy(s + start, s + start * 2 + 1, i - start * 2 - 1);
                                    j = i - start * 2 + j - 1;
                                } else {
                                    j = j - k + 1;
                                }
                                in = 0;
                                done = 1;
                                k = 0;
                            } else if (k - 2 < start) {
                                same = same && s[i] == s[k - 2];
                            }
                        }
                        if (len - 1 == i)
                            again = 0;
                    }
                }
                s[j] = 0;
            }

            /* Replace "\... " by a space, one per pass. */
            again = 1;
            while (again) {
                len = strlen(s);
                if (len <= 0)
                    break;
                in = 0;
                done = 0;
                k = 0;
                for (i = 0, j = 0; i < len; i++, j++) {
                    c = s[i];
                    s[j] = c;
                    if (!done) {
                        if (!in) {
                            if (c == '\\') {
                                in = 1;
                                k++;
                            }
                        } else {
                            k++;
                            if (c == ' ') {
                                s[i - k + 1] = ' ';
                                j = j - k + 1;
                                in = 0;
                                done = 1;
                                k = 0;
                            }
                        }
                        if (len - 1 == i)
                            again = 0;
                    }
                }
                s[j] = 0;
            }

            /* "..." becomes a space. */
            len = strlen(s);
            for (i = 0, j = 0; i < len; i++, j++) {
                c = s[i];
                if (i < len - 1)
                    next = s[i + 1];
                else
                    next = 0;
                if (i < len - 2)
                    next2 = s[i + 2];
                else
                    next2 = 0;
                s[j] = c;
                if (c == '.' && next == '.' && next2 == '.') {
                    s[j] = ' ';
                    i += 2;
                }
            }
            s[j] = 0;

            /* Cut at the first ',' or '\'. */
            len = strlen(s);
            for (i = 0; i < len; i++) {
                if (s[i] == ',') {
                    s[i] = 0;
                    break;
                }
                if (s[i] == '\\') {
                    s[i] = 0;
                    break;
                }
            }

            /* Drop punctuation, and digits unless option 0x10. */
            len = strlen(s);
            for (i = 0, j = 0; i < len; i++, j++) {
                c = s[i];
                s[j] = c;
                switch (c) {
                case 2:
                case '!':
                case '"':
                case '&':
                case '\'':
                case '-':
                case '.':
                case '/':
                case '`':
                    j--;
                    break;
                default:
                    if (!(sort_option & 0x10) && (c >= '0' && c <= '9'))
                        j--;
                }
            }
            s[j] = 0;

            /* Trim leading spaces. */
            len = strlen(s);
            in = 0;
            for (i = 0, j = 0; i < len; i++, j++) {
                c = s[i];
                s[j] = c;
                if (!in && c == ' ')
                    j--;
                else
                    in = 1;
            }
            s[j] = 0;

            /* Trim trailing spaces. */
            len = strlen(s);
            in = 0;
            for (i = len - 1, j = len - 1; i >= 0; i--) {
                c = s[i];
                if (!in && c == ' ')
                    j--;
                else
                    in = 1;
            }
            s[j + 1] = 0;
        }

        if (!(sort_option & 4) && !(sort_option & 0x40) && !(sort_option & 0x80) &&
            !(sort_option & 0x200)) {
            len = strlen(s);
            for (i = 0; i < len; i++) {
                c = s[i];
                if (c > 0x12 && c < ' ')
                    s[i] = code_value[c - 0x13];
            }
        }
    }
}

/* Compares a and b after PreprocHeadword on copies of both: strcmp's
   result, 0 if both are empty, and empty sorts first. 0 as well when a
   copy cannot be allocated (after a message). */
int WordCmp(const char *a, const char *b)
{
    char *s1 = NULL;
    char *s2 = NULL;
    int ret = 0;

    if (a == NULL || *a == '\0') {
        if (b == NULL || *b == '\0')
            return 0;
        else
            return -1;
    }
    if (b == NULL || *b == '\0')
        return 1;
    s1 = malloc(strlen(a) + 1);
    s2 = malloc(strlen(b) + 1);
    if (s1 != NULL) {
        memset(s1, 0, strlen(a) + 1);
        memcpy(s1, a, strlen(a));
        PreprocHeadword(s1);
    }
    if (s2 != NULL) {
        memset(s2, 0, strlen(b) + 1);
        memcpy(s2, b, strlen(b));
        PreprocHeadword(s2);
    }
    if (s1 != NULL && s2 != NULL)
        ret = strcmp(s1, s2);
    else
        puts("malloc failed, the result is wrong.");
    if (s1 != NULL) {
        free(s1);
        s1 = NULL;
    }
    if (s2 != NULL) {
        free(s2);
        s2 = NULL;
    }
    return ret;
}

/* As WordCmp, but only lower-cases the copies; NULL (not empty) sorts
   first. */
int StrCmpIgnoreCase(const char *a, const char *b)
{
    char *s1 = NULL;
    char *s2 = NULL;
    int ret = 0;

    if (a == NULL) {
        if (b == NULL)
            return 0;
        else
            return -1;
    }
    if (b == NULL)
        return 1;
    s1 = malloc(strlen(a) + 1);
    s2 = malloc(strlen(b) + 1);
    if (s1 != NULL) {
        memset(s1, 0, strlen(a) + 1);
        memcpy(s1, a, strlen(a));
        LowerString(s1);
    }
    if (s2 != NULL) {
        memset(s2, 0, strlen(b) + 1);
        memcpy(s2, b, strlen(b));
        LowerString(s2);
    }
    if (s1 != NULL && s2 != NULL)
        ret = strcmp(s1, s2);
    else
        puts("malloc failed, the result is wrong.");
    if (s1 != NULL) {
        free(s1);
        s1 = NULL;
    }
    if (s2 != NULL) {
        free(s2);
        s2 = NULL;
    }
    return ret;
}

/* Clears ctx and compiles word into a caseless PCRE pattern ('?' becomes
   '.', '*' becomes ".*"); the part of word before the first wildcard is
   kept in ctx->prefix. 0: success, 1: bad pattern, -1: out of memory. */
int FuzzySearchInit(const char *word, struct FuzzySearchContext *ctx)
{
    char *pattern;
    unsigned int i;
    unsigned int j;
    size_t len;
    char c;
    unsigned char wild;
    const char *error;
    int erroffset;

    memset(ctx, 0, sizeof(*ctx));
    len = strlen(word);
    /* vendor bug: no room for the terminator. A word of only '*'s fills
       the buffer exactly ("*" -> ".*"), as does "" (malloc(0)), and
       pcre_compile reads past it into whatever the heap holds: the result
       varies from run to run, for the vendor library too. */
#ifdef __mips__
    pattern = malloc(len << 1);
#else
    pattern = calloc(len + 1, 2);
#endif
    if (pattern != NULL)
        memset(pattern, 0, len << 1);
    else
        return -1;
    wild = 0;
    for (i = 0, j = 0; i < len; i++, j++) {
        c = word[i];
        if (c == '?') {
            pattern[j] = '.';
            wild = 1;
        } else if (c == '*') {
            pattern[j] = '.';
            pattern[j + 1] = '*';
            j++;
            wild = 1;
        } else {
            pattern[j] = c;
        }
        if (!wild)
            ctx->prefix[i] = c;
    }
    ctx->re = pcre_compile(pattern, PCRE_CASELESS, &error, &erroffset, NULL);
    free(pattern);
    pattern = NULL;
    if (ctx->re == NULL) {
        printf("PCRE compilation failed at offset %d: %s\n", erroffset, error);
        return 1;
    }
    ctx->current = 0;
    ctx->first = 0;
    ctx->total = 0;
    ctx->end = 0;
    ctx->active = 1;
    return 0;
}

/* Frees the pattern of an active context. */
void FuzzySearchFinal(struct FuzzySearchContext *ctx)
{
    if (ctx != NULL && ctx->active) {
        (*pcre_free)(ctx->re);
        ctx->re = NULL;
        ctx->end = 0;
    }
}

#define OVECCOUNT 6

/* 1 if the whole of word matches the context's pattern. */
int FuzzyMatch(struct FuzzySearchContext *ctx, const char *word)
{
    int len;
    int rc;
    int ovector[OVECCOUNT];

    len = strlen(word);
    rc = pcre_exec(ctx->re, NULL, word, len, 0, 0, ovector, OVECCOUNT);
    if (rc < 0) {
        if (rc != PCRE_ERROR_NOMATCH)
            printf("Matching error %d\n", rc);
        return 0;
    }
    if (rc == 0) {
        rc = OVECCOUNT / 3;
        printf("ovector only has room for %d captured substrings\n", rc - 1);
    }
    if (rc == 1 && ovector[1] - ovector[0] == len)
        return 1;
    return 0;
}

/* 1 if s starts with prefix, ignoring ASCII case; a byte above 0x80 and
   the one after it must match exactly. A NULL prefix matches. */
int StartsWith(const char *s, const char *prefix)
{
    size_t len1;
    size_t len2;
    unsigned int i;
    unsigned char c1;
    unsigned char c2;

    if (s == NULL)
        return 0;
    if (prefix == NULL)
        return 1;
    len1 = strlen(s);
    len2 = strlen(prefix);
    for (i = 0; i < len1 && i < len2; i++) {
        c1 = s[i];
        c2 = prefix[i];
        if (c1 > 0x80 || c2 > 0x80) {
            if (c1 != c2)
                break;
            i++;
            c1 = s[i];
            c2 = prefix[i];
            if (c1 != c2)
                break;
        }
        if (tolower(s[i]) != tolower(prefix[i]))
            break;
    }
    return i == len2;
}

/* 1 if s ends with suffix, ignoring case. A NULL suffix matches. */
int EndsWith(const char *s, const char *suffix)
{
    unsigned int len1;
    unsigned int len2;
    int i;
    int j;

    if (s == NULL)
        return 0;
    if (suffix == NULL)
        return 1;
    len1 = strlen(s);
    len2 = strlen(suffix);
    for (i = len1 - 1, j = len2 - 1; i >= 0 && j >= 0; i--, j--)
        if (tolower(s[i]) != tolower(suffix[j]))
            break;
    return j == -1;
}

/* Lower-cases s in place. */
static void LowerString(char *s)
{
    int i;
    int len;

    if (s != NULL) {
        len = strlen(s);
        for (i = 0; i < len; i++)
            s[i] = tolower(s[i]);
    }
}
