/*
 * mullangparser.cpp: MulLangParser (see mullangparser.h).
 */
#include "mullangparser.h"

#include <qregexp.h>
#include <qtextcodec.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The language letters (ParseMulSpecial): the data's GBK code from A155
   on, and the font's code for it. Not const: the vendor's table is in
   .data. */
static char s_mulSpecial[128][2][3] = {
    { "\xa1\x55", "\xa9\xfd" }, { "\xa1\x56", "\xa9\xfe" }, { "\xa1\x57", "\xaa\xa1" }, { "\xa1\x58", "\xaa\xa2" },
    { "\xa1\x59", "\xaa\xa3" }, { "\xa1\x5a", "\xaa\xa4" }, { "\xa1\x5b", "\xaa\xa5" }, { "\xa1\x5c", "\xaa\xa6" },
    { "\xa1\x5d", "\xaa\xa7" }, { "\xa1\x5e", "\xaa\xa8" }, { "\xa1\x5f", "\xaa\xa9" }, { "\xa1\x60", "\xaa\xaa" },
    { "\xa1\x61", "\xaa\xab" }, { "\xa1\x62", "\xaa\xac" }, { "\xa1\x63", "\xaa\xad" }, { "\xa1\x64", "\xaa\xae" },
    { "\xa1\x65", "\xaa\xaf" }, { "\xa1\x66", "\xaa\xb0" }, { "\xa1\x67", "\xaa\xb1" }, { "\xa1\x68", "\xaa\xb2" },
    { "\xa1\x69", "\xaa\xb3" }, { "\xa1\x6a", "\xaa\xb4" }, { "\xa1\x6b", "\xaa\xb5" }, { "\xa1\x6c", "\xaa\xb6" },
    { "\xa1\x6d", "\xaa\xb7" }, { "\xa1\x6e", "\xaa\xb8" }, { "\xa1\x6f", "\xaa\xb9" }, { "\xa1\x70", "\xaa\xba" },
    { "\xa1\x71", "\xaa\xbb" }, { "\xa1\x72", "\xaa\xbc" }, { "\xa1\x73", "\xaa\xbd" }, { "\xa1\x74", "\xaa\xbe" },
    { "\xa1\x75", "\xaa\xbf" }, { "\xa1\x76", "\xaa\xc0" }, { "\xa1\x77", "\xaa\xc1" }, { "\xa1\x78", "\xaa\xc2" },
    { "\xa1\x79", "\xaa\xc3" }, { "\xa1\x7a", "\xaa\xc4" }, { "\xa1\x7b", "\xaa\xc5" }, { "\xa1\x7c", "\xaa\xc6" },
    { "\xa1\x7d", "\xaa\xc7" }, { "\xa1\x7e", "\xaa\xc8" }, { "\xa1\x7f", "\xaa\xc9" }, { "\xa1\x80", "\xaa\xca" },
    { "\xa1\x81", "\xaa\xcb" }, { "\xa1\x82", "\xaa\xcc" }, { "\xa1\x83", "\xaa\xcd" }, { "\xa1\x84", "\xaa\xce" },
    { "\xa1\x85", "\xaa\xcf" }, { "\xa1\x86", "\xaa\xd0" }, { "\xa1\x87", "\xaa\xd1" }, { "\xa1\x88", "\xaa\xd2" },
    { "\xa1\x89", "\xaa\xd3" }, { "\xa1\x8a", "\xaa\xd4" }, { "\xa1\x8b", "\xaa\xd5" }, { "\xa1\x8c", "\xaa\xd6" },
    { "\xa1\x8d", "\xaa\xd7" }, { "\xa1\x8e", "\xaa\xd8" }, { "\xa1\x8f", "\xaa\xd9" }, { "\xa1\x90", "\xaa\xda" },
    { "\xa1\x91", "\xaa\xdb" }, { "\xa1\x92", "\xaa\xdc" }, { "\xa1\x93", "\xaa\xdd" }, { "\xa1\x94", "\xaa\xde" },
    { "\xa1\x95", "\xaa\xdf" }, { "\xa1\x96", "\xaa\xe0" }, { "\xa1\x97", "\xaa\xe1" }, { "\xa1\x98", "\xaa\xe2" },
    { "\xa1\x99", "\xaa\xe3" }, { "\xa1\x9a", "\xaa\xe4" }, { "\xa1\x9b", "\xaa\xe5" }, { "\xa1\x9c", "\xaa\xe6" },
    { "\xa1\x9d", "\xaa\xe7" }, { "\xa1\x9e", "\xaa\xe8" }, { "\xa1\x9f", "\xaa\xe9" }, { "\xa1\xa0", "\xaa\xea" },
    { "\xa1\xa1", "\xaa\xeb" }, { "\xa1\xa2", "\xaa\xec" }, { "\xa1\xa3", "\xaa\xed" }, { "\xa1\xa4", "\xaa\xee" },
    { "\xa1\xa5", "\xaa\xef" }, { "\xa1\xa6", "\xaa\xf0" }, { "\xa1\xa7", "\xaa\xf1" }, { "\xa1\xa8", "\xaa\xf2" },
    { "\xa1\xa9", "\xaa\xf3" }, { "\xa1\xaa", "\xaa\xf4" }, { "\xa1\xab", "\xaa\xf5" }, { "\xa1\xac", "\xaa\xf6" },
    { "\xa1\xad", "\xaa\xf7" }, { "\xa1\xae", "\xaa\xf8" }, { "\xa1\xaf", "\xaa\xf9" }, { "\xa1\xb0", "\xaa\xfa" },
    { "\xa1\xb1", "\xaa\xfb" }, { "\xa1\xb2", "\xaa\xfc" }, { "\xa1\xb3", "\xaa\xfd" }, { "\xa1\xb4", "\xaa\xfe" },
    { "\xa1\xb5", "\xab\xa1" }, { "\xa1\xb6", "\xab\xa2" }, { "\xa1\xb7", "\xab\xa3" }, { "\xa1\xb8", "\xab\xa4" },
    { "\xa1\xb9", "\xab\xa5" }, { "\xa1\xba", "\xab\xa6" }, { "\xa1\xbb", "\xab\xa7" }, { "\xa1\xbc", "\xab\xa8" },
    { "\xa1\xbd", "\xab\xa9" }, { "\xa1\xbe", "\xab\xaa" }, { "\xa1\xbf", "\xab\xab" }, { "\xa1\xc0", "\xab\xac" },
    { "\xa1\xc1", "\xab\xad" }, { "\xa1\xc2", "\xab\xae" }, { "\xa1\xc3", "\xab\xaf" }, { "\xa1\xc4", "\xab\xb0" },
    { "\xa1\xc5", "\xab\xb1" }, { "\xa1\xc6", "\xab\xb2" }, { "\xa1\xc7", "\xab\xb3" }, { "\xa1\xc8", "\xab\xb4" },
    { "\xa1\xc9", "\xab\xb5" }, { "\xa1\xca", "\xab\xb6" }, { "\xa1\xcb", "\xab\xb7" }, { "\xa1\xcc", "\xab\xb8" },
    { "\xa1\xcd", "\xab\xb9" }, { "\xa1\xce", "\xab\xba" }, { "\xa1\xcf", "\xab\xbb" }, { "\xa1\xd0", "\xab\xbc" },
    { "\xa1\xd1", "\xab\xbd" }, { "\xa1\xd2", "\xab\xbe" }, { "\xa1\xd3", "\xab\xbf" }, { "\xa1\xd4", "\xab\xc0" },
};

