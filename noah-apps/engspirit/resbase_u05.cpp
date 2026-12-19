/*
 * resbase_u05.cpp: the ResBase TU proper (vendor 0x49e770..0x49fa8c):
 * ResBase's image / name / class functions, destructor and constructor,
 * followed by some of ConsumeObject's accessors (the vendor kept them in this
 * TU).
 *
 * ResBase's small accessors (getClass .. getCanTrade, vendor 0x49e0a0..
 * 0x49e600) are in resbase.cpp (unit u04). In the vendor binary they sit
 * before the previous TU's static initialiser (0x49e600..0x49e770), i.e. at
 * the end of the respack TU; this file starts the next TU. (This file is
 * separate from resbase.cpp only because two units were written in parallel;
 * it can be appended to it.)
 *
 * Functions marked "unreferenced" are never called; the vendor's executable
 * has no .dynsym entry for them (only GOT-referenced symbols are exported), so
 * their names are guessed from the neighbouring accessors.
 *
 * Vendor quirks kept:
 * - setClass() accepts 0..10 but its error message says "0~8".
 */
#include <qapplication.h>
#include <qtextcodec.h>
#include <iostream>
#include <string.h>

#include "resbase.h"
#include "consumeobj.h"

using namespace std;

QPixmap ResBase::getImage() const
{
    return image;
}

void ResBase::setImage(QPixmap image)
{
    this->image = image;
}

/* unreferenced */
void ResBase::setImage(QString file)
{
    /* An empty "then" branch: the vendor's code tests the saved load()
     * result after the temporary path is destroyed ("!" would be
     * evaluated before). */
    if (image.load("/mnt/Data/pe/icons/ress/images/" + file)) {
    } else {
        cout << " 图片装载失败 " << endl;
    }
}

QString ResBase::getDepict() const
{
    return depict;
}

QString ResBase::getName() const
{
    return name;
}

void ResBase::setDepict()
{
    QTextCodec *codec = qApp->defaultCodec();
    depict = codec->toUnicode(r_depict);
}

void ResBase::setName()
{
    QTextCodec *codec = qApp->defaultCodec();
    name = codec->toUnicode(r_name);
}

void ResBase::setrDepict(const char *depict)
{
    strcpy(r_depict, depict);
}

void ResBase::setrName(const char *name)
{
    strcpy(r_name, name);
}

void ResBase::setClass(int res_class)
{
    switch (res_class) {
    case 0:
        this->res_class = 0;
        break;
    case 1:
        this->res_class = 1;
        break;
    case 2:
        this->res_class = 2;
        break;
    case 3:
        this->res_class = 3;
        break;
    case 4:
        this->res_class = 4;
        break;
    case 5:
        this->res_class = 5;
        break;
    case 6:
        this->res_class = 6;
        break;
    case 7:
        this->res_class = 7;
        break;
    case 8:
        this->res_class = 8;
        break;
    case 9:
        this->res_class = 9;
        break;
    case 10:
        this->res_class = 10;
        break;
    default:
        /* Vendor quirk: the message says 0~8, the switch takes 0..10. */
        cout << "物品范围 0~8 :" << res_class << " error" << endl;
        break;
    }
}

ResBase::~ResBase()
{
}

ResBase::ResBase()
{
    QTextCodec *codec = qApp->defaultCodec();

    res_class = 10;
    id = 0;
    in_shop = 0;
    can_trade = 0;
    verdict = 0;
    num = 0;
    width = 0;
    height = 0;
    money = 0;
    grade = 0;
    max = 0;
    image_id = 0;
    strncpy(r_name, "0", 16);
    strncpy(r_depict, "0", 64);
    name = "";
    depict = codec->toUnicode("......");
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
int ConsumeObject::get_x_Coordinate()
{
    return x_coordinate;
}

/* unreferenced */
int ConsumeObject::get_y_Coordinate()
{
    return y_coordinate;
}
