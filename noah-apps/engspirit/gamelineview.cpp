/*
 * gamelineview.cpp: game_line_view, the letter grid of the line game
 * (vendor TU 0x5323a0..0x55d2e4; includes <iostream>; the static init at
 * 0x532418 also builds the two letter-picture name tables). Functions in
 * vendor address order. Init_window (125 KB of code in the vendor binary)
 * places the letters along one of eight paths per grid size.
 */
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qcolor.h>
#include <qpen.h>
#include <qbrush.h>
#include <qtimer.h>
#include <qstring.h>

#include "gamelineview.h"
#include "wordqueue.h"
#include "qpetsoundplayer.h"
#include "ressave.h"
#include <qlist.h>      /* the vendor TU emitted QGList::count() (its .pdr, notes 17) */

using namespace std;

/* .data 0x722490 (name guessed): the number of each grid cell, row by row */
static int cell_no[25] = {
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20,
    21, 22, 23, 24, 25
};

/* .bss 0x73aa24 and 0x73aa98 (names guessed) */
static QString line_small_pic[29] = {
    "/word/small_30/a.png", "/word/small_30/b.png", "/word/small_30/c.png",
    "/word/small_30/d.png", "/word/small_30/e.png", "/word/small_30/f.png",
    "/word/small_30/g.png", "/word/small_30/h.png", "/word/small_30/i.png",
    "/word/small_30/j.png", "/word/small_30/k.png", "/word/small_30/l.png",
    "/word/small_30/m.png", "/word/small_30/n.png", "/word/small_30/o.png",
    "/word/small_30/p.png", "/word/small_30/q.png", "/word/small_30/r.png",
    "/word/small_30/s.png", "/word/small_30/t.png", "/word/small_30/u.png",
    "/word/small_30/v.png", "/word/small_30/w.png", "/word/small_30/x.png",
    "/word/small_30/y.png", "/word/small_30/z.png", "/word/small_30/_'_.png",
    "/word/small_30/_._.png", "/word/small_30/_-_.png"
};
static QString line_big_pic[26] = {
    "/word/big_30/a.png", "/word/big_30/b.png", "/word/big_30/c.png",
    "/word/big_30/d.png", "/word/big_30/e.png", "/word/big_30/f.png",
    "/word/big_30/g.png", "/word/big_30/h.png", "/word/big_30/i.png",
    "/word/big_30/j.png", "/word/big_30/k.png", "/word/big_30/l.png",
    "/word/big_30/m.png", "/word/big_30/n.png", "/word/big_30/o.png",
    "/word/big_30/p.png", "/word/big_30/q.png", "/word/big_30/r.png",
    "/word/big_30/s.png", "/word/big_30/t.png", "/word/big_30/u.png",
    "/word/big_30/v.png", "/word/big_30/w.png", "/word/big_30/x.png",
    "/word/big_30/y.png", "/word/big_30/z.png"
};

game_line_view::game_line_view(WordQueue *queue, int index, QWidget *parent, const char *name,
                               WFlags f)
    : QWidget(parent, name)
{
    setBackgroundMode(NoBackground);
    wordqueue = queue;
    word_index = index;
    cout << " 传进来的单词 " << (const char *)wordqueue->getWord(word_index) << endl;
    cout << " 单词转换后 " << wordqueue->getWord(word_index).latin1() << endl;
    setGeometry(148, 65, 120, 120);
    small_list = new list<line_vocable *>;
    word_list = new list<line_vocable *>;
    big_list = new list<line_vocable *>;
    pick_list = new list<char *>;
    word = new char[25];
    cells = 9;
    cur_status = 0;
    result = 1;
    cur_mouse_move = 0;
    again = 0;
    next = 0;
    ready = 1;
    grid_n = 0;
    last_cell = 0;
    last_x = 0;
    last_y = 0;
    press_x = 0;
    press_y = 0;
    layout = 0;
    started = 0;
    memset(center_x, 0, sizeof(center_x));
    memset(center_y, 0, sizeof(center_y));
    memset(cell_x, 0, sizeof(cell_x));
    memset(cell_y, 0, sizeof(cell_y));
    memset(col_x, 0, sizeof(col_x));
    memset(row_y, 0, sizeof(row_y));
    memset(pos9_x, 0, sizeof(pos9_x));
    memset(pos9_y, 0, sizeof(pos9_y));
    memset(pos16_x, 0, sizeof(pos16_x));
    memset(pos16_y, 0, sizeof(pos16_y));
    memset(pos25_x, 0, sizeof(pos25_x));
    memset(pos25_y, 0, sizeof(pos25_y));
    Init_line_view();
    Init_full_word();
    Init_word(wordqueue->getWord(word_index).latin1());
    pix_painter = new QPainter(this);
    QRect r = paintRect();
    pix_buffer = new QPixmap(r.size());
    pix_buffer->fill(white);
    line_painter = new QPainter(&pix_back, this);
    timer = new QTimer(this);
    bitBlt(pix_buffer, 0, 0, &pix_back, 0, 0, pix_back.size().width(),
           pix_back.size().height());
    Init_window();
    connect(timer, SIGNAL(timeout()), this, SLOT(line_results_show()));
    puts("gmae_bas_view ok!");
}

/* Vendor quirks: center_x/center_y have room for 4 columns (a 5x5 grid
 * would overrun them); three unused locals (u1..u3). */
void game_line_view::divide_up_picture(int len)
{
    list<line_vocable *>::iterator it;
    int w = pix_back.size().width();
    int h = pix_back.size().height();
    int row = 0;
    int col = 0;
    int k = 0;
    int u1 = 0;
    int ty = 0;
    int u2 = 0;
    int u3 = 0;
    int cw = 0;
    int ch = 0;
    int pw = 0;
    int ph = 0;
    cw = w / grid_n;
    ch = h / grid_n;
    cout << " 方格宽 " << cw << endl;
    cout << " 方格高 " << ch << endl;
    for (it = word_list->begin(); it != word_list->end(); it++) {
        pw = (*it)->pix.size().width();
        ph = (*it)->pix.size().height();
        if (col % grid_n == 0) {
            col = 0;
            if (cells == 9) {
                pos9_x[row][col] = rect.x() + cw * col + cw / 2 - pw / 2;
                pos9_y[row][col] = rect.y() + ch * row + ch / 2 - ph / 2;
                cell_x[k] = pos9_x[row][col] - cw / 2 + pw / 2;
                cell_y[k] = pos9_y[row][col] - ch / 2 + ph / 2;
            } else if (cells == 16) {
                pos16_x[row][col] = rect.x() + cw * col + cw / 2 - pw / 2;
                pos16_y[row][col] = rect.y() + ch * row + ch / 2 - ph / 2;
                cell_x[k] = pos16_x[row][col] - cw / 2 + pw / 2;
                cell_y[k] = pos16_y[row][col] - ch / 2 + ph / 2;
            } else if (cells == 25) {
                pos25_x[row][col] = rect.x() + cw * col + cw / 2 - pw / 2;
                pos25_y[row][col] = rect.y() + ch * row + ch / 2 - ph / 2;
                ty = pos25_y[row][col];
                cell_x[k] = pos25_x[row][col] - cw / 2 + pw / 2;
                cell_y[k] = ty - ch / 2 + ph / 2;
            }
            row++;
        } else if (cells == 9) {
            pos9_x[row - 1][col] = rect.x() + cw * col + cw / 2 - pw / 2;
            pos9_y[row - 1][col] = rect.y() + ch * (row - 1) + ch / 2 - ph / 2;
            cell_x[k] = pos9_x[row - 1][col] - cw / 2 + pw / 2;
            cell_y[k] = pos9_y[row - 1][col] - ch / 2 + ph / 2;
        } else if (cells == 16) {
            pos16_x[row - 1][col] = rect.x() + cw * col + cw / 2 - pw / 2;
            pos16_y[row - 1][col] = rect.y() + ch * (row - 1) + ch / 2 - ph / 2;
            cell_x[k] = pos16_x[row - 1][col] - cw / 2 + pw / 2;
            cell_y[k] = pos16_y[row - 1][col] - ch / 2 + ph / 2;
        } else if (cells == 25) {
            pos25_x[row - 1][col] = rect.x() + cw * col + cw / 2 - pw / 2;
            pos25_y[row - 1][col] = ty;
            cell_x[k] = pos25_x[row - 1][col] - cw / 2 + pw / 2;
            cell_y[k] = ty - ch / 2 + ph / 2;
        }
        col++;
        k++;
    }
    for (row = 0; row < grid_n + 1; row++) {
        if (row < grid_n) {
            col_x[row] = cell_x[row];
            row_y[row] = cell_y[grid_n * row];
        } else {
            col_x[row] = col_x[row - 1] + cw;
            row_y[row] = row_y[row - 1] + ch;
        }
    }
    for (row = 0; row < grid_n; row++) {
        center_x[row] = cell_x[row] + cw / 2;
        center_y[row] = cell_y[grid_n * row] + ch / 2;
    }
}

