/*
 * prov_u23.h: provisional declarations, for unit u23 (qpianokey.cpp,
 * mybutton.cpp, mypopmenu.cpp, petrole.cpp), of classes and functions that
 * belong to other units. Sizes are the vendor's; data members are padding
 * except the ones u23's code uses, which sit at the vendor's offsets.
 *
 * Not compatible with provisional.h (which has its own myButton and a
 * smaller QPetSoundPlayer): u23's files do not include it.
 */
#ifndef PROV_U23_H
#define PROV_U23_H

#include <qobject.h>
#include <qwidget.h>
#include <qpoint.h>

class QPixmap;

/* Sound helper (all static); its file is not reconstructed yet. */
class QPetSoundPlayer
{
public:
    static void PlaySound(const char *file, bool b);
    static void PlaySound(int n, bool b);
    static void RepeatPlaySound(const char *file, int repeat, bool b);
    static void StopPlay();
};

/* A walking path: pts[0..count-1], cur = the point the pet is at. */
struct _road
{
    QPoint *pts;                    /* +0x00 */
    int count;                      /* +0x04 */
    int cur;                        /* +0x08 */
};

/* pet kind (T_smart_role::T_smart_role(bool, int, T_VOCATION)); values
 * unknown, 3 kinds (pet_property_init_data rows) */
enum T_VOCATION { T_VOCATION_0, T_VOCATION_1, T_VOCATION_2 };

/* walking direction (name and value names unknown) */
enum T_WALK_DIR { WALK_UP, WALK_DOWN, WALK_LEFT, WALK_RIGHT };

/* size 616. The pet. (moc: T_smart_role : QObject | timerOutDone()) */
class T_smart_role : public QObject
{
public:
    T_WALK_DIR walk_get_orientation(int x1, int y1, int x2, int y2);
    QPixmap *walk_get_next_animation_pic(_road *road);
    void set_active(bool b);
    void energy_value_init();
    void hunger_value_init();
    void cleanness_value_init();
    void friendly_value_init();
    void thirst_add(int n);
    /* never called; names unknown (petrole.cpp) */
    void get_pos(int *x, int *y);
    void set_val_17c(int v);
    void set_val_180(int v);
    void set_val_184(int v);
    void set_val_188(int v);
    void set_val_18c(int v);
    int get_val_17c();
    int get_val_180();
    int get_val_184();
    int get_val_188();
    int get_val_18c();

    bool active;                    /* +0x24 */
    char pad_25_[0xd0 - 0x25];
    T_VOCATION kind;                /* +0xd0 row of pet_property_init_data */
    char pad_d4_[0xf0 - 0xd4];
    int energy;                     /* +0xf0 */
    int force;                      /* +0xf4 (energy_value_init: *2) */
    int intelligence;               /* +0xf8 */
    int charm;                      /* +0xfc */
    int pad_100_;
    int grade;                      /* +0x104 */
    char pad_108_[0x124 - 0x108];
    int hunger;                     /* +0x124 */
    int pad_128_;
    int cleanness;                  /* +0x12c */
    int pad_130_;
    int friendly;                   /* +0x134 */
    int pad_138_;
    int energy_max;                 /* +0x13c */
    int hunger_max;                 /* +0x140 */
    int pad_144_;
    int cleanness_max;              /* +0x148 */
    int pad_14c_;
    int friendly_max;               /* +0x150 */
    char pad_154_[0x17c - 0x154];
    int val_17c;                    /* +0x17c..+0x18c: set/read by the five */
    int val_180;                    /*   accessor pairs in petrole.cpp */
    int val_184;
    int val_188;
    int val_18c;
    char pad_190_[0x1b4 - 0x190];
    T_WALK_DIR walk_dir;            /* +0x1b4 */
    int walk_frame;                 /* +0x1b8 0..3 */
    QPixmap *walk_pic[4][4];        /* +0x1bc [dir][frame] */
    char pad_1fc_[0x208 - 0x1fc];
    int pos_x;                      /* +0x208 */
    int pos_y;                      /* +0x20c */
    char pad_210_[616 - 0x210];
};

/* size 168 (moc: T_upgrade_congratulation : QWidget | timerOutDone()) */
class T_upgrade_congratulation : public QWidget
{
public:
protected:
    void mouseReleaseEvent(QMouseEvent *e);
public:
    char pad_99_[0xa4 - 0x99];
    bool can_close;                 /* +0xa4 */
    char pad_a5_[168 - 0xa5];
};

/* size 192 (moc: T_pet_status : QWidget | btn_quit() btn_help() ...) */
class T_pet_status : public QWidget
{
public:
    void btn_quit();
private:
    char pad_[192 - 0x99];
};

/* size 188 (moc: T_pet_status_shape : QWidget | btn_quit() ...) */
class T_pet_status_shape : public QWidget
{
public:
    void btn_quit();
private:
    char pad_[188 - 0x99];
};

#endif
