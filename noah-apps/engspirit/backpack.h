/*
 * backpack.h: the pet's backpack window (宠物背包) and its parts
 * (backpack.cpp, vendor TU 0x4f7860..0x51e0e0).
 *
 *   Back_Variety      the full-screen window (exe_ResBackpack creates it)
 *   Back_ButtonArea   the three kind tabs (consume / decorate / equip)
 *   Back_DepositArea  the 3x3 item grid, its paging and the "use" dialogs
 *   backMessageBox    the message / confirmation box with up to 3 buttons
 *
 * Member names are ours unless a vendor string names them.
 */
#ifndef BACKPACK_H
#define BACKPACK_H

#include <iostream>     /* the vendor header includes it: its moc TU has the
                           ios_base::Init static-init pair */
#include <qwidget.h>
#include <qpixmap.h>
#include <qstring.h>
#include <list>
#include "nmqwidget.h"

class QMouseEvent;
class QPaintEvent;
class QKeyEvent;
class DecorateObject;
class ConsumeObject;
class EquipmentObject;
class PetPrimp;
class MissionRes;
class T_room;
class QScreenWindows;
class T_pet_status;
class myButton;

/* size 0x15c (348) */
class Back_ButtonArea : public QWidget
{
    Q_OBJECT
public:
    Back_ButtonArea(DecorateObject *deco, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~Back_ButtonArea();
    void Init_button_picture();
    void Init_affix_button();

protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);

public slots:
    void list_buttShow(int n);
    void list_butt_show(int n);

signals:
    void clack_button(int n);

public:
    DecorateObject *deco;           /* +0x9c replace mode: the piece to replace */
    int consume_down;               /* +0xa0 tab pressed states */
    int decorate_down;              /* +0xa4 */
    int equip_down;                 /* +0xa8 */
    int list_show;                  /* +0xac */
    int press_x;                    /* +0xb0 */
    int press_y;                    /* +0xb4 */
    QPixmap backdrop;               /* +0xb8 */
    QPixmap *buffer;                /* +0xc8 */
    QPixmap consume_heng_up;        /* +0xcc */
    QPixmap decorate_heng_up;       /* +0xdc */
    QPixmap equip_heng_up;          /* +0xec */
    QPixmap consume_heng_down;      /* +0xfc */
    QPixmap decorate_heng_down;     /* +0x10c */
    QPixmap equip_heng_down;        /* +0x11c */
    QPixmap button_s2;              /* +0x12c */
    QPixmap button_s1;              /* +0x13c */
    QPixmap button_s3;              /* +0x14c */
};

