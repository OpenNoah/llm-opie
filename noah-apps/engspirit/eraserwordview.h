/*
 * eraserwordview.h: eraser_word_view, the word card at the top of the
 * eraser game (vendor TU 0x51fa60..0x523cd0, moc TU at 0x697e20): the word
 * and its phonetic, the explanation (two lines at a time, scrolled with the
 * up/down buttons), and the sound, exit and next buttons, all drawn by
 * paintEvent. Member names are guesses.
 */
#ifndef ERASERWORDVIEW_H
#define ERASERWORDVIEW_H

#include <iostream>     /* the vendor header includes it: its moc TU has the
                           ios_base::Init static-init pair */
#include <qwidget.h>
#include <qstring.h>
#include <qstringlist.h>
#include <qpixmap.h>
#include <qrect.h>

class WordQueue;

/* size 424 */
class eraser_word_view : public QWidget
{
    Q_OBJECT
public:
    eraser_word_view(WordQueue *queue, QWidget *parent, const char *name, WFlags f);
    ~eraser_word_view();
    QRect paintRect() const;
    void word_show(int index);
    void button_down();
    void button_up();
    void Init_word_list();
    void Init_pixmap();
protected:
    void keyPressEvent(QKeyEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
private slots:
    void exit_btn_btn_click();
    void next_btn_click(int index, int status);
    void error_wordShow(int show);
    void eraser_buttonShow(int show);
    void eraser_word_audio();
signals:
    void eraser_word_next(int index);
    void eraser_word_again();
private:
    QStringList explain_list;       /* +0x9c explanation, wrapped */
    QString explain;                /* +0xa0 */
    WordQueue *wordqueue;           /* +0xa4 */
    QWidget *main_wnd;              /* +0xa8 the MainEraserWindow (parent) */
    int line_index;                 /* +0xac first explanation line pair shown */
    int word_index;                 /* +0xb0 */
    int word_sum;                   /* +0xb4 */
    int press_x;                    /* +0xb8 */
    int press_y;                    /* +0xbc */
    int next_pressed;               /* +0xc0 */
    int buttons_enabled;            /* +0xc4 set by eraser_buttonShow */
    int word_visible;               /* +0xc8 */
    int sound_down;                 /* +0xcc */
    int up_down;                    /* +0xd0 */
    int down_down;                  /* +0xd4 */
    int exit_down;                  /* +0xd8 */
    int next_down;                  /* +0xdc */
    QPixmap pix_back;               /* +0xe0 */
    QPixmap *pix_paint;             /* +0xf0 */
    QPixmap *pix_buffer;            /* +0xf4 */
    QPixmap pix_sound;              /* +0xf8 */
    QPixmap pix_sound_down;         /* +0x108 */
    QPixmap pix_up;                 /* +0x118 */
    QPixmap pix_up_down;            /* +0x128 */
    QPixmap pix_down;               /* +0x138 */
    QPixmap pix_down_down;          /* +0x148 */
    QPixmap pix_exit;               /* +0x158 */
    QPixmap pix_exit_down;          /* +0x168 */
    QPixmap pix_next;               /* +0x178 */
    QPixmap pix_next_down;          /* +0x188 */
    QRect rect;                     /* +0x198 */
};

#endif
