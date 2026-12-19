/*
 * consumeobj.h: ConsumeObject, a consumable item (food, medicine, ...).
 * Size 208.
 *
 * Its accessors getAddwhat .. getMoods and the coordinate accessors are at
 * the end of resbase.cpp's TU (vendor layout); setAddwhat, the destructor and
 * the constructor are consumeobj.cpp.
 */
#ifndef CONSUMEOBJ_H
#define CONSUMEOBJ_H

#include "resbase.h"

/* size 208 */
class ConsumeObject : public ResBase
{
public:
    ConsumeObject();
    ~ConsumeObject();

    /* resbase.cpp */
    int getAddwhat();
    void setEfficacy(int efficacy);
    int getEfficacy();
    void setMoods(int moods);
    int getMoods();
    void setCoordinate(int x, int y);   /* unreferenced (not in .dynsym) */
    int get_x_Coordinate();             /* unreferenced */
    int get_y_Coordinate();             /* unreferenced */

    /* consumeobj.cpp */
    void setAddwhat(int addwhat);

protected:
    int x_coordinate;               /* +0xbc */
    int y_coordinate;               /* +0xc0 */
    int addwhat;                    /* +0xc4 1..10 */
    int efficacy;                   /* +0xc8 */
    int moods;                      /* +0xcc */
};

#endif
