/*
 * prov_u10.h: declarations from other units used by the shop (shop.cpp,
 * unit u10). Vendor sizes and signatures; data members are padding except
 * the fields the shop uses.
 */
#ifndef PROV_U10_H
#define PROV_U10_H

#include <qobject.h>
#include <qwidget.h>
#include <qpixmap.h>
#include <qfont.h>
#include <qcolor.h>
#include <qstring.h>
#include <list>

class ConsumeObject;
class DecorateObject;
class EquipmentObject;
class PetPrimp;
class MissionRes;
class ResPack;

/* size 232 (moc: myTextView : QWidget; signals text_end(), scroll_end()) */
class myTextView : public QWidget
{
public:
    myTextView(QWidget *parent, QPixmap back, bool b, QString text, int x, int y, int w,
               int h, bool b2, QFont font, QColor color);
private:
    char pad_[232 - sizeof(QWidget)];
};

/* size 616 (moc: T_smart_role : QObject). The pet. */
class T_smart_role : public QObject
{
public:
    void money_set(int n);
private:
    char pad0_[0xf0 - sizeof(QObject)];
public:
    int energy;                     /* +0xf0 */
    int force;                      /* +0xf4 */
    int intelligence;               /* +0xf8 */
    int charm;                      /* +0xfc */
    int experience;                 /* +0x100 */
    int grade;                      /* +0x104 */
private:
    char pad1_[0x110 - 0x108];
public:
    int money;                      /* +0x110 */
private:
    char pad2_[0x124 - 0x114];
public:
    int hunger;                     /* +0x124 */
    int thirst;                     /* +0x128 */
    int cleanness;                  /* +0x12c */
    int temper;                     /* +0x130 */
    int friendly;                   /* +0x134 */
private:
    char pad3_[0x1bc - 0x138];
public:
    char *walk_pic[4][4];           /* +0x1bc [dir][frame] */
private:
    char pad4_[616 - 0x1fc];
};

/* size 0x68 (104); ressave.h (unit u11to12) has the real declaration. */
class ResSave : public QObject
{
public:
    std::list<ConsumeObject *> *getConsumeSave();
    std::list<DecorateObject *> *getDecorateSave();
    std::list<EquipmentObject *> *getEquipmentSave();
    std::list<PetPrimp *> *getPrimpSave();
    std::list<MissionRes *> *getMissSave();
    int ress_lessen(int id);
    int ress_add(int id, int num, int from_shop);
private:
    char pad_[104 - sizeof(QObject)];
};

/* size 1224; room.h (unit of T_room) has the real declaration. */
class T_room : public QWidget
{
public:
    static QPixmap get_screenshot_extra(int w, int h, DecorateObject *obj);
private:
    char pad_[1224 - sizeof(QWidget)];
};

extern T_smart_role *pet;
extern ResPack *res_pack;
extern ResSave *reSave;
extern int shop_ress_class;         /* .data 0x722860 (initial value 10), a later TU */

#endif
