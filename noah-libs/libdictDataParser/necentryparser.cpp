/*
 * necentryparser.cpp: NECEntryParser (see necentryparser.h).
 */
#include "necentryparser.h"

#include <qregexp.h>
#include <qtextcodec.h>

#include <stdio.h>

QString NECEntryParser::Parse(const void *entry) const
{
    const char *e = (const char *)entry;
    if (e == 0)
        return QString::null;
    QString ret;
    if (HasPart(1)) {
        char color[7] = "000000";
        sprintf(color, "%06x", 0xff7319);
        QString head = ParseHeadword(e);
        ret += QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(QString(color)).arg(head);
    }
    if (HasPart(4)) {
        /* unsigned: the vendor's two buffers have separate stack slots. */
        unsigned char color[7] = "000000";
        sprintf((char *)color, "%06x", 0xde4200);
        QString s = ParsePhonetic(e + 0x85);
        s = s.replace(QRegExp(QString("\x03"), TRUE, FALSE), QString(""));
        if (!s.isNull() && !s.isEmpty())
            ret += QString("<font color=\"#%1\">%2</font><br>").arg(QString((char *)color)).arg(s);
    }
    if (HasPart(2)) {
        QString s = ParserBase::Parse(e + 0xc1);
        if (!s.isNull() && !s.isEmpty())
            ret += s;
    }
    return ret;
}

NECEntryParser::NECEntryParser(const QString &imageDir, int fontSize)
    : ParserBase(imageDir, fontSize)
{
}

QString NECEntryParser::ParseHeadword(const char *s) const
{
    QString r = QTextCodec::codecForName("gbk")->toUnicode(s);
    return r.replace(QRegExp(QString("\x02"), TRUE, FALSE), QString(""));
}

QString NECEntryParser::NecParseAttribute(const void *attr) const
{
    QString r = QTextCodec::codecForName("gbk")->toUnicode((const char *)attr);
    r = r.replace(QRegExp(QString("[\t\n\r]"), TRUE, FALSE), QString("<br>"));
    r = r.replace(QRegExp(QString("[\x06\x07]"), TRUE, FALSE), QString(""));
    r = MarkItalic(r);
    r = ParseInlinePhonetic(r, QChar(0x0003), FALSE);
    return r;
}
