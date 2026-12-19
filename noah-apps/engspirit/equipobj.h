/*
 * equipobj.h: EquipmentObject, a wearable item (head-dress, arms, ...).
 * Size 252.
 *
 * Its int accessors are at the end of decorateobj.cpp's TU (vendor layout);
 * the picture accessors, the destructor and the constructor are equipobj.cpp.
 */
#ifndef EQUIPOBJ_H
#define EQUIPOBJ_H

#include "resbase.h"

/* size 252 */
class EquipmentObject : public ResBase
{
public:
    EquipmentObject();
    ~EquipmentObject();

    /* decorateobj.cpp */
    void setCoordinate(int x, int y);   /* unreferenced (not in .dynsym) */
    int get_x_Coordinate();             /* unreferenced */
    int get_y_Coordinate();             /* unreferenced */
    void set_put_Length();              /* unreferenced */
    int get_putLength();                /* unreferenced */
    void set_put_Width();               /* unreferenced */
    int get_putWidth();                 /* unreferenced */
    void setCharm(int charm);
    int getCharm();
    void setStrong(int strong);
    int getStrong();
    void setBrains(int brains);
    int getBrains();
    void setBloodMax(int n);
    int getBloodMax();
    void setDear(int dear);
    int getDear();
    void setMoodPerSec(int n);
    int getMoodPerSec();
    void setBloodPerSec(int n);
    int getBloodPerSec();
    void setPicture_ID(int id);         /* unreferenced */
    int getPicture_ID();                /* unreferenced */

    /* equipobj.cpp */
    QPixmap getPicture() const;         /* unreferenced */
    void setPicture(QString file);      /* unreferenced */

protected:
    int x_coordinate;               /* +0xbc */
    int y_coordinate;               /* +0xc0 */
    int put_length;                 /* +0xc4 picture width */
    int put_width;                  /* +0xc8 picture height */
    int charm;                      /* +0xcc */
    int strong;                     /* +0xd0 */
    int brains;                     /* +0xd4 */
    int blood_max;                  /* +0xd8 */
    int dear;                       /* +0xdc */
    int mood_per_sec;               /* +0xe0 */
    int blood_per_sec;              /* +0xe4 */
    int picture_id;                 /* +0xe8 (name guessed) */
    QPixmap picture;                /* +0xec */
};

#endif
