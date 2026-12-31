/*
 * ttstag.c: libTTS's text tagging. Before the text goes to the engine, InsertTag puts
 * engine tags into it: the speed ([s<n>]) and a voice/language switch at each change
 * between letters (role 3: [g2][me20], role 4: [g2][me17]) and hanzi (role 3: [g1][mc3],
 * role 4: [g1][mc4]); line breaks become a full-width semicolon so that each line ends a
 * sentence. InsertTagAdd is the same code with the shorter symbol list (vendor copy).
 */
#include <stdio.h>
#include <string.h>
#include "aitts.h"

/* -32768..32767 in ten steps. */
short iTTS_Range_ary[11] = {
    -32768, -26215, -19662, -13108, -6555, 0, 6553, 13106, 19660, 26213, 32767
};

static int s_tagLineStart = 1;  /* InsertTag: at the start of a line */
static int s_addLineStart = 1;  /* InsertTagAdd */
static int s_tagEnglish;        /* InsertTag: the last voice tag was English */
static int s_tagChinese;        /* InsertTag: ... Chinese */
static int s_addEnglish;        /* InsertTagAdd */
static int s_addChinese;

/* Vendor quirk: only the first five steps are compared; anything above returns 10. */
int covert_range(int value)
{
    int i;

    printf("covert %d\n", value);
    for (i = 0; i < 5; i++)
        if (value <= iTTS_Range_ary[i])
            return i;
    return 10;
}

/* Copy n bytes of s to out; give up (returning size) when buf is full. */
#define PUT(s, n) \
    do { \
        memcpy(out, s, n); \
        left -= n; \
        if (left < 0) \
            return size; \
        out += n; \
    } while (0)

#define PUT_ENGLISH() \
    do { \
        if (role == 3) \
            memcpy(out, "[g2][me20]", 10); \
        else \
            memcpy(out, "[g2][me17]", 10); \
        left -= 10; \
        if (left < 0) \
            return size; \
        out += 10; \
        PUT(speedTag, speedLen); \
    } while (0)

#define PUT_CHINESE() \
    do { \
        if (role == 3) \
            memcpy(out, "[g1][mc3]", 9); \
        else \
            memcpy(out, "[g1][mc4]", 9); \
        left -= 9; \
        if (left < 0) \
            return size; \
        out += 9; \
        PUT(speedTag, speedLen); \
    } while (0)

#define INSERT_TAG(NAME, OTHER_SYMBOL, LINE_START, ENGLISH, CHINESE) \
int NAME(const char *text, char *buf, int size, int volume, int speed, int pitch, int role) \
{ \
    char speedTag[256]; \
    int speedLen, len, left, i; \
    const char *p; \
    char *out; \
    char c; \
 \
    memset(speedTag, 0, sizeof(speedTag)); \
    sprintf(speedTag, "[s%d]", speed); \
    speedLen = strlen(speedTag); \
    LINE_START = 1; \
    CHINESE = 0; \
    ENGLISH = 0; \
    if (!text || !buf || size <= 0) \
        return -1; \
    len = strlen(text); \
    out = buf; \
    left = size; \
    PUT_ENGLISH(); \
    for (i = 0; i < len; ) { \
        p = text + i; \
        c = *p; \
        if ((c < 0 && p[1] != 0) || c == '\n') { \
            if (IsSBCAlpha(p)) { \
                if (!ENGLISH) { \
                    PUT_ENGLISH(); \
                    ENGLISH = 1; \
                    CHINESE = 0; \
                } \
            } else if (IsSBCComma(p)) { \
            } else if (IsSBCOtherSymbol(p)) { \
                out[0] = p[0]; \
                out[1] = p[1]; \
                out += 2; \
                if (!CHINESE) { \
                    PUT_CHINESE(); \
                    CHINESE = 1; \
                    ENGLISH = 0; \
                } \
                left -= 2; \
                i += 2; \
                if (left < 0) \
                    return size; \
                LINE_START = 0; \
                continue; \
            } else if (IsSBCNumeral(p)) { \
                goto numeral2; \
            } else if (IsSBCHz(p)) { \
                if (!CHINESE) { \
                    PUT_CHINESE(); \
                    CHINESE = 1; \
                    ENGLISH = 0; \
                } \
            } else if (IsReturn(p) || IsCarriage(p)) { \
                goto newline; \
            } else { \
            numeral2: \
                if (LINE_START) { \
                    PUT_CHINESE(); \
                    CHINESE = 1; \
                    ENGLISH = 0; \
                } \
            } \
            out[0] = p[0]; \
            out[1] = p[1]; \
            left -= 2; \
            if (left < 0) \
                return size; \
            out += 2; \
            i += 2; \
            LINE_START = 0; \
        } else { \
            if (IsDBCAlpha(c)) { \
                if (!ENGLISH) { \
                    PUT_ENGLISH(); \
                    ENGLISH = 1; \
                    CHINESE = 0; \
                } \
            } else if (IsDBCComma(c)) { \
            } else if (OTHER_SYMBOL(c)) { \
                /* dropped */ \
                left -= 1; \
                i++; \
                if (left < 0) \
                    return size; \
                continue; \
            } else if (IsDBCNumeral(c)) { \
                goto numeral1; \
            } else if (IsEnter(p)) { \
                out[0] = 0xa3; \
                out[1] = 0xbb; \
                out[2] = p[0]; \
                out[3] = p[1]; \
                left -= 4; \
                if (left < 0) \
                    return size; \
                out += 4; \
                i += 2; \
                LINE_START = 1; \
                continue; \
            } else if (IsReturn(p) || IsCarriage(p)) { \
            newline: \
                out[0] = 0xa3; \
                out[1] = 0xbb; \
                out[2] = p[0]; \
                left -= 3; \
                if (left < 0) \
                    return size; \
                out += 3; \
                i++; \
                LINE_START = 1; \
                continue; \
            } else { \
            numeral1: \
                if (LINE_START) { \
                    PUT_CHINESE(); \
                    CHINESE = 1; \
                    ENGLISH = 0; \
                } \
            } \
            *out = c; \
            left -= 1; \
            if (left < 0) \
                return size; \
            out++; \
            i++; \
            LINE_START = 0; \
        } \
    } \
    *out = 0; \
    return size - left; \
}

INSERT_TAG(InsertTag, IsDBCOtherSymbol, s_tagLineStart, s_tagEnglish, s_tagChinese)
INSERT_TAG(InsertTagAdd, IsDBCOtherSymbolAdd, s_addLineStart, s_addEnglish, s_addChinese)