/* The words of an entry (see mullangparser.h). Packed: the vendor reads
   them with unaligned loads. */
struct MulLangEntry {
    unsigned int lang;
    char head[0x64];
    int headLen;
    int definitionLen;
    int phoneticLen;
} __attribute__((packed));

MulLangParser::MulLangParser(const QString &imageDir, int fontSize)
    : ParserBase(imageDir, fontSize)
{
}

MulLangParser::~MulLangParser()
{
}

QString MulLangParser::ParseMulSpecial(char *s, int len, char mark, bool b)
{
    if (s == 0)
        return QString::null;
    uint n;
    if (len == 0)
        n = strlen(s);
    else
        n = len;
    char buf[n + 1];
    memset(buf, 0, n + 1);
    memcpy(buf, s, n);
    bool in;
    in = FALSE;
    for (uint i = 0; i < n; i++) {
        if (buf[i] == mark) {
            if (b) {
                if (i < n - 1 && buf[i + 1] != 0)
                    continue;
                i++;
                buf[i] = mark;
            }
            in = !in;
        } else if (in && i < n - 1) {
            int c = (uchar)buf[i + 1] + ((uchar)buf[i] << 8);
            if (c >= 0xa155 && c <= 0xa1d4) {
                const char *g = s_mulSpecial[c - 0xa155][1];
                buf[i] = g[0];
                buf[i + 1] = g[1];
                i++;
            }
        }
    }
    QString r = QTextCodec::codecForName("gbk")->toUnicode(buf);
    return r;
}

