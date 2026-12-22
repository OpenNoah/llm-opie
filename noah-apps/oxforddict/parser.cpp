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

/* Whether all the bits of part are set in m_parts. The library's own
   OXParser (libdictDataParser) tests its parts through such an inline
   ParserBase::HasPart; the app's dictdataparser.h does not declare it, so
   it is local here. With it gcc keeps the headword test unfolded as the
   vendor has it ((m_parts & 1) == 1: andi; li v0,1; beq). */
static inline bool HasPart(const ParserBase *p, long part)
{
    return (p->m_parts & part) == part;
}

/* Not identical to the vendor code (66 lines, the same instruction count):
   the first block's loads (the shared-null reference count of ret, the
   "000000" pieces, m_parts) come in another order and other registers, and
   two .rodata addresses ("000000", "%06x") differ with the string order.
   Aligned instruction by instruction the rest is the same up to a
   consistent register renaming (notes 30). */
QString OXParser::Parse(const void *entry) const
{
    const OXEntry *e = (const OXEntry *)entry;
    QString ret;
    char color[7] = "000000";
    if (HasPart(this, 1)) {
        sprintf(color, "%06x", 0xff7319);
        QString s = QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(QString(color))
                    .arg(QTextCodec::codecForName("gbk")->toUnicode(e->headword));
        ret += s;
    }
    if (HasPart(this, 4)) {
        QString s = QTextCodec::codecForName("gbk")->toUnicode(e->phonetic);
        s = ParseInlinePhonetic(s, QChar((ushort)0x03), FALSE);
        if (!s.isNull() && !s.isEmpty()) {
            sprintf(color, "%06x", 0xde4200);
            s = QString("<font color=\"#%1\">%2</font><br>").arg(QString(color)).arg(s);
            ret += s;
        }
    }
    if (HasPart(this, 2)) {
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
