/*
 * ntparser.cpp: NTParser (see ntparser.h).
 */
#include "ntparser.h"

#include <qtextcodec.h>

#include <stdio.h>

QString NTParser::ParseHeadword(const char *s) const
{
    return QTextCodec::codecForName("gbk")->toUnicode(s);
}

NTParser::NTParser(const QString &imageDir, int fontSize)
    : ParserBase(imageDir, fontSize)
{
}

NTParser::~NTParser()
{
}

QString NTParser::Parse(const void *entry) const
{
    const NTEntry *e = (const NTEntry *)entry;
    QString ret;
    char color[7] = "000000";
    sprintf(color, "%06x", 0xff7319);
    QString head = QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(QString(color))
                   .arg(QTextCodec::codecForName("gbk")->toUnicode(e->headword));
    QString phonetic = ParsePhonetic(e->phonetic);
    QString definition = ParserBase::Parse(e->definition);
    if (HasPart(1))
        ret = head;
    if (HasPart(4) && !phonetic.isNull() && !phonetic.isEmpty()) {
        sprintf(color, "%06x", 0xde4200);
        ret += QString("<font color=\"#%1\">[%2]</font><br>").arg(QString(color)).arg(phonetic);
    }
    if (HasPart(2) && !definition.isNull() && !definition.isEmpty())
        ret += definition;
    return ret;
}
