/*
 * consumeobj.cpp: ConsumeObject (vendor TU 0x49fa8c..0x4a085c), followed by
 * DecorateObject's int accessors (the vendor kept them in this TU).
 *
 * Functions marked "unreferenced" have no vendor .dynsym entry; their names
 * are guessed.
 *
 * Vendor quirks kept:
 * - setAddwhat(0) is rejected ("0~8" in the message, but 1..10 accepted).
 */
#include <iostream>

#include "consumeobj.h"
#include "decorateobj.h"

using namespace std;

void ConsumeObject::setAddwhat(int addwhat)
{
    switch (addwhat) {
    case 1:
        this->addwhat = 1;
        break;
    case 2:
        this->addwhat = 2;
        break;
    case 3:
        this->addwhat = 3;
        break;
    case 4:
        this->addwhat = 4;
        break;
    case 5:
        this->addwhat = 5;
        break;
    case 6:
        this->addwhat = 6;
        break;
    case 7:
        this->addwhat = 7;
        break;
    case 8:
        this->addwhat = 8;
        break;
    case 9:
        this->addwhat = 9;
        break;
    case 10:
        this->addwhat = 10;
        break;
    default:
        /* Vendor quirk: the message says 0~8, the switch takes 1..10. */
        cout << "属性范围 0~8 :" << addwhat << " error" << endl;
        break;
    }
}

ConsumeObject::~ConsumeObject()
{
}

ConsumeObject::ConsumeObject()
{
    x_coordinate = 0;
    y_coordinate = 0;
    addwhat = 2;
    efficacy = 0;
    moods = 0;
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

/* unreferenced */
void DecorateObject::set_put_Width(int width)
{
    put_width = width;
}

void DecorateObject::set_put_Width()
{
    put_width = picture.size().height();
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

int DecorateObject::getFunctionadddear() const
{
    return function_add_dear;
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
