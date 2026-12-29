// vendor: the vendor wrote its Chinese strings as GBK bytes. The files here are
// UTF-8 and the compiler turns the strings into GBK (-fexec-charset, see the Makefile).
#ifndef __gbkstring_h__
#define __gbkstring_h__

#include <qtextcodec.h>

#define GBK( s ) QTextCodec::codecForName( "GBK" )->toUnicode( s )

#endif
