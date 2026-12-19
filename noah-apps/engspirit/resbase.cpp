/*
 * resbase.cpp: ResBase (vendor TU from 0x49e0a0). This file holds the
 * accessors up to getCanTrade (unit u04); the rest of the TU (getImage ..
 * ResBase's constructor, then ConsumeObject / DecorateObject /
 * EquipmentObject) follows in later units. Function order follows the
 * vendor's addresses.
 */
#include <iostream>

#include "resbase.h"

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
