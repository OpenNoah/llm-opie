/*
 * gamelineview.h: game_line_view, the letter grid of the line game (vendor
 * TU 0x5323a0..0x55d2e4, moc TU at 0x69ad10). The word plus random filler
 * letters are laid out on a 3x3 or 4x4 grid along one of eight paths
 * (Init_window); the player draws a line through the letters, which reveals
 * the word's picture piece by piece. Member names are guesses (some from
 * the vendor's printf texts: cur_status, cur_mouse_move, pack_pix,
 * word_pic, back_pix).
 */
#ifndef GAMELINEVIEW_H
#define GAMELINEVIEW_H

#include <iostream>     /* the vendor header includes it: its moc TU has the
                           ios_base::Init static-init pair */
#include <qwidget.h>
#include <qpixmap.h>
#include <qrect.h>
#include <list>

using std::list;

class QPainter;
class QTimer;
class WordQueue;

/* One letter picture (24 bytes). */
struct line_vocable
{
    int id;                         /* +0 index in the alphabet */
    char letter;                    /* +4 */
    QPixmap pix;                    /* +8 */
};

/* size 3168 */
class game_line_view : public QWidget
{
    Q_OBJECT
public:
    game_line_view(WordQueue *queue, int index, QWidget *parent, const char *name, WFlags f);
    ~game_line_view();
    QRect paintRect() const;
    void divide_up_picture(int len);
    int right_word();
    char *word_rectify(const char *word);
    void Init_word(const char *word);
    void load_back_init();
    void Init_line_view();
    void Init_window();
    void line_repeat_click(const char *word);
    void Init_full_word();
protected:
    void mousePressEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
    void mouseMoveEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
public slots:
    void Information_show();
    void right_show();
    void line_area_word_next(int index);
    void line_repeat(int index);
    void line_results_show();
signals:
    void line_right_show(int index, int status, int flag);
    void game_word_show(list<char *> *letters);
    void right_or_error(int result);
    void mword_show(int show);
private:
    line_vocable small_letter[29];          /* +0x9c a..z ' . - */
    line_vocable big_letter[26];            /* +0x354 A..Z */
    list<line_vocable *> *small_list;       /* +0x5c4 loaded small letters */
    list<line_vocable *> *big_list;         /* +0x5c8 loaded big letters */
    list<line_vocable *> *word_list;        /* +0x5cc letters on the grid */
    list<char *> *pick_list;                /* +0x5d0 letters picked by the line */
    WordQueue *wordqueue;           /* +0x5d4 */
    int word_index;                 /* +0x5d8 */
    int grid_n;                     /* +0x5dc 3, 4 (5) */
    int cells;                      /* +0x5e0 9, 16 (25) */
    int cur_status;                 /* +0x5e4 1 = playing */
    int cur_mouse_move;             /* +0x5e8 */
    int result;                     /* +0x5ec 2 right, 4 wrong */
    int again;                      /* +0x5f0 */
    int next;                       /* +0x5f4 */
    int ready;                      /* +0x5f8 "ready go" picture shown */
    int started;                    /* +0x5fc */
    int cell_x[25];                 /* +0x600 */
    int cell_y[25];                 /* +0x664 */
    int col_x[6];                   /* +0x6c8 */
    int row_y[6];                   /* +0x6e0 */
    int last_cell;                  /* +0x6f8 */
    int last_x;                     /* +0x6fc */
    int last_y;                     /* +0x700 */
    int press_x;                    /* +0x704 */
    int press_y;                    /* +0x708 */
    int layout;                     /* +0x70c 1..8, the path of Init_window */
    int center_x[4];                /* +0x710 */
    int center_y[4];                /* +0x720 */
    char *word;                     /* +0x730 new char[25] */
    char grid[25];                  /* +0x734 letter of each cell */
    char cur_letter;                /* +0x74d */
    int pos9_x[3][3];                  /* +0x750 letter positions, 3x3 */
    int pos9_y[3][3];                  /* +0x774 */
    int pos16_x[4][4];                /* +0x798 4x4 */
    int pos16_y[4][4];                /* +0x7d8 */
    int pos25_x[5][5];                /* +0x818 5x5 */
    int pos25_y[5][5];                /* +0x87c */
    QPainter *line_painter;         /* +0x8e0 on pix_back */
    QPainter *pix_painter;          /* +0x8e4 */
    QPixmap pix_back;               /* +0x8e8 _spelling.png */
    QPixmap pix_picture;            /* +0x8f8 the word's picture */
    QPixmap pix_default;            /* +0x908 back_pixNN.png */
    QPixmap pix_ready;              /* +0x918 */
    QPixmap *pix_buffer;            /* +0x928 */
    QPixmap pack_pix[25];           /* +0x92c picture pieces */
    QPixmap word_pic[25];           /* +0xabc letter of each cell */
    QRect rect;                     /* +0xc4c */
    QTimer *timer;                  /* +0xc5c */
};

#endif
