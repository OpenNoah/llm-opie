/*
 * eraserbasview.cpp: eraser_bas_view, the letter board of the eraser game
 * (vendor TU 0x523cd0..0x52c9d0; includes <iostream>; the static init at
 * 0x523d48 also builds the two letter-picture name tables). Functions in
 * vendor address order.
 */
#include <iostream>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qcolor.h>
#include <qbrush.h>
#include <qtimer.h>
#include <qstring.h>

#include "eraserbasview.h"
#include "wordqueue.h"
#include "qpetsoundplayer.h"
#include <qlist.h>      /* the vendor TU emitted QGList::count() (its .pdr, notes 17) */

using namespace std;

/* .bss 0x73a914 and 0x73a988 (names guessed); the last three entries of
 * big_letter_pic are empty */
static QString small_letter_pic[29] = {
    "/word/small/a.png", "/word/small/b.png", "/word/small/c.png", "/word/small/d.png",
    "/word/small/e.png", "/word/small/f.png", "/word/small/g.png", "/word/small/h.png",
    "/word/small/i.png", "/word/small/j.png", "/word/small/k.png", "/word/small/l.png",
    "/word/small/m.png", "/word/small/n.png", "/word/small/o.png", "/word/small/p.png",
    "/word/small/q.png", "/word/small/r.png", "/word/small/s.png", "/word/small/t.png",
    "/word/small/u.png", "/word/small/v.png", "/word/small/w.png", "/word/small/x.png",
    "/word/small/y.png", "/word/small/z.png", "/word/small/_'_.png", "/word/small/_._.png",
    "/word/small/_-_.png"
};
static QString big_letter_pic[29] = {
    "/word/big/a.png", "/word/big/b.png", "/word/big/c.png", "/word/big/d.png",
    "/word/big/e.png", "/word/big/f.png", "/word/big/g.png", "/word/big/h.png",
    "/word/big/i.png", "/word/big/j.png", "/word/big/k.png", "/word/big/l.png",
    "/word/big/m.png", "/word/big/n.png", "/word/big/o.png", "/word/big/p.png",
    "/word/big/q.png", "/word/big/r.png", "/word/big/s.png", "/word/big/t.png",
    "/word/big/u.png", "/word/big/v.png", "/word/big/w.png", "/word/big/x.png",
    "/word/big/y.png", "/word/big/z.png"
};

void eraser_bas_view::eraser_right()
{
    QPainter p(pix_paint);
    cout << endl << " **eraser** ERASER_GAME_RIGHT " << endl;
    emit eraser_word_show(1);
    if (pix_right.isNull() != true)
        p.drawPixmap(letter_x[letter_count] + 15, 45, pix_right);
    else
        cout << endl << " **eraser** right_pix is null ! " << endl;
    update();
}

void eraser_bas_view::eraser_game_right()
{
    emit eraser_right_show(word_index, 1);
    emit button_eraser_show(1);
}

eraser_bas_view::eraser_bas_view(WordQueue *queue, int index, QWidget *parent,
                                 const char *name, WFlags f)
    : QWidget(parent, name)
{
    setBackgroundMode(NoBackground);
    wordqueue = queue;
    word_index = index;
    QColor color;
    setGeometry(0, 110, 320, 130);
    small_list = new std::list<eraser_vocable *>;
    big_list = new std::list<eraser_vocable *>;
    word_list = new std::list<eraser_vocable *>;
    word = new char[20];
    show_word = new char[20];
    playing = 0;
    unknown_5ec = 0;
    moved = 0;
    pressed = 0;
    result = 1;
    error_shown = 0;
    again = 0;
    next = 0;
    erase_index = 0;
    letter_count = 0;
    press_x = 0;
    press_y = 0;
    cur_x = 0;
    cur_y = 0;
    adhibit_now = 0;
    ready = 1;
    memset(letter_x, -1, sizeof(letter_x));
    memset(unknown_668, -1, sizeof(unknown_668));
    memset(erased, 0, sizeof(erased));
    Init_full_word();
    Init_eraser_view();
    Init_word(wordqueue->getWord(word_index).latin1());
    win_painter = new QPainter(this);
    QRect r = paintRect();
    pix_buffer = new QPixmap(r.size());
    pix_buffer->fill(white);
    pix_paint = new QPixmap(r.size());
    pix_paint->fill(white);
    pix_work = new QPixmap(r.size());
    pix_work->fill(white);
    work_painter = new QPainter(pix_work, this);
    paint_painter = new QPainter(pix_paint, this);
    bitBlt(pix_work, 0, 0, &pix_back, 0, 110, pix_back.size().width(),
           pix_back.size().height());
    bitBlt(pix_buffer, 0, 0, pix_work, 0, 0, pix_work->size().width(),
           pix_work->size().height());
    bitBlt(pix_paint, 0, 0, pix_work, 0, 0, pix_work->size().width(),
           pix_work->size().height());
    if (adhibit_now == 1)
        adhibit_word();
    cout << endl << " **eraser** game_bas_view ok! " << endl;
}

