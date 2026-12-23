/*
 * abbrevparser.cpp: AbbrevParser (see abbrevparser.h).
 */
#include "abbrevparser.h"

#include <qregexp.h>
#include <qtextcodec.h>

#include <stdio.h>
#include <string.h>

/* An entry: three GBK strings. */
struct AbbrevEntry {
    char head[0x80];
    char phonetic[0x80];
    char definition[1];
};

AbbrevParser::AbbrevParser(const QString &imageDir, int fontSize)
    : ParserBase(imageDir, fontSize)
{
}

AbbrevParser::~AbbrevParser()
{
}

/* The text between two U+0004 marks in bold. Residual (2 lines): start's
   -1 is loaded one instruction later than the vendor's. */
QString AbbrevParser::MarkBold(QString &s) const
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
    r = r.replace(QRegExp(QString("\x01"), TRUE, FALSE), QString("<b>"));
    r = r.replace(QRegExp(QString("\x02"), TRUE, FALSE), QString("</b>"));
    return r;
}

QString AbbrevParser::Parse(const void *entry) const
{
    const AbbrevEntry *e = (const AbbrevEntry *)entry;
    QString ret;
    if (HasPart(1)) {
        QString head = QTextCodec::codecForName("gbk")->toUnicode(e->head);
        char color[7] = "000000";
        sprintf(color, "%06x", 0xff7319);
        ret += QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(QString(color)).arg(head);
    }
    if (HasPart(4)) {
        QString s = QTextCodec::codecForName("gbk")->toUnicode(e->phonetic);
        if (!s.isNull() && !s.isEmpty()) {
            /* unsigned: the vendor's two buffers have separate stack slots. */
            unsigned char color[7] = "000000";
            sprintf((char *)color, "%06x", 0xde4200);
            if (e->phonetic[0] == '[' && e->phonetic[strlen(e->phonetic) - 1] == ']') {
                char buf[0x80] = "";
                strncpy(buf, e->phonetic + 1, strlen(e->phonetic) - 2);
                ret += QString("<font color=\"#%1\">[%2]</font><br>").arg(QString((char *)color))
                       .arg(ParsePhonetic(buf));
            } else
                ret += QString("<font color=\"#%1\">%2</font><br>").arg(QString((char *)color))
                       .arg(ParseInlinePhonetic(s, QChar(0x0003), TRUE));
        }
    }
    if (HasPart(2)) {
        QString s = QTextCodec::codecForName("gbk")->toUnicode(e->definition);
        s = ParseInlinePhonetic(s, QChar(0x0003), FALSE);
        s = MarkBold(s);
        if (!s.isNull() && !s.isEmpty())
            ret += s;
    }
    return ret;
}
