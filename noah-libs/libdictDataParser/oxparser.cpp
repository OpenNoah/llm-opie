/*
 * oxparser.cpp: OXParser (see oxparser.h).
 */
#include "oxparser.h"

#include <qregexp.h>
#include <qtextcodec.h>

#include <stdio.h>

QString OXParser::ParseHeadword(const char *s) const
{
    return QTextCodec::codecForName("gbk")->toUnicode(s);
}

OXParser::OXParser(const QString &imageDir, int fontSize)
    : ParserBase(imageDir, fontSize)
{
}

OXParser::~OXParser()
{
}

QString OXParser::Parse(const void *entry) const
{
    const OXEntry *e = (const OXEntry *)entry;
    QString ret;
    char color[7] = "000000";
    if (HasPart(1)) {
        sprintf(color, "%06x", 0xff7319);
        QString s = QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(QString(color))
                        .arg(QTextCodec::codecForName("gbk")->toUnicode(e->headword));
        ret += s;
    }
    if (HasPart(4)) {
        QString s = QTextCodec::codecForName("gbk")->toUnicode(e->phonetic);
        s = ParseInlinePhonetic(s, QChar(0x0003), FALSE);
        if (!s.isNull() && !s.isEmpty()) {
            sprintf(color, "%06x", 0xde4200);
            s = QString("<font color=\"#%1\">%2</font><br>").arg(QString(color)).arg(s);
            ret += s;
        }
    }
    if (HasPart(2)) {
        QString s = QTextCodec::codecForName("gbk")->toUnicode(e->definition);
        s = ParseInlinePhonetic(s, QChar(0x0003), FALSE);
        if (!s.isNull() && !s.isEmpty())
            ret += s;
    }
    ret = ret.replace(QRegExp(QString("\x03"), TRUE, FALSE), QString(""));
    ret = ret.replace(QRegExp(QString("\x02"), TRUE, FALSE), QString(""));
    ret = ret.replace(QRegExp(QString("\r"), TRUE, FALSE), QString("<br>"));
    return ret;
}
