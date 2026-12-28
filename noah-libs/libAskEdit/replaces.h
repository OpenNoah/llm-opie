// Signs of the text and their names in MathML (libAskEdit.so).
#ifndef REPLACES_H
#define REPLACES_H

#include <qstring.h>

class Replaces
{
public:
    static QString replaces(QString s);
    static QString unreplaces(QString s);
    static QString replaceToSBCcase(QString s);
    static QString replaceToDBCcase(QString s);

private:
    static const QString table[74][2];
    static const QString asiicTable[80][2];
};

#endif