eraser_bas_view::~eraser_bas_view()
{
    cout << endl << " **eraser** ==== eraser_bas_view::~eraser_bas_view ==== " << endl;
    delete small_list;
    delete big_list;
    delete word_list;
    /* Vendor quirk: both were allocated with new[] */
    delete show_word;
    delete word;
    delete work_painter;
    delete paint_painter;
    delete win_painter;
    delete pix_work;
    delete pix_buffer;
    delete pix_paint;
}

void eraser_bas_view::mousePressEvent(QMouseEvent *e)
{
    int i = 0;
    int x = e->pos().x();
    int y = e->pos().y();
    cout << endl << " **eraser** ===Player::mousePressEvent :1=======" << endl;
    cout << endl << " **eraser** p.x()的数值 %d" << x << endl;
    cout << endl << " **eraser** p.y()的数值 %d" << y << endl;
    QPetSoundPlayer::PlaySound(14, true);
    if (playing == 1 && x > 0 && x < 320 && y > 43 && y < 93) {
        for (; i < letter_count; i++) {
            if (x < letter_x[i + 1]) {
                erased[i] = 1;
                break;
            }
        }
        erase_index = i + 1;
        bitBlt(pix_paint, rect.x(), rect.y(), pix_work, 0, 0, pix_work->size().width(),
               pix_work->size().height());
        paint_painter->begin(pix_paint, this);
        paint_painter->drawPixmap(x - 10, y - 10, pix_eraser);
        paint_painter->end();
        pressed = 1;
        update();
    }
    press_x = x;
    press_y = y;
    cur_x = x;
    cur_y = y;
}

void eraser_bas_view::paintEvent(QPaintEvent *e)
{
    QPainter p(pix_paint);
    if (ready == 1) {
        if (pix_ready.isNull() != true)
            p.drawPixmap(100, 45, pix_ready);
        else
            cout << endl << " **eraser** ready_pix is null ! " << endl;
    }
    bitBlt(this, rect.x(), rect.y(), pix_paint, 0, 0, pix_paint->size().width(),
           pix_paint->size().height());
}

void eraser_bas_view::Init_full_word()
{
    for (int i = 0; i < 26; i++) {
        small_letter[i].id = i;
        small_letter[i].letter = i + 'a';
        big_letter[i].id = i;
        big_letter[i].letter = i + 'A';
        if (small_letter[i].pix.load("/mnt/Data/pe/icons/eraser" + small_letter_pic[i]))
            small_list->push_back(&small_letter[i]);
        if (big_letter[i].pix.load("/mnt/Data/pe/icons/eraser" + big_letter_pic[i]))
            big_list->push_back(&big_letter[i]);
    }
    small_letter[26].id = 26;
    small_letter[26].letter = '\'';
    if (small_letter[26].pix.load("/mnt/Data/pe/icons/eraser" + small_letter_pic[26]))
        small_list->push_back(&small_letter[26]);
    small_letter[27].id = 27;
    small_letter[27].letter = '.';
    if (small_letter[27].pix.load("/mnt/Data/pe/icons/eraser" + small_letter_pic[27]))
        small_list->push_back(&small_letter[27]);
    small_letter[28].id = 28;
    small_letter[28].letter = '-';
    if (small_letter[28].pix.load("/mnt/Data/pe/icons/eraser" + small_letter_pic[28]))
        small_list->push_back(&small_letter[28]);
}

void eraser_bas_view::eraser_area_word_next(int index)
{
    word_index = index;
    next = 1;
    eraser_new_click(wordqueue->getWord(word_index).latin1());
}

/* Inserts one or two random letters (capitals if the word is all capitals)
 * at random places. Vendor quirk: returns the address of its local array
 * (the caller copies it at once). */
