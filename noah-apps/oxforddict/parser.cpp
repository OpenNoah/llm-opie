/*
 * parser.cpp: OXParser (see parser.h). The dictionary text marks italics
 * with \x05 (toggling), and uses \x02, \x03 (removed) and \r (line break).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <string.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include "parser.h"

/* Not identical to the vendor code (63 lines): the vendor tests the
   headword bit as (m_parts & 1) == 1 without folding the comparison
   (andi; li v0,1; beq), ours folds it to a bnez, and the first block's
   loads (m_parts, the "000000" pieces) come in another order and other
   registers. Aligned instruction by instruction the rest is the same up to
   a consistent register renaming (notes 30). m_parts % 2 == 1 gives the
   vendor's registers but adds the sign test; a mask variable, an inline
   helper, casts and other comparisons did not give the vendor's code. */
QString OXParser::Parse(const void *entry) const
{
    const OXEntry *e = (const OXEntry *)entry;
    QString ret;
    char color[7] = "000000";
    if ((m_parts & 1) == 1) {
        sprintf(color, "%06x", 0xff7319);
        QString s = QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(QString(color))
                    .arg(QTextCodec::codecForName("gbk")->toUnicode(e->headword));
        ret += s;
    }
    if (m_parts & 4) {
        QString s = QTextCodec::codecForName("gbk")->toUnicode(e->phonetic);
        s = ParseInlinePhonetic(s, QChar((ushort)0x03), FALSE);
        if (!s.isNull() && !s.isEmpty()) {
            sprintf(color, "%06x", 0xde4200);
            s = QString("<font color=\"#%1\">%2</font><br>").arg(QString(color)).arg(s);
            ret += s;
        }
    }
    if (m_parts & 2) {
        QString s = QTextCodec::codecForName("gbk")->toUnicode(e->definition);
        s = ParseInlinePhonetic(s, QChar((ushort)0x03), FALSE);
        if (!s.isNull() && !s.isEmpty())
            ret += s;
    }
    int n = 0;
    int pos = 0;
    do {
        pos = ret.find(QRegExp(QString("\x05")), pos);
        if (pos == -1)
            break;
        n++;
        pos++;
        if (n % 2)
            ret = ret.insert(pos, QString("<i>"));
        else
            ret = ret.insert(pos, QString("</i>"));
    } while (pos != -1);
    ret = ChangeCode(ret);
    ret = ret.replace(QRegExp(QString("\x05")), QString(""));
    ret = ret.replace(QRegExp(QString("\x03")), QString(""));
    ret = ret.replace(QRegExp(QString("\x02")), QString(""));
    ret = ret.replace(QRegExp(QString("\r")), QString("<br>"));
    return ret;
}

QString OXParser::ParseHeadword(const char *s) const
{
    QString ret = QTextCodec::codecForName("gbk")->toUnicode(s);
    ret = ChangeCode(ret);
    ret = ret.replace(QRegExp(QString("\x02")), QString(""));
    return ret;
}

OXParser::OXParser(const QString &imageDir, int fontSize)
    : ParserBase(imageDir, fontSize)
{
}

OXParser::~OXParser()
{
}

QString OXParser::ChangeCode(QString &s) const
{
    return ParseGbkToUnicode(s);
}
