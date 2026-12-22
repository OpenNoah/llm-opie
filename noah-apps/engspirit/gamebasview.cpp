/*
 * gamebasview.cpp: game_bas_view (vendor TU 0x58d130..0x58e1b0). The
 * methods are empty stubs, followed by the TU's <iostream> static
 * initialiser (0x58d408), then get_ball_rect() and the constructor and
 * destructor. Several unexported (never referenced) methods: their names are
 * guesses. Neither the constructor nor get_ball_rect() (vendor name unknown)
 * is referenced anywhere in the vendor binary (no dynamic symbol); the first
 * constructor argument's type is unknown.
 */
#include <iostream>
#include <qpixmap.h>
#include <qpainter.h>
#include <qrect.h>

#include "gamebasview.h"
#include <qlist.h>      /* the vendor TU emitted QGList::count() (its .pdr, notes 17) */

void game_bas_view::ChangeMove()
{
}

void game_bas_view::unknown_58d3c0()
{
}

void game_bas_view::unknown_58d178()
{
}

void game_bas_view::unknown_58d19c(void *p)
{
}

void game_bas_view::mousePressEvent(QMouseEvent *e)
{
}

void game_bas_view::mouseReleaseEvent(QMouseEvent *e)
{
}

const char *game_bas_view::get_input_text()
{
    input_got = true;
    return "abb";
}

void game_bas_view::paintEvent(QPaintEvent *e)
{
}

void game_bas_view::keyPressEvent(QKeyEvent *e)
{
}

void game_bas_view::ball_btn_click()
{
}

QRect game_bas_view::ball_area_Rect() const
{
    QRect r(160, 20, 300, 140);
    return r;
}

QRect game_bas_view::move_area_Rect() const
{
    QRect r(180, 40, 15, 100);
    return r;
}

void game_bas_view::unknown_58d154()
{
}

void game_bas_view::show_result()
{
}

game_bas_view::game_bas_view(void *unknown, QWidget *parent, const char *name)
    : QWidget(parent, name)
{
}

game_bas_view::~game_bas_view()
{
    delete child;
}

QRect game_bas_view::get_ball_rect()
{
    QRect r(180, 120, 15, 20);
    ball_y -= 10;
    if (ball_y < 40)
        ball_y = 130;
    r.moveCenter(QPoint(ball_x + 7, ball_y + 10));
    return r;
}
