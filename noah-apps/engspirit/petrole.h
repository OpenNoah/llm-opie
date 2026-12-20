/*
 * petrole.h: the pet (T_smart_role), its status windows (T_pet_status,
 * T_pet_status_shape), the upgrade animation (T_upgrade_congratulation), the
 * pet property tables and the save-data functions.
 *
 * Vendor TU 0x5ad1e0..0x5bd564, split in two here: petrole.cpp
 * (0x5ad1e0..0x5adf28) and petstatus.cpp (0x5adf28..0x5bd564); moc TU
 * 0x6a4740..0x6a61c0. The global `pet` itself is defined in the new-game TU
 * (newcreate.cpp; its .bss sits there). File names are guesses.
 *
 * Field names are guesses unless printed by the vendor's own messages
 * (birth_*, index_cur/index_max, portrait_cut_pic, potential, ...).
 */
#ifndef PETROLE_H
#define PETROLE_H

#include <iostream>     /* the vendor header includes it: its moc TU has the
                           ios_base::Init static-init pair */
#include <qobject.h>
#include <qwidget.h>
#include <qpoint.h>
#include <qsize.h>
#include <qstring.h>
#include <qpixmap.h>
#include <qdatetime.h>

class QTimer;
class QPainter;
class QScreenWindows;
class myButton;

/* A walking path: pts[0..count-1] (new[]), cur = the point the pet is at. */
struct _road
{
    QPoint *pts;                    /* +0x00 */
    int count;                      /* +0x04 */
    int cur;                        /* +0x08 */
};

/* pet vocation (T_smart_role::T_smart_role(bool, int, T_VOCATION)); values
 * 0..2 (rows of pet_property_init_data); value names unknown */
enum T_VOCATION { T_VOCATION_0, T_VOCATION_1, T_VOCATION_2 };

/* walking direction (name and value names unknown) */
enum T_WALK_DIR { WALK_UP, WALK_DOWN, WALK_LEFT, WALK_RIGHT };

/* size 616 (0x268). The pet. The block from `data_head` (+0x28) to the end
 * of `history_potential` (+0x1b0, 0x188 bytes) is what pet_save() writes to
 * /Settings/pe/petData and pet_version_convert() reads back. */
class T_smart_role : public QObject
{
    Q_OBJECT
public:
    T_smart_role(bool active, int id, T_VOCATION vocation);
    ~T_smart_role();

    /* petrole.cpp */
    T_WALK_DIR walk_get_orientation(int x1, int y1, int x2, int y2);
    char *walk_get_next_animation_pic(_road *road);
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

    /* petstatus.cpp */
    void road_free();
    void money_set(int n);
    void money_add(int n);
    void experience_add_only(int n); /* never called; name a guess */
    void history_potential_add(int n);
    void potential_add_only(int n);
    void hunger_add_percent(float f);
    void energy_add_percent(float f, bool of_max);
    void energy_set(int n);
    void charm_add(int n);
    void intelligence_add(int n);
    void force_add(int n);
    QString get_pet_nick_name();
    void shutdown_time_deal();
    int step_move(QPainter *p);
    QPixmap get_walk_pixmap_cur();
    void show(QPainter *p);
    void show(QPainter *p, int x, int y);
    void init_show(QPainter *p, int x, int y, int dir, int frame);
    int times_passed(QDateTime &last);
    void health_add(int n);
    void friendly_add(int n);
    void temper_add(int n);
    void cleanness_add(int n);
    void hunger_add(int n);
    void energy_add(int n);
    void walk_animation_pic_free();
    int walk_animation_pic_load();
    void update_grade();
    void experience_add(int n);
    void potential_add(int n);

public slots:
    void timerOutDone();

public:
    bool active;                    /* +0x24 timerOutDone updates the values */
    /* ---- saved block (0x188 bytes) ---- */
    int data_head;                  /* +0x28 first word of the saved block */
    unsigned int version;           /* +0x2c PET_DATA_VERSION (11) */
    int id;                         /* +0x30 pet id 1..3 (pet<id>_... files) */
    unsigned short nickname[32];    /* +0x34 QChar text */
    int nickname_len;               /* +0x74 */
    char pad_78_[0xd0 - 0x78];
    T_VOCATION vocation;            /* +0xd0 row of pet_property_init_data */
    int birth_year;                 /* +0xd4 */
    int birth_month;                /* +0xd8 */
    int birth_day;                  /* +0xdc */
    int birth_hour;                 /* +0xe0 */
    int birth_minute;               /* +0xe4 */
    int birth_second;               /* +0xe8 */
    int age_hours;                  /* +0xec */
    int energy;                     /* +0xf0 */
    int force;                      /* +0xf4 */
    int intelligence;               /* +0xf8 */
    int charm;                      /* +0xfc */
    int experience;                 /* +0x100 */
    int grade;                      /* +0x104 1..grade_max */
    int grade_max;                  /* +0x108 29 */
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
    int thirst_max;                 /* +0x144 */
    int cleanness_max;              /* +0x148 */
    int temper_max;                 /* +0x14c */
    int friendly_max;               /* +0x150 */
    int health_max;                 /* +0x154 */
    int energy_min;                 /* +0x158 */
    int hunger_min;                 /* +0x15c */
    int thirst_min;                 /* +0x160 */
    int cleanness_min;              /* +0x164 */
    int temper_min;                 /* +0x168 */
    int friendly_min;               /* +0x16c */
    int health_min;                 /* +0x170 */
    QSize walk_size;                /* +0x174 size of the walk pictures */
    int val_17c;                    /* +0x17c..+0x18c: set/read by the five */
    int val_180;                    /*   accessor pairs in petrole.cpp */
    int val_184;
    int val_188;
    int val_18c;
    int save_year;                  /* +0x190 time of the last pet_save() */
    int save_month;                 /* +0x194 */
    int save_day;                   /* +0x198 */
    int save_hour;                  /* +0x19c */
    int save_minute;                /* +0x1a0 */
    int save_second;                /* +0x1a4 */
    int potential;                  /* +0x1a8 points to distribute */
    int history_potential;          /* +0x1ac */
    /* ---- end of the saved block ---- */
    int pad_1b0_;
    T_WALK_DIR walk_dir;            /* +0x1b4 */
    int walk_frame;                 /* +0x1b8 0..3 */
    char *walk_pic[4][4];           /* +0x1bc [dir][frame] file names (malloc) */
    _road road;                     /* +0x1fc */
    int pos_x;                      /* +0x208 */
    int pos_y;                      /* +0x20c */
    QDateTime energy_time;          /* +0x210 last energy_add */
    QDateTime value_time;           /* +0x21c last hunger/cleanness/temper_add */
    QDateTime time_228;             /* +0x228 */
    QDateTime time_234;             /* +0x234 */
    QDateTime time_240;             /* +0x240 */
    QDateTime friendly_time;        /* +0x24c last friendly_add */
    QDateTime health_time;          /* +0x258 last health_add */
    QTimer *timer;                  /* +0x264 180 s: timerOutDone */
};

