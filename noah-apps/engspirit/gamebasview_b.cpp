/*
 * gamebasview_b.cpp: the game_bas_view constructor/destructor TU (vendor
 * 0x58d574..0x58e1a8, between the game_bas_view methods' TU, which ends with
 * its static init at 0x58d520, and drumroll.cpp). game_bas_view itself
 * belongs to unit u21; the class declaration used here is the stand-in in
 * prov_u22.h.
 *
 * Neither the constructor nor get_ball_rect() (vendor name unknown) is
 * referenced anywhere in the vendor binary (no dynamic symbol); the first
 * constructor argument's type is unknown.
 */
#include <qpixmap.h>
#include <qpainter.h>
#include <qrect.h>

#include "prov_u22.h"

QRect game_bas_view::get_ball_rect()
{
    QRect r(180, 120, 15, 20);
    ball_y -= 10;
    if (ball_y < 40)
        ball_y = 130;
    r.moveCenter(QPoint(ball_x + 7, ball_y + 10));
    return r;
}

game_bas_view::~game_bas_view()
{
    delete child;
}

game_bas_view::game_bas_view(void *unknown, QWidget *parent, const char *name)
    : QWidget(parent, name)
{
}
