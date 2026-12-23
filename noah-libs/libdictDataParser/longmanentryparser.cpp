/*
 * longmanentryparser.cpp: LongmanEntryParser (see longmanentryparser.h).
 */
#include "longmanentryparser.h"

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

static const QString s_compareImage[3] = {
    "dui_compare_show_12.png",
    "dui_compare_show.png",
    "dui_compare_show_24.png"
};

static const QString s_antonymImage[3] = {
    "dui_antonym_show_12.png",
    "dui_antonym.png",
    "dui_antonym_show24.png"
};

/* U+000B..U+001F in headwords (doHeadwordReplace), as GradeParser's. */
static const unsigned short s_headwordChars[21] = {
    0xe54f, 0xe551, 0x000d, 0xe558, 0xe559, 0xe55a, 0xe55b, 0xe55c,
    0xe566, 0xe544, 0xe529, 0xe527, 0xe532, 0xe534, 0xe53b, 0xe535,
    0xe53d, 0xe565, 0xe533, 0xe52e, 0xe53a,
};

LongmanEntryParser::LongmanEntryParser(const QString &imageDir, int fontSize)
    : ParserBase(imageDir, fontSize)
{
    m_flag = 1;
    m_ling = 0;
    m_parts = 23;
}

QString LongmanEntryParser::MarkItalic(QString &s) const
{
    return ParserBase::MarkItalic(s);
}

QString &LongmanEntryParser::doHeadwordReplace(QString &s) const
{
    for (int i = 0; i < s.length(); i++) {
        QChar c = s.at(i);
        if (c.unicode() > 10 && c.unicode() < 0x20)
            s[i] = QChar(s_headwordChars[c.latin1() - 0xb]);
    }
    return s;
}

QString &LongmanEntryParser::MarkPhonetic(QString &s) const
{
    bool in = FALSE;
    int start = -1;
    for (int i = 0; i < s.length(); i++) {
        if (!in) {
            if (s.at(i) == '\x03') {
                in = TRUE;
                start = i;
            }
        } else if (s.at(i) == '\x03') {
            s[i] = ']';
            s[start] = '[';
            in = FALSE;
        }
    }
    return s;
}

QString LongmanEntryParser::CharToImageSrc(QChar c) const
{
    int size = 2;
    if (m_fontSize != 24)
        size = m_fontSize == 16;
    if (c == QChar(0xa7c3))
        return m_imageDir + s_exampleImage[size];
    /* By bytes: the vendor compares two of the four so. */
    if (c.cell() == 0xe0 && c.row() == 0xfe)
        return m_imageDir + s_antonymImage[size];
    if (c == QChar(0xfee1))
        return m_imageDir + s_compareImage[size];
    if (c.cell() == 0xe2 && c.row() == 0xfe)
        return m_imageDir + s_referImage[size];
    return QString::null;
}

QString LongmanEntryParser::ParseHeadword(const char *s) const
{
    QString r;
    r = QTextCodec::codecForName("gbk")->toUnicode(s);
    r = r.replace(QRegExp(QString("[\x05\x08]"), TRUE, FALSE), QString(""));
    return r;
}

