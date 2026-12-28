// The fonts of the formula editor (libAskEdit.so).
#ifndef INPUTFONT_H
#define INPUTFONT_H

#include <qfont.h>

class InputHandle;

class InputFont
{
public:
    static QFont &getViewer(InputHandle *handle);
    static QFont &getStandardFont(InputHandle *handle);
    static QFont &getSmallFont(InputHandle *handle);
    static QFont &getSymbol(InputHandle *handle);
    static QFont &getSymbol2(InputHandle *handle);
};

#endif