char *eraser_bas_view::word_rectify(const char *word)
{
    char letters[29] = {0};
    char lower[27] = "abcdefghijklmnopqrstuvwxyz";
    char upper[27] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    char tmp[20] = {0};
#ifdef NOAH_HOST_PORT
    static char result[20];     /* host builds: it is returned */
#else
    char result[20] = "";
#endif
    char *str = result;
    char *tail;
    int i = 0;
    int all_upper = 0;
    int lo = 0;
    int hi = 0;
    int c = 0;
    int len1 = 0;
    int len2 = 0;
    int pos = 0;
    int k = 0;
    int r = 0;
    int n = 0;
    strcpy(str, word);
    srand(time(0));
    n = rand() % 2 + 1;
    lo = 'A';
    hi = 'Z';
    for (; i < strlen(str); i++) {
        c = str[i];
        if (c < lo)
            break;
        if (c > hi)
            break;
    }
    if (i == strlen(word))
        all_upper = 1;
    i = 0;
    if (all_upper != 1) {
        for (; i < n; i++) {
            r = rand();
            strcpy(tmp, str);
            strcpy(letters, lower);
            len1 = strlen(tmp);
            len2 = strlen(letters);
            pos = r % len1;
            k = r % len2;
            tail = tmp + pos;
            str[pos] = letters[k];
            *(str + pos + 1) = '\0';
            strcat(str, tail);
        }
    } else {
        for (; i < n; i++) {
            r = rand();
            strcpy(tmp, str);
            strcpy(letters, upper);
            len1 = strlen(tmp);
            len2 = strlen(letters);
            pos = r % len1;
            k = r % len2;
            tail = tmp + pos;
            str[pos] = letters[k];
            *(str + pos + 1) = '\0';
            strcat(str, tail);
        }
    }
    return str;
}

void eraser_bas_view::Init_eraser_view()
{
    pix_back.load("/mnt/Data/pe/icons/eraser/backdrop.png");
    pix_ready.load("/mnt/Data/pe/icons/public/readygo.png");
    pix_eraser.load("/mnt/Data/pe/icons/eraser/_eraser.png");
    pix_right.load("/mnt/Data/pe/icons/public/right.png");
    pix_error.load("/mnt/Data/pe/icons/public/error.png");
}

QRect eraser_bas_view::paintRect() const
{
    QRect r(0, 110, 340, 130);
    return r;
}

void eraser_bas_view::adhibit_word()
{
    int started = 0;
    int i = 0;
    int x = 0;
    int w = 0;
    std::list<eraser_vocable *>::iterator it;
    bitBlt(pix_work, 0, 0, pix_buffer, 0, 0, pix_buffer->size().width(),
           pix_buffer->size().height());
    QPainter p(pix_work);
    for (it = word_list->begin(); it != word_list->end(); it++) {
        if (started == 0) {
            x += 30;
            w = (*it)->pix.size().width();
        } else {
            x += w;
            w = (*it)->pix.size().width();
        }
        p.drawPixmap(x, 45, (*it)->pix, 0, 0, (*it)->pix.size().width(),
                     (*it)->pix.size().height());
        letter_x[i] = x;
        started = 1;
        i++;
    }
    letter_x[i] = x + w;
    letter_count = i;
    bitBlt(pix_paint, 0, 0, pix_work, 0, 0, pix_work->size().width(),
           pix_work->size().height());
}

void eraser_bas_view::eraser_new_click(const char *w)
{
    playing = 0;
    unknown_5ec = 0;
    result = 1;
    pressed = 0;
    moved = 0;
    error_shown = 0;
    letter_count = 0;
    erase_index = 0;
    cur_x = 0;
    cur_y = 0;
    memset(letter_x, -1, sizeof(letter_x));
    memset(unknown_668, -1, sizeof(unknown_668));
    memset(erased, 0, sizeof(erased));
    word_list->clear();
    if (again == 1) {
        Init_word(word);
        again = 0;
    } else if (next == 1) {
        Init_word(w);
        next = 0;
    }
    adhibit_now = 0;
    ready = 1;
    emit eraser_word_show(1);
    if (adhibit_now == 1)
        adhibit_word();
    bitBlt(pix_work, 0, 0, pix_buffer, 0, 0, pix_buffer->size().width(),
           pix_buffer->size().height());
    bitBlt(pix_paint, 0, 0, pix_work, 0, 0, pix_work->size().width(),
           pix_work->size().height());
    update();
}

void eraser_bas_view::Init_word(const char *w)
{
    int i = 0;
    char sample[20] = "pi'ct.ure";
    std::list<eraser_vocable *>::iterator it;
    std::list<eraser_vocable *>::iterator it2;
    strcpy(word, w);
    strcpy(show_word, word_rectify(word));
    for (; i < strlen(show_word); i++) {
        for (it = small_list->begin(); it != small_list->end(); it++) {
            if (show_word[i] == (*it)->letter) {
                word_list->push_back(*it);
                break;
            }
        }
        for (it2 = big_list->begin(); it2 != big_list->end(); it2++) {
            if (show_word[i] == (*it2)->letter) {
                word_list->push_back(*it2);
                break;
            }
        }
    }
}