/* size 0x3ac (940) */
class Back_DepositArea : public QWidget
{
    Q_OBJECT
public:
    Back_DepositArea(T_room *room, DecorateObject *deco, int res_class,
                     QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~Back_DepositArea();
    int getMoney();
    int getResClass();
    void class_DataNull();
    void Init_DepoData();
    void Init_depo_list();
    void Init_depo_button();
    void Init_depo_picture();
    void clack_depo_down();
    void clack_depo_up();
    std::list<void *> *depoFiltrate_list(int res_class, std::list<void *> *list);
    void to_depoList();
    void keyReleaseEvent(int key);
    std::list<void *> *depoDecorate_list(DecorateObject *deco, std::list<void *> *list);
    DecorateObject *obj_dataCopy(DecorateObject *dst, DecorateObject *src);
    void depo_Bale();

protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);

public slots:
    void list_depoShow(int n);
    void depo_resUse();
    void depo_buttShow(int n);
    void ress_use_error(int ok, int keep, DecorateObject *floor);
    void depo_ress_add(int id);
    void depo_ress_reduce(int id);
    void depo_ress_use();
    void use_box_show();
    void decorate_box_show();
    void depo_error_show();
    void depo_food_show();
    void depo_food_full();
    void depo_food_veryfull();
    void go_home_error();

signals:
    void ress_depUse();
    void list_useShow(int n);
    void clack_dbutton(int n);
    void menu_button_hide(int n);
    void arms_show();
    void ress_add_decorat(Back_DepositArea *area, DecorateObject *deco);
    void depo_gohome();

public:
    T_room *room;                   /* +0x9c */
    DecorateObject *deco;           /* +0xa0 replace mode: the piece to replace */
    ConsumeObject *consume_data[9];     /* +0xa4 the 9 cells of the page */
    DecorateObject *decorate_data[9];   /* +0xc8 */
    EquipmentObject *equip_data[9];     /* +0xec */
    PetPrimp *primp_data[9];            /* +0x110 */
    MissionRes *miss_data[9];           /* +0x134 */
    ConsumeObject *consume_null;    /* +0x158 empty-cell placeholders */
    DecorateObject *decorate_null;  /* +0x15c */
    EquipmentObject *equip_null;    /* +0x160 */
    PetPrimp *primp_null;           /* +0x164 */
    MissionRes *miss_null;          /* +0x168 */
    DecorateObject *new_deco;       /* +0x16c */
    std::list<void *> *depo_list;   /* +0x170 the items of the current kind */
    std::list<void *> *page_list;   /* +0x174 */
    std::list<void *> *filter_list; /* +0x178 */
    int depo_cell;                  /* +0x17c selected cell 1..9 (0 none) */
    int res_class;                  /* +0x180 */
    int depo_count;                 /* +0x184 */
    int depo_rows;                  /* +0x188 */
    int money;                      /* +0x18c */
    int ress_id;                    /* +0x190 */
    int butt_show;                  /* +0x194 */
    int butt_down;                  /* +0x198 */
    int press_x;                    /* +0x19c */
    int press_y;                    /* +0x1a0 */
    int left_down;                  /* +0x1a4 page buttons pressed */
    int right_down;                 /* +0x1a8 */
    int food_down;                  /* +0x1ac sub-kind buttons pressed */
    int cleanliness_down;           /* +0x1b0 */
    int teshu_down;                 /* +0x1b4 */
    int amusement_down;             /* +0x1b8 */
    int headdress_down;             /* +0x1bc */
    int fitment_down;               /* +0x1c0 */
    int furniture_down;             /* +0x1c4 */
    int arms_down;                  /* +0x1c8 */
    int nurse_down;                 /* +0x1cc */
    int trump_down;                 /* +0x1d0 */
    QPixmap backdrop;               /* +0x1d4 */
    QPixmap *buffer;                /* +0x1e4 */
    QPixmap box;                    /* +0x1e8 */
    QPixmap box_error;              /* +0x1f8 message-box picture */
    QPixmap box_error_save;         /* +0x208 */
    QPixmap error_pix;              /* +0x218 */
    QPixmap food_full;              /* +0x228 */
    QPixmap food_veryfull;          /* +0x238 */
    QPixmap pix_248;                /* +0x248 */
    QPixmap pix_258;                /* +0x258 */
    QPixmap backdrop_zx;            /* +0x268 */
    QPixmap backdrop_zx_save;       /* +0x278 */
    QPixmap left_up;                /* +0x288 */
    QPixmap left_down_pix;          /* +0x298 */
    QPixmap right_up;               /* +0x2a8 */
    QPixmap right_down_pix;         /* +0x2b8 */
    QPixmap button_s2;              /* +0x2c8 */
    QPixmap food_down_pix;          /* +0x2d8 */
    QPixmap cleanliness_down_pix;   /* +0x2e8 */
    QPixmap teshu_down_pix;         /* +0x2f8 */
    QPixmap button_s1;              /* +0x308 */
    QPixmap amusement_down_pix;     /* +0x318 */
    QPixmap headdress_down_pix;     /* +0x328 */
    QPixmap fitment_down_pix;       /* +0x338 */
    QPixmap furniture_down_pix;     /* +0x348 */
    QPixmap button_s3;              /* +0x358 */
    QPixmap arms_down_pix;          /* +0x368 */
    QPixmap nurse_down_pix;         /* +0x378 */
    QPixmap trump_down_pix;         /* +0x388 */
    QPixmap box_pix;                /* +0x398 dialog picture */
    QPixmap *box_buffer;            /* +0x3a8 */
};

