/*
 * resbase.cpp: ResBase, the base of the shop/pack items (vendor TU
 * 0x49e0a0..0x49f770). The accessors calling nothing come first, then the
 * TU's <iostream> static initialiser (0x49e600), then the image / name /
 * class functions, destructor and constructor.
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
#include <qlist.h>      /* the vendor TU emitted QGList::count() (its .pdr, notes 17) */

using namespace std;

int ResBase::getClass()
{
    return res_class;
}

void ResBase::setID(int id)
{
    this->id = id;
}

int ResBase::getID() const
{
    return id;
}

void ResBase::setrName(const char *name)
{
    strcpy(r_name, name);
}

void ResBase::setWidth()
{
    width = image.size().width();
}

/* Not referenced by the vendor. */
int ResBase::getWidth()
{
    return width;
}

void ResBase::setHeight()
{
    height = image.size().height();
}

/* Not referenced by the vendor. */
int ResBase::getHeight()
{
    return height;
}

void ResBase::setMoney(int money)
{
    this->money = money;
}

QString ResBase::getName() const
{
    return name;
}

int ResBase::getMoney() const
{
    return money;
}

void ResBase::setGrade(int grade)
{
    this->grade = grade;
}

int ResBase::getGrade() const
{
    return grade;
}

void ResBase::setMax(int max)
{
    this->max = max;
}

int ResBase::getMax() const
{
    return max;
}

void ResBase::setImage_ID(int id)
{
    image_id = id;
}

int ResBase::getImage_ID() const
{
    return image_id;
}

void ResBase::setVerdict(int verdict)
{
    this->verdict = verdict;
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

int ResBase::getVerdict() const
{
    return verdict;
}

void ResBase::setNum(int num)
{
    this->num = num;
}

int ResBase::getNum() const
{
    return num;
}

void ResBase::setInShop(int in_shop)
{
    this->in_shop = in_shop;
}

void ResBase::setName()
{
    QTextCodec *codec = qApp->defaultCodec();
    name = codec->toUnicode(r_name);
}

ResBase::~ResBase()
{
}

int ResBase::getInShop() const
{
    return in_shop;
}

void ResBase::setCanTrade(int can_trade)
{
    this->can_trade = can_trade;
}

int ResBase::getCanTrade() const
{
    return can_trade;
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

void ResBase::setrDepict(const char *depict)
{
    strcpy(r_depict, depict);
}

void ResBase::setDepict()
{
    QTextCodec *codec = qApp->defaultCodec();
    depict = codec->toUnicode(r_depict);
}

QString ResBase::getDepict() const
{
    return depict;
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

void ResBase::setImage(QPixmap image)
{
    this->image = image;
}
QPixmap ResBase::getImage() const
{
    return image;
}
