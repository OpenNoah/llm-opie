/*
 * ttschar.c: libTTS's character classes for the text it tags (GBK text; the vendor
 * calls the single-byte characters "DBC" and the double-byte ones "SBC").
 */
#include "aitts.h"

/* GBK 。．？；］ (lead byte << 8 | trail byte): sentence ends. */
static const unsigned short s_sbcOtherSymbols[5] = { 0xa1a3, 0xa3ae, 0xa3bf, 0xa3bb, 0xa3dd };
/* Single-byte symbols dropped from the text (InsertTagAdd, InsertTag). Never written:
   gcc's unit-at-a-time mode (this object only, see the Makefile) places them in
   .data.rel.ro, as in the vendor library. */
static const char *s_otherSymbolsAdd = "]*|";
static const char *s_otherSymbols = "]*|<>";

int IsEnter(const char *p)
{
    return p[0] == '\r' && p[1] == '\n';
}

int IsReturn(const char *p)
{
    return p[0] == '\n';
}

int IsCarriage(const char *p)
{
    return p[0] == '\r';
}

int IsDBCComma(char c)
{
    return c == ',';
}

int IsDBCOtherSymbol(char c)
{
    int i;

    for (i = 0; s_otherSymbols[i]; i++)
        if (s_otherSymbols[i] == c)
            return -1;
    return 0;
}

int IsDBCOtherSymbolAdd(char c)
{
    int i;

    for (i = 0; s_otherSymbolsAdd[i]; i++)
        if (s_otherSymbolsAdd[i] == c)
            return -1;
    return 0;
}

int IsDBCAlpha(char c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

int IsDBCNumeral(char c)
{
    return c >= '0' && c <= '9';
}

int IsSBCComma(const char *p)
{
    return 0;
}

int IsSBCOtherSymbol(const char *p)
{
    unsigned short code = (unsigned char)p[0] << 8 | (unsigned char)p[1];
    int i;

    for (i = 0; i < 5; i++)
        if (s_sbcOtherSymbols[i] == code)
            return -1;
    return 0;
}

/* Full-width A-Z, a-z. */
int IsSBCAlpha(const char *p)
{
    unsigned char c;

    if (p[0] != (char)0xa3)
        return 0;
    c = p[1];
    return (c >= 0xc1 && c <= 0xda) || (c >= 0xe1 && c <= 0xfa);
}

/* GBK hanzi lead bytes 0x81..0xa0 and 0xaa..0xfe. */
int IsSBCHz(const char *p)
{
    char c = p[0];

    return (c >= (char)0x81 && c <= (char)0xa0) || (c >= (char)0xaa && c <= (char)0xfe);
}

int IsSBCNumeral(const char *p)
{
    return 0;
}

/* Copies text into buf in runs up to the next sentence symbol, putting a language tag
   before each run that has hanzi ([g1][m3]) or only letters ([g2][m17]) when the
   language changes. Returns -1 when all text fit (buf NUL-terminated), else 0. */
int IsLangRoute(const char *text, char *buf, int size)
{
    int lang = -1;
    const char *p;
    char c;
    int i, alpha, hz, k;

    while (*text) {
        p = text;
        c = *p;
        hz = 0;
        alpha = 0;
        i = 0;
        do {
            if ((c < 0 && text[i + 1] != 0) || c == '\n') {
                if (IsSBCOtherSymbol(p)) {
                    i += 2;
                    break;
                }
                if (IsSBCAlpha(p))
                    alpha++;
                else if (IsSBCHz(p))
                    hz++;
                i += 2;
            } else {
                i++;
                if (IsDBCOtherSymbol(c))
                    break;
                if (IsDBCAlpha(c))
                    alpha++;
            }
            p = text + i;
            c = *p;
        } while (c);
        if (hz) {
            if (lang != 0) {
                if (size < 9)
                    return 0;
                buf[0] = '[';           /* "[g1][m3]" */
                buf[1] = 'g';
                buf[2] = '1';
                buf[3] = ']';
                buf[4] = '[';
                buf[5] = 'm';
                buf[6] = '3';
                buf[7] = ']';
                size -= 8;
                buf += 8;
                lang = 0;
            }
        } else if (alpha) {
            if (lang != 1) {
                if (size < 9)
                    return 0;
                buf[0] = '[';           /* "[g2][m17]" */
                buf[1] = 'g';
                buf[2] = '2';
                buf[3] = ']';
                buf[4] = '[';
                buf[5] = 'm';
                buf[6] = '1';
                buf[7] = '7';
                buf[8] = ']';
                /* Vendor quirk: 9 bytes written, size reduced by 8. */
                size -= 8;
                buf += 9;
                lang = 1;
            }
        }
        if (i >= size)
            return 0;
        if (i) {
            for (k = 0; k < i; k++)
                *buf++ = text[k];
        }
        text += i;
        size -= i;
    }
    if (size > 0) {
        *buf = 0;
        return -1;
    }
    return 0;
}
