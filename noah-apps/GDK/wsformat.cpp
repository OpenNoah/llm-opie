// WSFormat (see wsformat.h).

#include "nk2common.h"
#include "wsformat.h"
#include "wslink.h"
#include <qregexp.h>
#include <qtextcodec.h>

// The placeholders of the link templates below.
static QRegExp s_linkName("#LINK_NAME#");
static QRegExp s_linkIndex("#LINK_INDEX#");

// A highlighted keyword.
static QString s_keywordMark("<font color=\"#FF0000\">#LINK_NAME#</font>");
// A title link (the index: "offset,size" of the file), for light and dark backgrounds.
static QString s_titleLink("<font size=\"5\" color=\"#0000FF\"><a href=\"title://#LINK_INDEX#\">"
                           "#LINK_NAME#</a></font>");
static QString s_titleLinkDark("<font size=\"5\" color=\"#00FFFF\"><a href=\"title://#LINK_INDEX#\">"
                               "#LINK_NAME#</a></font>");
// A text link; the second is unused.
static QString s_textLink("<font color=\"#0000FF\"><a href=\"text://#LINK_NAME#\">#LINK_NAME#</a>"
                          "</font>");
static QString s_textLinkDark("<font color=\"#00FFFF\"><a href=\"text://#LINK_NAME#\">#LINK_NAME#</a>"
                              "</font>");

void wsTrimKeywords(const QString &text, QStringList &keys)
{
    uint count = keys.count();
    for (uint i = 0; i < count; i++) {
        while (keys[i].length() != 0 && text.find(keys[i], 0, FALSE) < 0)
            keys[i].truncate(keys[i].length() - 1);
    }
    keys.remove(QString(""));
}

int WSFormat::findStringFirst(const QString &text, long index, const QStringList &keys,
                              unsigned long &which)
{
    uint count = keys.count();
    QString key;
    int first = -1;
    for (uint i = 0; i < count; i++) {
        key = keys[i];
        int pos = text.find(key, index, FALSE);
        if (pos > 0) {
            // Skip the matches inside a tag.
            int open = text.findRev('<', pos);
            int close = text.findRev('>', pos);
            int nextOpen = text.find('<', pos + key.length());
            int nextClose = text.find('>', pos + key.length());
            if (open >= 0 && open > close && nextClose > 0
                && (nextOpen < 0 || nextOpen > nextClose))
                continue;
        } else if (pos != 0) {
            continue;
        }
        if (pos < first || first < 0) {
            which = i;
            first = pos;
        }
    }
    return first;
}

void WSFormat::markLinkSymbol(QString &text)
{
    QString link;
    QString html;
    int len = WS_LINK_BEGIN.length();
    int start = text.find(WS_LINK_BEGIN, 0);
    int end = text.find(WS_LINK_END, start + len);
    while (start >= 0 && start < end) {
        link = text.mid(start + len, end - start - len);
        html = s_textLink;
        html.replace(s_linkName, link);
        text.replace(start, end - start + 1, html);
        start = text.find(WS_LINK_BEGIN, 0);
        end = text.find(WS_LINK_END, start + len);
    }
}

void WSFormat::delHtmlFlag(QString &text)
{
    text.replace(QRegExp("<br>"), "\n");
    QString unused1;
    QString unused2;
    int start = text.find('<');
    int end = text.find('>', start + 1);
    while (start >= 0 && start < end) {
        text.replace(start, end - start + 1, "");
        start = text.find('<');
        end = text.find('>', start + 1);
    }
    text.replace(QRegExp("<"), " ");
    text.replace(QRegExp(">"), " ");
}

QString WSFormat::convMention(const char *title, tagFileItemStruct item, int dark)
{
    if (!title)
        return QString::null;
    QString s;
    if (!dark)
        s = s_titleLink;
    else
        s = s_titleLinkDark;
    s.replace(s_linkName, QTextCodec::codecForName("GBK")->toUnicode(title));
    s.replace(s_linkIndex, QString("%1,%2").arg(item.offset).arg(item.size));
    return s;
}

QString WSFormat::convTitle(const char *title, const QString &, tagFileItemStruct item, int dark)
{
    if (!title)
        return QString::null;
    QString name = QTextCodec::codecForName("GBK")->toUnicode(title);
    QString s;
    if (!dark)
        s = s_titleLink;
    else
        s = s_titleLinkDark;
    s.replace(s_linkName, name);
    s.replace(s_linkIndex, QString("%1,%2").arg(item.offset).arg(item.size));
    s.insert(0, "<p>");
    s += "</p>";
    return s;
}

void WSFormat::_convText(QString &text)
{
    text.replace(QRegExp("<br>"), "\n");
    text.replace(QRegExp("<br/>"), "\n");
    text.replace(QRegExp("<"), QTextCodec::codecForName("GBK")->toUnicode("〈"));
    text.replace(QRegExp(">"), QTextCodec::codecForName("GBK")->toUnicode("〉"));
    text.replace(QRegExp("\n"), "<br>");
    markLinkSymbol(text);
}

QString WSFormat::convText(const char *text)
{
    if (!text)
        return QString::null;
    QString s = QTextCodec::codecForName("GBK")->toUnicode(text);
    _convText(s);
    return s;
}

void WSFormat::markKeyword(QString &text, const QString &keywords)
{
    QStringList keys = QStringList::split(' ', keywords);
    QString mark;
    unsigned long which = 0;
    for (int pos = findStringFirst(text, 0, keys, which); pos >= 0;
         pos = findStringFirst(text, pos + mark.length(), keys, which)) {
        mark = s_keywordMark;
        mark.replace(s_linkName, text.mid(pos, keys[which].length()));
        text.replace(pos, keys[which].length(), mark);
    }
}

QString WSFormat::getSummary(const char *text, const QString &keywords, long more)
{
    if (!text)
        return QString::null;
    QString s = QTextCodec::codecForName("GBK")->toUnicode(text);
    s.replace(QRegExp("\n"), " ");
    s.replace(QRegExp("<br/>"), " ");
    s.replace(QRegExp("<br>"), " ");
    if (more)
        s.truncate(s.length() - 1);
    s.replace(QRegExp(WS_LINK_BEGIN), "");
    s.replace(QRegExp(WS_LINK_END), "");
    s.replace(QRegExp("<"), QTextCodec::codecForName("GBK")->toUnicode("〈"));
    s.replace(QRegExp(">"), QTextCodec::codecForName("GBK")->toUnicode("〉"));
    int len = s.length();
    QString head("");
    QString tail("");
    QStringList keys = QStringList::split(' ', keywords);
    unsigned long which = 0;
    if (len > 50) {
        int pos = findStringFirst(s, 0, keys, which);
        if (pos < 0)
            pos = 0;
        head = "...";
        tail = "...";
        if (pos < 9) {
            head = "";
            pos = 0;
        } else {
            int rest = len - pos + 8;
            int back = 8;
            if (rest < 50) {
                back = 58 - rest;
                tail = "";
            }
            pos -= back;
            if (pos < 0)
                pos = 0;
        }
        s = s.mid(pos, 50);
    }
    if (more)
        tail = "...";
    markKeyword(s, keywords);
    markLinkSymbol(s);
    s.insert(0, head);
    s += tail + "<br>";
    return s;
}
