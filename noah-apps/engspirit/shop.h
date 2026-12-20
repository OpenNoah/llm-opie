/*
 * shop.h: the shop (宠物商店 / 杂货铺; vendor TU 0x4a7430..0x4ef368, moc TU
 * 0x68df00..0x6947a0).
 *
 *   MainShop        the shop counter: the shopkeeper 布鲁诺 and the
 *                   buy / mission / leave menu.
 *   VarietyShop     the shop window: the category buttons (ButtonArea), the
 *                   shop's goods (ShoppingArea), the backpack (DepositArea),
 *                   the item information and the buy / sell buttons.
 *   ButtonArea      the category buttons (consumables, decorations,
 *                   equipment) and their drop-down menus.
 *   ShoppingArea    the list of goods for sale.
 *   DepositArea     the list of items in the backpack.
 *   shopMessageBox  the buy / sell dialog (up to six buttons, item picture,
 *                   amount and price boxes, pet preview).
 *   ShopBox         a number box (amount / price) or a picture box.
 *
 * Field names are guesses unless they follow from the code.
 */
#ifndef SHOP_H
#define SHOP_H

#include <iostream>     /* the vendor header includes it: its moc TU has the
                           ios_base::Init static-init pair */
#include <qwidget.h>
#include <qpixmap.h>
#include <qstring.h>
#include <qfont.h>
#include <qcolor.h>
#include <list>

#include "nmqwidget.h"

class QTimer;
class myButton;
class myTextView;
class GraphScrollBar;
class ConsumeObject;
class DecorateObject;
class EquipmentObject;
class PetPrimp;
class MissionRes;
class ShopBox;
class ButtonArea;
class ShoppingArea;
class DepositArea;
class VarietyShop;
class MainShop;
class shopMessageBox;

/* size 468: the category buttons and their drop-down menus. */
class ButtonArea : public QWidget
{
    Q_OBJECT
public:
    ButtonArea(QWidget *parent, const char *name, WFlags f);
    ~ButtonArea();
    void Init_affix_button();
    void Init_button_picture();
    void drew_buttonText();
    void drew_ressText();
protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
public slots:
    void button_show(int a, int b, int c, QString name, ConsumeObject *consume,
                     DecorateObject *decorate, PetPrimp *primp, EquipmentObject *equip,
                     MissionRes *miss);
    void button_menu_hide();
    void shop_food_Show();
    void shop_depurate_Show();
    void shop_teshu_Show();
    void shop_headdress_Show();
    void shop_disport_Show();
    void shop_fitment_Show();
    void shop_fitmentx_Show();
    void shop_arms_Show();
    void shop_protect_Show();
    void shop_talisman_Show();
signals:
    void clack_button(int n);
private:
    shopMessageBox *menu0;          /* +0x9c */
    shopMessageBox *menu1;          /* +0xa0 */
    shopMessageBox *menu2;          /* +0xa4 */
    ConsumeObject *consume;         /* +0xa8 */
    DecorateObject *decorate;       /* +0xac */
    EquipmentObject *equip;         /* +0xb0 */
    PetPrimp *primp;                /* +0xb4 */
    MissionRes *miss;               /* +0xb8 */
    int info_b;                     /* +0xbc */
    int menu0_shown;                /* +0xc0 */
    int menu1_shown;                /* +0xc4 */
    int menu2_shown;                /* +0xc8 */
    int consume_pressed;                       /* +0xcc */
    int adorn_pressed;                       /* +0xd0 */
    int equip_pressed;                       /* +0xd4 */
    int cat_consume;                       /* +0xd8 */
    int cat_food;                       /* +0xdc */
    int cat_clean;                       /* +0xe0 */
    int cat_special;                       /* +0xe4 */
    int cat_decorate;                       /* +0xe8 */
    int cat_ornament;                       /* +0xec */
    int cat_disport;                       /* +0xf0 */
    int cat_furniture;                       /* +0xf4 */
    int cat_fitment;                       /* +0xf8 */
    int cat_equip;                       /* +0xfc */
    int cat_arms;                      /* +0x100 */
    int cat_protect;                      /* +0x104 */
    int cat_talisman;                      /* +0x108 */
    int info_a;                     /* +0x10c */
    int press_x;                    /* +0x110 */
    int press_y;                    /* +0x114 */
    int info_c;                     /* +0x118 */
    QString info_name;              /* +0x11c */
    QPixmap backdrop;               /* +0x120 */
    QPixmap *buffer;                /* +0x130 */
    QPixmap information;            /* +0x134 */
    QPixmap consume_up;             /* +0x144 */
    QPixmap consume_down;                /* +0x154 */
    QPixmap adorn_up;               /* +0x164 */
    QPixmap adorn_down;                /* +0x174 */
    QPixmap equip_up;               /* +0x184 */
    QPixmap equip_down;             /* +0x194 */
    QPixmap consume_menu;           /* +0x1a4 _consume_menu.png */
    QPixmap decorate_menu;          /* +0x1b4 _decorate_menu.png */
    QPixmap equipment_menu;         /* +0x1c4 _equipment_menu.png */
};