game_line_view::~game_line_view()
{
    cout << " ==== game_line_view::~game_line_view ==== " << endl;
    delete small_list;
    delete big_list;
    delete word_list;
    delete pick_list;
    /* Vendor quirk: allocated with new[] */
    delete word;
    delete line_painter;
    delete pix_painter;
    delete pix_buffer;
    delete timer;
}

/* Vendor quirk: unused locals j and sample. */
void game_line_view::Init_word(const char *w)
{
    int i = 0;
    int j = 0;
    char sample[30] = "thank";
    char buf[30] = "";
    list<line_vocable *>::iterator it;
    list<line_vocable *>::iterator it2;
    strcpy(word, w);
    strcpy(buf, word_rectify(word));
    for (; i < strlen(buf); i++) {
        for (it = small_list->begin(); it != small_list->end(); it++) {
            if ((*it)->letter == *(buf + i)) {
                word_list->push_back(*it);
                break;
            }
        }
        for (it2 = big_list->begin(); it2 != big_list->end(); it2++) {
            if ((*it2)->letter == *(buf + i)) {
                word_list->push_back(*it2);
                break;
            }
        }
    }
    divide_up_picture(strlen(word));
}

void game_line_view::Init_full_word()
{
    for (int i = 0; i < 26; i++) {
        small_letter[i].id = i;
        small_letter[i].letter = i + 'a';
        if (small_letter[i].pix.load("/mnt/Data/pe/icons/line" + line_small_pic[i]))
            small_list->push_back(&small_letter[i]);
        big_letter[i].id = i;
        big_letter[i].letter = i + 'A';
        if (big_letter[i].pix.load("/mnt/Data/pe/icons/line" + line_big_pic[i]))
            big_list->push_back(&big_letter[i]);
    }
    small_letter[26].id = 26;
    small_letter[26].letter = '\'';
    if (small_letter[26].pix.load("/mnt/Data/pe/icons/line" + line_small_pic[26]))
        small_list->push_back(&small_letter[26]);
    small_letter[27].id = 27;
    small_letter[27].letter = '.';
    if (small_letter[27].pix.load("/mnt/Data/pe/icons/line" + line_small_pic[27]))
        small_list->push_back(&small_letter[27]);
    small_letter[28].id = 28;
    small_letter[28].letter = '-';
    if (small_letter[28].pix.load("/mnt/Data/pe/icons/line" + line_small_pic[28]))
        small_list->push_back(&small_letter[28]);
}

/* The vendor indexes the position tables and sets slot relative to the
 * loop counters (pos9_x[vrow + 1][hrow - 1], slot = hrow + 2, ...), not with
 * constants; in each branch the counters hold known values, so the cells
 * are fixed ones. */
