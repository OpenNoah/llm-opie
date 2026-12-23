/*
 * xhsyparser.cpp: XHSYParser (see xhsyparser.h).
 */
#include "xhsyparser.h"

#include <qregexp.h>
#include <qtextcodec.h>

/* The cross-reference picture for each font size (CharToImageSrc), as
   IDIOMParser's. Vendor quirk: the third (24-pixel) entry is never used. */
static const QString s_referImage[3] = {
    "dui_refer_to_show 12A.png",
    "dui_refer_to_show.png",
    "dui_refer_to24.png"
};

QString XHSYParser::CharToImageSrc(QChar c) const
{
    int size = m_fontSize == 16;
    if (c == QChar(0xa7c6))
        return m_imageDir + s_referImage[size];
    return QString::null;
}

QString XHSYParser::delEnglish(QString &s) const
{
    QString r(s);
    int len = r.length();
    int depth = 0;
    bool in = FALSE;
    int n = 0;
    int i = 0;
    int j = 0;
    for (; i < len; i++, j++) {
        QChar c = r.at(i);
        r[j] = c;
        if (!in) {
            if (c == '{') {
                depth++;
                n++;
                in = TRUE;
            }
        } else {
            n++;
            if (c == '{')
                depth++;
            else if (c == '}' && --depth == 0) {
                j -= n;
                n = 0;
                in = FALSE;
            }
        }
    }
    r.truncate(j);
    return r;
}

/* Runs of line breaks become one, those at the start go. Residual
   (8 lines): entering the inner loop, the vendor increments i and then
   takes the character's offset, ours takes the offset of i + 1. */
QString XHSYParser::delRepeatedRowFlag(QString &s) const
{
    QString r;
    int len = s.length();
    int i = 0;
    while (s.at(i) == QChar('\r'))
        i++;
    int j = 0;
    while (i < len) {
        r[j] = s.at(i);
        if (s.at(i) == QChar('\r')) {
            j++;
            do
                i++;
            while (s.at(i) == QChar('\r'));
        } else {
            i++;
            j++;
        }
    }
    return r;
}

QString XHSYParser::TransitFlag(QString &s) const
{
    QString r(s);
    r = r.replace(QRegExp(QString("\x02"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("\x06"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("\x08"), TRUE, FALSE), QString(""));
    r = ParseInlinePinyin(r, QChar(0x0007));
    return r;
}

QString XHSYParser::ParseHeadword(const char *s) const
{
    QString r;
    r += QTextCodec::codecForName("gbk")->toUnicode(s);
    r = r.replace(QRegExp(QString("\x02"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("\x05"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("\x06"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("\x08"), TRUE, FALSE), QString(""));
    r = ParseGbkToUnicode(r);
    return r;
}

QString XHSYParser::SetImages(QString &s) const
{
    QString r(s);
    r = r.replace(QRegExp(QTextCodec::codecForName("gbk")->toUnicode("\x04\xa7\xc6"), TRUE, FALSE),
                  "<img src=\"" + CharToImageSrc(QChar(0xa7c6)) + "\">");
    return r;
}

QString XHSYParser::ExplainParse(const void *text) const
{
    if (text == 0)
        return QString::null;
    QString s = QTextCodec::codecForName("gbk")->toUnicode((const char *)text);
    s = ParseGbkToUnicode(s);
    s = s.replace(QRegExp(QString("<"), TRUE, FALSE), QString("&lt;"));
    s = s.replace(QRegExp(QString(">"), TRUE, FALSE), QString("&gt;"));
    s = SetImages(s);
    s = TransitFlag(s);
    s = ChangeLing(s);
    return s;
}

QString XHSYParser::Parse(const void *entry) const
{
    const char *e = (const char *)entry;
    if (e == 0)
        return QString("");
    QString ret;
    if (HasPart(1)) {
        QString h;
        h = QTextCodec::codecForName("gbk")->toUnicode(e);
        h = h.replace(QRegExp(QString("\x02"), TRUE, FALSE), QString(""));
        h = h.replace(QRegExp(QString("\x05"), TRUE, FALSE), QString(""));
        h = h.replace(QRegExp(QString("\x06"), TRUE, FALSE), QString(""));
        h = h.replace(QRegExp(QString("\x08"), TRUE, FALSE), QString(""));
        h = ParseGbkToUnicode(h);
        h = QString("<font color=#FF7319>").append(h).append(QString("</font>"));
        ret += h + "<br>";
    }
    if (HasPart(8)) {
        QString p;
        p = QTextCodec::codecForName("gbk")->toUnicode(e + 0x7c);
        QString c = ParseInlinePinyin(p, QChar(0x0007));
        c = QString("<font color=#DE4200>").append(c).append(QString("</font>"));
        ret += c + "<br>";
    }
    if (HasPart(2)) {
        QString x = ExplainParse(e + 0xd6);
        x = QString("<font>").append(x).append(QString("</font>"));
        ret += x + "<br>";
    }
    return ret;
}

QString XHSYParser::ChangeLing(QString &s) const
{
    QString r(s);
    if (m_delEnglish == 0) {
        r = r.replace(QRegExp(QString("\r"), TRUE, FALSE), QString("<br>"));
        r = r.replace(QRegExp(QString("{"), TRUE, FALSE), QString(" "));
        r = r.replace(QRegExp(QString("}"), TRUE, FALSE), QString(" "));
    } else {
        r = delEnglish(r);
        r = delRepeatedRowFlag(r);
        r = r.replace(QRegExp(QString("\r"), TRUE, FALSE), QString("<br>"));
    }
    return r;
}

XHSYParser::XHSYParser(const QString &imageDir, int fontSize)
    : ParserBase(imageDir, fontSize)
{
    m_delEnglish = 1;
    m_parts = 11;
}

XHSYParser::~XHSYParser()
{
}
