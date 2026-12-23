/*
 * lmddentryparser.cpp: LmddEntryParser (see lmddentryparser.h).
 */
#include "lmddentryparser.h"
#include "phonetictable.h"

#include <qregexp.h>
#include <qtextcodec.h>

#include <stdio.h>

/* The pictures for each font size (12, 16, 24; CharToImageSrc). */
static const QString s_exampleImage[3] = {
    "dui_exap_show 12A.png",
    "dui_exap_show.png",
    "dui_exap24.png"
};

static const QString s_partnImage[3] = {
    "dui_partn_show 12A.png",
    "dui_partn_show.png",
    "dui_partn_show24.png"
};

/* U+000B..U+001F in headwords (doHeadwordReplace), as GradeParser's. */
static const unsigned short s_headwordChars[21] = {
    0xe54f, 0xe551, 0x000d, 0xe558, 0xe559, 0xe55a, 0xe55b, 0xe55c,
    0xe566, 0xe544, 0xe529, 0xe527, 0xe532, 0xe534, 0xe53b, 0xe535,
    0xe53d, 0xe565, 0xe533, 0xe52e, 0xe53a,
};

/* Two copies of the phonetic symbols and their Unicode characters,
   converted on first use: ParsePhoneticInHead's and ParsePhonetic's. */
static char s_headPhonetic[186][3] = PHONETIC_SYMBOLS;

static unsigned short s_headPhoneticCache[93];

static char s_phonetic[186][3] = PHONETIC_SYMBOLS;

static unsigned short s_phoneticCache[93];

LmddEntryParser::LmddEntryParser(const QString &imageDir, int fontSize)
    : ParserBase(imageDir, fontSize)
{
    m_flag = 1;
    m_explain = 0;
}

QString LmddEntryParser::MarkItalic(QString &s) const
{
    return ParserBase::MarkItalic(s);
}

QString &LmddEntryParser::doHeadwordReplace(QString &s) const
{
    for (int i = 0; i < s.length(); i++) {
        QChar c = s.at(i);
        if (c.unicode() > 10 && c.unicode() < 0x20)
            s[i] = QChar(s_headwordChars[c.latin1() - 0xb]);
    }
    return s;
}

QString LmddEntryParser::CharToImageSrc(QChar c) const
{
    int size = 2;
    if (m_fontSize != 24)
        size = m_fontSize == 16;
    if (c == QChar(0x0001))
        return m_imageDir + s_exampleImage[size];
    if (c == QChar(0x0008))
        return m_imageDir + s_partnImage[size];
    return QString::null;
}

QString &LmddEntryParser::MarkPhonetic(QString &s) const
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

QString LmddEntryParser::ParsePhoneticInHead(QString &s) const
{
    if (s.length() == 0)
        return QString::null;
    QString r(s);
    bool in = FALSE;
    for (uint i = 0; i < r.length(); i++) {
        QChar c = r.at(i);
        if (c.unicode() == 3)
            in = !in;
        else if (in && c.unicode() > 0x20 && c.unicode() < 0x7e) {
            if (s_headPhoneticCache[c.latin1() - 0x21] == 0) {
                QString t = QTextCodec::codecForName("gbk")->toUnicode(s_headPhonetic[(c.latin1() - 0x21) * 2 + 1]);
                /* Vendor bug: only an empty conversion is stored, so the
                   cache never holds a character and each one is
                   converted again (the text is the same). */
                if (t.length() == 0)
                    s_headPhoneticCache[c.latin1() - 0x21] = QChar::null.unicode();
                r[i] = t.at(0);
            } else
                r[i] = QChar(s_headPhoneticCache[c.latin1() - 0x21]);
        }
    }
    return r;
}