void game_line_view::Init_window()
{
    int vrow = 0;
    int hrow = 0;
    int col = 0;
    int slot = 0;
    int r1 = 0;
    int r2 = 0;
    list<line_vocable *>::iterator it;
    srand(time(0));
    r1 = rand() % 2;
    r2 = rand() % 2;
    bitBlt(&pix_back, 0, 0, pix_buffer, 0, 0, pix_buffer->size().width(),
           pix_buffer->size().height());
    QColor color(255, 204, 0);
    QPainter p(&pix_back, this);
    if (cells == 9) {
        p.fillRect(pix_back.size().width() / grid_n - 2, 0, 4, 120, QBrush(color));
        p.fillRect(pix_back.size().width() / grid_n * 2 - 2, 0, 4, 120, QBrush(color));
        p.fillRect(0, pix_back.size().height() / grid_n - 2, 120, 4, QBrush(color));
        p.fillRect(0, pix_back.size().height() / grid_n * 2 - 2, 120, 4, QBrush(color));
        if (started == 1) {
            if (r2 == 0 && r1 == 0) {
                if (rand() % 2) {
                    layout = 1;
                    for (it = word_list->begin(); it != word_list->end(); it++) {
                        if (col > grid_n - 1) {
                            col = 0;
                            vrow++;
                        }
                        if (vrow == 0) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow][hrow],
                                             pos9_y[vrow][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            } else if (col == 1) {
                                p.drawPixmap(pos9_x[vrow][hrow + 1],
                                             pos9_y[vrow][hrow + 1],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 2) {
                                p.drawPixmap(pos9_x[vrow][hrow + 2],
                                             pos9_y[vrow][hrow + 2],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            }
                        } else if (vrow == 1) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow][hrow] + pix_back.size().width() / grid_n * 2,
                                             pos9_y[vrow][hrow + 2],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 1) {
                                p.drawPixmap(pos9_x[vrow][hrow + 1],
                                             pos9_y[vrow][hrow + 1],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 2) {
                                p.drawPixmap(pos9_x[vrow][hrow + 2] - pix_back.size().width() / grid_n * 2,
                                             pos9_y[vrow][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            }
                        } else if (vrow == 2) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow][hrow],
                                             pos9_y[vrow][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            } else if (col == 1) {
                                p.drawPixmap(pos9_x[vrow][hrow + 1],
                                             pos9_y[vrow][hrow + 1],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 2) {
                                p.drawPixmap(pos9_x[vrow][hrow + 2],
                                             pos9_y[vrow][hrow + 2],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            }
                        }
                        grid[grid_n * vrow + slot] = (*it)->letter;
                        word_pic[grid_n * vrow + slot] = (*it)->pix;
                        col++;
                    }
                } else {
                    layout = 2;
                    for (it = word_list->begin(); it != word_list->end(); it++) {
                        if (col > grid_n - 1) {
                            col = 0;
                            hrow++;
                        }
                        if (hrow == 0) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow][hrow],
                                             pos9_y[vrow][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos9_x[vrow][hrow + 1] - pix_back.size().width() / grid_n,
                                             pos9_y[vrow][hrow + 1] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos9_x[vrow][hrow + 2] - pix_back.size().width() / grid_n * 2,
                                             pos9_y[vrow][hrow + 2] + pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                        } else if (hrow == 1) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow + 1][hrow - 1] + pix_back.size().width() / grid_n,
                                             pos9_y[vrow + 1][hrow - 1] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos9_x[vrow + 1][hrow],
                                             pos9_y[vrow + 1][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos9_x[vrow + 1][hrow + 1] - pix_back.size().width() / grid_n,
                                             pos9_y[vrow + 1][hrow + 1] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                        } else if (hrow == 2) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow + 2][hrow - 2] + pix_back.size().width() / grid_n * 2,
                                             pos9_y[vrow + 2][hrow - 2] - pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos9_x[vrow + 2][hrow - 1] + pix_back.size().width() / grid_n,
                                             pos9_y[vrow + 2][hrow - 1] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos9_x[vrow + 2][hrow],
                                             pos9_y[vrow + 2][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                        }
                        grid[grid_n * slot + hrow] = (*it)->letter;
                        word_pic[grid_n * slot + hrow] = (*it)->pix;
                        col++;
                    }
                }
            } else if (r2 == 0 && r1 == 1) {
                if (rand() % 2) {
                    layout = 3;
                    for (it = word_list->begin(); it != word_list->end(); it++) {
                        if (col > grid_n - 1) {
                            col = 0;
                            vrow++;
                        }
                        if (vrow == 0) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow][hrow] + pix_back.size().width() / grid_n * 2,
                                             pos9_y[vrow][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 1) {
                                p.drawPixmap(pos9_x[vrow][hrow + 1],
                                             pos9_y[vrow][hrow + 1],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 2) {
                                p.drawPixmap(pos9_x[vrow][hrow + 2] - pix_back.size().width() / grid_n * 2,
                                             pos9_y[vrow][hrow + 2],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            }
                        } else if (vrow == 1) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow][hrow],
                                             pos9_y[vrow][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            } else if (col == 1) {
                                p.drawPixmap(pos9_x[vrow][hrow + 1],
                                             pos9_y[vrow][hrow + 1],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 2) {
                                p.drawPixmap(pos9_x[vrow][hrow + 2],
                                             pos9_y[vrow][hrow + 2],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            }
                        } else if (vrow == 2) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow][hrow] + pix_back.size().width() / grid_n * 2,
                                             pos9_y[vrow][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 1) {
                                p.drawPixmap(pos9_x[vrow][hrow + 1],
                                             pos9_y[vrow][hrow + 1],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 2) {
                                p.drawPixmap(pos9_x[vrow][hrow + 2] - pix_back.size().width() / grid_n * 2,
                                             pos9_y[vrow][hrow + 2],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            }
                        }
                        grid[grid_n * vrow + slot] = (*it)->letter;
                        word_pic[grid_n * vrow + slot] = (*it)->pix;
                        col++;
                    }
                } else {
                    layout = 4;
                    hrow = 2;
                    for (it = word_list->begin(); it != word_list->end(); it++) {
                        if (col > grid_n - 1) {
                            col = 0;
                            hrow--;
                        }
                        if (hrow == 0) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow + 2][hrow],
                                             pos9_y[vrow + 2][hrow] - pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos9_x[vrow + 2][hrow + 1] - pix_back.size().width() / grid_n,
                                             pos9_y[vrow + 2][hrow + 1] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos9_x[vrow + 2][hrow + 2] - pix_back.size().width() / grid_n * 2,
                                             pos9_y[vrow + 2][hrow + 2],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                        } else if (hrow == 1) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow + 1][hrow - 1] + pix_back.size().width() / grid_n,
                                             pos9_y[vrow + 1][hrow - 1] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos9_x[vrow + 1][hrow],
                                             pos9_y[vrow + 1][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos9_x[vrow + 1][hrow + 1] - pix_back.size().width() / grid_n,
                                             pos9_y[vrow + 1][hrow + 1] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                        } else if (hrow == 2) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow][hrow - 2] + pix_back.size().width() / grid_n * 2,
                                             pos9_y[vrow][hrow - 2],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos9_x[vrow][hrow - 1] + pix_back.size().width() / grid_n,
                                             pos9_y[vrow][hrow - 1] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos9_x[vrow][hrow],
                                             pos9_y[vrow][hrow] + pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                        }
                        grid[grid_n * slot + hrow] = (*it)->letter;
                        word_pic[grid_n * slot + hrow] = (*it)->pix;
                        col++;
                    }
                }
            } else if (r2 == 1 && r1 == 0) {
                if (rand() % 2) {
                    layout = 5;
                    vrow = 2;
                    for (it = word_list->begin(); it != word_list->end(); it++) {
                        if (col > grid_n - 1) {
                            col = 0;
                            vrow--;
                        }
                        if (vrow == 0) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow + 2][hrow],
                                             pos9_y[vrow + 2][hrow] - pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            } else if (col == 1) {
                                p.drawPixmap(pos9_x[vrow + 2][hrow + 1],
                                             pos9_y[vrow + 2][hrow + 1] - pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 2) {
                                p.drawPixmap(pos9_x[vrow + 2][hrow + 2],
                                             pos9_y[vrow + 2][hrow + 2] - pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            }
                        } else if (vrow == 1) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow][hrow] + pix_back.size().width() / grid_n * 2,
                                             pos9_y[vrow][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 1) {
                                p.drawPixmap(pos9_x[vrow][hrow + 1],
                                             pos9_y[vrow][hrow + 1],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 2) {
                                p.drawPixmap(pos9_x[vrow][hrow + 2] - pix_back.size().width() / grid_n * 2,
                                             pos9_y[vrow][hrow + 2],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            }
                        } else if (vrow == 2) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow - 2][hrow],
                                             pos9_y[vrow - 2][hrow] + pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            } else if (col == 1) {
                                p.drawPixmap(pos9_x[vrow - 2][hrow + 1],
                                             pos9_y[vrow - 2][hrow + 1] + pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 2) {
                                p.drawPixmap(pos9_x[vrow - 2][hrow + 2],
                                             pos9_y[vrow - 2][hrow + 2] + pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            }
                        }
                        grid[grid_n * vrow + slot] = (*it)->letter;
                        word_pic[grid_n * vrow + slot] = (*it)->pix;
                        col++;
                    }
                } else {
                    layout = 6;
                    for (it = word_list->begin(); it != word_list->end(); it++) {
                        if (col > grid_n - 1) {
                            col = 0;
                            hrow++;
                        }
                        if (hrow == 0) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow][hrow],
                                             pos9_y[vrow][hrow] + pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos9_x[vrow][hrow + 1] - pix_back.size().width() / grid_n,
                                             pos9_y[vrow][hrow + 1] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos9_x[vrow][hrow + 2] - pix_back.size().width() / grid_n * 2,
                                             pos9_y[vrow][hrow + 2],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                        } else if (hrow == 1) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow + 1][hrow - 1] + pix_back.size().width() / grid_n,
                                             pos9_y[vrow + 1][hrow - 1] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos9_x[vrow + 1][hrow],
                                             pos9_y[vrow + 1][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos9_x[vrow + 1][hrow + 1] - pix_back.size().width() / grid_n,
                                             pos9_y[vrow + 1][hrow + 1] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                        } else if (hrow == 2) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow + 2][hrow - 2] + pix_back.size().width() / grid_n * 2,
                                             pos9_y[vrow + 2][hrow - 2],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos9_x[vrow + 2][hrow - 1] + pix_back.size().width() / grid_n,
                                             pos9_y[vrow + 2][hrow - 1] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos9_x[vrow + 2][hrow],
                                             pos9_y[vrow + 2][hrow] - pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                        }
                        grid[grid_n * slot + hrow] = (*it)->letter;
                        word_pic[grid_n * slot + hrow] = (*it)->pix;
                        col++;
                    }
                }
            } else if (r2 == 1 && r1 == 1) {
                if (rand() % 2) {
                    layout = 7;
                    vrow = 2;
                    for (it = word_list->begin(); it != word_list->end(); it++) {
                        if (col > grid_n - 1) {
                            col = 0;
                            vrow--;
                        }
                        if (vrow == 0) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow + 2][hrow] + pix_back.size().width() / grid_n * 2,
                                             pos9_y[vrow + 2][hrow] - pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 1) {
                                p.drawPixmap(pos9_x[vrow + 2][hrow + 1],
                                             pos9_y[vrow + 2][hrow + 1] - pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 2) {
                                p.drawPixmap(pos9_x[vrow + 2][hrow + 2] - pix_back.size().width() / grid_n * 2,
                                             pos9_y[vrow + 2][hrow + 2] - pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            }
                        } else if (vrow == 1) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow][hrow],
                                             pos9_y[vrow][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            } else if (col == 1) {
                                p.drawPixmap(pos9_x[vrow][hrow + 1],
                                             pos9_y[vrow][hrow + 1],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 2) {
                                p.drawPixmap(pos9_x[vrow][hrow + 2],
                                             pos9_y[vrow][hrow + 2],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            }
                        } else if (vrow == 2) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow - 2][hrow] + pix_back.size().width() / grid_n * 2,
                                             pos9_y[vrow - 2][hrow] + pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 1) {
                                p.drawPixmap(pos9_x[vrow - 2][hrow + 1],
                                             pos9_y[vrow - 2][hrow + 1] + pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 2) {
                                p.drawPixmap(pos9_x[vrow - 2][hrow + 2] - pix_back.size().width() / grid_n * 2,
                                             pos9_y[vrow - 2][hrow + 2] + pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            }
                        }
                        grid[grid_n * vrow + slot] = (*it)->letter;
                        word_pic[grid_n * vrow + slot] = (*it)->pix;
                        col++;
                    }
                } else {
                    layout = 8;
                    hrow = 2;
                    for (it = word_list->begin(); it != word_list->end(); it++) {
                        if (col > grid_n - 1) {
                            col = 0;
                            hrow--;
                        }
                        if (hrow == 0) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow + 2][hrow],
                                             pos9_y[vrow + 2][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos9_x[vrow + 2][hrow + 1] - pix_back.size().width() / grid_n,
                                             pos9_y[vrow + 2][hrow + 1] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos9_x[vrow + 2][hrow + 2] - pix_back.size().width() / grid_n * 2,
                                             pos9_y[vrow + 2][hrow + 2] - pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                        } else if (hrow == 1) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow + 1][hrow - 1] + pix_back.size().width() / grid_n,
                                             pos9_y[vrow + 1][hrow - 1] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos9_x[vrow + 1][hrow],
                                             pos9_y[vrow + 1][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos9_x[vrow + 1][hrow + 1] - pix_back.size().width() / grid_n,
                                             pos9_y[vrow + 1][hrow + 1] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                        } else if (hrow == 2) {
                            if (col == 0) {
                                p.drawPixmap(pos9_x[vrow][hrow - 2] + pix_back.size().width() / grid_n * 2,
                                             pos9_y[vrow][hrow - 2] + pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos9_x[vrow][hrow - 1] + pix_back.size().width() / grid_n,
                                             pos9_y[vrow][hrow - 1] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos9_x[vrow][hrow],
                                             pos9_y[vrow][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                        }
                        grid[grid_n * slot + hrow] = (*it)->letter;
                        word_pic[grid_n * slot + hrow] = (*it)->pix;
                        col++;
                    }
                }
            }
        }
    } else if (cells == 16) {
        p.fillRect(pix_back.size().width() / grid_n - 1, 0, 2, 120, QBrush(color));
        p.fillRect(pix_back.size().width() / grid_n * 2 - 1, 0, 2, 120, QBrush(color));
        p.fillRect(pix_back.size().width() / grid_n * 3 - 1, 0, 2, 120, QBrush(color));
        p.fillRect(0, pix_back.size().height() / grid_n - 1, 120, 2, QBrush(color));
        p.fillRect(0, pix_back.size().height() / grid_n * 2 - 1, 120, 2, QBrush(color));
        p.fillRect(0, pix_back.size().height() / grid_n * 3 - 1, 120, 2, QBrush(color));
        if (started == 1) {
            if (r2 == 0 && r1 == 0) {
                if (rand() % 2) {
                    layout = 1;
                    for (it = word_list->begin(); it != word_list->end(); it++) {
                        if (col > grid_n - 1) {
                            col = 0;
                            vrow++;
                        }
                        if (vrow == 0) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow][hrow],
                                             pos16_y[vrow][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            } else if (col == 1) {
                                p.drawPixmap(pos16_x[vrow][hrow + 1],
                                             pos16_y[vrow][hrow + 1],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 2) {
                                p.drawPixmap(pos16_x[vrow][hrow + 2],
                                             pos16_y[vrow][hrow + 2],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 3) {
                                p.drawPixmap(pos16_x[vrow][hrow + 3],
                                             pos16_y[vrow][hrow + 3],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 3;
                            }
                        } else if (vrow == 1) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow][hrow] + pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 3;
                            } else if (col == 1) {
                                p.drawPixmap(pos16_x[vrow][hrow + 1] + pix_back.size().width() / grid_n,
                                             pos16_y[vrow][hrow + 1],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 2) {
                                p.drawPixmap(pos16_x[vrow][hrow + 2] - pix_back.size().width() / grid_n,
                                             pos16_y[vrow][hrow + 2],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 3) {
                                p.drawPixmap(pos16_x[vrow][hrow + 3] - pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow][hrow + 3],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            }
                        } else if (vrow == 2) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow][hrow],
                                             pos16_y[vrow][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            } else if (col == 1) {
                                p.drawPixmap(pos16_x[vrow][hrow + 1],
                                             pos16_y[vrow][hrow + 1],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 2) {
                                p.drawPixmap(pos16_x[vrow][hrow + 2],
                                             pos16_y[vrow][hrow + 2],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 3) {
                                p.drawPixmap(pos16_x[vrow][hrow + 3],
                                             pos16_y[vrow][hrow + 3],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 3;
                            }
                        } else if (vrow == 3) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow][hrow] + pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 3;
                            } else if (col == 1) {
                                p.drawPixmap(pos16_x[vrow][hrow + 1] + pix_back.size().width() / grid_n,
                                             pos16_y[vrow][hrow + 1],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 2) {
                                p.drawPixmap(pos16_x[vrow][hrow + 2] - pix_back.size().width() / grid_n,
                                             pos16_y[vrow][hrow + 2],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 3) {
                                p.drawPixmap(pos16_x[vrow][hrow + 3] - pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow][hrow + 3],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            }
                        }
                        grid[grid_n * vrow + slot] = (*it)->letter;
                        word_pic[grid_n * vrow + slot] = (*it)->pix;
                        col++;
                    }
                } else {
                    layout = 2;
                    for (it = word_list->begin(); it != word_list->end(); it++) {
                        if (col > grid_n - 1) {
                            col = 0;
                            hrow++;
                        }
                        if (hrow == 0) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow][hrow],
                                             pos16_y[vrow][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos16_x[vrow][hrow + 1] - pix_back.size().width() / grid_n,
                                             pos16_y[vrow][hrow + 1] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos16_x[vrow][hrow + 2] - pix_back.size().width() / grid_n * 2,
                                             pos16_y[vrow][hrow + 2] + pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 3) {
                                p.drawPixmap(pos16_x[vrow][hrow + 3] - pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow][hrow + 3] + pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 3;
                            }
                        } else if (hrow == 1) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow - 1] + pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 1][hrow - 1] + pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 3;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow],
                                             pos16_y[vrow + 1][hrow] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow + 1] - pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 1][hrow + 1],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 3) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow + 2] - pix_back.size().width() / grid_n * 2,
                                             pos16_y[vrow + 1][hrow + 2] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                        } else if (hrow == 2) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow + 2][hrow - 2] + pix_back.size().width() / grid_n * 2,
                                             pos16_y[vrow + 2][hrow - 2] - pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos16_x[vrow + 2][hrow - 1] + pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 2][hrow - 1] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos16_x[vrow + 2][hrow],
                                             pos16_y[vrow + 2][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 3) {
                                p.drawPixmap(pos16_x[vrow + 2][hrow + 1] - pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 2][hrow + 1] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 3;
                            }
                        } else if (hrow == 3) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow - 3] + pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow + 3][hrow - 3],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 3;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow - 2] + pix_back.size().width() / grid_n * 2,
                                             pos16_y[vrow + 3][hrow - 2] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow - 1] + pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 3][hrow - 1] - pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 3) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow],
                                             pos16_y[vrow + 3][hrow] - pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                        }
                        grid[grid_n * slot + hrow] = (*it)->letter;
                        word_pic[grid_n * slot + hrow] = (*it)->pix;
                        col++;
                    }
                }
            } else if (r2 == 0 && r1 == 1) {
                if (rand() % 2) {
                    layout = 3;
                    for (it = word_list->begin(); it != word_list->end(); it++) {
                        if (col > grid_n - 1) {
                            col = 0;
                            vrow++;
                        }
                        if (vrow == 0) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow][hrow] + pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 3;
                            } else if (col == 1) {
                                p.drawPixmap(pos16_x[vrow][hrow + 1] + pix_back.size().width() / grid_n,
                                             pos16_y[vrow][hrow + 1],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 2) {
                                p.drawPixmap(pos16_x[vrow][hrow + 2] - pix_back.size().width() / grid_n,
                                             pos16_y[vrow][hrow + 2],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 3) {
                                p.drawPixmap(pos16_x[vrow][hrow + 3] - pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow][hrow + 3],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            }
                        } else if (vrow == 1) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow][hrow],
                                             pos16_y[vrow][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            } else if (col == 1) {
                                p.drawPixmap(pos16_x[vrow][hrow + 1],
                                             pos16_y[vrow][hrow + 1],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 2) {
                                p.drawPixmap(pos16_x[vrow][hrow + 2],
                                             pos16_y[vrow][hrow + 2],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 3) {
                                p.drawPixmap(pos16_x[vrow][hrow + 3],
                                             pos16_y[vrow][hrow + 3],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 3;
                            }
                        } else if (vrow == 2) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow][hrow] + pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 3;
                            } else if (col == 1) {
                                p.drawPixmap(pos16_x[vrow][hrow + 1] + pix_back.size().width() / grid_n,
                                             pos16_y[vrow][hrow + 1],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 2) {
                                p.drawPixmap(pos16_x[vrow][hrow + 2] - pix_back.size().width() / grid_n,
                                             pos16_y[vrow][hrow + 2],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 3) {
                                p.drawPixmap(pos16_x[vrow][hrow + 3] - pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow][hrow + 3],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            }
                        } else if (vrow == 3) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow][hrow],
                                             pos16_y[vrow][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            } else if (col == 1) {
                                p.drawPixmap(pos16_x[vrow][hrow + 1],
                                             pos16_y[vrow][hrow + 1],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 2) {
                                p.drawPixmap(pos16_x[vrow][hrow + 2],
                                             pos16_y[vrow][hrow + 2],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 3) {
                                p.drawPixmap(pos16_x[vrow][hrow + 3],
                                             pos16_y[vrow][hrow + 3],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 3;
                            }
                        }
                        grid[grid_n * vrow + slot] = (*it)->letter;
                        word_pic[grid_n * vrow + slot] = (*it)->pix;
                        col++;
                    }
                } else {
                    layout = 4;
                    hrow = 3;
                    for (it = word_list->begin(); it != word_list->end(); it++) {
                        if (col > grid_n - 1) {
                            col = 0;
                            hrow--;
                        }
                        if (hrow == 0) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow],
                                             pos16_y[vrow + 3][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 3;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow + 1] - pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 3][hrow + 1] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow + 2] - pix_back.size().width() / grid_n * 2,
                                             pos16_y[vrow + 3][hrow + 2] - pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 3) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow + 3] - pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow + 3][hrow + 3] - pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                        } else if (hrow == 1) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow + 2][hrow - 1] + pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 2][hrow - 1] - pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos16_x[vrow + 2][hrow],
                                             pos16_y[vrow + 2][hrow] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos16_x[vrow + 2][hrow + 1] - pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 2][hrow + 1],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 3) {
                                p.drawPixmap(pos16_x[vrow + 2][hrow + 2] - pix_back.size().width() / grid_n * 2,
                                             pos16_y[vrow + 2][hrow + 2] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 3;
                            }
                        } else if (hrow == 2) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow - 2] + pix_back.size().width() / grid_n * 2,
                                             pos16_y[vrow + 1][hrow - 2] + pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 3;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow - 1] + pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 1][hrow - 1] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow],
                                             pos16_y[vrow + 1][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 3) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow + 1] - pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 1][hrow + 1] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                        } else if (hrow == 3) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow][hrow - 3] + pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow][hrow - 3],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos16_x[vrow][hrow - 2] + pix_back.size().width() / grid_n * 2,
                                             pos16_y[vrow][hrow - 2] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos16_x[vrow][hrow - 1] + pix_back.size().width() / grid_n,
                                             pos16_y[vrow][hrow - 1] + pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 3) {
                                p.drawPixmap(pos16_x[vrow][hrow],
                                             pos16_y[vrow][hrow] + pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 3;
                            }
                        }
                        grid[grid_n * slot + hrow] = (*it)->letter;
                        word_pic[grid_n * slot + hrow] = (*it)->pix;
                        col++;
                    }
                }
            } else if (r2 == 1 && r1 == 0) {
                if (rand() % 2) {
                    layout = 5;
                    vrow = 3;
                    for (it = word_list->begin(); it != word_list->end(); it++) {
                        if (col > grid_n - 1) {
                            col = 0;
                            vrow--;
                        }
                        if (vrow == 0) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow] + pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow + 3][hrow] - pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 3;
                            } else if (col == 1) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow + 1] + pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 3][hrow + 1] - pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 2) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow + 2] - pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 3][hrow + 2] - pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 3) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow + 3] - pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow + 3][hrow + 3] - pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            }
                        } else if (vrow == 1) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow],
                                             pos16_y[vrow + 1][hrow] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            } else if (col == 1) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow + 1],
                                             pos16_y[vrow + 1][hrow + 1] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 2) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow + 2],
                                             pos16_y[vrow + 1][hrow + 2] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 3) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow + 3],
                                             pos16_y[vrow + 1][hrow + 3] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 3;
                            }
                        } else if (vrow == 2) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow - 1][hrow] + pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow - 1][hrow] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 3;
                            } else if (col == 1) {
                                p.drawPixmap(pos16_x[vrow - 1][hrow + 1] + pix_back.size().width() / grid_n,
                                             pos16_y[vrow - 1][hrow + 1] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 2) {
                                p.drawPixmap(pos16_x[vrow - 1][hrow + 2] - pix_back.size().width() / grid_n,
                                             pos16_y[vrow - 1][hrow + 2] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 3) {
                                p.drawPixmap(pos16_x[vrow - 1][hrow + 3] - pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow - 1][hrow + 3] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            }
                        } else if (vrow == 3) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow - 3][hrow],
                                             pos16_y[vrow - 3][hrow] + pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            } else if (col == 1) {
                                p.drawPixmap(pos16_x[vrow - 3][hrow + 1],
                                             pos16_y[vrow - 3][hrow + 1] + pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 2) {
                                p.drawPixmap(pos16_x[vrow - 3][hrow + 2],
                                             pos16_y[vrow - 3][hrow + 2] + pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 3) {
                                p.drawPixmap(pos16_x[vrow - 3][hrow + 3],
                                             pos16_y[vrow - 3][hrow + 3] + pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 3;
                            }
                        }
                        grid[grid_n * vrow + slot] = (*it)->letter;
                        word_pic[grid_n * vrow + slot] = (*it)->pix;
                        col++;
                    }
                } else {
                    layout = 6;
                    for (it = word_list->begin(); it != word_list->end(); it++) {
                        if (col > grid_n - 1) {
                            col = 0;
                            hrow++;
                        }
                        if (hrow == 0) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow][hrow],
                                             pos16_y[vrow][hrow] + pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 3;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos16_x[vrow][hrow + 1] - pix_back.size().width() / grid_n,
                                             pos16_y[vrow][hrow + 1] + pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos16_x[vrow][hrow + 2] - pix_back.size().width() / grid_n * 2,
                                             pos16_y[vrow][hrow + 2] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 3) {
                                p.drawPixmap(pos16_x[vrow][hrow + 3] - pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow][hrow + 3],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                        } else if (hrow == 1) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow - 1] + pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 1][hrow - 1] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow],
                                             pos16_y[vrow + 1][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow + 1] - pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 1][hrow + 1] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 3) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow + 2] - pix_back.size().width() / grid_n * 2,
                                             pos16_y[vrow + 1][hrow + 2] + pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 3;
                            }
                        } else if (hrow == 2) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow + 2][hrow - 2] + pix_back.size().width() / grid_n * 2,
                                             pos16_y[vrow + 2][hrow - 2] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 3;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos16_x[vrow + 2][hrow - 1] + pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 2][hrow - 1],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos16_x[vrow + 2][hrow],
                                             pos16_y[vrow + 2][hrow] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 3) {
                                p.drawPixmap(pos16_x[vrow + 2][hrow + 1] - pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 2][hrow + 1] - pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                        } else if (hrow == 3) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow - 3] + pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow + 3][hrow - 3] - pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow - 2] + pix_back.size().width() / grid_n * 2,
                                             pos16_y[vrow + 3][hrow - 2] - pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow - 1] + pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 3][hrow - 1] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 3) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow],
                                             pos16_y[vrow + 3][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 3;
                            }
                        }
                        grid[grid_n * slot + hrow] = (*it)->letter;
                        word_pic[grid_n * slot + hrow] = (*it)->pix;
                        col++;
                    }
                }
            } else if (r2 == 1 && r1 == 1) {
                if (rand() % 2) {
                    layout = 7;
                    vrow = 3;
                    for (it = word_list->begin(); it != word_list->end(); it++) {
                        if (col > grid_n - 1) {
                            col = 0;
                            vrow--;
                        }
                        if (vrow == 0) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow],
                                             pos16_y[vrow + 3][hrow] - pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            } else if (col == 1) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow + 1],
                                             pos16_y[vrow + 3][hrow + 1] - pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 2) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow + 2],
                                             pos16_y[vrow + 3][hrow + 2] - pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 3) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow + 3],
                                             pos16_y[vrow + 3][hrow + 3] - pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 3;
                            }
                        } else if (vrow == 1) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow] + pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow + 1][hrow] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 3;
                            } else if (col == 1) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow + 1] + pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 1][hrow + 1] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 2) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow + 2] - pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 1][hrow + 2] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 3) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow + 3] - pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow + 1][hrow + 3] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            }
                        } else if (vrow == 2) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow - 1][hrow],
                                             pos16_y[vrow - 1][hrow] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            } else if (col == 1) {
                                p.drawPixmap(pos16_x[vrow - 1][hrow + 1],
                                             pos16_y[vrow - 1][hrow + 1] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 2) {
                                p.drawPixmap(pos16_x[vrow - 1][hrow + 2],
                                             pos16_y[vrow - 1][hrow + 2] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 3) {
                                p.drawPixmap(pos16_x[vrow - 1][hrow + 3],
                                             pos16_y[vrow - 1][hrow + 3] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 3;
                            }
                        } else if (vrow == 3) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow - 3][hrow] + pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow - 3][hrow] + pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 3;
                            } else if (col == 1) {
                                p.drawPixmap(pos16_x[vrow - 3][hrow + 1] + pix_back.size().width() / grid_n,
                                             pos16_y[vrow - 3][hrow + 1] + pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 2;
                            } else if (col == 2) {
                                p.drawPixmap(pos16_x[vrow - 3][hrow + 2] - pix_back.size().width() / grid_n,
                                             pos16_y[vrow - 3][hrow + 2] + pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow + 1;
                            } else if (col == 3) {
                                p.drawPixmap(pos16_x[vrow - 3][hrow + 3] - pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow - 3][hrow + 3] + pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = hrow;
                            }
                        }
                        grid[grid_n * vrow + slot] = (*it)->letter;
                        word_pic[grid_n * vrow + slot] = (*it)->pix;
                        col++;
                    }
                } else {
                    layout = 8;
                    hrow = 3;
                    for (it = word_list->begin(); it != word_list->end(); it++) {
                        if (col > grid_n - 1) {
                            col = 0;
                            hrow--;
                        }
                        if (hrow == 0) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow],
                                             pos16_y[vrow + 3][hrow] - pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow + 1] - pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 3][hrow + 1] - pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow + 2] - pix_back.size().width() / grid_n * 2,
                                             pos16_y[vrow + 3][hrow + 2] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 3) {
                                p.drawPixmap(pos16_x[vrow + 3][hrow + 3] - pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow + 3][hrow + 3],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 3;
                            }
                        } else if (hrow == 1) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow + 2][hrow - 1] + pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 2][hrow - 1] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 3;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos16_x[vrow + 2][hrow],
                                             pos16_y[vrow + 2][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos16_x[vrow + 2][hrow + 1] - pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 2][hrow + 1] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 3) {
                                p.drawPixmap(pos16_x[vrow + 2][hrow + 2] - pix_back.size().width() / grid_n * 2,
                                             pos16_y[vrow + 2][hrow + 2] - pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                        } else if (hrow == 2) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow - 2] + pix_back.size().width() / grid_n * 2,
                                             pos16_y[vrow + 1][hrow - 2] - pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow - 1] + pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 1][hrow - 1],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow],
                                             pos16_y[vrow + 1][hrow] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 3) {
                                p.drawPixmap(pos16_x[vrow + 1][hrow + 1] - pix_back.size().width() / grid_n,
                                             pos16_y[vrow + 1][hrow + 1] + pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 3;
                            }
                        } else if (hrow == 3) {
                            if (col == 0) {
                                p.drawPixmap(pos16_x[vrow][hrow - 3] + pix_back.size().width() / grid_n * 3,
                                             pos16_y[vrow][hrow - 3] + pix_back.size().height() / grid_n * 3,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 3;
                            }
                            if (col == 1) {
                                p.drawPixmap(pos16_x[vrow][hrow - 2] + pix_back.size().width() / grid_n * 2,
                                             pos16_y[vrow][hrow - 2] + pix_back.size().height() / grid_n * 2,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 2;
                            }
                            if (col == 2) {
                                p.drawPixmap(pos16_x[vrow][hrow - 1] + pix_back.size().width() / grid_n,
                                             pos16_y[vrow][hrow - 1] + pix_back.size().height() / grid_n,
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow + 1;
                            }
                            if (col == 3) {
                                p.drawPixmap(pos16_x[vrow][hrow],
                                             pos16_y[vrow][hrow],
                                             (*it)->pix, 0, 0, (*it)->pix.size().width(), (*it)->pix.size().height());
                                slot = vrow;
                            }
                        }
                        grid[grid_n * slot + hrow] = (*it)->letter;
                        word_pic[grid_n * slot + hrow] = (*it)->pix;
                        col++;
                    }
                }
            }
        }
    } else if (cells == 25) {
        cout << " 超出范围 " << endl;
        cur_status = 0;
        result = 4;
    }
    update();
}

