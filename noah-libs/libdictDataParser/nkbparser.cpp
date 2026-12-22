/*
 * nkbparser.cpp: NkbParser (see nkbparser.h).
 */
#include "nkbparser.h"

#include <qtextcodec.h>

#include <stdio.h>

NkbParser::NkbParser(const QString &imageDir, int fontSize)
    : ParserBase(imageDir, fontSize)
{
}

NkbParser::~NkbParser()
{
}

QString NkbParser::Parse(const void *entry) const
{
    const char *e = (const char *)entry;
    const char *phonetic = e + 0x21d;
    QString ret;
    if (HasPart(1)) {
        char color[7] = "000000";
        sprintf(color, "%06x", 0xff7319);
        QString head = QTextCodec::codecForName("gbk")->toUnicode(e);
        ret += QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(QString(color)).arg(head);
    }
    if (HasPart(4) && phonetic && *phonetic) {
        /* unsigned: the vendor's two buffers have separate stack slots. */
        unsigned char color[7] = "000000";
        sprintf((char *)color, "%06x", 0xde4200);
        QString s = QTextCodec::codecForName("gbk")->toUnicode(phonetic);
        ret += QString("<font color=\"#%1\">%2</font><br>").arg(QString((char *)color))
               .arg(ParseInlinePhonetic(s, QChar(0x0003), TRUE));
    }
    if (HasPart(2))
        ret += QTextCodec::codecForName("gbk")->toUnicode(e + 0x31d);
    return ret;
}