/* Vendor quirk: the U+0004 runs between the italic tags are set bold. */
QString LmddEntryParser::ParsePOS(const char *s) const
{
    if (s == 0 || *s == 0)
        return QString::null;
    QString r = QTextCodec::codecForName("gbk")->toUnicode(s);
    r = "<i>" + r + " </i>";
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
    r = r.replace(QRegExp(QString("\x01"), TRUE, FALSE), QString("</i><b>"));
    r = r.replace(QRegExp(QString("\x02"), TRUE, FALSE), QString("</b><i>"));
    return r;
}

/* Vendor quirk: the GBK text goes through QString(const char *) and
   latin1() before the conversion (dropping the U+000E/U+000F marks). */
QString LmddEntryParser::ParseDefinition(const char *s) const
{
    if (s == 0)
        return QString::null;
    if (*s == 0)
        return QString();
    QString r(s);
    r = r.replace(QRegExp(QString("\x0e"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("\x0f"), TRUE, FALSE), QString(""));
    r = QTextCodec::codecForName("gbk")->toUnicode(r.latin1());
    r = doHeadwordReplace(r);
    r = ChangeLing(r);
    r = MarkImages(r);
    r = ParseInlinePhonetic(r, QChar(0x0003), FALSE);
    r = MarkItalic(r);
    r = MarkBold(r);
    r = MarkBreak(r);
    return r;
}

QString LmddEntryParser::ParseOtherDefinition(const char *s) const
{
    QString r("");
    if (s != 0 && *s != 0) {
        r = QTextCodec::codecForName("gbk")->toUnicode(s);
        r = doHeadwordReplace(r);
        r = ChangeLing(r);
        r = MarkImages(r);
        r = ParseInlinePhonetic(r, QChar(0x0003), FALSE);
        r = MarkItalic(r);
        r = MarkBold(r);
        r = MarkBreak(r);
        int len = r.length();
        QString dash = QTextCodec::codecForName("gbk")->toUnicode("-");
        /* U+0888: ParseInlinePhonetic's marks. */
        for (int i = 0; i < len; i++) {
            if (r.at(i).unicode() == 0x0888)
                r[i] = dash.at(0);
            else if (r.at(i).unicode() == 3)
                r[i] = dash.at(0);
        }
        r = r.replace(QRegExp(QString("-"), TRUE, FALSE), QString(""));
    }
    return r;
}

QString LmddEntryParser::MarkBold(QString &s) const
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

QString LmddEntryParser::MarkBreak(QString &s) const
{
    return s.replace(QRegExp(QString("[\r\n\t]+"), TRUE, FALSE), QString("<BR>"));
}

QString LmddEntryParser::ChangeLing(QString &s) const
{
    QString r(s);
    if (m_explain == 0)
        r = r.replace(QRegExp(QString("[\x06\x07]"), TRUE, FALSE), QString(""));
    else {
        QChar mark;
        if (m_explain == 1)
            mark = QChar(0x0006);
        else if (m_explain == 2)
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

QString LmddEntryParser::ParseStudyNotes(const char *s) const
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

QString LmddEntryParser::ParsePhonetic(const char *s)
{
    QString t;
    t += QTextCodec::codecForName("gbk")->toUnicode(s);
    if (t.length() == 0)
        return QString::null;
    QString r(t);
    bool in = FALSE;
    for (uint i = 0; i < r.length(); i++) {
        QChar c = r.at(i);
        if (c.unicode() == 3)
            in = !in;
        else if (in && c.unicode() > 0x20 && c.unicode() < 0x7e) {
            if (s_phoneticCache[c.latin1() - 0x21] == 0) {
                QString t = QTextCodec::codecForName("gbk")->toUnicode(s_phonetic[(c.latin1() - 0x21) * 2 + 1]);
                s_phoneticCache[c.latin1() - 0x21] = t.at(0).unicode();
                r[i] = t.at(0);
            } else
                r[i] = QChar(s_phoneticCache[c.latin1() - 0x21]);
        }
    }
    return r;
}

QString LmddEntryParser::ParseHeadword(const char *s) const
{
    QString r = QTextCodec::codecForName("gbk")->toUnicode(s);
    r = doHeadwordReplace(r);
    r = ParsePhoneticInHead(r);
    r = r.replace(QRegExp(QString("\x03"), TRUE, FALSE), QString(""));
    return r;
}

QString LmddEntryParser::FilterExplain(QString &s)
{
    QString r;
    r = "";
    r = s;
    for (;;) {
        int start = r.find("[");
        if (start < 0)
            break;
        int end = r.find("]", start);
        r = r.remove(start, end - start + 1);
    }
    return r;
}

/* Vendor quirks: "<\font>" (a form feed) for "</font>", and the result is
   the GBK bytes as Latin-1 characters (fromUnicode). */
QString LmddEntryParser::ParseExplainForPinyin(const char *s)
{
    if (s == 0)
        return QString::null;
    QString r(s);
    r = FilterExplain(r);
    r = QTextCodec::codecForName("gbk")->toUnicode(r.latin1());
    r = r.replace(QRegExp(QString("<font[^>]*>"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("<\font>"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("<img[^>]*>"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("<\\>"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("<b>"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("</b>"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("<i>"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("</i>"), TRUE, FALSE), QString(""));
    r = r.replace(QRegExp(QString("<br>"), TRUE, FALSE), QString("\n"));
    r = r.replace(QRegExp(QString("&lt;"), TRUE, FALSE), QString("<"));
    r = r.replace(QRegExp(QString("&gt;"), TRUE, FALSE), QString(">"));
    r = QTextCodec::codecForName("gbk")->fromUnicode(r);
    return r;
}

QString LmddEntryParser::Parse(const void *entry) const
{
    const char *e = (const char *)entry;
    if (e == 0)
        return QString::null;
    QString ret("");
    if (HasPart(1)) {
        char color[7] = "000000";
        sprintf(color, "%06x", 0xff7319);
        ret += QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(QString(color))
                   .arg(ParseHeadword(e));
    }
    if (HasPart(4)) {
        /* unsigned: the vendor's two buffers have separate stack slots. */
        unsigned char color[7] = "000000";
        sprintf((char *)color, "%06x", 0xde4200);
        if (e[0x100] != 0) {
            ret += QString("<font color=\"#%1\">[%2]</font><br>").arg(QString((char *)color))
                       .arg(ParsePhonetic(e + 0x100));
            ret = doHeadwordReplace(ret);
            ret = MarkItalic(ret);
        }
    }
    if (HasPart(16)) {
        if (e[0x200] != 0)
            ret += ParseOtherDefinition(e + 0x200) + "<br>";
        if (e[0x4a50] != 0)
            ret += ParseDefinition(e + 0x4a50) + "<br>";
    }
    if (HasPart(2)) {
        if (e[0x400] == 0)
            ret += ParseDefinition("\x01");
        else
            ret += ParseDefinition(e + 0x400);
    }
    ret = ret.replace(QRegExp(QString("\x03"), TRUE, FALSE), QString(""));
    ret = ret.replace(QRegExp(QString("\x04"), TRUE, FALSE), QString(""));
    ret = ret.replace(QRegExp(QString("\x05"), TRUE, FALSE), QString(""));
    ret = ret.replace(QRegExp(QString("\x06"), TRUE, FALSE), QString(""));
    ret = ret.replace(QRegExp(QString("\x07"), TRUE, FALSE), QString(""));
    return ret;
}

QString LmddEntryParser::MarkImages(QString &s) const
{
    QString r(s);
    QString example = QTextCodec::codecForName("GBK")->toUnicode(QString("\xa7\xc3").latin1());
    r = r.replace(QRegExp(example, TRUE, FALSE),
                  "<img src=\"" + CharToImageSrc(QChar(0x0001)) + "\">");
    r = r.replace(QRegExp(QString("\\x08"), TRUE, FALSE),
                  "<img src=\"" + CharToImageSrc(QChar(0x0008)) + "\">");
    return r;
}
