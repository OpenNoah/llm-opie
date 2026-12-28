// Makes the box for the number of a symbol (libAskEdit.so).
#ifndef SELECTOR_H
#define SELECTOR_H

#include <qstring.h>

class BBox;
class InputHandle;

class Selector
{
public:
    static BBox *select(const QString &cmd, InputHandle *handle);
};

#endif
