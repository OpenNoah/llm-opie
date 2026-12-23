/*
 * lmceparser.cpp: LmceParser (see lmceparser.h).
 */
#include "lmceparser.h"

#include <qregexp.h>
#include <qtextcodec.h>

#include <stdio.h>

/* The pictures for each font size (12, 16, 24; CharToImageSrc). */
static const QString s_exampleImage[3] = {
    "dui_exap_show 12A.png",
    "dui_exap_show.png",
    "dui_exap24.png"
};

static const QString s_referImage[3] = {
    "dui_refer_to_show 12A.png",
    "dui_refer_to_show.png",
    "dui_refer_to24.png"
};

LmceParser::LmceParser(const QString &imageDir, int fontSize)
    : ParserBase(imageDir, fontSize)
{
}

LmceParser::~LmceParser()
{
}

QString LmceParser::StripHeadword(QString s) const
{
    return s.stripWhiteSpace();
}

QString LmceParser::ChangeCode(QString &s) const
{
    return ParseGbkToUnicode(s);
}

QString LmceParser::CharToImageSrc(QChar c) const
{
    int size = 2;
    if (m_fontSize != 24)
        size = m_fontSize == 16;
    if (c == QChar(0xa7c3))
        return m_imageDir + s_exampleImage[size];
    if (c == QChar(0xfee2))
        return m_imageDir + s_referImage[size];
    return QString::null;
}

QString LmceParser::MarkExampleImages(QString s) const
{
    QString r(s);
    r = r.replace(QRegExp(QTextCodec::codecForName("gbk")->toUnicode("\xa7\xc3"), TRUE, FALSE),
                  "<img src=\"" + CharToImageSrc(QChar(0xa7c3)) + "\">");
    return r;
}

QString LmceParser::ParseDefinition(const void *s) const
{
    if (s == 0)
        return QString::null;
    QString r = QTextCodec::codecForName("gbk")->toUnicode((const char *)s);
    r = ParseInlinePinyin(r, QChar(0x0007));
    r = RepaceHTMLSpecialChar(r);
    r = MarkExampleImages(r);
    r = MarkSeealsoImages(r);
    r = r.replace(QRegExp(QString("\r"), TRUE, FALSE), QString("<br>"));
    return r;
}

/* The GBK corner brackets: an example sentence and its translation. */
QString LmceParser::ParseExample(QString s) const
{
    QString r(s);
    r = r.replace(QRegExp(QTextCodec::codecForName("gbk")->toUnicode("\xa1\xba"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QTextCodec::codecForName("gbk")->toUnicode("\xa1\xbb\xa1\xb8"), TRUE, FALSE), QString("<br>"));
    r = r.replace(QRegExp(QTextCodec::codecForName("gbk")->toUnicode("\xa1\xb9"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("\r"), TRUE, FALSE), QString("<br>"));
    r = r.replace(QRegExp(QString("\n"), TRUE, FALSE), QString("<br>"));
    r = ChangeCode(r);
    r = r.replace(QRegExp(QString("\x08"), TRUE, FALSE), QString(""));
    return r;
}

/* Vendor quirk: the first character is always dropped (a leading mark of
   the record, presumably). */
QString LmceParser::ParseCompound(const char *s) const
{
    QString r = QTextCodec::codecForName("gbk")->toUnicode(s);
    r = ParseInlinePinyin(r, QChar(0x0007));
    r = r.replace(QRegExp(QString("\r"), TRUE, FALSE), QString("<br>"));
    r = ChangeCode(r);
    r = r.replace(QRegExp(QString("\x07"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("\x08"), TRUE, FALSE), QString(""));
    return r.remove(0, 1);
}

QString LmceParser::ParseHeadword(const char *s) const
{
    QString r = QTextCodec::codecForName("gbk")->toUnicode(s);
    r = ChangeCode(r);
    r = r.replace(QRegExp(QString("\x08"), TRUE, FALSE), QString(""));
    return r;
}

QString LmceParser::MarkSeealsoImages(QString s) const
{
    QString r(s);
    r = r.replace(QRegExp(QTextCodec::codecForName("gbk")->toUnicode("\xfe\xe2"), TRUE, FALSE),
                  "<img src=\"" + CharToImageSrc(QChar(0xfee2)) + "\">");
    return r;
}

QString LmceParser::Parse(const void *entry) const
{
    const char *e = (const char *)entry;
    QString ret;
    char color[7] = "000000";
    if (HasPart(1)) {
        sprintf(color, "%06x", 0xff7319);
        QString s = QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(QString(color))
                        .arg(QTextCodec::codecForName("gbk")->toUnicode(e));
        ret = s;
    }
    if (HasPart(8)) {
        QString phonetic = QTextCodec::codecForName("gbk")->toUnicode(e + 0x8f);
        QString pinyin = QTextCodec::codecForName("gbk")->toUnicode(e + 0x273);
        pinyin = ParseInlinePinyin(pinyin, QChar(0x0007));
        if (!pinyin.isNull() && !pinyin.isEmpty()) {
            sprintf(color, "%06x", 0xde4200);
            ret += QString("<font color=\"#%1\">%2%3%4</font><br>").arg(QString(color))
                       .arg(phonetic).arg(QString("")).arg(pinyin);
        }
    }
    if (HasPart(2)) {
        QString d = ParseDefinition((const void *)(e + 0x457));
        if (!d.isNull() && !d.isEmpty())
            ret += d;
    }
    ret = ChangeCode(ret);
    ret = ret.replace(QRegExp(QString("\x07"), TRUE, FALSE), QString(""));
    ret = ret.replace(QRegExp(QString("\x08"), TRUE, FALSE), QString(""));
    return ret;
}