void game_line_view::Init_line_view()
{
    if (pix_back.load("/mnt/Data/pe/icons/line/_spelling.png")) {
    } else {
        cout << " _spelling.png load error !" << endl;
    }
    if (pix_ready.load("/mnt/Data/pe/icons/public/readygo.png")) {
    } else {
        cout << " readygo.png load error !" << endl;
    }
    cout << "PET_ID = " << PET_ID << endl;
    if (PET_ID == 1) {
        cout << "== 鸡 ==" << endl;
        if (pix_picture.load("/mnt/Data/pe/icons/line/back_pix01.png")) {
        } else {
            cout << " back_pix01.png load error !" << endl;
        }
        pix_default = pix_picture;
    } else if (PET_ID == 2) {
        cout << "== 猪 ==" << endl;
        if (pix_picture.load("/mnt/Data/pe/icons/line/back_pix02.png")) {
        } else {
            cout << " back_pix02.png load error !" << endl;
        }
        pix_default = pix_picture;
    } else if (PET_ID == 3) {
        cout << "== 猴子 ==" << endl;
        if (pix_picture.load("/mnt/Data/pe/icons/line/back_pix03.png")) {
        } else {
            cout << " back_pix03.png load error !" << endl;
        }
        pix_default = pix_picture;
    }
}