/* size 168. Full-screen upgrade animation (frames from upgrade_pic.dat). */
class T_upgrade_congratulation : public QWidget
{
    Q_OBJECT
public:
    T_upgrade_congratulation();
    ~T_upgrade_congratulation();
    QPixmap get_animation_pixmap(int index);
protected:
    void mouseReleaseEvent(QMouseEvent *e);
public slots:
    void timerOutDone();
public:
    QTimer *timer;                  /* +0x9c 100 ms */
    int frame;                      /* +0xa0 */
    bool can_close;                 /* +0xa4 */
};

/* size 192. The pet status window (3 pages, potential distribution). */
class T_pet_status : public QWidget
{
    Q_OBJECT
public:
    T_pet_status(QScreenWindows *screen);
    ~T_pet_status();
    void charm_add();
    void intelligence_add();
    void force_add();
    void potential_button_status_set();
    static QPixmap get_portrait_pixmap_extra();
    void disp_page(int page);
    void portrait_cut_pic_load(int id, int grade);
    void refresh_after_add();
    QPixmap getPetPortrail();
protected:
    void paintEvent(QPaintEvent *e);
public slots:
    void btn_quit();
    void btn_help();
    void btn_prev_clicked();
    void btn_next_clicked();
    void btn_articles();
    void btn_shape();
    void btn_force_add_click();
    void btn_intelligence_add_click();
    void btn_charm_add_click();
    void btn_auto_distribute_click();
public:
    bool flag_99;                   /* +0x99 set by the ctor, never read here */
    int page;                       /* +0x9c 1..3 */
    QString portrait_cut_pic;       /* +0xa0 */
    myButton *btn_force_add;        /* +0xa4 */
    myButton *btn_intelligence_add; /* +0xa8 */
    myButton *btn_charm_add;        /* +0xac */
    myButton *btn_auto_distribute;  /* +0xb0 */
    myButton *btn_prev;             /* +0xb4 */
    myButton *btn_next;             /* +0xb8 */
    QScreenWindows *screen;         /* +0xbc */
};

/* size 188. The pet's portraits by level. */
class T_pet_status_shape : public QWidget
{
    Q_OBJECT
public:
    T_pet_status_shape();
    ~T_pet_status_shape();
    QPixmap portrait_pic_load(int id, int level);
    static QPixmap getPetPortrail();
    void disp_page(int index);
protected:
    void paintEvent(QPaintEvent *e);
public slots:
    void btn_quit();
    void btn_prev_clicked();
    void btn_next_clicked();
public:
    QPixmap back;                   /* +0x9c the screen under it + frame */
    int index_cur;                  /* +0xac */
    int index_max;                  /* +0xb0 */
    myButton *btn_prev;             /* +0xb4 */
    myButton *btn_next;             /* +0xb8 */
};

/* experience needed for each grade */
extern int experience_data[29];
/* per pet kind: [0] energy per grade, [1..3] initial force/intelligence/charm,
 * [4] hunger per grade, [6] friendly per grade, [7] cleanness per grade,
 * [10] initial potential */
extern int pet_property_init_data[3][11];

extern T_smart_role *pet;           /* newcreate.cpp */

int pet_save_check_code_generate(const unsigned char *data, int len, unsigned char *code);
int pet_data_valid_check(unsigned char *data, int len, unsigned char code);
int pet_version_convert_v11_to_v12(T_smart_role *role);
int pet_version_convert(T_smart_role *role, const char *data, int len);
int pet_data_file_read(char **data, int *len);
int pet_save(T_smart_role *role);
void congratulation_show();
int pet_load();

#endif
