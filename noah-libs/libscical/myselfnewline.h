/*
 * MySelfNewLineClass -- a QString that is word-wrapped to a column width (libscical.so).
 *
 * Reconstructed from the vendor binary. The class has no data members of its own (the
 * QString base holds the text). The (char *, width) constructor splits the text at blanks
 * and at word ends, inserting a blank where a line break is taken.
 */
#ifndef SCICAL_MY_SELF_NEW_LINE_H
#define SCICAL_MY_SELF_NEW_LINE_H

#include <qstring.h>

class MySelfNewLineClass : public QString
{
public:
    MySelfNewLineClass( char *, unsigned int );
    MySelfNewLineClass( unsigned char *, unsigned int );
    MySelfNewLineClass( QString, unsigned int );
    ~MySelfNewLineClass();

    QString text();
};

#endif
