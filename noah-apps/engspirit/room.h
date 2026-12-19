/*
 * room.h: the pet's home (vendor TU 0x5f2060..0x611710, moc TU
 * 0x6aef80..0x6b1a40, moc class order T_room, myMessageBox, next_page_tip,
 * tip_flag, T_pet_status_tip).
 *
 *   T_room            one room of the home (parlor / bedroom / bathroom):
 *                     scrolling scene of four decoration layers, the pet
 *                     walking in it, the base and operate menus, random
 *                     dialog events.
 *   myMessageBox      generic message box (text view or text lines, up to
 *                     three buttons); used all over the program.
 *   next_page_tip     blinking "next page" arrow.
 *   tip_flag          blinking flag (two pixmaps).
 *   T_pet_status_tip  the pet status pad (five bars); closes on click.
 *
 * Field names are guesses unless they follow from the code.
 */
#ifndef ROOM_H
#define ROOM_H

#include <iostream>     /* the vendor header includes it: its moc TU has the
                           ios_base::Init static-init pair */
#include <qwidget.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qstring.h>
#include <qstringlist.h>
#include <qfont.h>
#include <qcolor.h>
#include <qrect.h>
#include <qdatetime.h>
#include <list>

class QTimer;
class myButton;
class myPopMenu;
class myTextView;
class DecorateObject;
class Back_DepositArea;
class next_page_tip;
class tip_flag;

/* The random home events (T_room::have_dialog_event); values follow the
 * code, names are guesses. */
enum T_DIALOG_EVENT
{
    DIALOG_EVENT_0, DIALOG_EVENT_1, DIALOG_EVENT_2, DIALOG_EVENT_3,
    DIALOG_EVENT_4, DIALOG_EVENT_5, DIALOG_EVENT_6, DIALOG_EVENT_7,
    DIALOG_EVENT_8, DIALOG_EVENT_9, DIALOG_EVENT_10, DIALOG_EVENT_11
};

/* size 1224 */
class T_room : public QWidget
{
    Q_OBJECT
public:
    T_room(int a, int kind, int wall_h, int floor_h, int e, int f);
    ~T_room();

    void room_width_calculate();
    void menu_base_hide();
    QPixmap get_bar_pixmap(int value, int max, const QString &file);
    void pet_hide();
    void combine_layers_to_scenePixmap();
    void sleep_energy_grow_disp();
    void show_status_pad(int x, int y);
    std::list<void *>::iterator *which_decoration_pointed_layer(int x, int y,
                                                                std::list<void *> *l);
    std::list<void *>::iterator *decoration_seek(std::list<void *> *l, DecorateObject *obj);
    void erase_rect(QPixmap *pix, QRect r);
    void erase_decoraton_pixmap(DecorateObject *obj);
    QPixmap stick_doorplate(DecorateObject *obj);
    static void pave_floor_extra2(QPixmap *pix, DecorateObject *obj);
    void pave_floor_extra(QPixmap *pix, DecorateObject *obj);
    static void pave_wall_extra2(QPixmap *pix, DecorateObject *obj);
    void pave_wall_extra(QPixmap *pix, DecorateObject *obj);
    void pave_floor(QPixmap *pix);
    void pave_wall(QPixmap *pix);
    void create_layer_1_pixmap();
    bool IsFirstIn();
    void draw_to_pixmap(QPixmap *dst, QPixmap src, int x, int y);
    void draw_decoraton_to_layerPixmap(QPixmap &pix, int x, int y, std::list<void *> *l);
    void play_background_music();
    QPixmap get_outPort_animation_pixmap(int n);
    void show_dialog_win(T_DIALOG_EVENT ev, QString &text);
    bool have_dialog_event(T_DIALOG_EVENT *ev, QString *text);
    void decoration_delete(std::list<void *> *l, std::list<void *>::iterator it);
    bool detect_have_intersects(std::list<void *> *l, QRect &r, DecorateObject *a,
                               DecorateObject *b, std::list<void *> *l2, int n,
                               DecorateObject **hit);
    bool can_move_right(std::list<void *> *l, DecorateObject *obj);
    bool can_move_left(std::list<void *> *l, DecorateObject *obj);
    void arrow_button_deal();
    QPixmap get_screenshot(int x, int y, DecorateObject *a, DecorateObject *b);
    static QPixmap get_screenshot_extra(int w, int h, DecorateObject *obj);  /* vendor: no this */
    void create_layer_4_pixmap();
    void create_layer_3_pixmap();
    void create_layer_2_pixmap();
    bool is_pet_pointed(int x, int y);
    std::list<void *>::iterator *which_decoration_point(int x, int y, std::list<void *> **l,
                                                        bool *pet_pointed);
    int *road_data_generate_inter(int from, int to, int *count);
    void road_data_generate(int x1, int y1, int x2, int y2);
    void decoration_list_create();
    static void go_home();                          /* vendor: no this */

