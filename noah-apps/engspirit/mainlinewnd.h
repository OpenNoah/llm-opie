/*
 * mainlinewnd.h: MainLineWindow, the window of the line word game (vendor
 * TU 0x52c9d0..0x530f30, moc TU at 0x699c00). It holds the word card
 * (line_word_view, left) and the letter grid (game_line_view) and draws the
 * word being built, the result picture and the sound/exit/next buttons.
 * Member names are guesses.
 */
#ifndef MAINLINEWND_H
#define MAINLINEWND_H

#include <iostream>     /* the vendor header includes it: its moc TU has the
                           ios_base::Init static-init pair */
#include <qwidget.h>
#include <qstring.h>
#include <qpixmap.h>
#include <nmqwidget.h>
#include <list>

using std::list;

class QPainter;
class WordQueue;
class line_word_view;
class game_line_view;

/* size 388 */
class MainLineWindow : public NMQWidget
{
    Q_OBJECT
public:
    MainLineWindow(WordQueue &queue, QWidget *parent, const char *name, WFlags f);
    ~MainLineWindow();
    void Init_word_list();
    void word_show(int index);
    void Init_line();
protected:
    void mouseReleaseEvent(QMouseEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
public slots:
    void exit_btn_btn_click();
    void next_btn_click(int index, int status, int flag);
    void release_wnd();
    void main_word_show(list<char *> *letters);
    void main_right_error(int result);
    void cword_show(int show);
    void line_word_audio();
signals:
    void line_word_next(int index);
    void main_repeat(int index);
private:
    line_word_view *word_view;      /* +0xc8 */
    game_line_view *game_view;      /* +0xcc */
    WordQueue *wordqueue;           /* +0xd0 */
    QString word_main;              /* +0xd4 letters picked so far */
    int press_x;                    /* +0xd8 */
    int press_y;                    /* +0xdc */
    int word_visible;               /* +0xe0 */
    int result;                     /* +0xe4 2 right, 4 wrong */
    int word_index;                 /* +0xe8 */
    int word_sum;                   /* +0xec */
    int sound_down;                 /* +0xf0 */
    int exit_down;                  /* +0xf4 */
    int next_down;                  /* +0xf8 */
    QPixmap pix_back;               /* +0xfc _line.png */
    QPixmap *pix_buffer;            /* +0x10c */
    QPixmap pix_sound;              /* +0x110 */
    QPixmap pix_sound_down;         /* +0x120 */
    QPixmap pix_exit;               /* +0x130 */
    QPixmap pix_exit_down;          /* +0x140 */
    QPixmap pix_next;               /* +0x150 */
    QPixmap pix_next_down;          /* +0x160 */
    QPixmap pix_result;             /* +0x170 */
    QPainter *painter;              /* +0x180 on pix_back */
};

/* exe_linegame() is declared in wordqueue.h. */

#endif
