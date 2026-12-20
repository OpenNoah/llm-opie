/*
 * basegamewindow.h: the baseball word game (vendor TU 0x55d2e4..0x56f66c,
 * moc TU 0x69c0a0..0x69da80). The player sees a word with one, two or
 * three letters cut out and moved to a "ball"; hitting the ball (dragging
 * from the ball towards the gap) puts the letters back.
 *
 *   hjxButton       a two-picture push button that emits clicked(data).
 *   BaseGameWindow  the game window (exe_basegame()).
 *
 * Unexported functions (0x55d3a8, 0x55d490: empty; 0x55d4b8: returns
 * QRect(160, 20, 300, 140)) have guessed names, after the basketball copy.
 */
#ifndef BASEGAMEWINDOW_H
#define BASEGAMEWINDOW_H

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
class hjxButton : public QWidget
{
    Q_OBJECT
public:
    hjxButton(QWidget *parent, const char *name, const char *normal, const char *down,
              void *data);
    ~hjxButton();
    void unknown_55d2c0();          /* empty, unexported: class and name unknown */
protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
signals:
    void clicked(void *data);
private:
    void *data;                     /* +0x9c passed by clicked() */
    QPixmap *pix_normal;            /* +0xa0 */
    QPixmap *pix_down;              /* +0xa4 */
};

/* size 440 */
class BaseGameWindow : public NMQWidget
{
    Q_OBJECT
public:
    BaseGameWindow(WordQueue &queue, QWidget *parent, const char *name, WFlags f);
    ~BaseGameWindow();
    QRect paintRect() const;
    QRect ball_area_Rect() const;           /* name guessed (unexported) */
    void unknown_55d3a8(void *p);           /* name guessed (unexported, empty) */
    void unknown_55d490(void *p);           /* name guessed (unexported, empty) */
    void draw_game_word();
    void paintpixmapbak();
    void paintTraft();
    void load_picture();
    void Init_base_view();
protected:
    void paintEvent(QPaintEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void mouseMoveEvent(QMouseEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void keyPressEvent(QKeyEvent *e);
public slots:
    void close_base_ap(void *data);
    void refresh_label(void *data);
    void pe_playsound(void *data);
    void deal_input_word();
    void show_result();
    char *get_input_text();
    void do_next_word();
    void ChangeMove();
    void realDestroy();
    void close_base_demo();
    void ShowWord();
    void app_play_right_sound();
    void app_play_fail_sound();
    void app_stop_play_sound();
    void NextPage();
    void LastPage();
    void play_word_sound();
signals:
    void mouse_release();
    void base_main_close();
    void play_fail_sound();
    void play_right_sound();
    void stop_play_sound();
private:
    WordQueue *wordqueue;           /* +0xc8 */
    QLabel *word_label;             /* +0xcc word and phonetics */
    int unknown_d0;                 /* +0xd0 */
    int unknown_d4;                 /* +0xd4 */
    myButton *up_btn;               /* +0xd8 explanation page up */
    myButton *down_btn;             /* +0xdc explanation page down */
    hjxButton *next_btn;            /* +0xe0 */
    hjxButton *exit_btn;            /* +0xe4 */
    myButton *sound_btn;            /* +0xe8 */
    bool input_done;                /* +0xec set by get_input_text() */
    bool unknown_ed;                /* +0xed */
    bool answer_right;              /* +0xee the ball fills the gap */
    bool unknown_ef;                /* +0xef */
    bool picture_loaded;            /* +0xf0 */
    bool aiming; /* +0xf1 */
    bool aim_too_high; /* +0xf2 press above y 111 */
    unsigned char locked; /* +0xf3 */
    unsigned char ready_pressed; /* +0xf4 the "ready go" picture was pressed */
    bool first_come;                /* +0xf5 */
    bool need_update;               /* +0xf6 */
    int mouse_x;                    /* +0xf8 */
    int mouse_y;                    /* +0xfc */
    int unknown_100;                /* +0x100 */
    int unknown_104;                /* +0x104 */
    int state;                      /* +0x108 0 start, 1 aim, 3/4 ball flying,
                                     * 7 right, 9 wrong */
    int stop_index;                 /* +0x10c gap the ball is aimed at */
    int cut_index;                  /* +0x110 first letter cut out */
    int cut_count;                  /* +0x114 letters cut out */
    int word_len;                   /* +0x118 */
    int word_num;                   /* +0x11c */
    int word_index;                 /* +0x120 */
    int ball_x;                     /* +0x124 */
    int ball_y;                     /* +0x128 */
    int text_x;                     /* +0x12c letters on the ball */
    int text_y;                     /* +0x130 */
    int anim_count;                 /* +0x134 result animation frame */
    int page;                       /* +0x138 explanation page (2 lines) */
    QStringList m_strExplan;        /* +0x13c */
    unsigned int rand_num;          /* +0x140 */
    short key_dir;                  /* +0x144 set by the arrow keys */
    int unknown_148;                /* +0x148 */
    QPixmap *pixmap_buf;            /* +0x14c off-screen buffer */
    QPixmap *back_pix;              /* +0x150 */
    QPixmap *ball_pix0;             /* +0x154 baseballbig*.png */
    QPixmap *ball_pix1;             /* +0x158 */
    QPixmap *ball_pix2;             /* +0x15c */
    QPixmap *ball_pix3;             /* +0x160 */
    QPixmap *bang_pix0;             /* +0x164 ballwithbang*.png */
    QPixmap *bang_pix1;             /* +0x168 */
    QPixmap *readygo_pix;           /* +0x16c */
    QPixmap *right_pix;             /* +0x170 */
    QPixmap *error_pix;             /* +0x174 */
    QPainter *painter;              /* +0x178 on the window */
    QPainter *pix_painter;          /* +0x17c on pixmap_buf */
    QRect paint_rect;               /* +0x180 */
    int unknown_190[5];             /* +0x190 */
    QString show_word;              /* +0x1a4 word with the letters cut out */
    QString main_word;              /* +0x1a8 */
    QString explanation;            /* +0x1ac */
    QTimer *move_timer;             /* +0x1b0 ChangeMove() */
    QTimer *show_timer;             /* +0x1b4 ShowWord() */
};

/* exe_basegame() is declared in wordqueue.h. */

#endif
