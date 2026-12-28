// Text to <mi>, <mn> and <mo> (libAskEdit.so).
#ifndef TEXTPARSER_H
#define TEXTPARSER_H

#include <qstring.h>

class TextParser
{
public:
    TextParser();
    ~TextParser();

    static QString parseText(QString s);
    static signed char getFirstType(char c, QString s);
    static bool validateID(const QString &s);
    static QString getSegment(signed char type, QString s);

private:
    static int segmentLength;
};

#endif
