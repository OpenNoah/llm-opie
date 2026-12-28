// The signs of the symbols (libAskEdit.so).
#ifndef SYMTABLE_H
#define SYMTABLE_H

#include <qstring.h>

class SymTable
{
public:
    static QString getValue(const QString &cmd);
    static QString getCmd(int code);

private:
    static const QString string_table[131][2];
};

#endif