    /* unexported (never called; names are guesses) */
    void sys_env_set_reserved();                    /* 0x5f2118 (class unknown) */
    /* -- room_a.cpp unexported -- */
    void pet_draw();                                /* 0x5fd0a4 */
    void play_bath_sound();                         /* 0x5fde78 */
    void play_sleep_sound();                        /* 0x5fdedc */
    void play_walk_sound();                         /* 0x5fe024 */
    void music_pause();                             /* 0x5fed28 */
    void music_resume();                            /* 0x5fed9c */
    /* -- room_b.cpp unexported -- */
    void road_data_append(int *data, int n, bool horizontal, int fixed);  /* 0x6085c8 */
    /* -- room_c.cpp unexported -- */

protected:
    void mousePressEvent(QMouseEvent *e);
    void focusInEvent(QFocusEvent *e);
    void paintEvent(QPaintEvent *e);

public slots:
    void outPort_timerOut();
    void dialog_event_timerOut();
    void pet_moving_timerOut();
    void scene_moving_timerOut();
    void energy_grow_timerOut();
    void btn_menu_click();
    void btn_ok_click();
    void btn_left_arrow_click();
    void btn_right_arrow_click();
    void menu_base_click(void *data);
    void menu_operate_click(void *data);
    void decoration_replace(Back_DepositArea *area, DecorateObject *obj);
    void decoration_add(Back_DepositArea *area, DecorateObject *obj);
    void dialog_event_gossip_ok_click();
    void dialog_event_school_ok_click();
    void dialog_event_school_ignore_click();
    void dialog_event_forest_ok_click();
    void dialog_event_forest_ignore_click();
    void dialog_event_sports_ok_click();
    void dialog_event_sports_ignore_click();
    void dialog_event_articles_ok_click();
    void dialog_event_articles_ignore_click();
    void dialog_event_shop_ok_click();
    void dialog_event_shop_ignore_click();
    void dialog_event_hospital_ok_click();
    void dialog_event_hospital_ignore_click();
    void dialog_event_goout();
    void dialog_event_ignore();

public:
    static bool at_home;                    /* .bss 0x73aca4 */
    static QDateTime at_home_start_time;    /* .bss 0x73aca8 */

    std::list<void *> layer_1_list;         /* +0x9c decorations per layer */
    std::list<void *> layer_2_list;         /* +0xa4 */
    std::list<void *> layer_3_list;         /* +0xac */
    std::list<void *> layer_4_list;         /* +0xb4 */
    myButton *btn_menu;                     /* +0xbc */
    myButton *btn_ok;                       /* +0xc0 */
    myButton *btn_left_arrow;               /* +0xc4 */
    myButton *btn_right_arrow;              /* +0xc8 */
    myPopMenu *menu_base;                   /* +0xcc */
    myPopMenu *menu_operate;                /* +0xd0 */
    unsigned int room_a;                    /* +0xd4 ctor arg 1 (not int: the vendor converts) */
    unsigned int room_kind;                 /* +0xd8 ctor arg 2 (0 bathroom, 1 parlor, 2 bedroom; not int: the vendor converts) */
    int mode;                               /* +0xdc 0 normal, 2 ... */
    int room_width;                         /* +0xe0 always 320 */
    int wall_height;                        /* +0xe4 ctor arg 3 */
    int floor_height;                       /* +0xe8 ctor arg 4 */
    int move_step;                          /* +0xec */
    int pet_x0;                             /* +0xf0 ctor arg 5 (pet start x) */
    int pet_y0;                             /* +0xf4 ctor arg 6 (pet start y) */
    QPixmap *layer_1_pixmap;                /* +0xf8 */
    QPixmap *layer_2_pixmap;                /* +0xfc */
    QPixmap *layer_3_pixmap;                /* +0x100 */
    QPixmap *layer_4_pixmap;                /* +0x104 */
    QPixmap *scene_pixmap;                  /* +0x108 layers 1..3 combined */
    QPixmap *scene_pixmap2;                 /* +0x10c */
    QPixmap *screen_pixmap;                 /* +0x110 320x240 */
    int unk_114;                            /* +0x114 */
    QPainter scene_painter;                 /* +0x118 open on scene_pixmap */
    QPainter scene_painter2;                /* +0x220 open on scene_pixmap2 */
    QPainter screen_painter;                /* +0x328 open on the widget */
    int scene_x;                            /* +0x430 */
    int scene_y;                            /* +0x434 */
    QTimer *outPort_timer;                  /* +0x438 */
    QTimer *dialog_event_timer;             /* +0x43c */
    QTimer *pet_moving_timer;               /* +0x440 */
    QTimer *scene_moving_timer;             /* +0x444 */
    QTimer *energy_grow_timer;              /* +0x448 */
    int scene_moving_state;                 /* +0x44c */
    int scene_moving_x;                     /* +0x450 */
    int scene_moving_y;                     /* +0x454 */
    std::list<void *> *cur_list;            /* +0x458 */
    std::list<void *>::iterator cur_iter;   /* +0x45c */
    int floor_top;                          /* +0x460 195 - pet height */
    int floor_top2;                         /* +0x464 floor_top + 30 */
    int unk_468;                            /* +0x468 */
    int unk_46c;                            /* +0x46c */
    myButton *menu_item_move;               /* +0x470 */
    myButton *menu_item_replace;            /* +0x474 */
    myButton *menu_item_delete;             /* +0x478 */
    DecorateObject *left_obj;               /* +0x47c */
    DecorateObject *right_obj;              /* +0x480 */
    bool flag_484;                          /* +0x484 */
    bool flag_485;                          /* +0x485 */
    bool menu_base_hidden;                  /* +0x486 */
    bool flag_487;                          /* +0x487 */
    bool flag_488;                          /* +0x488 */
    bool flag_489;                          /* +0x489 */
    DecorateObject *energy_obj;             /* +0x48c */
    DecorateObject *obj_490;                /* +0x490 */
    int outPort_frame;                      /* +0x494 */
    int outPort_x;                          /* +0x498 */
    int outPort_y;                          /* +0x49c */
    int outPort_w;                          /* +0x4a0 */
    int outPort_h;                          /* +0x4a4 */
    int dialog_event_interval;              /* +0x4a8 ms */
    int music_pos;                          /* +0x4ac */
    QRect rect_4b0;                         /* +0x4b0 */
    tip_flag *mail_tip;                     /* +0x4c0 */
    int unk_4c4;                            /* +0x4c4 */
};

