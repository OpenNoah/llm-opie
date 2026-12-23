#include "wsformat.h"
#include "wslink.h"
#include <qregexp.h>
#include <qtextcodec.h>
#include <qdir.h>
#include <stdio.h>
#include <stdlib.h>
#include <qpe/noahrootfs.h>

// The placeholders of the link templates below.
static QRegExp s_linkName("#LINK_NAME#");
static QRegExp s_linkIndex("#LINK_INDEX#");

// A highlighted keyword.
static QString s_keywordMark("<font color=\"#FF0000\">#LINK_NAME#</font>");
// A title link (the index: "offset,size" of the file).
static QString s_titleLink("<font size=\"5\" color=\"#0000FF\"><a href=\"title://#LINK_INDEX#\">"
                           "#LINK_NAME#</a></font>");
// A text link (unused).
static QString s_textLink("<font color=\"#0000FF\"><a href=\"text://#LINK_NAME#\">#LINK_NAME#</a>"
                          "</font>");
// A text link: %1 the name, %2 the text searched for.
static QString s_textArgLink("<font color=\"#0000FF\"><a href=\"text://%1\">%1</a></font>");
// The play button: %1 the voice file, %2 the button picture.
static QString s_playLink("<a href=\"file://%1\"><img src=\"%2\"></a>");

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

QString WSFormat::convMention(const char *title, tagFileItemStruct item)
{
    if (!title)
        return QString::null;
    QString s = s_titleLink;
    s.replace(s_linkName, QTextCodec::codecForName("GBK")->toUnicode(title));
    s.replace(s_linkIndex, QString("%1,%2").arg(item.offset).arg(item.size));
    return s;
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

QString WSFormat::getTempFilePath(QString &file)
{
    QString path = QTextCodec::codecForName("GBK")->toUnicode("/tmp/bwc/")
                   + file.right(file.length() - file.findRev('/') - 1);
    tagFileItemStruct item =
        NK2_NOH_GetFileIndexInPack(QTextCodec::codecForName("GBK")->fromUnicode(file));
    if (item.offset != (nk2_ulong32)-1 && item.size != 0) {
        char *data = 0;
        int size = NK2_NOH_GetGeneralFileContent(item, &data);
        if (size == -1) {
            printf("Error: get picture failed\n");
        } else {
            FILE *fp = fopen(NOAH_PATH_C(QTextCodec::codecForName("GBK")->fromUnicode(path)), "wb");
            if (!fp) {
                printf("Error: write picture to tmp file failed\n");
            } else {
                fwrite(data, 1, size, fp);
                fclose(fp);
            }
            if (data)
                free(data);
        }
    }
    return path;
}

void WSFormat::replaceStaticImg(QString &text)
{
    QDir dir("/tmp/");
    dir.mkdir("bwc");
    int pos = text.find(QRegExp("<img *src= *\" */"));
    while (pos != -1) {
        int start = text.find('/', pos);
        int end = text.find("\"", start + 1);
        if (end == -1)
            break;
        QString file = text.mid(start + 1, end - start - 1);
        QString path = getTempFilePath(file);
        text.replace(start, end - start, path);
        pos = text.find(QRegExp("<img *src= *\" */"), pos + path.length());
    }
}

void WSFormat::markLinkSymbol(QString &text)
{
    // RE: same behaviour, not instruction-identical: registers and instruction order.
    QString link;
    QString html;
    int len = WS_LINK_BEGIN.length();
    int start = text.find(WS_LINK_BEGIN, 0);
    int end = text.find(WS_LINK_END, start + len);
    while (start >= 0 && start < end) {
        link = text.mid(start + len, end - start - len);
        QString name = link;
        delHtmlFlag(name);
        html = QString(s_textArgLink).arg(name).arg(link);
        text.replace(start, end - start + 1, html);
        start = text.find(WS_LINK_BEGIN, 0);
        end = text.find(WS_LINK_END, start + len);
    }
}

void WSFormat::_convText(QString &text)
{
    markLinkSymbol(text);
    replaceStaticImg(text);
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
    // RE: same behaviour, not instruction-identical: registers and instruction order.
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
    s = s.left(512);
    s.replace(QRegExp("\n"), " ");
    s.replace(QRegExp("<br/>"), " ");
    s.replace(QRegExp("<br>"), " ");
    s.replace(QRegExp("&nbsp;"), "");
    if (more)
        s.truncate(s.length() - 1);
    delHtmlFlag(s);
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
    s.replace(QRegExp(WS_LINK_BEGIN), "");
    s.replace(QRegExp(WS_LINK_END), "");
    s.insert(0, head);
    s += tail + "<br>";
    return s;
}

QString WSFormat::convTitle(const char *title, const QString &keywords, tagFileItemStruct item,
                            const char *voice)
{
    if (!title)
        return QString::null;
    QString name = QTextCodec::codecForName("GBK")->toUnicode(title);
    markKeyword(name, keywords);
    QString s = s_titleLink;
    s.replace(s_linkName, name);
    s.replace(s_linkIndex, QString("%1,%2").arg(item.offset).arg(item.size));
    if (voice && *voice) {
        QString play = s_playLink.arg(voice).arg(QString(getenv("OPIEDIR"))
                                                  + "/pics/np1000/HandBookcase/play.png");
        s += "      ";
        s += play;
    }
    s.insert(0, "<p>");
    s += "</p>";
    return s;
}