/* size 480: the goods for sale (three rows visible). */
class ShoppingArea : public QWidget
{
    Q_OBJECT
public:
    ShoppingArea(QWidget *parent, const char *name, WFlags f);
    ~ShoppingArea();
    void Init_shop_list();
    void classData_Null(int n);
    void Init_shop_picture();
    void clack_shop_down();
    void to_ShopList();
    void clack_shop_up();
    void shop_Bale();
    std::list<void *> *filtrate_list(int res_class, std::list<void *> *l);
    void bye_decorate_box(int n);
    void bye_box_show(int n);
protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
public slots:
    void list_show(int n);
    void Information_show();
    void Information_hide();
    void shop_show(int a, int b, int c, QString name, ConsumeObject *consume,
                   DecorateObject *decorate, PetPrimp *primp, EquipmentObject *equip,
                   MissionRes *miss);
    void shop_ressBye(int n);
    void shop_infor_stop();
    void shop_ress_bye(int n);
    void scroll_bar_value_changed(int value);
    void keyReleaseEvent(int key);
signals:
    void InforShop_show(int a, int b, int c, QString name, ConsumeObject *consume,
                        DecorateObject *decorate, PetPrimp *primp, EquipmentObject *equip,
                        MissionRes *miss);
    void shop_byeOK(int id, int num);
    void update_Money(int money);
    void shop_byeDefeat();
    void shop_information_stop();
    void shop_menu_hide();
private:
    QTimer *hide_timer;             /* +0x9c */
    GraphScrollBar *scroll_bar;     /* +0xa0 */
    ConsumeObject *consume[3];      /* +0xa4 the visible rows */
    DecorateObject *decorate[3];    /* +0xb0 */
    EquipmentObject *equip[3];      /* +0xbc */
    PetPrimp *primp[3];             /* +0xc8 */
    MissionRes *miss[3];            /* +0xd4 */
    ConsumeObject *null_consume;    /* +0xe0 "empty row" objects */
    DecorateObject *null_decorate;  /* +0xe4 */
    EquipmentObject *null_equip;    /* +0xe8 */
    PetPrimp *null_primp;           /* +0xec */
    MissionRes *null_miss;          /* +0xf0 */
    std::list<void *> *ress_list;   /* +0xf4 */
    std::list<void *> *list_f8;     /* +0xf8 */
    std::list<void *> *list_fc;     /* +0xfc */
    int f_100;                      /* +0x100 */
    int f_104;                      /* +0x104 */
    int info_a;                     /* +0x108 */
    int res_class;                  /* +0x10c */
    int f_110;                      /* +0x110 */
    int press_x;                    /* +0x114 */
    int press_y;                    /* +0x118 */
    int f_11c;                      /* +0x11c */
    int f_120;                      /* +0x120 */
    int f_124;                      /* +0x124 */
    int f_128;                      /* +0x128 */
    int info_b;                     /* +0x12c */
    int f_130;                      /* +0x130 */
    int f_134;                      /* +0x134 */
    int f_138;                      /* +0x138 */
    int f_13c;                      /* +0x13c */
    int f_140;                      /* +0x140 */
    QString info_name;              /* +0x144 */
    QPixmap backdrop;               /* +0x148 */
    QPixmap *buffer;                /* +0x158 */
    QPixmap information;            /* +0x15c */
    QPixmap pix_16c;                /* +0x16c */
    QPixmap pix_17c;                /* +0x17c */
    QPixmap pix_18c;                /* +0x18c */
    QPixmap pix_19c;                /* +0x19c */
    QPixmap pix_1ac;                /* +0x1ac */
    QPixmap pix_1bc;                /* +0x1bc */
    QPixmap choice;                 /* +0x1cc choice_shop.png */
    QTimer *show_timer;             /* +0x1dc */
};