/* size 176 */
class myMessageBox : public QWidget
{
    Q_OBJECT
public:
    myMessageBox(int x, int y, int w, int h, const QPixmap &back, QString text,
                 int tx, int ty, int tw, int th, bool b, QFont font, QColor color,
                 int x0, int y0, int w0, int h0, const QPixmap *n0, const QPixmap *p0,
                 int x1, int y1, int w1, int h1, const QPixmap *n1, const QPixmap *p1,
                 int x2, int y2, int w2, int h2, const QPixmap *n2, const QPixmap *p2,
                 bool modal);
    myMessageBox(int x, int y, int w, int h, const char *back,
                 int x0, int y0, int w0, int h0, const char *n0, const char *p0,
                 int x1, int y1, int w1, int h1, const char *n1, const char *p1,
                 int x2, int y2, int w2, int h2, const char *n2, const char *p2,
                 bool modal);
    myMessageBox(int x, int y, int w, int h, const char *back, int tx, int ty,
                 QFont font, QColor color, QStringList &text,
                 int x0, int y0, int w0, int h0, const char *n0, const char *p0,
                 int x1, int y1, int w1, int h1, const char *n1, const char *p1,
                 int x2, int y2, int w2, int h2, const char *n2, const char *p2,
                 bool modal);
    ~myMessageBox();
public slots:
    void button_0_click_emit();
    void button_1_click_emit();
    void button_2_click_emit();
    void dialog_text_end();
    void dialog_scroll_end();
signals:
    void button_0_clicked();
    void button_1_clicked();
    void button_2_clicked();
public:
    myTextView *text_view;                  /* +0x9c */
    next_page_tip *next_tip;                /* +0xa0 */
    myButton *button_0;                     /* +0xa4 */
    myButton *button_1;                     /* +0xa8 */
    myButton *button_2;                     /* +0xac */
};

/* size 192 */
class next_page_tip : public QWidget
{
    Q_OBJECT
public:
    next_page_tip(QWidget *parent, int x, int y, const char *normal, const char *press);
    ~next_page_tip();
protected:
    void paintEvent(QPaintEvent *e);
public slots:
    void timerOut();
public:
    QPixmap pix_0;                          /* +0x9c */
    QPixmap pix_1;                          /* +0xac */
    int count;                              /* +0xbc */
};

/* size 192 */
class tip_flag : public QWidget
{
    Q_OBJECT
public:
    tip_flag(QWidget *parent, int x, int y, QPixmap *pix_0, QPixmap *pix_1);
    ~tip_flag();
protected:
    void paintEvent(QPaintEvent *e);
public slots:
    void timerOut();
public:
    QPixmap pix_0;                          /* +0x9c */
    QPixmap pix_1;                          /* +0xac */
    int count;                              /* +0xbc */
};

/* size 156 */
class T_pet_status_tip : public QWidget
{
    Q_OBJECT
public:
    T_pet_status_tip(int x, int y);
    ~T_pet_status_tip();
    static QPixmap get_bar_pixmap(int value, int max);
protected:
    void mouseReleaseEvent(QMouseEvent *e);
};

bool compFunction(void *a, void *b);
/* unexported (never called; name is a guess): copies src's (sx, sy, sw, sh)
 * to dst at (dx, dy) pixel by pixel, clearing the alpha of opaque pixels */
void pixmap_copy_pixels(QPixmap *dst, int dx, int dy, QPixmap *src, int sx, int sy,
                        int sw, int sh);

/* the room TU's globals */
extern T_room *bathroom;
extern T_room *parlor;
extern T_room *bedroom;
extern QWidget *dialog_base_win;              /* plain QWidget backdrop of the event dialogs */
extern T_pet_status_tip *pet_status_pad_win;
extern QPixmap *scene_layer_1_pixmap_backup;
extern std::list<void *> *res_list;

#endif
