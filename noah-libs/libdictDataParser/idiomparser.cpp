/*
 * idiomparser.cpp: IDIOMParser (see idiomparser.h).
 */
#include "idiomparser.h"

#include <qregexp.h>
#include <qtextcodec.h>

/* The cross-reference picture for each font size (CharToImageSrc).
   Vendor quirk: the third (24-pixel) entry is never used. */
static const QString s_referImage[3] = {
    "dui_refer_to_show 12A.png",
    "dui_refer_to_show.png",
    "dui_refer_to24.png"
};

IDIOMParser::IDIOMParser(const QString &imageDir, int fontSize)
    : ParserBase(imageDir, fontSize)
{
    m_parts = 11;
}

IDIOMParser::~IDIOMParser()
{
}

QString IDIOMParser::ChangeCode(QString &s) const
{
    return ParseGbkToUnicode(s);
}

QString IDIOMParser::CharToImageSrc(QChar c) const
{
    int size = m_fontSize == 16;
    if (c == QChar(0x818a))
        return m_imageDir + s_referImage[size];
    return QString::null;
}

QString IDIOMParser::ParseHeadword(const char *s) const
{
    QString r;
    r = QTextCodec::codecForName("gbk")->toUnicode(s);
    r = ChangeCode(r);
    r = r.replace(QRegExp(QString("\x08"), TRUE, FALSE), QString(""));
    return r;
}

QString IDIOMParser::SetImages(QString &s) const
{
    QString r(s);
    r = r.replace(QRegExp(QTextCodec::codecForName("gbk")->toUnicode("\x04\x08\x81\x8a"), TRUE, FALSE),
                  "<img src=\"" + CharToImageSrc(QChar(0x818a)) + "\">");
    return r;
}

QString IDIOMParser::ExplainParse(const void *text) const
{
    if (text == 0)
        return QString::null;
    QString s = QTextCodec::codecForName("gbk")->toUnicode((const char *)text);
    s = s.replace(QRegExp(QString("<"), TRUE, FALSE), QString("&lt;"));
    s = s.replace(QRegExp(QString(">"), TRUE, FALSE), QString("&gt;"));
    s = ParseInlinePinyin(s, QChar(0x0007));
    s = SetImages(s);
    s = ChangeCode(s);
    s = s.replace(QRegExp(QString("\x08"), TRUE, FALSE), QString(""));
    s = s.replace(QRegExp(QString("\x04"), TRUE, FALSE), QString(""));
    return s;
}

QString IDIOMParser::Parse(const void *entry) const
{
    const char *e = (const char *)entry;
    if (e == 0)
        return QString("");
    QString ret;
    if (HasPart(1)) {
        QString h;
        h = QTextCodec::codecForName("gbk")->toUnicode(e);
        h = ChangeCode(h);
        h = h.replace(QRegExp(QString("\r"), TRUE, FALSE), QString("<br>"));
        h = h.replace(QRegExp(QString("\x08"), TRUE, FALSE), QString(""));
        h = QString("<font color=#FF7319>").append(h).append(QString("</font>"));
        ret += h + "<br>";
    }
    if (HasPart(8)) {
        QString p;
        p = QTextCodec::codecForName("gbk")->toUnicode(e + 0x24);
        p = p.replace(QRegExp(QString("\r"), TRUE, FALSE), QString("<br>"));
        QString c = ParseInlineColorPinyin(p, QChar(0x0007));
        c = QString("<font color=#DE4200>").append(c).append(QString("</font>"));
        ret += c + "<br>";
    }
    if (HasPart(2)) {
        QString x = ExplainParse(e + 0xa4);
        x = x.replace(QRegExp(QString("\r"), TRUE, FALSE), QString("<br>"));
        x = QString("<font>").append(x).append(QString("</font>"));
        ret += x + "<br>";
    }
    return ret;
}