/* size 540: the items in the backpack (nine rows). */
class DepositArea : public QWidget
{
    Q_OBJECT
public:
    DepositArea(QWidget *parent, const char *name, WFlags f);
    ~DepositArea();
    void class_DataNull();
    void Init_depo_list();
    void Init_depo_picture();
    void clack_depo_down();
    void to_depoList();
    void clack_depo_up();
    std::list<void *> *depoFiltrate_list(int res_class, std::list<void *> *l);
    void depo_list_show();
    void depo_Bale();
    void keyReleaseEvent(int key);
    void set_f_1a4(int v);          /* unexported (0x4a791c); name is ours */
protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
public slots:
    void list_depoShow(int n);
    void Depo_show(int a, int b, int c, QString name, ConsumeObject *consume,
                   DecorateObject *decorate, PetPrimp *primp, EquipmentObject *equip,
                   MissionRes *miss);
    void Information_depoShow();
    void Information_depohide();
    void depo_ressBye(int id, int num);
    void depo_ressPlacing(int n);
    void depo_information_stop();
    void scrollBar_value_changed(int value);
signals:
    void InforDepo_show(int a, int b, int c, QString name, ConsumeObject *consume,
                        DecorateObject *decorate, PetPrimp *primp, EquipmentObject *equip,
                        MissionRes *miss);
    void update_Money(int money);
    void close_error();
    void depo_infor_stop();
    void depo_menu_hide();
private:
    QTimer *hide_timer;             /* +0x9c */
    GraphScrollBar *scroll_bar;     /* +0xa0 */
    ConsumeObject *consume[9];      /* +0xa4 */
    DecorateObject *decorate[9];    /* +0xc8 */
    EquipmentObject *equip[9];      /* +0xec */
    PetPrimp *primp[9];             /* +0x110 */
    MissionRes *miss[9];            /* +0x134 */
    ConsumeObject *null_consume;    /* +0x158 */
    DecorateObject *null_decorate;  /* +0x15c */
    EquipmentObject *null_equip;    /* +0x160 */
    PetPrimp *null_primp;           /* +0x164 */
    MissionRes *null_miss;          /* +0x168 */
    int f_16c[5];                   /* +0x16c unused? */
    std::list<void *> *ress_list;   /* +0x180 */
    std::list<void *> *list_184;    /* +0x184 */
    std::list<void *> *list_188;    /* +0x188 */
    int f_18c;                      /* +0x18c */
    int f_190;                      /* +0x190 */
    int res_class;                  /* +0x194 */
    int f_198;                      /* +0x198 */
    int info_a;                     /* +0x19c */
    int f_1a0;                      /* +0x1a0 */
    int f_1a4;                      /* +0x1a4 */
    int info_b;                     /* +0x1a8 */
    int f_1ac;                      /* +0x1ac */
    int f_1b0;                      /* +0x1b0 */
    int f_1b4;                      /* +0x1b4 */
    int f_1b8;                      /* +0x1b8 */
    int item_count;                 /* +0x1bc */
    int page_count;                 /* +0x1c0 */
    int f_1c4;                      /* +0x1c4 */
    int f_1c8;                      /* +0x1c8 */
    int f_1cc;                      /* +0x1cc */
    int press_x;                    /* +0x1d0 */
    int press_y;                    /* +0x1d4 */
    int f_1d8;                      /* +0x1d8 */
    int f_1dc;                      /* +0x1dc */
    QString info_name;              /* +0x1e0 */
    QPixmap backdrop;               /* +0x1e4 */
    QPixmap *buffer;                /* +0x1f4 */
    QPixmap information;            /* +0x1f8 */
    QPixmap choice;                 /* +0x208 choice_save.png */
    QTimer *show_timer;             /* +0x218 */
};

