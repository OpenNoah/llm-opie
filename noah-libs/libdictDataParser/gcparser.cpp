/*
 * gcparser.cpp: GCParser (see gcparser.h). The texts mark runs of GBK
 * private characters as U+0008 pairs; MarkPrivateChars turns them into the
 * escapes ParseGbkToUnicode reads.
 */
#include "gcparser.h"

#include <qtextcodec.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void MarkPrivateChars(char *s);

/* In place: \b c1 c2 [c3 c4 ...] \b, two bytes per character, becomes
   0xff c1 c2 [0xff c3 c4 ...]; s keeps its length (at most 1200 bytes). Name
   ours (the function is not exported). */
static void MarkPrivateChars(char *s)
{
    char src[1200];
    char out[1200];
    memset(src, 0, 1200);
    memset(out, 0, 1200);
    /* Vendor quirk: strlen runs before the null test. */
#ifndef __mips__
    if (s == 0 || strlen(s) >= sizeof(src))
        return;
#endif
    short len = strlen(s);
    if (s == 0 || *s == 0 || len == 0)
        return;
    memcpy(src, s, strlen(s));
    memset(s, 0, len);
    int i = 0;
    int j = 0;
    for (; src[i]; i++) {
        if (src[i] == '\b') {
            i++;
            out[j++] = 0xff;
            out[j++] = src[i++];
            out[j++] = src[i++];
            while (src[i] != '\b') {
                out[j++] = 0xff;
                out[j++] = src[i++];
                out[j++] = src[i++];
            }
        } else
            out[j++] = src[i];
    }
    memcpy(s, out, len);
}

GCParser::GCParser(const QString &imageDir, int fontSize)
    : ParserBase(imageDir, fontSize)
{
}

GCParser::~GCParser()
{
}

QString &GCParser::ylBufferParse(QString &s) const
{
    return ParseInlinePinyin(s, QChar(0x0007));
}

/* Vendor quirk: the entry's definition is rewritten in place, and the
   program exits if it comes out empty. */
QString GCParser::DispParse(const void *entry) const
{
    const GCEntry *e = (const GCEntry *)entry;
    MarkPrivateChars((char *)e->definition);
    QString d = ParserBase::Parse(e->definition);
    QString ret = ParseInlinePinyin(d, QChar(0x0007));
    ret = ParseGbkToUnicode(ret);
    if (ret.isNull() || ret.isEmpty())
        exit(0);
    return ret;
}

QString GCParser::ParseHeadword(const char *s) const
{
    char buf[51];
    memset(buf, 0, 51);
    memcpy(buf, s, 51);
    MarkPrivateChars(buf);
    QString r = QTextCodec::codecForName("gbk")->toUnicode(buf);
    r = ParseGbkToUnicode(r);
    return ParseInlinePinyin(r, QChar(0x0007));
}

/* Vendor quirk: the entry's headword and definition are rewritten in place. */
QString GCParser::Parse(const void *entry) const
{
    const GCEntry *e = (const GCEntry *)entry;
    char color[7] = "000000";
    MarkPrivateChars((char *)e->headword);
    QString h = QTextCodec::codecForName("gbk")->toUnicode(e->headword);
    h = ParseGbkToUnicode(h);
    sprintf(color, "%06x", 0xff7319);
    QString head = QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(QString(color))
                   .arg(ParseInlinePinyin(h, QChar(0x0007)));
    MarkPrivateChars((char *)e->definition);
    QString definition = ParserBase::Parse(e->definition);
    definition = ParseInlinePinyin(definition, QChar(0x0007));
    definition = ParseGbkToUnicode(definition);
    QString ret;
    if (HasPart(1))
        ret = head;
    if (HasPart(2) && !definition.isNull() && !definition.isEmpty())
        ret += definition;
    return ret;
}

/* Vendor quirk: buf is not terminated when the headword fills its 51 bytes;
   MarkPrivateChars' strlen then runs into the stack. */
QString GCParser::DispHeadwordParse(const void *entry) const
{
    char buf[51];
    memset(buf, 0, 51);
    memcpy(buf, entry, 51);
    MarkPrivateChars(buf);
    QString r = QTextCodec::codecForName("gbk")->toUnicode(buf);
    r = ParseGbkToUnicode(r);
    return (QString("<font color=#DE4200>") += ParseInlinePinyin(r, QChar(0x0007)))
           += QString("</font>");
}
