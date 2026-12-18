/*
 * gbkString -- the vendor's GBK message helper (reconstructed 2026-12-18).
 *
 * Every GBK message in the vendor rmanager is built inside the consuming
 * call's argument as
 *     QString r( bytes ); r = QTextCodec::codecForName( "GBK" )->toUnicode( bytes );
 * (QString(const char*), codecForName, toUnicode(const char*), operator=, with
 * each literal referenced twice). That is the inlined shape of this function;
 * using it made NMFileBrowser::ButtonClicked byte-identical (fdiff 421 -> 0).
 * static inline: no symbol, as in the vendor.
 */
#ifndef GBKSTRING_H
#define GBKSTRING_H

#include <qstring.h>
#include <qtextcodec.h>

static inline QString gbkString( const char * s )
{
    QString r( s );
    r = QTextCodec::codecForName( "GBK" )->toUnicode( s );
    return r;
}

#endif