QString LongmanEntryParser::ParseDefinition(const char *s) const
{
    if (s == 0)
        return QString::null;
    if (*s == 0)
        return QString();
    QString r = QTextCodec::codecForName("gbk")->toUnicode(s);
    r = ChangeLing(r);
    r = MarkImages(r);
    r = ParseInlinePhonetic(r, QChar(0x0003), FALSE);
    r = MarkItalic(r);
    r = MarkBold(r);
    r = MarkBreak(r);
    r = r.replace(QRegExp(QString("[\x06\x07\x03\x04\x05\x08\t]"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("\r"), TRUE, FALSE), QString("<br>"));
    return r;
}

QString LongmanEntryParser::MarkBold(QString &s) const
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

QString LongmanEntryParser::MarkBreak(QString &s) const
{
    return s.replace(QRegExp(QString("[\r\n\t]+"), TRUE, FALSE), QString("<BR>"));
}

QString LongmanEntryParser::ChangeLing(QString &s) const
{
    QString r(s);
    if (m_ling == 0)
        r = r.replace(QRegExp(QString("[\x06\x07]"), TRUE, FALSE), QString(""));
    else {
        QChar mark;
        if (m_ling == 1)
            mark = QChar(0x0006);
        else if (m_ling == 2)
            mark = QChar(0x0007);
        else
            mark = QChar(0x0006);
        int len = r.length();
        int i = 0;
        int n = 0;
        int j = 0;
        bool in = FALSE;
        for (; i < len; i++, j++) {
            QChar c = r.at(i);
            r[j] = c;
            if (!in) {
                if (r.at(i) == mark) {
                    n++;
                    in = TRUE;
                }
            } else {
                n++;
                if (r.at(i) == mark) {
                    if (i + 1 < len && r.at(i + 1) == '\t') {
                        i++;
                        j++;
                        n++;
                    }
                    j -= n;
                    in = FALSE;
                    n = 0;
                }
            }
        }
        r.truncate(j);
        r = r.replace(QRegExp(QString("[\x06\x07]"), TRUE, FALSE), QString(""));
    }
    return r;
}

/* U+0006 pairs, U+0004 and U+0003 runs get U+0005 (italic) marks. */
QString LongmanEntryParser::ParseAttribute(const char *s) const
{
    QString src = QTextCodec::codecForName("gbk")->toUnicode(s);
    QString r("");
    int len = src.length();
    int j = 0;
    bool open = TRUE;
    int i = 0;
    bool closed = TRUE;
    for (; i < len; i++) {
        if (src.at(i) == QChar(0x0006)) {
            open = !open;
            if (open) {
                r[j++] = QChar(0x0005);
                r[j++] = QChar('\r');
                closed = TRUE;
            } else {
                r[j++] = QChar(0x0005);
                closed = FALSE;
            }
        } else if (src.at(i) == QChar(0x0004)) {
            if (!closed) {
                r[j++] = QChar(0x0005);
                closed = TRUE;
            }
            r[j++] = src.at(i++);
            for (; i < len; i++) {
                if (src.at(i) == QChar(0x0004)) {
                    r[j++] = src.at(i);
                    r[j++] = QChar(0x0005);
                    closed = FALSE;
                    break;
                }
                r[j++] = src.at(i);
            }
        } else if (src.at(i) == QChar(0x0003)) {
            if (!closed) {
                r[j++] = QChar(0x0005);
                closed = TRUE;
            }
            r[j++] = src.at(i++);
            for (; i < len; i++) {
                if (src.at(i) == QChar(0x0003)) {
                    r[j++] = src.at(i);
                    r[j++] = QChar(0x0005);
                    closed = FALSE;
                    break;
                }
                r[j++] = src.at(i);
            }
        } else
            r[j++] = src.at(i);
    }
    r = ParseInlinePhonetic(r, QChar(0x0003), FALSE);
    r = MarkItalic(r);
    r = MarkBold(r);
    r = r.replace(QRegExp(QString("[\r]"), TRUE, FALSE), QString("<br>"));
    r = r.replace(QRegExp(QString("[\x07\x03\x04\x05\x08\x06]"), TRUE, FALSE), QString(""));
    return r;
}

QString LongmanEntryParser::ParseStudyNotes(const char *s) const
{
    QString r = QTextCodec::codecForName("gbk")->toUnicode(s);
    r = r.stripWhiteSpace();
    r = r.replace(QRegExp(QString("[\x01\x02\x03]"), TRUE, FALSE), QString("<BR>"));
    r = MarkBold(r);
    r = MarkBreak(r);
    r = r.replace(QRegExp(QString("<BR>\x05"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("\x05<BR>"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("<BR><BR><BR>"), TRUE, FALSE), QString("<BR>"));
    r = r.replace(QRegExp(QString("<BR><BR>"), TRUE, FALSE), QString("<BR>"));
    if (r.startsWith(QString("<BR>")))
        r = r.remove(0, 4);
    return r;
}

/* Vendor quirk: the U+0004 runs are marked bold (U+0001/U+0002) and the
   marks then removed. */
QString LongmanEntryParser::ParsePOS(const char *s) const
{
    if (s == 0 || *s == 0)
        return QString::null;
    QString r = QTextCodec::codecForName("gbk")->toUnicode(s);
    r = ParseInlinePhonetic(r, QChar(0x0003), FALSE);
    r = MarkItalic(r);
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
    r = r.replace(QRegExp(QString("\r"), TRUE, FALSE), QString("<br>"));
    r = r.replace(QRegExp(QString("\x05"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("\x04"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("[\x01\x02]"), TRUE, FALSE), QString(""));
    return r;
}

QString LongmanEntryParser::Parse(const void *entry) const
{
    const char *e = (const char *)entry;
    if (e == 0)
        return QString::null;
    QString ret;
    if (HasPart(1)) {
        char color[7] = "000000";
        sprintf(color, "%06x", 0xff7319);
        QString h;
        h = QTextCodec::codecForName("gbk")->toUnicode(e + 0x20);
        h = MarkItalic(h);
        h = h.replace(QRegExp(QString("[\x05\x08]"), TRUE, FALSE), QString(""));
        ret += QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(QString(color)).arg(h);
    }
    if (HasPart(4) && e[0x21e] != 0) {
        QString p = QTextCodec::codecForName("gbk")->toUnicode(e + 0x21e);
        p = ParseInlinePhonetic(p, QChar(0x0003), FALSE);
        p = p.replace(QRegExp(QString("[][]"), TRUE, FALSE), QString(""));
        p = MarkItalic(p);
        p = MarkBold(p);
        p = p.replace(QRegExp(QString("[\x01\x02\x03\x04\x05]"), TRUE, FALSE), QString(""));
        /* unsigned: the vendor's two buffers have separate stack slots. */
        unsigned char color[7] = "000000";
        sprintf((char *)color, "%06x", 0xde4200);
        ret += QString("<font color=\"#%1\">%2</font><br>").arg(QString((char *)color)).arg(p);
    }
    if (HasPart(16) && e[0x31d] != 0)
        ret += ParsePOS(e + 0x31d) + "<br>";
    if (HasPart(2))
        ret += ParseDefinition(e + 0x41c);
    ret = ret.replace(QRegExp(QString("[\x06\x07\x03\x04\x05\x08\t]"), TRUE, FALSE), QString(""));
    ret = ret.replace(QRegExp(QString("\r"), TRUE, FALSE), QString("<br>"));
    return ret;
}

QString LongmanEntryParser::MarkImages(QString &s) const
{
    QString r(s);
    r = r.replace(QRegExp(QTextCodec::codecForName("gbk")->toUnicode("\xa7\xc3"), TRUE, FALSE),
                  "<img src=\"" + CharToImageSrc(QChar(0xa7c3)) + "\">");
    r = r.replace(QRegExp(QTextCodec::codecForName("gbk")->toUnicode("\xfe\xe0"), TRUE, FALSE),
                  "<img src=\"" + CharToImageSrc(QChar(0xfee0)) + "\">");
    r = r.replace(QRegExp(QTextCodec::codecForName("gbk")->toUnicode("\xfe\xe1"), TRUE, FALSE),
                  "<img src=\"" + CharToImageSrc(QChar(0xfee1)) + "\">");
    r = r.replace(QRegExp(QTextCodec::codecForName("gbk")->toUnicode("\xfe\xe2"), TRUE, FALSE),
                  "<img src=\"" + CharToImageSrc(QChar(0xfee2)) + "\">");
    return r;
}
