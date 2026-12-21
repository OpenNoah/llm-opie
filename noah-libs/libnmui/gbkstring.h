/*
 * gbkstring.h -- the vendor's GBK message helper (private to libnmui; same helper as
 * rmanager's gbkstring.h, notes 15).
 *
 * Every GBK message in the vendor library is built inside the consuming call's argument
 * as
 *     QString r( bytes ); r = QTextCodec::codecForName( "GBK" )->toUnicode( bytes );
 * (QString(const char*), codecForName, toUnicode(const char*), operator=, each literal
 * referenced twice). That is the inlined shape of this function. static inline: no
 * symbol, as in the vendor.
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
