// WSFormat: turns the data pack's GBK text into the rich text of the result views: titles
// and "see also" entries as title:// links, !%name% link marks as text:// links, keyword
// highlighting, short summaries, and pack pictures copied to /tmp/bwc/ for <img> tags.
// All members are static. Function names are the vendor's (dynamic symbols); the
// header-defined statics and parameter names are ours.

#ifndef WSFORMAT_H
#define WSFORMAT_H

#include <qstring.h>
#include <qstringlist.h>
#include "wspublic.h"
#include "nk2noh.h"

// The link mark in the pack's text: !%name%.
static QString WS_LINK_BEGIN("!%");
static QString WS_LINK_END("%");

class WSFormat
{
public:
    // The first keyword found in text from index on (outside the HTML tags); which: its
    // index in keys. -1: none.
    static int findStringFirst(const QString &text, long index, const QStringList &keys,
                               unsigned long &which);
    // A "see also" entry: the title link of item.
    static QString convMention(const char *title, tagFileItemStruct item);
    // Copies the pack picture file to /tmp/bwc/; returns the copy's path.
    static QString getTempFilePath(QString &file);
    // Points the <img src="/..."> tags of text at the copies made by getTempFilePath().
    static void replaceStaticImg(QString &text);
    // Turns <br> into line breaks and drops the other tags.
    static void delHtmlFlag(QString &text);
    // Turns the !%name% marks into text:// links.
    static void markLinkSymbol(QString &text);
    static void _convText(QString &text);
    // The body text of a knowledge point.
    static QString convText(const char *text);
    // Highlights the keywords (separated by spaces) in text.
    static void markKeyword(QString &text, const QString &keywords);
    // A 50 character summary around the first keyword; more: the text goes on.
    static QString getSummary(const char *text, const QString &keywords, long more);
    // A result title: the title link of item, with the play button for voice.
    static QString convTitle(const char *title, const QString &keywords,
                             tagFileItemStruct item, const char *voice);
};

// Shortens each keyword until text contains it (case-insensitive), then drops the empty
// ones. Unreferenced; the name is ours.
void wsTrimKeywords(const QString &text, QStringList &keys);

#endif
