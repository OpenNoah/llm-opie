/*
 * decorateobj.h: DecorateObject, a room decoration (furniture) item.
 * Size 268.
 *
 * Its int accessors (setCoordinate .. getRoom) are at the end of
 * consumeobj.cpp's TU (vendor layout); the picture accessors, setRoom, the
 * destructor and the constructor are decorateobj.cpp.
 */
#ifndef DECORATEOBJ_H
#define DECORATEOBJ_H

#include "resbase.h"

/* size 268 */
class DecorateObject : public ResBase
{
public:
    DecorateObject();
    ~DecorateObject();

    /* consumeobj.cpp */
    void setCoordinate(int x, int y);
    int get_x_Coordinate();
    int get_y_Coordinate();
    void setPosition(int position);
    int getPosition();
    void setCallback(int callback);
    int getCallback() const;
    void setMoved(int moved);
    int getMoved() const;
    void set_put_Length(int length);    /* unreferenced (not in .dynsym) */
    void set_put_Length();
    int get_putLength() const;
    void set_put_Width(int width);      /* unreferenced (not in .dynsym) */
    void set_put_Width();
    int get_putWidth() const;
    void setPenetration(int penetration);
    int getPenetration() const;
    void setCleanness(int cleanness);
    int getCleanness() const;
    void setBloodPerSec(int n);
    int getBloodPerSec() const;
    void setMoodPerSec(int n);
    int getMoodPerSec() const;
    void setFunction(int function);
    int getFunction() const;
    void setFunctionaddmood(int n);
    int getFunctionaddmood() const;
    void setFunctionadddear(int n);
    int getFunctionadddear() const;
    void setPicture_ID(int id);
    int getPicture_ID() const;
    int getRoom();

    /* decorateobj.cpp */
    QPixmap getPicture() const;
    void setPicture(QPixmap picture);
    void setPicture(QString file);      /* unreferenced (not in .dynsym) */
    void setRoom(int room);

public:   /* data members are public: T_room and compFunction read them directly */
    int x_coordinate;               /* +0xbc */
    int y_coordinate;               /* +0xc0 */
    int position;                   /* +0xc4 */
    int callback;                   /* +0xc8 */
    int moved;                      /* +0xcc */
    int put_length;                 /* +0xd0 picture width */
    int put_width;                  /* +0xd4 picture height */
    int penetration;                /* +0xd8 */
    int cleanness;                  /* +0xdc */
    int blood_per_sec;              /* +0xe0 */
    int mood_per_sec;               /* +0xe4 */
    int function;                   /* +0xe8 */
    int function_add_mood;          /* +0xec */
    int function_add_dear;          /* +0xf0 */
    int picture_id;                 /* +0xf4 */
    int room;                       /* +0xf8 0..2 */
    QPixmap picture;                /* +0xfc */
};

#endif
