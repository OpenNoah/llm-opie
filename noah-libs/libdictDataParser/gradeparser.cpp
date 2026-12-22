/*
 * gradeparser.cpp: GradeParser (see gradeparser.h).
 */
#include "gradeparser.h"

#include <qregexp.h>
#include <qtextcodec.h>

#include <stdio.h>
#include <string.h>

/* U+000B..U+001F in headwords: the private-use characters of the data's
   font (U+000D stays). */
static const unsigned short s_headwordChars[21] = {
    0xe54f, 0xe551, 0x000d, 0xe558, 0xe559, 0xe55a, 0xe55b, 0xe55c,
    0xe566, 0xe544, 0xe529, 0xe527, 0xe532, 0xe534, 0xe53b, 0xe535,
    0xe53d, 0xe565, 0xe533, 0xe52e, 0xe53a,
};

/* An entry: three GBK strings. */
struct GradeEntry {
    char head[0x100];
    char phonetic[0xff];
    char definition[1];
};

GradeParser::GradeParser(const QString &imageDir, int fontSize)
    : ParserBase(imageDir, fontSize)
{
}

GradeParser::~GradeParser()
{
}

QString &GradeParser::doHeadwordReplace(QString &s) const
{
    for (int i = 0; i < s.length(); i++) {
        QChar c = s.at(i);
        if (c.unicode() > 10 && c.unicode() < 0x20)
            s[i] = QChar(s_headwordChars[c.latin1() - 0xb]);
    }
    return s;
}

QString GradeParser::ParseHeadword(const char *s) const
{
    QString r;
    r = QTextCodec::codecForName("gbk")->toUnicode(s);
    r = doHeadwordReplace(r);
    return r;
}

/* The text between two U+0004 marks in bold. */
QString GradeParser::MarkBold(QString &s) const
{
    QString r(s);
    bool in = FALSE;
    int start = -1;
    for (int i = 0; i < r.length(); i++) {
        if (!in) {
            if (r.at(i) == QChar(0x0004)) {
                in = TRUE;
                start = i;
            }
        } else if (r.at(i) == QChar(0x0004)) {
            r[start] = QChar(0x0001);
            r[i] = QChar(0x0002);
            in = FALSE;
        }
    }
    r = r.replace(QRegExp(QString("\x01"), TRUE, FALSE), QString("<b>"));
    r = r.replace(QRegExp(QString("\x02"), TRUE, FALSE), QString("</b>"));
    return r;
}

QString GradeParser::Parse(const void *entry) const
{
    const GradeEntry *e = (const GradeEntry *)entry;
    QString ret;
    if (HasPart(1)) {
        char color[7] = "000000";
        sprintf(color, "%06x", 0xff7319);
        ret += QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(QString(color)).arg(ParseHeadword(e->head));
    }
    if (HasPart(4)) {
        QString s = QTextCodec::codecForName("gbk")->toUnicode(e->phonetic);
        if (!s.isNull() && !s.isEmpty()) {
            /* unsigned: the vendor's two buffers have separate stack slots. */
            unsigned char color[7] = "000000";
            sprintf((char *)color, "%06x", 0xde4200);
            if (e->phonetic[0] == '[' && e->phonetic[strlen(e->phonetic) - 1] == ']') {
                char buf[0xff] = "";
                strncpy(buf, e->phonetic + 1, strlen(e->phonetic) - 2);
                ret += QString("<font color=\"#%1\">[%2]</font><br>").arg(QString((char *)color))
                       .arg(ParsePhonetic(buf));
            } else
                ret += QString("<font color=\"#%1\">%2%3%4</font><br>").arg(QString((char *)color))
                       .arg('[').arg(ParseInlinePhonetic(s, QChar(0x0003), FALSE)).arg(']');
        }
    }
    if (HasPart(2)) {
        QString s = QTextCodec::codecForName("gbk")->toUnicode(e->definition);
        s = ParseInlinePhonetic(s, QChar(0x0003), FALSE);
        s = MarkBold(s);
        if (!s.isNull() && !s.isEmpty())
            ret += s;
    }
    ret = ret.replace(QRegExp(QString("\x02"), TRUE, FALSE), QString(""));
    ret = ret.replace(QRegExp(QString("\x03"), TRUE, FALSE), QString(""));
    return ret;
}