QString MulLangParser::MarkItalic(QString &s) const
{
    QString r(s);
    bool in = FALSE;
    int start = -1;
    for (int i = 0; i < r.length(); i++) {
        if (!in) {
            if (r.at(i) == '\x04') {
                in = TRUE;
                start = i;
            }
        } else if (r.at(i) == '\x04') {
            r[start] = QChar(0x0001);
            r[i] = QChar(0x0002);
            in = FALSE;
        }
    }
    r = r.replace(QRegExp(QString("\x01"), TRUE, FALSE), QString("<i>"));
    r = r.replace(QRegExp(QString("\x02"), TRUE, FALSE), QString("</i>"));
    return r;
}

/* Vendor quirk: a special word in a GBK run (outside a special run)
   takes the bytes since the run start as UTF-16. */
QString MulLangParser::ParseGBKEmbededUnicode(unsigned char *s, int len, unsigned short uniMark,
                                              unsigned short special)
{
    QString ret;
    QString u;
    QString g;
    int uStart = 0;
    int gMark = 0;
    int gStart = 0;
    int sStart = 0;
    bool inGbk = FALSE;
    bool inSpecial = FALSE;
    for (int i = 0; i < len; i++) {
        if (!inGbk) {
            if (i < len - 1 && uniMark == (s[i] + (s[i + 1] << 8))) {
                u.setUnicodeCodes((const ushort *)(s + uStart), (i - uStart) / 2);
                gMark = i;
                ret += u;
                i++;
                inGbk = TRUE;
            }
        } else if (!inSpecial && i < len - 1 && special == (s[i] + (s[i + 1] << 8))) {
            if (gStart < gMark + 2)
                gStart = gMark + 2;
            u.setUnicodeCodes((const ushort *)(s + gStart), (i - gStart) / 2);
            sStart = i;
            ret += u;
            i++;
            inSpecial = TRUE;
        } else if (inSpecial && i < len - 1 && special == (s[i] + (s[i + 1] << 8))) {
            g = ParseMulSpecial((char *)s + sStart, i - sStart + 2, (char)special, TRUE);
            gStart = i + 2;
            ret += g;
            i++;
            inSpecial = FALSE;
        } else if (i < len - 1 && uniMark == (s[i] + (s[i + 1] << 8))) {
            if (gStart < gMark + 2)
                gStart = gMark + 2;
            int n = i - gStart;
            if (n > 0) {
                g = QTextCodec::codecForName("gbk")->toUnicode((const char *)s + gStart, n);
                ret += g;
            }
            inGbk = FALSE;
            uStart = i + 2;
            i++;
        }
    }
    if (uStart < len - 1) {
        u.setUnicodeCodes((const ushort *)(s + uStart), (len - uStart) / 2);
        ret += u;
    }
    return ret;
}

