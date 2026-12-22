/*
 * dmparser.cpp: DMParser (see dmparser.h).
 */
#include "dmparser.h"

#include <qregexp.h>
#include <qtextcodec.h>

#include <stdio.h>

DMParser::DMParser(const QString &imageDir, int fontSize)
    : ParserBase(imageDir, fontSize)
{
}

DMParser::~DMParser()
{
}

QString DMParser::ParseHeadword(const char *s) const
{
    return QTextCodec::codecForName("gbk")->toUnicode(s);
}

/* Vendor quirk: the spaces are removed with replace() whose result is
   dropped (replace works in place, so the text changes all the same). */
QString DMParser::Parse(const void *entry) const
{
    const char *e = (const char *)entry;
    QString ret;
    char color[7] = "000000";
    QString head = ParseHeadword(e);
    QString phonetic(e + 0xd0);
    phonetic = ParseInlinePhonetic(phonetic, QChar(0x0003), FALSE);
    QString definition = ParseDefinition(e + 0x1ca);
    if (HasPart(1)) {
        QString t(head);
        head = t.stripWhiteSpace();
        sprintf(color, "%06x", 0xff7319);
        ret += QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(QString(color)).arg(head);
    }
    if (HasPart(4) && !phonetic.isNull() && !phonetic.isEmpty()) {
        phonetic = QString("[") + phonetic + QString("]");
        QString t(phonetic);
        phonetic = t.stripWhiteSpace();
        phonetic.replace(QRegExp(QString(" "), TRUE, FALSE), QString(""));
        sprintf(color, "%06x", 0xde4200);
        ret += QString("<font color=\"#%1\">%2</font><br>").arg(QString(color)).arg(phonetic);
    }
    if (HasPart(2)) {
        definition = ParseInlinePhonetic(definition, QChar(0x0003), FALSE);
        if (!definition.isNull() && !definition.isEmpty()) {
            QString t(definition);
            definition = t.stripWhiteSpace();
            definition.replace(QRegExp(QString(" "), TRUE, FALSE), QString(""));
            ret += definition;
        }
    }
    return ret;
}
