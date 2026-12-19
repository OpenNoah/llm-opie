/*
 * decorateobj.cpp: DecorateObject (vendor TU 0x4a085c..0x4a1784), followed
 * by EquipmentObject's int accessors (the vendor kept them in this TU).
 *
 * Functions marked "unreferenced" have no vendor .dynsym entry; their names
 * are guessed.
 */
#include <iostream>

#include "decorateobj.h"
#include "equipobj.h"

using namespace std;

QPixmap DecorateObject::getPicture() const
{
    return picture;
}

void DecorateObject::setPicture(QPixmap picture)
{
    this->picture = picture;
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

DecorateObject::~DecorateObject()
{
}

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

/* unreferenced */
void EquipmentObject::setCoordinate(int x, int y)
{
    x_coordinate = x;
    y_coordinate = y;
}

/* unreferenced */
int EquipmentObject::get_x_Coordinate()
{
    return x_coordinate;
}

/* unreferenced */
int EquipmentObject::get_y_Coordinate()
{
    return y_coordinate;
}

/* unreferenced */
void EquipmentObject::set_put_Length()
{
    put_length = picture.size().width();
}

/* unreferenced */
int EquipmentObject::get_putLength()
{
    return put_length;
}

/* unreferenced */
void EquipmentObject::set_put_Width()
{
    put_width = picture.size().height();
}

/* unreferenced */
int EquipmentObject::get_putWidth()
{
    return put_width;
}

void EquipmentObject::setCharm(int charm)
{
    this->charm = charm;
}

int EquipmentObject::getCharm()
{
    return charm;
}

void EquipmentObject::setStrong(int strong)
{
    this->strong = strong;
}

int EquipmentObject::getStrong()
{
    return strong;
}

void EquipmentObject::setBrains(int brains)
{
    this->brains = brains;
}

int EquipmentObject::getBrains()
{
    return brains;
}

void EquipmentObject::setBloodMax(int n)
{
    blood_max = n;
}

int EquipmentObject::getBloodMax()
{
    return blood_max;
}

void EquipmentObject::setDear(int dear)
{
    this->dear = dear;
}

int EquipmentObject::getDear()
{
    return dear;
}

void EquipmentObject::setMoodPerSec(int n)
{
    mood_per_sec = n;
}

int EquipmentObject::getMoodPerSec()
{
    return mood_per_sec;
}

void EquipmentObject::setBloodPerSec(int n)
{
    blood_per_sec = n;
}

int EquipmentObject::getBloodPerSec()
{
    return blood_per_sec;
}

/* unreferenced */
void EquipmentObject::setPicture_ID(int id)
{
    picture_id = id;
}

/* unreferenced */
int EquipmentObject::getPicture_ID()
{
    return picture_id;
}
