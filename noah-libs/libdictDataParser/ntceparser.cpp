/*
 * ntceparser.cpp: NTCEParser (see ntceparser.h). The equivalents are
 * headwords of the English-Chinese part, read through libDictEngine (the
 * app links it; this library does not).
 */
#include "ntceparser.h"

#include <dictengine.h>
#include <qtextcodec.h>

#include <stdio.h>
#include <string.h>

QString NTCEParser::ParseHeadword(const char *s) const
{
    return QTextCodec::codecForName("gbk")->toUnicode(s);
}

NTCEParser::NTCEParser(const QString &imageDir, int fontSize)
    : ParserBase(imageDir, fontSize)
{
}

NTCEParser::~NTCEParser()
{
}

QString NTCEParser::Parse(const void *entry) const
{
    const NTCEEntry *e = (const NTCEEntry *)entry;
    QString ret;
    char color[7] = "000000";
    char word[0x81];
    unsigned int index;
    sprintf(color, "%06x", 0xff7319);
    QString head = QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(QString(color))
                   .arg(QTextCodec::codecForName("gbk")->toUnicode(e->headword));
    QString attrs;
    for (unsigned short n = 1; n <= e->attrCount; n++) {
        index = 0;
        NTCEGetAttrIndex(e->attrAddr, n, &index);
        memset(word, 0, 0x80);
        NTGetWordByIndex(index, word, 0x80);
        attrs += QTextCodec::codecForName("gbk")->toUnicode(word) += QString("<br>");
    }
    if (HasPart(1))
        ret = head;
    if (HasPart(2) && !attrs.isNull() && !attrs.isEmpty())
        ret += attrs;
    return ret;
}
