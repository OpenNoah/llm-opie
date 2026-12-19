/*
 * gamebasview.cpp: the game_bas_view methods (vendor TU 0x58d130..0x58d520,
 * iostream static init at its end). All of them are empty stubs; the
 * constructor and destructor are in gamebasview_b.cpp. Several unexported
 * (never referenced) methods: their names are guesses.
 */
#include <iostream>
#include <qrect.h>

#include "gamebasview.h"

void game_bas_view::ChangeMove()
{
}

void game_bas_view::unknown_58d154()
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

void game_bas_view::unknown_58d3c0()
{
}

void game_bas_view::show_result()
{
}