void game_line_view::Information_show()
{
    emit line_right_show(word_index, -1, 1);
}

int game_line_view::right_word()
{
    int index = 0;
    int count = 0;
    list<char *>::iterator it;
    list<char *>::iterator it2;
    for (it = pick_list->begin(); it != pick_list->end(); it++)
        count++;
    if (count == strlen(word)) {
        for (it2 = pick_list->begin(); it2 != pick_list->end(); it2++) {
            if (**it2 == word[index])
                index++;
            else
                return 4;
        }
        return 2;
    } else {
        return 4;
    }
}

void game_line_view::mouseReleaseEvent(QMouseEvent *e)
{
    cur_mouse_move = 0;
    cout << "cur_status = " << cur_status << endl;
    cout << "cur_mouse_move = " << cur_mouse_move << endl;
    if (ready == 0 && cur_mouse_move == 0)
        timer->start(200, true);
    if (cur_status != 1 && ready == 1 && last_x > 0 && last_x < 120 && last_y > 45
        && last_y < 75) {
        cout << "READY_GO" << endl;
        cur_status = 1;
        ready = 0;
        started = 1;
        Init_window();
        load_back_init();
        if (pack_pix[0].isNull() != true) {
            pix_painter->begin(&pack_pix[0]);
            if (grid_n == 3)
                pix_painter->drawPixmap(pos9_x[0][0], pos9_y[0][0], word_pic[0]);
            if (grid_n == 4)
                pix_painter->drawPixmap(pos16_x[0][0], pos16_y[0][0], word_pic[0]);
            pix_painter->end();
        } else {
            cout << "pack_pix[0] is null ! " << endl;
        }
        emit mword_show(0);
    }
}

