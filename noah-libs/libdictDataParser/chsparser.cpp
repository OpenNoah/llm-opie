/*
 * chsparser.cpp: CHSParser (see chsparser.h).
 */
#include "chsparser.h"

#include <qtextcodec.h>

#include <stdio.h>
#include <string.h>

QString CHSParser::ParseHeadword(const char *s) const
{
    return QTextCodec::codecForName("gbk")->toUnicode(s);
}

CHSParser::CHSParser(const QString &imageDir, int fontSize)
    : ParserBase(imageDir, fontSize)
{
}

CHSParser::~CHSParser()
{
}

QString CHSParser::Parse(const void *entry) const
{
    const CHSEntry *e = (const CHSEntry *)entry;
    QString ret;
    char color[7] = "000000";
    sprintf(color, "%06x", 0xff7319);
    QString head = QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(QString(color))
                   .arg(QTextCodec::codecForName("gbk")->toUnicode(e->headword));
    QString pinyin(e->pinyin);
    pinyin = ParseInlinePinyin(pinyin, QChar(0x0007));
    QString explain = parseExplain((char *)e->explain);
    explain = ParseInlinePinyin(explain, QChar(0x0007));
    if (HasPart(1))
        ret = head;
    if (HasPart(8) && !pinyin.isNull() && !pinyin.isEmpty()) {
        sprintf(color, "%06x", 0xde4200);
        ret += QString("<font color=\"#%1\">%2</font><br>").arg(QString(color)).arg(pinyin);
    }
    if (HasPart(2) && !explain.isNull() && !explain.isEmpty())
        ret += explain;
    return ret;
}

/* < and > as HTML entities, tabs as line breaks. */
QString CHSParser::parseExplain(char *s) const
{
    char buf[1000];
    char out[1000];
    memset(buf, 0, 1000);
    memset(out, 0, 1000);
    unsigned short n = 0;
    for (char *q = s; *q; q++) {
        if (*q == '<') {
            strcpy(buf + n, "&lt;");
            n += 4;
        } else if (*q == '>') {
            strcpy(buf + n, "&gt;");
            n += 4;
        } else
            buf[n++] = *q;
    }
    n = 0;
    for (char *p = buf; *p; p++) {
        if (*p == '\t') {
            strcpy(out + n, "<br>");
            n += 4;
        } else
            out[n++] = *p;
    }
    return QTextCodec::codecForName("gbk")->toUnicode(out);
}

