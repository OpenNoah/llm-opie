/*
 * consumeobj.cpp: ConsumeObject (vendor TU 0x49f770..0x49ffa0).
 *
 * Functions marked "unreferenced" have no vendor .dynsym entry; their names
 * are guessed.
 *
 * Vendor quirks kept:
 * - setAddwhat(0) is rejected ("0~8" in the message, but 1..10 accepted).
 */
#include <iostream>

#include "consumeobj.h"

using namespace std;

ConsumeObject::ConsumeObject()
{
    x_coordinate = 0;
    y_coordinate = 0;
    addwhat = 2;
    efficacy = 0;
    moods = 0;
}

int ConsumeObject::getAddwhat()
{
    return addwhat;
}

void ConsumeObject::setEfficacy(int efficacy)
{
    this->efficacy = efficacy;
}

int ConsumeObject::getEfficacy()
{
    return efficacy;
}

void ConsumeObject::setMoods(int moods)
{
    this->moods = moods;
}

ConsumeObject::~ConsumeObject()
{
}

int ConsumeObject::getMoods()
{
    return moods;
}

/* unreferenced */
void ConsumeObject::setCoordinate(int x, int y)
{
    x_coordinate = x;
    y_coordinate = y;
}

/* unreferenced */
int ConsumeObject::get_y_Coordinate()
{
    return y_coordinate;
}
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

/* unreferenced */
int ConsumeObject::get_x_Coordinate()
{
    return x_coordinate;
}
