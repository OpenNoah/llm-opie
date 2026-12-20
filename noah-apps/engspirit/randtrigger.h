/*
 * randtrigger.h: the random events on the map (a monster or a riddle
 * appears; vendor TU 0x5cc080..0x5e618c, randtrigger.cpp; moc TU
 * 0x6a61c0..0x6a9f40) and the paged text view widget myTextView used by the
 * dialogs of several units.
 *
 *   random_trigger_select  the encounter: picture, text, and the choices
 *                          (answer a question / fight / run away)
 *   random_trigger_answer  a multiple-choice question from question.txt
 *   random_trigger_fight   the fight screen (strength bars, attack
 *                          animations, run away)
 *   random_trigger_prize   the reward page (won the fight / right answer)
 *   random_trigger_punish  the penalty page (lost / wrong answer)
 *
 * The data of the current encounter is the global the_FAData (a copy of the
 * QPetFightAnswerData given to random_trigger_select). Field and function
 * names are guesses unless printed by the vendor's own messages.
 */
#ifndef RANDTRIGGER_H
#define RANDTRIGGER_H

#include <iostream>     /* the vendor header includes it: its moc TU has the
                           ios_base::Init static-init pair */
#include <qwidget.h>
#include <qpixmap.h>
#include <qfont.h>
#include <qcolor.h>
#include <qstring.h>
#include <qstringlist.h>
#include <qrect.h>
#include <list>

#include "qpetfightanswerdata.h"

class QPainter;
class QTimer;
class QScreenWindows;
class next_page_tip;
class myTextView;
class random_trigger_fight;
class random_trigger_answer;

/* The encounter: choose answer / fight / run away (the choices offered are
 * the bits 4/2/1 of the_FAData's selection mask). size 228 */
class random_trigger_select : public QWidget
{
    Q_OBJECT
public:
    random_trigger_select(QPetFightAnswerData *fa, QScreenWindows *screen);
    ~random_trigger_select();
    static QPixmap monster_pixmap(QPetFightAnswerData *fa, int id);
    static void runaway_result(bool ok); /* never called; name is ours */
protected:
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
public slots:
    void dialog_scroll_end();
    void btn_answerQuestion_click();
    void btn_fight_click();
    void btn_runAway_click();
signals:
    void FightAnswerSignal(int sel, bool won, int data);
public:
    bool show_choices;              /* +0x99 */
    int monster_id;                 /* +0x9c 1..10 */
    myTextView *text_view;          /* +0xa0 */
    next_page_tip *next_tip;        /* +0xa4 */
    int unused_a8[3];               /* +0xa8 */
    QRect rect_answer;              /* +0xb4 */
    QRect rect_fight;               /* +0xc4 */
    QRect rect_runaway;             /* +0xd4 */

    static int the_MapItemID;
    static QScreenWindows *the_screen_window;
};

/* A question: the text and three choices from question.txt, then the right
 * answer ("[A]".."[C]"). size 228 */
class random_trigger_answer : public QWidget
{
    Q_OBJECT
public:
    random_trigger_answer(int monster_id);
    ~random_trigger_answer();
    void unused_func();             /* never called; name is ours */
    void get_question(QStringList &q);
protected:
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
public slots:
    void dialog_scroll_end();
    void btn_quit();
public:
    int monster_id;                 /* +0x9c */
    myTextView *text_view;          /* +0xa0 */
    next_page_tip *next_tip;        /* +0xa4 */
    QStringList question;           /* +0xa8 text, A, B, C, right answer */
    bool show_choices;              /* +0xac */
    QRect rect_a;                   /* +0xb0 */
    QRect rect_b;                   /* +0xc0 */
    QRect rect_c;                   /* +0xd0 */
    int unused_e0;                  /* +0xe0 */
};