/* size 476: the shop window. */
class VarietyShop : public NMQWidget
{
    Q_OBJECT
public:
    VarietyShop(QWidget *parent, const char *name, WFlags f);
    ~VarietyShop();
    void Init_ShopData();
    void affix_button();
    void Init_picture();
    void drew_varietyText();
    void drew_varText();
protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void keyReleaseEvent(QKeyEvent *e);
    void paintEvent(QPaintEvent *e);
public slots:
    void Infor_show(int a, int b, int c, QString name, ConsumeObject *consume,
                    DecorateObject *decorate, PetPrimp *primp, EquipmentObject *equip,
                    MissionRes *miss);
    void update_varMoney(int money);
    void close_varDemo();
    void bye_varError();
    void variety_error_show();
    void button_bye_show();
signals:
    void close_demo();
    void ress_bye(int n);
    void ress_placing(int n);
private:
    ButtonArea *button_area;        /* +0xc8 */
    ShoppingArea *shopping_area;    /* +0xcc */
    DepositArea *deposit_area;      /* +0xd0 */
    ConsumeObject *consume;         /* +0xd4 */
    DecorateObject *decorate;       /* +0xd8 */
    EquipmentObject *equip;         /* +0xdc */
    PetPrimp *primp;                /* +0xe0 */
    MissionRes *miss;               /* +0xe4 */
    int info_a;                     /* +0xe8 */
    int info_c;                     /* +0xec */
    int info_b;                     /* +0xf0 */
    int money;                      /* +0xf4 */
    int press_x;                    /* +0xf8 */
    int press_y;                    /* +0xfc */
    int close_pressed;              /* +0x100 */
    int help_pressed;               /* +0x104 */
    int buy_pressed;                /* +0x108 */
    int placing_pressed;            /* +0x10c */
    bool can_buy;                   /* +0x110 */
    QString info_name;              /* +0x114 */
    QPixmap backdrop;               /* +0x118 */
    QPixmap *buffer;                /* +0x128 */
    QPixmap information;            /* +0x12c */
    QPixmap close_up;               /* +0x13c */
    QPixmap close_down;             /* +0x14c */
    QPixmap help_up;                /* +0x15c */
    QPixmap help_down;              /* +0x16c */
    QPixmap buy_up;                 /* +0x17c */
    QPixmap buy_down;               /* +0x18c */
    QPixmap placing_up;             /* +0x19c */
    QPixmap placing_down;           /* +0x1ac */
    QPixmap error_pix;              /* +0x1bc */
    QPixmap error_pix2;             /* +0x1cc */
};

/* size 304: the shop counter. */
class MainShop : public NMQWidget
{
    Q_OBJECT
public:
    MainShop(QWidget *parent, const char *name, WFlags f);
    ~MainShop();
    void Init_picture();
    void shop_npcShow();
    void main_shopRen();
    void main_shopClose();
protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
public slots:
    void dialog_scroll_end();
    void dialog_scroll_close();
    void dialog_scroll_ren();
private:
    myTextView *text_view;          /* +0xc8 greeting */
    myTextView *text_view_ren;      /* +0xcc "level too low" */
    myTextView *text_view_close;    /* +0xd0 goodbye */
    int menu_shown;                 /* +0xd4 */
    int greeted;                    /* +0xd8 */
    int press_x;                    /* +0xdc */
    int press_y;                    /* +0xe0 */
    QFont *font;                    /* +0xe4 */
    QColor *color;                  /* +0xe8 */
    QPixmap back;                   /* +0xec shop_back.png */
    QPixmap *buffer;                /* +0xfc */
    QPixmap npc;                    /* +0x100 524320.png */
    QPixmap dialog;                 /* +0x110 Dialog.png */
    QPixmap next;                   /* +0x120 btn_origin_dialog_next.png */
};

