/*
 * prov_u11to12.h: provisional declarations, for unit u11to12 (ressave.cpp,
 * ressbinfile.cpp, backpack.cpp), of classes, functions and globals that
 * belong to other units. Sizes are the vendor's; data members are padding
 * except the ones this unit's code uses, which sit at the vendor's offsets.
 */
#ifndef PROV_U11TO12_H
#define PROV_U11TO12_H

#include <qobject.h>
#include <qwidget.h>

/* size 616 (moc: T_smart_role : QObject | timerOutDone()). The pet. */
class T_smart_role : public QObject
{
public:
    void charm_add(int n);
    void intelligence_add(int n);
    void force_add(int n);
    void friendly_add(int n);
    void energy_add(int n);
    void money_add(int n);
    void experience_add(int n);
    void temper_add(int n);
    void cleanness_add(int n);
    void hunger_add(int n);
private:
    char pad0_[0x30 - sizeof(QObject)];
public:
    int pet_id;                     /* +0x30 1 chicken, 2 pig, 3 orangutan */
private:
    char pad1_[0xf0 - 0x34];
public:                             /* names as in petrole.h */
    int energy;                     /* +0xf0 */
    int force;                      /* +0xf4 */
    int intelligence;               /* +0xf8 */
    int charm;                      /* +0xfc */
    int experience;                 /* +0x100 */
    int grade;                      /* +0x104 */
    int grade_max;                  /* +0x108 */
    int val_10c;                    /* +0x10c */
    int money;                      /* +0x110 */
    int val_114;                    /* +0x114 */
    int val_118;                    /* +0x118 */
    int val_11c;                    /* +0x11c */
    int val_120;                    /* +0x120 */
    int hunger;                     /* +0x124 */
    int thirst;                     /* +0x128 */
    int cleanness;                  /* +0x12c */
    int temper;                     /* +0x130 */
    int friendly;                   /* +0x134 */
    int health;                     /* +0x138 */
    int energy_max;                 /* +0x13c */
    int hunger_max;                 /* +0x140 */
private:
    char pad2_[0x1a8 - 0x144];
public:
    int potential;                  /* +0x1a8 points to distribute */
private:
    char pad2b_[0x1bc - 0x1ac];
public:
    char *walk_pic[4][4];           /* +0x1bc [dir][frame] file names */
private:
    char pad3_[616 - 0x1fc];
};

extern T_smart_role *pet;

class ResPack;
extern ResPack *res_pack;

/* the shop (unit u10) */
extern int shop_ress_class;

/* the home (size unknown here) */
class Back_DepositArea;
class DecorateObject;
class T_room : public QWidget
{
public:
    void decoration_replace(Back_DepositArea *area, DecorateObject *deco);
    QPixmap get_screenshot(int x, int y, DecorateObject *a, DecorateObject *b);
};

/* the map screen */
class QScreenWindows : public QWidget
{
public:
    void GoHome();
};

/* size 192 (moc: T_pet_status : QWidget) */
class T_pet_status : public QWidget
{
public:
    T_pet_status(QScreenWindows *screen);
    QPixmap getPetPortrail();
private:
    char pad_[192 - sizeof(QWidget)];
};

/* size 188 (moc: T_pet_status_shape : QWidget) */
class T_pet_status_shape : public QWidget
{
public:
    T_pet_status_shape();
private:
    char pad_[188 - sizeof(QWidget)];
};

void help_show(char *topic);

#endif