void game_line_view::line_area_word_next(int index)
{
    word_index = index;
    cout << " 传进来的单词 " << (const char *)wordqueue->getWord(word_index) << endl;
    next = 1;
    cout << word_index << " 传进来的单词转换后 " << wordqueue->getWord(word_index).latin1()
         << endl;
    line_repeat_click(wordqueue->getWord(word_index).latin1());
}

void game_line_view::load_back_init()
{
    int i = 0;
    int j = 0;
    int cw = pix_back.size().width() / grid_n;
    int w = pix_back.size().width();
    int ch = pix_back.size().height() / grid_n;
    cout << "pack_w = " << cw << endl;
    cout << "pack_h = " << ch << endl;
    cout << "_word_num = " << word_index << endl;
    if (wordqueue->getWordPixmap(word_index).isNull() != true) {
        cout << "back_pix is not null ! " << endl;
        pix_picture = wordqueue->getWordPixmap(word_index);
    } else {
        cout << "back_pix is null ! " << endl;
        pix_picture = pix_default;
    }
    for (; i < grid_n; i++) {
        for (j = 0; j < grid_n; j++) {
            if (grid_n - 1 != j)
                pack_pix[grid_n * i + j].resize(cw, ch);
            else
                pack_pix[grid_n * i + j].resize(w - (grid_n - 1) * cw, ch);
        }
    }
    i = 0;
    j = 0;
    for (; i < grid_n; i++) {
        for (j = 0; j < grid_n; j++) {
            if (grid_n - 1 != j) {
                if (pix_picture.isNull() != true) {
                    bitBlt(&pack_pix[grid_n * i + j], 0, 0, &pix_picture, col_x[j], row_y[i],
                           cw, ch);
                    if (pack_pix[grid_n * i + j].isNull() != true) {
                        if (word_pic[grid_n * i + j].isNull() != true) {
                            pix_painter->begin(&pack_pix[grid_n * i + j]);
                            if (grid_n == 3)
                                pix_painter->drawPixmap(pos9_x[0][0], pos9_y[0][0], word_pic[grid_n * i + j]);
                            if (grid_n == 4)
                                pix_painter->drawPixmap(pos16_x[0][0], pos16_y[0][0], word_pic[grid_n * i + j]);
                            pix_painter->end();
                        } else {
                            cout << "word_pic is null ! " << endl;
                        }
                    } else {
                        cout << "pack_pix is null ! " << j << endl;
                    }
                } else {
                    cout << "back_pix is null ! " << j << endl;
                }
            } else {
                if (pix_picture.isNull() != true) {
                    bitBlt(&pack_pix[grid_n * i + j], 0, 0, &pix_picture, col_x[j], row_y[i],
                           w - (grid_n - 1) * cw, ch);
                    if (pack_pix[grid_n * i + j].isNull() != true) {
                        if (word_pic[grid_n * i + j].isNull() != true) {
                            pix_painter->begin(&pack_pix[grid_n * i + j]);
                            if (grid_n == 3)
                                pix_painter->drawPixmap(pos9_x[0][2] - cw * 2, pos9_y[0][2], word_pic[grid_n * i + j]);
                            if (grid_n == 4)
                                pix_painter->drawPixmap(pos16_x[0][3] - cw * 3, pos16_y[0][3], word_pic[grid_n * i + j]);
                            pix_painter->end();
                        } else {
                            cout << "word_pic is null ! " << endl;
                        }
                    } else {
                        cout << "pack_pix is null ! " << j << endl;
                    }
                } else {
                    cout << "back_pix is null ! " << j << endl;
                }
            }
        }
    }
}