QString MulLangParser::Parse(const void *entry) const
{
    const char *e = (const char *)entry;
    unsigned int lang = ((const MulLangEntry *)e)->lang;
    QString head(""), phonetic(""), definition("");
    QString ret;
    if (HasPart(1)) {
        char color[7] = "000000";
        sprintf(color, "%06x", 0xff7319);
        if (lang == 'S' || lang == 'O' || lang == 'Q' || lang == 'P' || lang == 'R' || lang == 'N')
            head = ParseMulSpecial((char *)e + 4, 0, 8, FALSE);
        else if (lang == 'K')
            head = ParseMulSpecial((char *)e + 4, 0, 6, FALSE);
        else if (lang == 'M')
            head = ParseGBKEmbededUnicode((unsigned char *)e + 4, ((const MulLangEntry *)e)->headLen, 6, 8);
        else if (lang == 'L')
            head = ParseGBKEmbededUnicode((unsigned char *)e + 4, ((const MulLangEntry *)e)->headLen, 6, 8);
        else
            head = QTextCodec::codecForName("gbk")->toUnicode(e + 4);
        head = MarkItalic(head);
        head = head.replace(QRegExp(QString("\x08"), TRUE, FALSE), QString(""));
        head = head.replace(QRegExp(QString("\x06"), TRUE, FALSE), QString(""));
        if (head.length() != 0)
            ret += QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(QString(color)).arg(head);
    }
    char *p = (char *)e + 0x68;
    if (HasPart(4) && *p != 0) {
        if (lang == 'J') {
            phonetic = QTextCodec::codecForName("gbk")->toUnicode(p);
            phonetic = ParseInlinePinyin(phonetic, QChar(0x0007));
        } else if (lang == 'K')
            phonetic = ParseMulSpecial(p, 0, 6, FALSE);
        else if (lang == 'N') {
            phonetic = ParseMulSpecial(p, 0, 8, FALSE);
            phonetic = ParseInlinePinyin(phonetic, QChar(0x0007));
            phonetic = phonetic.replace(QRegExp(QString("\x04"), TRUE, FALSE), QString(""));
        } else if (lang == 'O') {
        } else if (lang == 'Q') {
            phonetic = ParseMulSpecial((char *)e + 0x6a, 0, 8, FALSE);
            phonetic = ParseInlinePhonetic(phonetic, QChar(0x0003), FALSE);
            phonetic = phonetic.replace(QRegExp(QString("\x03"), TRUE, FALSE), QString(""));
            phonetic = phonetic.replace(QRegExp(QString("\x08"), TRUE, FALSE), QString(""));
        } else if (lang == 'P') {
            phonetic = ParseMulSpecial(p, 0, 8, FALSE);
            phonetic = ParseInlinePinyin(phonetic, QChar(0x0007));
        } else if (lang == 'S') {
            phonetic = ParseMulSpecial(p, 0, 8, FALSE);
            phonetic = ParseInlinePhonetic(phonetic, QChar(0x0003), FALSE);
        } else if (lang == 'R') {
            phonetic = ParseMulSpecial(p, 0, 8, FALSE);
            phonetic = ParseInlinePinyin(phonetic, QChar(0x0007));
        } else if (lang == 'M') {
        } else if (lang == 'L')
            phonetic = ParseGBKEmbededUnicode((unsigned char *)e + 0x74, ((const MulLangEntry *)e)->phoneticLen, 6, 8);
        else {
            phonetic = ParseMulSpecial(p, 0, 6, FALSE);
            phonetic = ParsePinyin(phonetic);
        }
        phonetic = MarkItalic(phonetic);
        phonetic = phonetic.replace(QRegExp(QString("\x03"), TRUE, FALSE), QString(""));
        phonetic = phonetic.replace(QRegExp(QString("\x08"), TRUE, FALSE), QString(""));
        phonetic = phonetic.replace(QRegExp(QString("\x06"), TRUE, FALSE), QString(""));
        phonetic = phonetic.replace(QRegExp(QString("\x07"), TRUE, FALSE), QString(""));
        /* unsigned: the vendor's two buffers have separate stack slots. */
        unsigned char color[7] = "000000";
        sprintf((char *)color, "%06x", 0xff7319);
        if (phonetic.length() != 0)
            ret += QString("<font color=\"#%1\">%2</font><br>").arg(QString((char *)color)).arg(phonetic);
    }
    if (HasPart(2)) {
        if (lang == 'S' || lang == 'O' || lang == 'Q' || lang == 'N' || lang == 'R') {
            definition = ParseMulSpecial((char *)e + 0x1e8, 0, 8, FALSE);
            definition = definition.replace(QRegExp(QString("\x08"), TRUE, FALSE), QString(""));
            if (lang == 'S')
                definition = ParseInlinePhonetic(definition, QChar(0x0003), FALSE);
        } else if (lang == 'P') {
            definition = ParseMulSpecial((char *)e + 0x1e8, 0, 8, FALSE);
            definition = definition.replace(QRegExp(QString("\x08"), TRUE, FALSE), QString(""));
            definition = ParseInlinePhonetic(definition, QChar(0x0003), FALSE);
            definition = definition.replace(QRegExp(QString("\x03"), TRUE, FALSE), QString(""));
        } else if (lang == 'K') {
            definition = ParseMulSpecial((char *)e + 0x1e8, 0, 6, FALSE);
            definition = definition.replace(QRegExp(QString("\x06"), TRUE, FALSE), QString(""));
        } else if (lang == 'M')
            definition = ParseGBKEmbededUnicode((unsigned char *)e + 0x1e8, ((const MulLangEntry *)e)->definitionLen, 6, 8);
        else if (lang == 'L')
            definition = ParseGBKEmbededUnicode((unsigned char *)e + 0x1e8, ((const MulLangEntry *)e)->definitionLen, 6, 8);
        else
            definition = QTextCodec::codecForName("gbk")->toUnicode(e + 0x1e8);
        definition = ParseInlinePinyin(definition, QChar(0x0007));
        definition = MarkItalic(definition);
        definition = definition.replace(QRegExp(QString("[\x04\x06\x07\x08]"), TRUE, FALSE), QString(""));
        if (lang == 'S' || lang == 'Q') {
            uint i = 0;
            while (definition.at(i).unicode() == '\t')
                i++;
            if (i != 0)
                definition = definition.mid(i);
        }
        definition = definition.replace(QRegExp(QString("[\t\n\r]"), TRUE, FALSE), QString("<br>"));
        if (definition.length() != 0)
            ret += definition;
    }
    return ret;
}