void eraser_bas_view::mouseMoveEvent(QMouseEvent *e)
{
    int i = 0;
    int x = e->pos().x();
    int y = e->pos().y();
    cout << endl << " **eraser** ===Player::mouseMoveEvent :1=======" << endl;
    cout << endl << " **eraser** p.x()的数值 %d" << x << endl;
    cout << endl << " **eraser** p.y()的数值 %d" << y << endl;
    if (playing == 1 && pressed == 1 && x > 0 && x < 320 && y > 43 && y < 93) {
        for (; i < letter_count; i++) {
            if (letter_x[i] < x && x < letter_x[i + 1] && erased[i] == 1) {
                work_painter->begin(pix_work, this);
                work_painter->fillRect(x, y, letter_x[i + 1] - x, 91 - y, QBrush(white));
                work_painter->end();
                break;
            }
        }
        bitBlt(pix_paint, rect.x(), rect.y(), pix_work, 0, 0, pix_work->size().width(),
               pix_work->size().height());
        paint_painter->begin(pix_paint, this);
        paint_painter->drawPixmap(x - 10, y - 10, pix_eraser);
        paint_painter->end();
        moved = 1;
        cur_x = x;
        cur_y = y;
        update();
    }
}

void eraser_bas_view::mouseReleaseEvent(QMouseEvent *e)
{
    int dx = cur_x - press_x;
    int dy = cur_y - press_y;
    int dist = dx * dx + dy * dy;
    if (playing == 1 && dist > 25) {
        int i = 0;          /* Vendor quirk: never used */
        pressed = 0;
        memset(erased, 0, sizeof(erased));
        bitBlt(pix_paint, rect.x(), rect.y(), pix_work, 0, 0, pix_work->size().width(),
               pix_work->size().height());
        if (moved != 0)
            eliminate_word();
        adhibit_word();
        result = right_word();
        if (result == 2) {
            playing = 0;
            emit button_eraser_show(0);
            QPetSoundPlayer::PlaySound(6, true);
            QTimer::singleShot(200, this, SLOT(eraser_right()));
            QTimer::singleShot(2000, this, SLOT(eraser_game_right()));
        } else if (result == 4) {
            playing = 0;
            emit button_eraser_show(0);
            QPetSoundPlayer::PlaySound(7, true);
            QTimer::singleShot(200, this, SLOT(eraser_error()));
            QTimer::singleShot(2000, this, SLOT(eraser_game_error()));
        }
        erase_index = 0;
        update();
    } else if (playing == 1) {
        adhibit_word();
        erase_index = 0;
        update();
    }
    if (playing != 1 && ready == 1) {
        if (cur_x > 100 && cur_x < 220 && cur_y > 45 && cur_y < 75) {
            ready = 0;
            playing = 1;
            emit eraser_word_show(0);
            adhibit_word();
        }
        update();
    }
}

void eraser_bas_view::eraser_game_again()
{
    again = 1;
    eraser_new_click(0);
}

void eraser_bas_view::eliminate_word()
{
    int i = 0;
    std::list<eraser_vocable *>::iterator it;
    moved = 0;
    for (it = word_list->begin(); it != word_list->end(); it++) {
        if (erase_index - 1 == i) {
            word_list->erase(it);
            break;
        }
        i++;
    }
}

/* 2: the board spells the word, 4: same length but wrong, 1: still too
 * long. Vendor quirk: with fewer letters than the word it falls off the end
 * and returns garbage. */
int eraser_bas_view::right_word()
{
    int index = 0;
    int count = 0;
    std::list<eraser_vocable *>::iterator it;
    std::list<eraser_vocable *>::iterator it2;
    for (it = word_list->begin(); it != word_list->end(); it++)
        count++;
    if (count == strlen(word)) {
        for (it2 = word_list->begin(); it2 != word_list->end(); it2++) {
            if ((*it2)->letter == word[index])
                index++;
            else
                return 4;
        }
        return 2;
    } else if (count > strlen(word)) {
        return 1;
    }
#if __GNUC__ > 4 || defined(__clang__)
    return 0;       /* newer g++ emits no return at all here; neither 2 nor 4 */
#endif
}

void eraser_bas_view::eraser_game_error()
{
    emit eraser_right_show(word_index, -1);
    emit button_eraser_show(1);
}

void eraser_bas_view::eraser_error()
{
    QPainter p(pix_paint);
    cout << endl << " **eraser** ERASER_GAME_ERROR " << endl;
    emit eraser_word_show(1);
    if (pix_error.isNull() != true)
        p.drawPixmap(letter_x[letter_count] + 17, 47, pix_error);
    else
        cout << endl << " **eraser** error_pix is null ! " << endl;
    error_shown = 1;
    update();
}
