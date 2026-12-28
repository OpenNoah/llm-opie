// Ready made groups of symbols (libAskEdit.so).
#ifndef COMPAGES_H
#define COMPAGES_H

#include "inputhandle.h"

class BBox;

class Compages
{
public:
    static BBox *createCompages(int type, InputHandle handle);
    static BBox *create0401(InputHandle *handle);
    static BBox *createNegative1CircularFunction(int type, InputHandle *handle);
    static BBox *createCircularFunction(int type, InputHandle *handle);
};

#endif