/* Vendor quirk: on the right edge the row clamp tests y > 64 where the
 * column clamp tests x > 119. */
void game_line_view::mouseMoveEvent(QMouseEvent *e)
{
    int row = 0;
    int col = 0;
    int x = e->pos().x();
    int y = e->pos().y();
    QColor color(0, 128, 255);
    QPen pen(color, 4, SolidLine);
    cout << "===Player::mouseMoveEvent :1=======" << endl;
    cout << "p.x()的数值 %d" << x << endl;
    cout << "p.y()的数值 %d" << y << endl;
    if (cur_status == 1) {
        if (rect.x() < x && x < 120 && rect.y() < y && y < 120) {
            cur_mouse_move = 1;
            for (; row < grid_n; row++) {
                if (row_y[row] < y && y < row_y[row + 1]) {
                    for (; col < grid_n; col++) {
                        if (col_x[col] < x && x < col_x[col + 1]) {
                            if (cell_no[grid_n * row + col] != last_cell) {
                                last_cell = cell_no[grid_n * row + col];
                                cur_letter = grid[cell_no[grid_n * row + col] - 1];
                                pick_list->push_back(&grid[cell_no[grid_n * row + col] - 1]);
                                pix_painter->begin(&pix_back, this);
                                pix_painter->setPen(pen);
                                pix_painter->drawPixmap(col_x[col], row_y[row],
                                                        pack_pix[cell_no[grid_n * row + col] - 1]);
                                pix_painter->end();
                                emit game_word_show(pick_list);
                            }
                            goto found;
                        }
                    }
                }
            }
        found:
            line_painter->begin(&pix_back, this);
            line_painter->setPen(pen);
            line_painter->drawLine(last_x, last_y, x, y);
            line_painter->end();
            bitBlt(&pack_pix[cell_no[grid_n * row + col] - 1], 0, 0, &pix_back, col_x[col],
                   row_y[row], pack_pix[cell_no[grid_n * row + col] - 1].size().width(),
                   pack_pix[cell_no[grid_n * row + col] - 1].size().height());
            update();
        } else {
            cur_mouse_move = 1;
            if (rect.y() < y && y < 120) {
                if (rect.x() >= x)
                    col = 0;
                else if (x > 119)
                    col = grid_n - 1;
                for (; row < grid_n; row++) {
                    if (row_y[row] < y && y < row_y[row + 1]) {
                        if (cell_no[grid_n * row + col] != last_cell) {
                            last_cell = cell_no[grid_n * row + col];
                            cur_letter = grid[cell_no[grid_n * row + col] - 1];
                            pick_list->push_back(&grid[cell_no[grid_n * row + col] - 1]);
                            pix_painter->begin(&pix_back, this);
                            pix_painter->setPen(pen);
                            pix_painter->drawPixmap(col_x[col], row_y[row],
                                                    pack_pix[cell_no[grid_n * row + col] - 1]);
                            pix_painter->end();
                            emit game_word_show(pick_list);
                        }
                        break;
                    }
                }
                line_painter->begin(&pix_back, this);
                line_painter->setPen(pen);
                if (col == 0)
                    line_painter->drawLine(rect.x(), last_y, rect.x(), y);
                if (grid_n - 1 == col)
                    line_painter->drawLine(120, last_y, 120, y);
                line_painter->end();
                bitBlt(&pack_pix[cell_no[grid_n * row + col] - 1], 0, 0, &pix_back, col_x[col],
                       row_y[row], pack_pix[cell_no[grid_n * row + col] - 1].size().width(),
                       pack_pix[cell_no[grid_n * row + col] - 1].size().height());
            } else if (rect.x() < x && x < 120) {
                if (rect.y() >= y)
                    row = 0;
                else if (y > 64)
                    row = grid_n - 1;
                for (; col < grid_n; col++) {
                    if (col_x[col] < x && x < col_x[col + 1]) {
                        if (cell_no[grid_n * row + col] != last_cell) {
                            last_cell = cell_no[grid_n * row + col];
                            cur_letter = grid[cell_no[grid_n * row + col] - 1];
                            pick_list->push_back(&grid[cell_no[grid_n * row + col] - 1]);
                            pix_painter->begin(&pix_back, this);
                            pix_painter->setPen(pen);
                            pix_painter->drawPixmap(col_x[col], row_y[row],
                                                    pack_pix[cell_no[grid_n * row + col] - 1]);
                            pix_painter->end();
                            emit game_word_show(pick_list);
                        }
                        break;
                    }
                }
                line_painter->begin(&pix_back, this);
                line_painter->setPen(pen);
                if (row == 0)
                    line_painter->drawLine(last_x, rect.y(), x, rect.y());
                if (grid_n - 1 == row)
                    line_painter->drawLine(last_x, 120, x, 120);
                line_painter->end();
                bitBlt(&pack_pix[cell_no[grid_n * row + col] - 1], 0, 0, &pix_back, col_x[col],
                       row_y[row], pack_pix[cell_no[grid_n * row + col] - 1].size().width(),
                       pack_pix[cell_no[grid_n * row + col] - 1].size().height());
            }
            update();
        }
        last_x = x;
        last_y = y;
    }
}

