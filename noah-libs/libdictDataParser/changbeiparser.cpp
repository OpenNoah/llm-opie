/*
 * changbeiparser.cpp: CHANGBEIParser (see changbeiparser.h).
 */
#include "changbeiparser.h"

#include <dictquery.h>
#include <qregexp.h>
#include <qtextcodec.h>

#include <stdio.h>
#include <string.h>

unsigned short g_wCBDict;

CHANGBEIParser::CHANGBEIParser(const QString &imageDir, int fontSize)
    : ParserBase(imageDir, fontSize)
{
}

CHANGBEIParser::~CHANGBEIParser()
{
}

/* The text between two U+0005 marks in bold. */
QString CHANGBEIParser::MarkBold(QString &s) const
{
    QString r(s);
    bool in = FALSE;
    uint start = (uint)-1;
    for (uint i = 0; i < r.length(); i++) {
        if (!in) {
            if (r.at(i) == QChar(0x0005)) {
                in = TRUE;
                start = i;
            }
        } else if (r.at(i) == QChar(0x0005)) {
            r[start] = QChar(0x0001);
            r[i] = QChar(0x0002);
            in = FALSE;
        }
    }
    r = r.replace(QRegExp(QString("\x01"), TRUE, FALSE), QString("<b>"));
    r = r.replace(QRegExp(QString("\x02"), TRUE, FALSE), QString("</b>"));
    return r;
}

/* The colour buffers have distinct element types: the vendor gives each
   its own stack slot, which gcc does for block-scope arrays only if their
   types differ. */
QString CHANGBEIParser::Parse(const void *entry) const
{
    const char *e = (const char *)entry;
    qDebug("come here");
    char buf[0x80];
    memset(buf, 0, 0x80);
    QString ret;
    switch (g_wCBDict) {
    case DICT_CB_PROVERB: {
        /* Vendor quirk: the headword goes through GBK twice (latin1 of the
           converted text, then ParseHeadword). */
        char color[7] = "000000";
        sprintf(color, "%06x", 0xff7319);
        QString head = ParseHeadword(QTextCodec::codecForName("gbk")->toUnicode(e).latin1());
        ret += QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(QString(color)).arg(head);
        ret += QTextCodec::codecForName("gbk")->toUnicode(e + 128);
        break;
    }
    case DICT_CB_IRRVERB: {
        /* The text: the past tense, a tab, the past participle. */
        const char *p = e + 128;
        const char *q = p;
        while (*q != '\t')
            q++;
        strncpy(buf, p, q - p);
        unsigned char color[7] = "000000";
        sprintf((char *)color, "%06x", 0xff7319);
        ret = QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(QString((char *)color))
              .arg(QTextCodec::codecForName("gbk")->toUnicode(e));
        ret += QTextCodec::codecForName("gbk")->toUnicode("\xb9\xfd\xc8\xa5\xca\xbd");
        ret += QString("<br>");
        ret += QTextCodec::codecForName("gbk")->toUnicode(buf);
        ret += QString("<br>");
        ret += QTextCodec::codecForName("gbk")->toUnicode("\xb9\xfd\xc8\xa5\xb7\xd6\xb4\xca");
        ret += QString("<br>");
        ret += QTextCodec::codecForName("gbk")->toUnicode(q);
        break;
    }
    case DICT_CB_WORDHEAD:
    case DICT_CB_PLACENAME:
    case DICT_CB_WORDTAIL:
    case DICT_CB_PERSONNAME: {
        /* The text: the phonetics, a tab, the definition. */
        const char *p = e + 128;
        const char *q = p;
        while (*q != '\t')
            q++;
        signed char color[7] = "000000";
        signed char color2[7] = "000000";
        sprintf((char *)color, "%06x", 0xff7319);
        sprintf((char *)color2, "%06x", 0xde4200);
        strncpy(buf, p, q - p);
        QString phonetic = QTextCodec::codecForName("gbk")->toUnicode(buf);
        ret = QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(QString((char *)color))
              .arg(QTextCodec::codecForName("gbk")->toUnicode(e));
        ret += QString("<font color=\"#%1\">%2</font><br>").arg(QString((char *)color2))
               .arg(ParseInlinePhonetic(phonetic, QChar(0x0003), TRUE));
        QString def = QTextCodec::codecForName("gbk")->toUnicode(q + 1);
        ret += ParseInlinePhonetic(def, QChar(0x0003), TRUE);
        ret = MarkBold(ret);
        ret = ret.replace(QRegExp(QString("[\t]"), TRUE, FALSE), QString("<br>"));
        break;
    }
    }
    return ret;
}
