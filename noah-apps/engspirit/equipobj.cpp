/*
 * equipobj.cpp: EquipmentObject (vendor TU 0x4a10a0..0x4a1db0).
 *
 * Functions marked "unreferenced" have no vendor .dynsym entry; their names
 * are guessed.
 */
#include <iostream>

#include "equipobj.h"

using namespace std;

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

EquipmentObject::EquipmentObject()
{
    x_coordinate = 0;
    y_coordinate = 0;
    put_length = 0;
    put_width = 0;
    charm = 0;
    strong = 0;
    brains = 0;
    blood_max = 0;
    dear = 0;
    mood_per_sec = 0;
    blood_per_sec = 0;
    picture_id = 0;
}

EquipmentObject::~EquipmentObject()
{
}

/* unreferenced */
void EquipmentObject::setPicture(QString file)
{
    /* An empty "then" branch: the vendor's code tests the saved load()
     * result after the temporary path is destroyed ("!" would be
     * evaluated before). */
    if (picture.load("/mnt/Data/pe/icons/equipment/" + file)) {
    } else {
        cout << " 装备图片装载失败 " << endl;
    }
}
/* unreferenced */
QPixmap EquipmentObject::getPicture() const
{
    return picture;
}
