/*
 * balancewnd.h: BalanceWnd, the balance-beam word game (平衡木): the pet
 * walks along a beam towards two barriers while the player rubs out the
 * extra letters from a scrambled word with an eraser. Vendor TU
 * 0x613cf0..0x61de9c (its weak std::vector<t_WordItem> instances come from
 * the headers), moc TU 0x6b2130..0x6b2c98.
 */
#ifndef BALANCEWND_H
#define BALANCEWND_H

#include <iostream>     /* the vendor header includes it: its moc TU has the
                           ios_base::Init static-init pair */
#include <qwidget.h>
#include <qstring.h>
#include <qstringlist.h>
#include <qpixmap.h>
#include <vector>

class QTimer;
class myButton;
class WordQueue;

/* One letter tile of the scrambled word (24 bytes; all members implicit). */
struct t_WordItem
{
    QString letter;                 /* +0x0 */
    int reserved;                   /* +0x4 copied, never set (name unknown) */
    QPixmap pix;                    /* +0x8 the tile picture */
};

/* The barrier pictures: [kind][0] near, [kind][1] far (.bss 0x73acd0). */
extern QString PixBarrier[4][2];

/* size 592 */
class BalanceWnd : public QWidget
{
    Q_OBJECT
public:
    BalanceWnd(WordQueue &queue, QWidget *parent, const char *name, WFlags f);
    ~BalanceWnd();
    void PaintUi();
    void CheckWord();
    void SetWordsList();
protected:
    void paintEvent(QPaintEvent *e);
    bool event(QEvent *e);
private slots:
    void TimeOut();
    void Destory();
    void Help();
    void Quit();
    void Sound();
    void SetEraserClear();
    int GetPixsWideOfword();
    int GetPos(int x, int y);
    int GetPosX(int n);
    void NextPage();
    void Run();
    void HelpExit();
private:
    QTimer *timer;                  /* +0x9c */
    myButton *sound_btn;            /* +0xa0 */
    QPixmap *buffer;                /* +0xa4 off-screen picture */
    QPixmap hand;                   /* +0xa8 */
    QPixmap beam_bg;                /* +0xb8 */
    QPixmap frame;                  /* +0xc8 */
    QPixmap peng;                   /* +0xd8 the crash picture */
    QPixmap eraser[3];              /* +0xe8 */
    QPixmap barrier[2];             /* +0x118 */
    QPixmap walk[4];                /* +0x138 the pet's walk frames */
    QPixmap pet_op[3];              /* +0x178 */
    WordQueue *queue;               /* +0x1a8 */
    int word_index;                 /* +0x1ac */
    int unused_1b0;                 /* +0x1b0 */
    int tick;                       /* +0x1b4 */
    int tick2;                      /* +0x1b8 */
    int tick_max;                   /* +0x1bc */
    int extra_letters;              /* +0x1c0 by difficulty */
    int pet_len;                    /* +0x1c4 */
    int walk_x;                     /* +0x1c8 */
    int walk_y;                     /* +0x1cc */
    int op_x;                       /* +0x1d0 */
    int op_y;                       /* +0x1d4 */
    int barrier_x0;                 /* +0x1d8 */
    int barrier_x1;                 /* +0x1dc */
    int far_x;                      /* +0x1e0 barrier[1] */
    int far_y;                      /* +0x1e4 */
    int near_x;                     /* +0x1e8 barrier[0] */
    int near_y;                     /* +0x1ec */
    int eraser_x;                   /* +0x1f0 */
    int eraser_y;                   /* +0x1f4 */
    int bg_x0;                      /* +0x1f8 */
    int bg_x;                       /* +0x1fc */
    int bg_step;                    /* +0x200 */
    int hand_x;                     /* +0x204 */
    int hand_y;                     /* +0x208 */
    int distance;                   /* +0x20c */
    QStringList explanation;        /* +0x210 */
    QString word;                   /* +0x214 */
    QString letters;                /* +0x218 the scrambled word */
    int selected;                   /* +0x21c letter under the eraser, -1 */
    int page;                       /* +0x220 explanation page */
    std::vector<t_WordItem> items;  /* +0x224 */
    int unused_230;                 /* +0x230 */
    int state;                      /* +0x234 0 intro, 1 playing, 2 done */
    int show_mode;                  /* +0x238 1 tiles, 2 word */
    int show_hand;                  /* +0x23c */
    int eraser_state;               /* +0x240 */
    int result;                     /* +0x244 1 right, 2 wrong */
    int barrier_state;              /* +0x248 */
    int hit_played;                 /* +0x24c */
};

/* exeBalance() is declared in wordqueue.h. */

#endif