/* Vendor quirk: three unused locals. */
void game_line_view::paintEvent(QPaintEvent *e)
{
    int i = 0;
    int j = 0;
    int k = 0;
    QColor color(0, 0, 0);
    QPainter p(&pix_back);
    if (result == 2) {
        p.drawPixmap(0, 0, pix_picture);
        emit right_or_error(2);
    } else if (result == 4) {
        emit right_or_error(4);
    }
    if (ready == 1)
        p.drawPixmap(0, 45, pix_ready);
    bitBlt(this, rect.x(), rect.y(), &pix_back, 0, 0, pix_back.size().width(),
           pix_back.size().height());
}

void game_line_view::line_repeat(int index)
{
    again = 1;
    line_repeat_click(0);
}

/* Pads the word with distinct random letters (capitals if the word is all
 * capitals) up to the grid size, and picks the grid size from the word's
 * length. Vendor quirk: returns the address of its local array (the caller
 * copies it at once). */
char *game_line_view::word_rectify(const char *w)
{
    char letters[30] = {0};
    char lower[27] = "abcdefghijklmnopqrstuvwxyz";
    char upper[27] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    char buf[30] = {0};
#ifdef NOAH_HOST_PORT
    static char result[30];     /* host builds: it is returned */
#else
    char result[30] = "";
#endif
    char *str = result;
    int i = 0;
    int j = 0;
    int all_upper = 0;
    int lo = 0;
    int hi = 0;
    int c = 0;
    int len = 0;
    int llen = 0;
    int k = 0;
    srand(time(0));
    strcpy(str, w);
    strcpy(buf, str);
    lo = 'A';
    hi = 'Z';
    for (; i < strlen(str); i++) {
        c = *(str + i);
        if (c < lo)
            break;
        if (c > hi)
            break;
    }
    if (i == strlen(w))
        all_upper = 1;
    if (all_upper != 1)
        strcpy(letters, lower);
    else
        strcpy(letters, upper);
    i = 0;
    len = strlen(buf);
    llen = strlen(letters);
    if (len < 8) {
        cells = 9;
        grid_n = 3;
    } else if (len < 15) {
        cells = 16;
        grid_n = 4;
    } else if (len < 24) {
        cells = 25;
        grid_n = 5;
    }
    while (i < cells - len) {
        k = rand() % llen;
        for (j = 0; j < strlen(buf); j++) {
            if (letters[k] == *(buf + j))
                break;
        }
        if (j == strlen(buf)) {
            *(buf + j) = letters[k];
            *(buf + j + 1) = '\0';
            i++;
        }
    }
    strcpy(str, buf);
    return str;
}

void game_line_view::line_results_show()
{
    if (cur_status == 1 && cur_mouse_move == 0) {
        result = right_word();
        if (result == 2) {
            cur_status = 0;
            emit mword_show(1);
            QPetSoundPlayer::PlaySound(6, true);
            QTimer::singleShot(1000, this, SLOT(right_show()));
        } else if (result == 4) {
            cur_status = 0;
            emit mword_show(1);
            QPetSoundPlayer::PlaySound(7, true);
            QTimer::singleShot(1000, this, SLOT(Information_show()));
        }
        update();
    }
}

void game_line_view::right_show()
{
    emit line_right_show(word_index, 1, 1);
}

void game_line_view::mousePressEvent(QMouseEvent *e)
{
    int i = 0;
    int j = 0;
    int x = e->pos().x();
    int y = e->pos().y();
    cout << "===Player::mousePressEvent :1=======" << endl;
    if (cur_status == 1) {
        for (; i < grid_n; i++) {
            if (row_y[i] < y && y < row_y[i + 1]) {
                for (; j < grid_n; j++) {
                    if (col_x[j] < x && x < col_x[j + 1])
                        cout << cell_no[grid_n * i + j] << endl;
                }
            }
        }
        update();
    }
    last_x = x;
    last_y = y;
    press_x = x;
    press_y = y;
}

void game_line_view::line_repeat_click(const char *w)
{
    ready = 1;
    started = 0;
    cur_status = 0;
    result = 1;
    cur_mouse_move = 0;
    grid_n = 0;
    last_cell = 0;
    last_x = 0;
    last_y = 0;
    memset(cell_x, 0, sizeof(cell_x));
    memset(cell_y, 0, sizeof(cell_y));
    memset(col_x, 0, sizeof(col_x));
    memset(row_y, 0, sizeof(row_y));
    memset(pos9_x, 0, sizeof(pos9_x));
    memset(pos9_y, 0, sizeof(pos9_y));
    memset(pos16_x, 0, sizeof(pos16_x));
    memset(pos16_y, 0, sizeof(pos16_y));
    memset(pos25_x, 0, sizeof(pos25_x));
    memset(pos25_y, 0, sizeof(pos25_y));
    pick_list->clear();
    word_list->clear();
    if (again == 1) {
        Init_word(word);
        again = 0;
    } else if (next == 1) {
        Init_word(w);
        next = 0;
    }
    Init_window();
    load_back_init();
    emit game_word_show(pick_list);
    emit right_or_error(0);
    update();
}

QRect game_line_view::paintRect() const
{
    QRect r(148, 65, 120, 120);
    return r;
}
