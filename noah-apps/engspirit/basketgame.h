/*
 * basketgame.h: the basketball word game (vendor TU 0x570ae0..0x58bcc8, moc
 * TU 0x69e950..0x6a0120). A copy-and-modify of the base word game
 * (BaseGameWindow / hjxButton, basegame.h).
 *
 *   bas_hjxButton     picture button (normal/pressed pixmaps) that emits
 *                     clicked(data) on release.
 *   BasketGameWindow  the game window: a word with one to three letters
 *                     replaced by "?", a moving letter column and a ball;
 *                     shoot when the right letter passes the basket.
 *
 * Member names are guesses (some from the vendor's printf texts: move_y,
 * cur_status, stop_index, stop_index_r, instead_index0/1, use_paint).
 */
#ifndef BASKETGAME_H
#define BASKETGAME_H

#include <qwidget.h>
#include <qstring.h>
#include <qstringlist.h>
#include <qrect.h>
#include <nmqwidget.h>

class QPixmap;
class QPainter;
class QLabel;
class QTimer;
class myButton;
class WordQueue;

/* size 168 */
class bas_hjxButton : public QWidget
{
    Q_OBJECT
public:
    bas_hjxButton(QWidget *parent, const char *name, const char *normal, const char *down,
                  void *data);
    ~bas_hjxButton();
protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
signals:
    void clicked(void *data);
private:
    void *data;                     /* +0x9c */
    QPixmap *pix_normal;            /* +0xa0 */
    QPixmap *pix_down;              /* +0xa4 */
};

/* size 492 */
class BasketGameWindow : public NMQWidget
{
    Q_OBJECT
public:
    BasketGameWindow(WordQueue &queue, QWidget *parent, const char *name, WFlags f);
    ~BasketGameWindow();

    QRect paintRect() const;
    QRect ball_basket_area_Rect() const;
    QRect ball_area_Rect() const;           /* name guessed (unexported) */
    QRect move_area_Rect() const;           /* name guessed (unexported) */
    QRect moveRect();                       /* name guessed (unexported) */
    QRect ballmoveRect();
    int move_stop_position();
    void deal_input_word();
    void paintpixmapbak();
    void paintTraft();
    void load_picture();
    void Init_basket_view();
    void unknown_570ae0();                  /* name guessed (unexported, empty) */
    void unknown_570c30(void *p);           /* name guessed (unexported, empty) */

protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void paintEvent(QPaintEvent *e);

public slots:
    void close_base_ap(void *p);
    void bas_exit_btn_btn_click();
    void refresh_label(void *p);
    void pe_playsound(void *p);
    void ball_btn_click();
    void ChangeMove();
    void BasketballMove();
    const char *get_input_text();
    void show_result();
    void do_next_word();
    void realDestroy();
    void close_basket_demo();
    void ShowWord();
    void NextPage();
    void LastPage();
    void play_word_sound();

signals:
    void show_infor();
    void word_down();
    void basket_main_close();

private:
    int unknown_c8;                 /* +0xc8 never used */
    WordQueue *wordqueue;           /* +0xcc */
    int word_num;                   /* +0xd0 */
    int word_index;                 /* +0xd4 */
    int length;                     /* +0xd8 length of the word */
    int instead_index0;             /* +0xdc first "?" position */
    int letter_index;               /* +0xe0 index into the alphabet */
    int index_e4;                   /* +0xe4 */
    int instead_index1;             /* +0xe8 second "?" position */
    int instead_index2;             /* +0xec third "?" position */
    int unknown_f0[2];              /* +0xf0 */
    int index_f8;                   /* +0xf8 */
    int unknown_fc;                 /* +0xfc */
    int swap_tmp;                   /* +0x100 */
    QString word_show;              /* +0x104 the word with "?" */
    QString word_buff_v;            /* +0x108 the four candidate letters */
    QString str_10c;                /* +0x10c */
    QString cur_word;               /* +0x110 */
    QString str_114;                /* +0x114 */
    QLabel *word_label;             /* +0x118 */
    int unknown_11c[2];             /* +0x11c */
    myButton *up_btn;               /* +0x124 */
    myButton *down_btn;             /* +0x128 */
    bas_hjxButton *next_btn;        /* +0x12c */
    bas_hjxButton *exit_btn;        /* +0x130 */
    myButton *sound_btn;            /* +0x134 */
    bool need_rand;                 /* +0x138 */
    bool started;                   /* +0x139 */
    bool is_right;                  /* +0x13a */
    bool flag_13b;                  /* +0x13b */
    bool pic_loaded;                /* +0x13c */
    bool shooting;                  /* +0x13d */
    bool flag_13e;                  /* +0x13e */
    bool ball_up;                   /* +0x13f */
    bool flag_140;                  /* +0x140 */
    bool word_dealt;                /* +0x141 */
    bool right2;                    /* +0x142 */
    bool right3a;                   /* +0x143 */
    bool right3b;                   /* +0x144 */
    bool use_paint;                 /* +0x145 */
    bool flag_146;                  /* +0x146 */
    bool start_pressed;             /* +0x147 */
    bool flag_148;                  /* +0x148 */
    bool flag_149;                  /* +0x149 */
    bool flag_14a;                  /* +0x14a */
    bool flag_14b;                  /* +0x14b */
    bool third_done;                /* +0x14c */
    bool next_pressed;              /* +0x14d */
    int count_150;                  /* +0x150 */
    int show_count;                 /* +0x154 */
    int move_x;                     /* +0x158 */
    int move_y;                     /* +0x15c */
    int ball_x;                     /* +0x160 */
    int ball_y;                     /* +0x164 */
    int move_step;                  /* +0x168 */
    int cur_status;                 /* +0x16c */
    int stop_index;                 /* +0x170 */
    int stop_index_r;               /* +0x174 */
    int level;                      /* +0x178 */
    int index_17c;                  /* +0x17c */
    int page;                       /* +0x180 */
    int right_count;                /* +0x184 */
    QStringList explain_list;       /* +0x188 */
    unsigned int rand_v;            /* +0x18c */
    unsigned int rand_r;            /* +0x190 */
    short key_dir;                  /* +0x194 set by the arrow keys, never read */
    QTimer *move_timer;             /* +0x198 */
    QTimer *ball_timer;             /* +0x19c */
    QTimer *word_timer;             /* +0x1a0 */
    int unknown_1a4;                /* +0x1a4 */
    QPixmap *pix_move;              /* +0x1a8 */
    QPixmap *pix_selectrect;        /* +0x1ac */
    QPixmap *pix_ball_gate;         /* +0x1b0 */
    QPixmap *pix_handleft;          /* +0x1b4 */
    QPixmap *pix_handright;         /* +0x1b8 */
    QPixmap *pix_basketball;        /* +0x1bc */
    QPixmap *pix_readygo;           /* +0x1c0 */
    QPixmap *pix_buffer;            /* +0x1c4 */
    QPainter *buf_painter;          /* +0x1c8 */
    QPainter *win_painter;          /* +0x1cc */
    QPixmap *pix_back;              /* +0x1d0 */
    QPixmap *pix_right;             /* +0x1d4 */
    QPixmap *pix_error;             /* +0x1d8 */
    QRect rect_1dc;                 /* +0x1dc */
};

BasketGameWindow *exe_basketgame(WordQueue &queue);

#endif
