/*
 * eraserbasview.h: eraser_bas_view, the letter board of the eraser game
 * (vendor TU 0x523cd0..0x52c9d0, moc TU at 0x698820). The word is shown
 * with one or two random extra letters inserted (word_rectify); the player
 * rubs out letters with the eraser, and the board checks the remaining
 * letters against the word (right_word). Member names are guesses.
 */
#ifndef ERASERBASVIEW_H
#define ERASERBASVIEW_H

#include <iostream>     /* the vendor header includes it: its moc TU has the
                           ios_base::Init static-init pair */
#include <qwidget.h>
#include <qpixmap.h>
#include <qrect.h>
#include <list>

class QPainter;
class WordQueue;

/* One letter picture (24 bytes). */
struct eraser_vocable
{
    int id;                         /* +0 index in the alphabet */
    char letter;                    /* +4 */
    QPixmap pix;                    /* +8 */
};

/* size 1928 */
class eraser_bas_view : public QWidget
{
    Q_OBJECT
public:
    eraser_bas_view(WordQueue *queue, int index, QWidget *parent, const char *name, WFlags f);
    ~eraser_bas_view();
    QRect paintRect() const;
    int right_word();
    void eliminate_word();
    void adhibit_word();
    void Init_eraser_view();
    char *word_rectify(const char *word);
    void Init_word(const char *word);
    void eraser_new_click(const char *word);
    void Init_full_word();
protected:
    void paintEvent(QPaintEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void mouseMoveEvent(QMouseEvent *e);
    void mousePressEvent(QMouseEvent *e);
public slots:
    void eraser_area_word_next(int index);
    void eraser_game_right();
    void eraser_game_error();
    void eraser_right();
    void eraser_error();
    void eraser_game_again();
signals:
    void eraser_cancel(int index, int status);
    void eraser_right_show(int index, int status);
    void button_eraser_show(int show);
    void eraser_word_show(int show);
private:
    eraser_vocable small_letter[29];        /* +0x9c a..z ' . - */
    eraser_vocable big_letter[26];          /* +0x354 A..Z */
    std::list<eraser_vocable *> *small_list; /* +0x5c4 loaded small letters */
    std::list<eraser_vocable *> *big_list;  /* +0x5c8 loaded big letters */
    std::list<eraser_vocable *> *word_list; /* +0x5cc letters on the board */
    WordQueue *wordqueue;           /* +0x5d0 */
    int word_index;                 /* +0x5d4 */
    int adhibit_now;                /* +0x5d8 always 0 when tested */
    int ready;                      /* +0x5dc "ready go" picture shown */
    int erase_index;                /* +0x5e0 letter under the eraser + 1 */
    int letter_count;               /* +0x5e4 */
    int playing;                    /* +0x5e8 */
    int unknown_5ec;                /* +0x5ec */
    int pressed;                    /* +0x5f0 */
    int moved;                      /* +0x5f4 */
    int error_shown;                /* +0x5f8 */
    int result;                     /* +0x5fc right_word() */
    int again;                      /* +0x600 */
    int next;                       /* +0x604 */
    int press_x;                    /* +0x608 */
    int press_y;                    /* +0x60c */
    int cur_x;                      /* +0x610 */
    int cur_y;                      /* +0x614 */
    int letter_x[20];               /* +0x618 left edge of each letter */
    int unknown_668[20];            /* +0x668 */
    int erased[20];                 /* +0x6b8 */
    char *word;                     /* +0x708 new char[20] */
    char *show_word;                /* +0x70c the word with extra letters */
    QPainter *work_painter;         /* +0x710 on pix_work */
    QPainter *paint_painter;        /* +0x714 on pix_paint */
    QPainter *win_painter;          /* +0x718 on the widget */
    QPixmap pix_back;               /* +0x71c */
    QPixmap *pix_work;              /* +0x72c */
    QPixmap pix_ready;              /* +0x730 */
    QPixmap pix_right;              /* +0x740 */
    QPixmap pix_error;              /* +0x750 */
    QPixmap pix_eraser;             /* +0x760 */
    QPixmap *pix_buffer;            /* +0x770 */
    QPixmap *pix_paint;             /* +0x774 */
    QRect rect;                     /* +0x778 */
};

#endif