/* size 240: a number box (amount / price) or, when a picture is set, a
 * picture box (four pictures: the pet's four views). */
class ShopBox : public QWidget
{
    Q_OBJECT
public:
    ShopBox(int x, int y, int w, int h, int price, QPixmap p0, QPixmap p1, QPixmap p2,
            QPixmap p3, QWidget *parent, const char *name, WFlags f);
    ~ShopBox();
protected:
    void paintEvent(QPaintEvent *e);
public slots:
    void button_click_show(int n);
    void click_pet_show(int n);
private:
    int count;                      /* +0x9c */
    int total;                      /* +0xa0 price * count */
    int price;                      /* +0xa4 */
    int pix_index;                  /* +0xa8 which picture */
    QPixmap pix[4];                 /* +0xac */
    QPixmap *back;                  /* +0xec */
};

/* size 392: the buy / sell dialog. */
class shopMessageBox : public NMQWidget
{
    Q_OBJECT
public:
    shopMessageBox(bool a, bool has_count, int x, int y, int w, int h, QPixmap back,
                   QPixmap room_pack, int ress_x, int ress_y, QPixmap ress_pix,
                   int pet_x, int pet_y, QPixmap pet0, QPixmap pet2, QPixmap pet3,
                   QPixmap pet1, int box1_x, int box1_y, int price,
                   int x0, int y0, int w0, int h0, const char *n0, const char *p0,
                   int x1, int y1, int w1, int h1, const char *n1, const char *p1,
                   int x2, int y2, int w2, int h2, const char *n2, const char *p2,
                   int x3, int y3, int w3, int h3, const char *n3, const char *p3,
                   int x4, int y4, int w4, int h4, const char *n4, const char *p4,
                   int x5, int y5, int w5, int h5, const char *n5, const char *p5,
                   bool modal);
    ~shopMessageBox();
protected:
    void paintEvent(QPaintEvent *e);
public slots:
    void button_0_click_emit();
    void button_1_click_emit();
    void button_2_click_emit();
    void button_3_click_emit();
    void button_4_click_emit();
    void button_5_click_emit();
    void delete_all_win();
signals:
    void button_0_clicked(int count);
    void _button_0_clicked();
    void button_1_clicked();
    void button_2_clicked(int count);
    void _button_2_clicked();
    void button_3_clicked(int count);
    void _button_3_clicked();
    void button_4_clicked(int dir);
    void button_5_clicked(int dir);
private:
    bool has_count;                 /* +0xc6 (in NMQWidget's tail padding) */
    int count;                      /* +0xc8 amount */
    int ress_x;                     /* +0xcc */
    int ress_y;                     /* +0xd0 */
    int pet_x;                      /* +0xd4 */
    int pet_y;                      /* +0xd8 */
    int pet_dir;                    /* +0xdc 0..3 */
    int has_button[6];              /* +0xe0 */
    int has_box[3];                 /* +0xf8 */
    QPixmap room_pack;              /* +0x104 */
    QPixmap ress_pix;               /* +0x114 */
    QPixmap pet_pix0;               /* +0x124 */
    QPixmap pet_pix1;               /* +0x134 */
    QPixmap pet_pix2;               /* +0x144 */
    QPixmap pet_pix3;               /* +0x154 */
    myButton *button[6];            /* +0x164 */
    ShopBox *box[3];                /* +0x17c amount, price, pet */
};

void exe_MainShop();
void exe_ResShop();

#endif