/* The reward page. size 172 */
class random_trigger_prize : public QWidget
{
    Q_OBJECT
public:
    random_trigger_prize(int monster_id);
    ~random_trigger_prize();
protected:
    void paintEvent(QPaintEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
public slots:
    void dialog_scroll_end();
signals:
    void FightAnswerSignal(int sel, bool won, int data);
public:
    myTextView *text_view;          /* +0x9c */
    next_page_tip *next_tip;        /* +0xa0 */
    QString result;                 /* +0xa4 "金币 + n" etc. */
    bool show_result;               /* +0xa8 */
};

/* The penalty page (lost fight, failed escape question...). size 172 */
class random_trigger_punish : public QWidget
{
    Q_OBJECT
public:
    random_trigger_punish(int monster_id);
    ~random_trigger_punish();
protected:
    void paintEvent(QPaintEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
public slots:
    void dialog_scroll_end();
signals:
    void FightAnswerSignal(int sel, bool won, int data);
public:
    myTextView *text_view;          /* +0x9c */
    next_page_tip *next_tip;        /* +0xa0 */
    QString result;                 /* +0xa4 "金币 - n" etc. */
    bool show_result;               /* +0xa8 */
};

/* The fight. size 444 */
class random_trigger_fight : public QWidget
{
    Q_OBJECT
public:
    random_trigger_fight(QPetFightAnswerData *fa, int monster_id);
    ~random_trigger_fight();
    void button_hide();
    std::list<QString *>::iterator *list_node_seek(std::list<QString *> &l, int n);
    void play_fail_sound();
    void play_success_sound();
    QString get_monster_sound_file();
    void play_monster_attack_sound();
    QString get_pet_magic_sound_file();
    void play_pet_magic_attack_sound();
    QString get_pet_physical_sound_file();
    void play_pet_physical_attack_sound();
    QPixmap get_animation_pixmap(std::list<QString *> &l, int n);
    void monster_die_cartoon_play();
    void botton_show();
    QPixmap get_monster_head_pixmap();
    QPixmap get_pet_head_pixmap();
    void disp_monster_blood_bar(QPainter *p);
    void disp_pet_blood_bar(QPainter *p);
    void disp_monster_strength_bar(QPainter *p);
    void disp_pet_strength_bar(QPainter *p);
    void monster_attack_pic_load(QPetFightAnswerData *fa, int monster_id, int frames);
    void pet_magic_attack_pic_load(int id, int grade, int frames);
    void pet_physical_attack_pic_load(int id, int grade, int frames);
    void animation_frams_num_get(QPetFightAnswerData *fa, int id, int grade, int monster_id);
protected:
    void mousePressEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
public slots:
    void btn_physical_attack_click();
    void btn_magic_attack_click();
    void btn_runAway_click();
    void runAway_fail();
    void pet_strength_growup();
    void monster_strength_growup();
    void attack_timerOut();
    void monster_die_cartoon_play_timeOut();
signals:
    void FightAnswerSignal(int sel, bool won, int data);
public:
    bool first_paint;               /* +0x99 */
    int monster_id;                 /* +0x9c */
    int btn_physical_x;             /* +0xa0 the three buttons (x, y, w, h) */
    int btn_physical_y;             /* +0xa4 */
    int btn_physical_w;             /* +0xa8 */
    int btn_physical_h;             /* +0xac */
    int btn_magic_x;                /* +0xb0 */
    int btn_magic_y;                /* +0xb4 */
    int btn_magic_w;                /* +0xb8 */
    int btn_magic_h;                /* +0xbc */
    int btn_runaway_x;              /* +0xc0 */
    int btn_runaway_y;              /* +0xc4 */
    int btn_runaway_w;              /* +0xc8 */
    int btn_runaway_h;              /* +0xcc */
    QPainter *painter;              /* +0xd0 on the widget */
    QPainter *scene_painter;        /* +0xd4 on scene_buf */
    QPixmap slot_back;              /* +0xd8 bar frame */
    QPixmap slot_blood;             /* +0xe8 */
    QPixmap slot_energy;            /* +0xf8 */
    QPixmap scene_back;             /* +0x108 the background below the bars */
    QPixmap scene_buf;              /* +0x118 */
    QTimer *pet_timer;              /* +0x128 400 ms: pet_strength_growup */
    QTimer *monster_timer;          /* +0x12c 400 ms: monster_strength_growup */
    QTimer *attack_timer;           /* +0x130 100 ms: attack_timerOut */
    int pet_attack_kind;            /* +0x134 0 physical, 1 magic */
    int pet_frame;                  /* +0x138 */
    int monster_frame;              /* +0x13c */
    int pet_physical_frames;        /* +0x140 */
    int pet_magic_frames;           /* +0x144 */
    int monster_frames;             /* +0x148 */
    bool monster_attacking;         /* +0x14c */
    bool pet_attacking;             /* +0x14d */
    int pet_blood;                  /* +0x150 */
    int pet_blood_max;              /* +0x154 */
    int pet_strength;               /* +0x158 */
    int pet_strength_max;           /* +0x15c */
    int monster_blood_init;         /* +0x160 */
    int monster_force;              /* +0x164 */
    int monster_charm;              /* +0x168 */
    int monster_intelligence;       /* +0x16c */
    int monster_blood;              /* +0x170 */
    int monster_blood_max;          /* +0x174 */
    int monster_strength;           /* +0x178 */
    int monster_strength_max;       /* +0x17c */
    int pet_strength_up_speed;      /* +0x180 */
    int monster_strength_up_speed;  /* +0x184 */
    int pet_blood_down_speed;       /* +0x188 */
    int unused_18c;                 /* +0x18c */
    int unused_190;                 /* +0x190 */
    int monster_blood_down_speed_physical; /* +0x194 */
    int monster_blood_down_speed_magic;    /* +0x198 */
    std::list<QString *> pet_physical_pics; /* +0x19c */
    std::list<QString *> pet_magic_pics;    /* +0x1a4 */
    std::list<QString *> monster_pics;      /* +0x1ac */
    int die_step;                   /* +0x1b4 */
    bool buttons_shown;             /* +0x1b8 */
};

/*
 * A text in pages of whole lines (wrapped to the width minus a margin),
 * drawn over a background (a copy of the parent's background at its place,
 * or the given pixmap). A click shows the next page; at the end it emits
 * text_end() once the last line is shown, and scroll_end() on the next
 * click. size 232
 */
class myTextView : public QWidget
{
    Q_OBJECT
public:
    myTextView(QWidget *parent, QPixmap pix, bool parent_back, QString text, int x, int y,
               int w, int h, bool flag, QFont font, QColor color);
    ~myTextView();
    int page_count();               /* never called; name is ours */
    int page_show(int line);
    void text_load(QString &text);
    void text_reload(QString &text); /* never called; name is ours */
protected:
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
public slots:
    void btn_next_click();
signals:
    void text_end();
    void scroll_end();
public:
    bool first_paint;               /* +0x99 set by the constructor, cleared by paintEvent */
    int unused_9c;                  /* +0x9c */
    QPainter *painter;              /* +0xa0 */
    int unused_a4;                  /* +0xa4 */
    QFont font;                     /* +0xa8 */
    QColor color;                   /* +0xac */
    int geo_x;                      /* +0xb4 */
    int geo_y;                      /* +0xb8 */
    int geo_w;                      /* +0xbc */
    int geo_h;                      /* +0xc0 */
    int val_c4;                     /* +0xc4 2, never read */
    int line_spacing;               /* +0xc8 0 */
    int margin;                     /* +0xcc 5 */
    QStringList lines;              /* +0xd0 the wrapped lines */
    int top_line;                   /* +0xd4 first line of the page shown */
    int page_lines;                 /* +0xd8 lines per page */
    QPixmap *back;                  /* +0xdc */
    int line_height;                /* +0xe0 */
    bool flag;                      /* +0xe4 constructor argument, never read */
    bool text_ended;                /* +0xe5 the last line has been shown */
};

extern random_trigger_answer *answer_question_win;
extern random_trigger_fight *fight_win;
extern QPetFightAnswerData the_FAData;
extern unsigned char fight_can_runaway;

extern int shop_ress_class;         /* randtrigger.cpp: the shop's resource class */

#endif