/* s: either 88 08, UTF-16 with GBK runs, and the byte count (big-endian)
   at +0x60; or GBK with 06/08 special runs. */
QString MulLangParser::ParseHeadword(const char *s) const
{
    QString r;
    if (s[0] == (char)0x88 && s[1] == '\b') {
        r = ParseGBKEmbededUnicode((unsigned char *)s + 2,
                                   (uchar)s[0x63] + ((uchar)s[0x62] << 8) + ((uchar)s[0x61] << 16)
                                   + ((uchar)s[0x60] << 24) - 2, 6, 8);
        /* Vendor quirk: the results are dropped (replace works in place). */
        r.replace(QRegExp(QString("\\x0000"), TRUE, FALSE), QString(""));
        r.replace(QRegExp(QString("\\x0888"), TRUE, FALSE), QString(""));
        r.replace(QRegExp(QString("\\x0008"), TRUE, FALSE), QString(""));
    } else {
        char mark;
        bool found = FALSE;
        for (int i = 0; i < strlen(s); i++) {
            if (s[i] == '\b') {
                mark = 8;
                found = TRUE;
                break;
            }
            if (s[i] == 6) {
                mark = 6;
                found = TRUE;
                break;
            }
        }
        if (found) {
            char *buf = (char *)malloc(strlen(s) + 1);
            buf[0] = 0;
            strcpy(buf, s);
            r = ParseMulSpecial(buf, 0, mark, FALSE);
            free(buf);
            r = r.replace(QRegExp(QString("\x08"), TRUE, FALSE), QString(""));
            r = r.replace(QRegExp(QString("\x06"), TRUE, FALSE), QString(""));
        } else {
            /* Vendor quirk: the U+0008 marks are removed before the text
               is there. */
            r = r.replace(QRegExp(QString("\x08"), TRUE, FALSE), QString(""));
            r += QTextCodec::codecForName("gbk")->toUnicode(s);
        }
        r = MarkItalic(r);
    }
    return r;
}
