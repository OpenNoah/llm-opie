/*
 * gamebaseview.cpp: game_base_view (vendor TU 0x570000..0x570ad8; see
 * gamebaseview.h). Includes <iostream> (static init at 0x57034c).
 */
#include <iostream>
#include <qwidget.h>

#include "gamebaseview.h"
#include <qlist.h>      /* the vendor TU emitted QGList::count() (its .pdr, notes 17) */

void game_base_view::ChangePlace()
{
}

void game_base_view::unknown_5701a0()
{
}

void game_base_view::unknown_570048()
{
}

void game_base_view::unknown_570154(void *p)
{
}

void game_base_view::unknown_570094(register int a, int b)
{
}

void game_base_view::mousePressEvent(QMouseEvent *e)
{
}

void game_base_view::mouseMoveEvent(QMouseEvent *e)
{
}

void game_base_view::mouseReleaseEvent(QMouseEvent *e)
{
}

void game_base_view::get_input_text()
{
}

void game_base_view::unknown_57006c(void *p)
{
}

void game_base_view::deal_input_word()
{
}

void game_base_view::unknown_570024()
{
}

void game_base_view::paintEvent(QPaintEvent *e)
{
}

void game_base_view::keyPressEvent(QKeyEvent *e)
{
}

void game_base_view::ball_btn_click()
{
}

QRect game_base_view::unknown_rect_570238()
{
    QRect r(160, 20, 300, 140);
    return r;
}

QRect game_base_view::unknown_rect_5702b0()
{
    QRect r(0, 0, 80, 140);
    return r;
}

void game_base_view::show_result()
{
}

game_base_view::game_base_view(void *unknown, QWidget *parent, const char *name)
    : QWidget(parent, name)
{
}

game_base_view::~game_base_view()
{
}