/* size 0x1c0 (448) */
class Back_Variety : public NMQWidget
{
    Q_OBJECT
public:
    Back_Variety(T_room *room, DecorateObject *deco, int res_class, QScreenWindows *screen,
                 QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~Back_Variety();
    void Init_picture();
    void affix_button();

protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
    void keyReleaseEvent(QKeyEvent *e);

public slots:
    void close_varDemo();
    void arms_varShow();
    void back_ress_add();
    void arms_box_show(int id);
    void variety_go_home();

signals:
    void close_demo();
    void arms_show(int id);
    void pack_ress_add(int id);

public:
    T_room *room;                   /* +0xc8 */
    DecorateObject *deco;           /* +0xcc */
    QScreenWindows *screen;         /* +0xd0 */
    T_pet_status *status;           /* +0xd4 */
    Back_ButtonArea *button_area;   /* +0xd8 */
    Back_DepositArea *depo_area;    /* +0xdc */
    EquipmentObject *equip;         /* +0xe0 */
    PetPrimp *primp;                /* +0xe4 */
    int var_e8;                     /* +0xe8 */
    int arms_id;                    /* +0xec */
    int press_x;                    /* +0xf0 */
    int press_y;                    /* +0xf4 */
    int close_down;                 /* +0xf8 */
    int help_down;                  /* +0xfc */
    int fettle_down;                /* +0x100 */
    int configuration_down;         /* +0x104 */
    QString str_108;                /* +0x108 */
    QPixmap backdrop;               /* +0x10c */
    QPixmap *buffer;                /* +0x11c */
    QPixmap infor;                  /* +0x120 */
    QPixmap infor_save;             /* +0x130 */
    QPixmap close_up;               /* +0x140 */
    QPixmap close_down_pix;         /* +0x150 */
    QPixmap hellp_up;               /* +0x160 */
    QPixmap hellp_down;             /* +0x170 */
    QPixmap fettle_up;              /* +0x180 */
    QPixmap fettle_down_pix;        /* +0x190 */
    QPixmap configuration_up;       /* +0x1a0 */
    QPixmap configuration_down_pix; /* +0x1b0 */
};

/* size 0x120 (288) */
class backMessageBox : public NMQWidget
{
    Q_OBJECT
public:
    backMessageBox(bool modal, int x, int y, int w, int h, QPixmap backdrop,
                   QPixmap pix1, int pix2_x, int pix2_y, QPixmap pix2,
                   int pix3_x, int pix3_y, QPixmap pix3,
                   int b0_x, int b0_y, int b0_w, int b0_h, const char *b0_up, const char *b0_down,
                   int b1_x, int b1_y, int b1_w, int b1_h, const char *b1_up, const char *b1_down,
                   int b2_x, int b2_y, int b2_w, int b2_h, const char *b2_up, const char *b2_down,
                   bool popup);
    ~backMessageBox();

protected:
    void paintEvent(QPaintEvent *e);

public slots:
    void button_0_click_emit();
    void button_1_click_emit();
    void button_2_click_emit();
    void delete_all_win();

signals:
    void button_0_clicked();
    void button_1_clicked();
    void button_2_clicked();

public:
    bool modal;                     /* +0xc6 */
    int pix2_x;                     /* +0xc8 */
    int pix2_y;                     /* +0xcc */
    int pix3_x;                     /* +0xd0 */
    int pix3_y;                     /* +0xd4 */
    int has_button0;                /* +0xd8 */
    int has_button1;                /* +0xdc */
    int has_button2;                /* +0xe0 */
    QPixmap pix1;                   /* +0xe4 */
    QPixmap pix2;                   /* +0xf4 */
    QPixmap pix3;                   /* +0x104 */
    myButton *button0;              /* +0x114 */
    myButton *button1;              /* +0x118 */
    myButton *button2;              /* +0x11c */
};

void exe_ResBackpack(T_room *room, DecorateObject *deco, int res_class, QScreenWindows *screen);

#endif
