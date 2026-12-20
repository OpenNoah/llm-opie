/*
 * newcreate.h: the new-game screens (vendor TU 0x5bd590..0x5cc074, moc TU
 * 0x6ad050..0x6aef80; file name a guess).
 *
 *   new_create_tip        the story text (auto-scrolling) with the choice
 *                         "create by myself" / "recommend me a pet".
 *   new_create_self       pick one of the pets (pages from the pet info list).
 *   new_create_recommend  four questions (grade, gender, interest,
 *                         character) choose the pet.
 *   game_property_list    the new pet's property page: nickname, start game,
 *                         create again, quit.
 *
 * The pet info list (info_list_top) is read from
 * /mnt/Data/pe/icons/pet_info/info_index.txt by
 * new_create_tip::pet_info_list_create(): four lines per pet.
 *
 * Field names are guesses unless printed by the vendor's own messages
 * (grade_val, gender_val, interest_val, character_val, is_timeOut_cause,
 * vocation, age, text_file, name_file).
 */
#ifndef NEWCREATE_H
#define NEWCREATE_H

#include <iostream>     /* the vendor header includes it: its moc TU has the
                           ios_base::Init static-init pair */
#include <qwidget.h>
#include <qstring.h>
#include <qstringlist.h>
#include <qpixmap.h>
#include <list>

#include "mybutton.h"
#include "petrole.h"

class QTimer;
class QPainter;
class QLabel;
class QLineEdit;
class QComboBox;
class QMultiLineEdit;
class QTextCodec;
class GraphScrollBar;
class T_smart_role;

/* size 0x18: one pet of info_index.txt (malloc'd; linked by the gel_link_*
 * functions through casts, prev/next laid out as _gel_link_entry) */
struct _pet_info
{
    _pet_info *prev;                /* +0x00 */
    _pet_info *next;                /* +0x04 */
    T_VOCATION vocation;                  /* +0x08 T_VOCATION of the pet */
    int age;                        /* +0x0c */
    char *text_file;                /* +0x10 description, under pet_info/ */
    char *name_file;                /* +0x14 default nickname, under pet_info/ */
};

/* size 244 */
class new_create_tip : public QWidget
{
    Q_OBJECT
public:
    new_create_tip();
    ~new_create_tip();
    static int skip_null_flag(char **p, int *len);
    void draw_text_to_pixmap();
    void draw_text_init();
    char *info_index_file_load(int *count, int *size, int lines_per_pet);
    void list_free();
    int pet_info_list_create();
protected:
    void keyReleaseEvent(QKeyEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
public slots:
    void btn_quit();
    void btn_bySelf();
    void btn_recommend();
    void btn_up_click();
    void btn_down_click();
    void auto_scroll_timerOut();
    void scroll_bar_value_changed(int value);
public:
    GraphScrollBar *scroll_bar;     /* +0x9c */
    QTimer *timer;                  /* +0xa0 auto scroll */
    QStringList text_lines;         /* +0xa4 */
    QPixmap text_pixmap;            /* +0xa8 the text area */
    QPixmap text_back;              /* +0xb8 copy of the empty area */
    QPainter *painter;              /* +0xc8 open on text_pixmap */
    int text_x;                     /* +0xcc */
    int text_y;                     /* +0xd0 */
    int text_height;                /* +0xd4 */
    int font_height;                /* +0xd8 */
    int line_space;                 /* +0xdc */
    int top_line;                   /* +0xe0 */
    int first_y;                    /* +0xe4 y of the top line */
    int scroll_step;                /* +0xe8 pixels per timer tick */
    int lines_per_page;             /* +0xec */
    bool at_end;                    /* +0xf0 */
    bool is_timeOut_cause;          /* +0xf1 the scroll bar moved by the timer */
};

/* size 184 */
class new_create_self : public QWidget
{
    Q_OBJECT
public:
    new_create_self();
    ~new_create_self();
    static QString portrait_pic_load(int id);
    void disp_pet_info();           /* never called; name from its message */
protected:
    void keyReleaseEvent(QKeyEvent *e);
    void paintEvent(QPaintEvent *e);
public slots:
    void btn_prev_click();
    void btn_next_click();
    void btn_quit();
    void btn_ok();
public:
    bool need_disp;                 /* +0x99 */
    _pet_info *cur_info;            /* +0x9c */
    QTextCodec *codec;              /* +0xa0 never set */
    QMultiLineEdit *info_edit;      /* +0xa4 never set */
    QLabel *name_label;             /* +0xa8 never set */
    int pet_id;                     /* +0xac 1.. */
    myButton *btn_prev;             /* +0xb0 */
    myButton *btn_next;             /* +0xb4 */
};

/* size 188 */
class new_create_recommend : public QWidget
{
    Q_OBJECT
public:
    new_create_recommend();
    ~new_create_recommend();
protected:
    void keyReleaseEvent(QKeyEvent *e);
public slots:
    void btn_quit();
    void btn_ok();
    void comboBox_grade_change(int index);
    void comboBox_gender_change(int index);
    void comboBox_interest_change(int index);
    void comboBox_character_change(int index);
public:
    int grade_val;                  /* +0x9c */
    int gender_val;                 /* +0xa0 */
    int interest_val;               /* +0xa4 */
    int character_val;              /* +0xa8 */
    QComboBox *combo_grade;         /* +0xac */
    QComboBox *combo_gender;        /* +0xb0 */
    QComboBox *combo_interest;      /* +0xb4 */
    QComboBox *combo_character;     /* +0xb8 */
};

/* size 172 */
class game_property_list : public QWidget
{
    Q_OBJECT
public:
    game_property_list();
    ~game_property_list();
protected:
    void keyReleaseEvent(QKeyEvent *e);
    void paintEvent(QPaintEvent *e);
public slots:
    void btn_nickname_edit();
    void btn_quit();
    void btn_recreate();
    void btn_start();
    void tip_ok();
    void tip_cancel();
    void lzwtest_timerOutDone();
    void res_pack_init();
public:
    QLabel *nickname_label;         /* +0x9c */
    QLineEdit *nickname_edit;       /* +0xa0 */
    int pet_id;                     /* +0xa4 */
    bool res_ready;                 /* +0xa8 res_pack / reSave created */
};

void pet_info_list_print();         /* never called; name a guess */
void nickname_load(T_smart_role *role);
bool question_list_create();

extern _pet_info *info_list_top;
extern std::list<unsigned int> question_list;

#endif
