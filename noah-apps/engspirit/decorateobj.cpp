/*
 * decorateobj.cpp: DecorateObject (vendor TU 0x49ffa0..0x4a10a0).
 *
 * Functions marked "unreferenced" have no vendor .dynsym entry; their names
 * are guessed.
 */
#include <iostream>

#include "decorateobj.h"
#include <qlist.h>      /* the vendor TU emitted QGList::count() (its .pdr, notes 17) */

using namespace std;

DecorateObject::DecorateObject()
{
    x_coordinate = 0;
    y_coordinate = 0;
    position = 0;
    callback = 0;
    moved = 0;
    put_width = 0;
    put_length = 0;
    penetration = 0;
    cleanness = 0;
    blood_per_sec = 0;
    mood_per_sec = 0;
    function = 0;
    function_add_mood = 0;
    function_add_dear = 0;
    picture_id = 0;
    room = 1;
}

void DecorateObject::setCoordinate(int x, int y)
{
    x_coordinate = x;
    y_coordinate = y;
}

int DecorateObject::get_x_Coordinate()
{
    return x_coordinate;
}

int DecorateObject::get_y_Coordinate()
{
    return y_coordinate;
}

void DecorateObject::setPosition(int position)
{
    this->position = position;
}

int DecorateObject::getPosition()
{
    return position;
}

void DecorateObject::setCallback(int callback)
{
    this->callback = callback;
}

int DecorateObject::getCallback() const
{
    return callback;
}

void DecorateObject::setMoved(int moved)
{
    this->moved = moved;
}

int DecorateObject::getMoved() const
{
    return moved;
}

/* unreferenced */
void DecorateObject::set_put_Length(int length)
{
    put_length = length;
}

void DecorateObject::set_put_Length()
{
    put_length = picture.size().width();
}

int DecorateObject::get_putLength() const
{
    return put_length;
}

void DecorateObject::set_put_Width()
{
    put_width = picture.size().height();
}

/* unreferenced */
void DecorateObject::set_put_Width(int width)
{
    put_width = width;
}

int DecorateObject::get_putWidth() const
{
    return put_width;
}

void DecorateObject::setPenetration(int penetration)
{
    this->penetration = penetration;
}

int DecorateObject::getPenetration() const
{
    return penetration;
}

void DecorateObject::setCleanness(int cleanness)
{
    this->cleanness = cleanness;
}

int DecorateObject::getCleanness() const
{
    return cleanness;
}

void DecorateObject::setBloodPerSec(int n)
{
    blood_per_sec = n;
}

int DecorateObject::getBloodPerSec() const
{
    return blood_per_sec;
}

void DecorateObject::setMoodPerSec(int n)
{
    mood_per_sec = n;
}

int DecorateObject::getMoodPerSec() const
{
    return mood_per_sec;
}

void DecorateObject::setFunction(int function)
{
    this->function = function;
}

int DecorateObject::getFunction() const
{
    return function;
}

void DecorateObject::setFunctionaddmood(int n)
{
    function_add_mood = n;
}

int DecorateObject::getFunctionaddmood() const
{
    return function_add_mood;
}

void DecorateObject::setFunctionadddear(int n)
{
    function_add_dear = n;
}

DecorateObject::~DecorateObject()
{
}

void DecorateObject::setRoom(int room)
{
    switch (room) {
    case 0:
        this->room = 0;
        break;
    case 1:
        this->room = 1;
        break;
    case 2:
        this->room = 2;
        break;
    default:
        cout << "房间范围 0~2 :" << room << " error" << endl;
        break;
    }
}

/* unreferenced */
void DecorateObject::setPicture(QString file)
{
    /* An empty "then" branch: the vendor's code tests the saved load()
     * result after the temporary path is destroyed ("!" would be
     * evaluated before). */
    if (picture.load("/mnt/Data/pe/icons/ress/images/" + file)) {
    } else {
        cout << " 图片装载失败 " << endl;
    }
}

int DecorateObject::getFunctionadddear() const
{
    return function_add_dear;
}

void DecorateObject::setPicture(QPixmap picture)
{
    this->picture = picture;
}

void DecorateObject::setPicture_ID(int id)
{
    picture_id = id;
}

int DecorateObject::getPicture_ID() const
{
    return picture_id;
}

int DecorateObject::getRoom()
{
    return room;
}
QPixmap DecorateObject::getPicture() const
{
    return picture;
}
