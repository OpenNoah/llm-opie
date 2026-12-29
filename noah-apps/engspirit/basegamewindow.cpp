/*
 * basegamewindow.cpp: hjxButton and BaseGameWindow, the baseball word game
 * (vendor TU 0x55d2c0..0x56f710; see basegamewindow.h).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <iostream>
#include <qwidget.h>
#include <qlabel.h>
#include <qtimer.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qfont.h>
#include <qcolor.h>
#include <qpalette.h>
#include <qstring.h>
#include <qstringlist.h>

#include "basegamewindow.h"
#include "mybutton.h"
#include "wordqueue.h"
#include "qtextformat.h"
#include "qpetsoundplayer.h"

/* The ball pictures for the ten gaps, and the x where each is drawn. */
char ball_direct[10][55] = {
    "/mnt/Data/pe/icons/baseball//01.png",
    "/mnt/Data/pe/icons/baseball//02.png",
    "/mnt/Data/pe/icons/baseball//03.png",
    "/mnt/Data/pe/icons/baseball//04.png",
    "/mnt/Data/pe/icons/baseball//05.png",
    "/mnt/Data/pe/icons/baseball//06.png",
    "/mnt/Data/pe/icons/baseball//07.png",
    "/mnt/Data/pe/icons/baseball//08.png",
    "/mnt/Data/pe/icons/baseball//09.png",
    "/mnt/Data/pe/icons/baseball//10.png",
};
int stay_x_temp[10] = { 16, 49, 81, 113, 140, 159, 176, 182, 187, 193 };

void BaseGameWindow::realDestroy()
{
    move_timer->stop();
    show_timer->stop();
    delete this;
}

void BaseGameWindow::ShowWord()
{
    paintTraft();
    if (anim_count > 49)
        show_timer->stop();
}

void BaseGameWindow::ChangeMove()
{
    text_y -= 2;
    ball_y -= 2;
    if (stop_index == 0) {
        if (ball_y < 150 && ball_y > 139) {
            text_x -= 6;
            ball_x -= 6;
        } else {
            text_x -= 7;
            ball_x -= 7;
        }
    }
    if (stop_index == 1) {
        if (ball_y < 150 && ball_y > 139) {
            text_x -= 6;
            ball_x -= 6;
        } else {
            text_x -= 5;
            ball_x -= 5;
        }
    }
    if (stop_index == 2) {
        if (ball_y < 150 && ball_y > 139) {
            text_x -= 3;
            ball_x -= 3;
        } else {
            text_x -= 4;
            ball_x -= 4;
        }
    }
    if (stop_index == 3) {
        if (ball_y < 150 && ball_y > 139) {
            text_x -= 2;
            ball_x -= 2;
        } else {
            text_x -= 2;
            ball_x -= 2;
        }
    }
    if (stop_index == 4) {
        if (ball_y < 160 && ball_y > 139) {
            text_x -= 0;
            ball_x -= 0;
        } else {
            text_x -= 1;
            ball_x -= 1;
        }
    }
    if (stop_index == 5) {
        text_x += 1;
        ball_x += 1;
    }
    if (stop_index == 6) {
        if (ball_y < 150 && ball_y > 139) {
            text_x += 2;
            ball_x += 2;
        } else {
            text_x += 3;
            ball_x += 3;
        }
    }
    if (stop_index == 7) {
        if (ball_y < 150 && ball_y > 139) {
            text_x += 5;
            ball_x += 5;
        } else {
            text_x += 4;
            ball_x += 4;
        }
    }
    if (stop_index == 8) {
        text_x += 6;
        ball_x += 6;
    }
    if (stop_index == 9) {
        if (ball_y < 150 && ball_y > 139) {
            text_x += 9;
            ball_x += 9;
        } else {
            text_x += 7;
            ball_x += 7;
        }
    }
    if (ball_y < 141) {
        if (answer_right)
            state = 7;
        else
            state = 9;
        answer_right = false;
        move_timer->stop();
        show_timer->start(50);
    }
    paintTraft();
    if (state == 4)
        paintTraft();
}

void BaseGameWindow::close_base_ap(void *data)
{
    move_timer->stop();
    show_timer->stop();
    if (answer_right == false)
        wordqueue->markAnswerStatus(word_index, 0, false);
    else
        wordqueue->markAnswerStatus(word_index, 1, false);
    wordqueue->record();
    delete this;
}

void BaseGameWindow::app_play_right_sound()
{
    QPetSoundPlayer::PlaySound(4, true);
}

/* 0x55d2c0: an empty function with one pointer argument, the first of the
 * TU; never referenced, so its class and name are unknown. */
void hjxButton::unknown_55d2c0()
{
}

void hjxButton::mousePressEvent(QMouseEvent *e)
{
    switch (e->button()) {
    case LeftButton:
        if (pix_down)
            setBackgroundPixmap(*pix_down);
        break;
    }
}

void BaseGameWindow::unknown_55d490(void *p)
{
}

QRect BaseGameWindow::paintRect() const
{
    QRect r(0, 0, 320, 240);
    return r;
}

char *BaseGameWindow::get_input_text()
{
    input_done = true;
    return "abb";
}

void BaseGameWindow::unknown_55d3a8(void *p)
{
}

QRect BaseGameWindow::ball_area_Rect() const
{
    QRect r(160, 20, 300, 140);
    return r;
}

void BaseGameWindow::pe_playsound(void *data)
{
    if (wordqueue->canSound(word_index)) {
        sound_btn->set_enable(true);
        wordqueue->playSound(word_index);
    } else {
        sound_btn->set_enable(false);
    }
}

void BaseGameWindow::NextPage()
{
    if (m_strExplan.count() > page * 2 + 2) {
        page++;
        up_btn->set_enable(true);
        down_btn->set_enable(false);
    }
    update();
}

void BaseGameWindow::paintEvent(QPaintEvent *e)
{
    int i;
    int j;
    if (state == 0) {
        painter->begin(this);
        QColor c(0, 0, 0);
        c.setRgb(110, 0, 0);
        painter->setPen(c);
        painter->drawPixmap(0, 0, *pixmap_buf);
        painter->drawPixmap(180, 193, *bang_pix0);
        painter->drawPixmap(137, 180, *ball_pix0);
        for (i = 0; page * 2 + i < m_strExplan.count() && i < 2; i++)
            painter->drawText(16, i * 18 + 38, 212, 19, AlignLeft | AlignTop,
                              m_strExplan[page * 2 + i]);
        painter->drawPixmap(85, 140, *readygo_pix);
        painter->end();
    }
    if (state == 1) {
        deal_input_word();
        painter->begin(this);
        QColor c(0, 0, 0);
        c.setRgb(110, 0, 0);
        painter->setPen(c);
        painter->drawPixmap(0, 0, *pixmap_buf);
        painter->drawPixmap(180, 193, *bang_pix0);
        painter->drawPixmap(137, 180, *ball_pix0);
        for (j = 0; page * 2 + j < m_strExplan.count() && j < 2; j++)
            painter->drawText(16, j * 18 + 38, 212, 19, AlignLeft | AlignTop,
                              m_strExplan[page * 2 + j]);
        painter->end();
        draw_game_word();
    }
    if (state == 3)
        paintTraft();
    if (state == 7)
        paintTraft();
    if (state == 9)
        paintTraft();
    if (state == 4) {
        paintTraft();
        painter->begin(this);
        painter->end();
    }
}

void BaseGameWindow::load_picture()
{
    readygo_pix = new QPixmap(QString("/mnt/Data/pe/icons/public//readygo.png"));
    right_pix = new QPixmap(QString("/mnt/Data/pe/icons/public//right.png"));
    error_pix = new QPixmap(QString("/mnt/Data/pe/icons/public//error.png"));
    ball_pix0 = new QPixmap(QString("/mnt/Data/pe/icons/baseball//baseballbig.png"));
    ball_pix1 = new QPixmap(QString("/mnt/Data/pe/icons/baseball//baseballbig1.png"));
    ball_pix2 = new QPixmap(QString("/mnt/Data/pe/icons/baseball//baseballbig2.png"));
    ball_pix3 = new QPixmap(QString("/mnt/Data/pe/icons/baseball//baseballbig3.png"));
    bang_pix0 = new QPixmap(QString("/mnt/Data/pe/icons/baseball//ballwithbang.png"));
    bang_pix1 = new QPixmap(QString("/mnt/Data/pe/icons/baseball//ballwithbang1.png"));
    picture_loaded = true;
}

void BaseGameWindow::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Enter:
        Init_base_view();
        state = 0;
        rand_num = rand();
        update();
        break;
    case Key_Left:
        key_dir = 1;
        break;
    case Key_Right:
        key_dir = 2;
        break;
    case Key_Down:
        key_dir = 4;
        break;
    case Key_Up:
        key_dir = 3;
        break;
    case Key_Escape:
        wordqueue->record();
        delete this;
        return;
    }
    e->accept();
}

BaseGameWindow::BaseGameWindow(WordQueue &queue, QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f)
{
    QColor color;
    QString explan;
    setGeometry(0, 0, 320, 240);
    back_pix = new QPixmap(QString("/mnt/Data/pe/icons/baseball//baseball_back.png"));
    setBackgroundPixmap(*back_pix);
    word_label = new QLabel(QString(""), this);
    word_label->setGeometry(45, 10, 270, 20);
    word_label->setBackgroundOrigin(WindowOrigin);
    word_label->setBackgroundPixmap(*back_pix);
    QPalette pal;
    QColor c(0, 0, 0);
    c.setRgb(110, 0, 0);
    pal.setColor(QColorGroup::Foreground, c);
    word_label->setPalette(pal);
    up_btn = new myButton(this, 0, 230, 36, 20, 20,
                          "/mnt/Data/pe/icons/public//ClickUp.png",
                          "/mnt/Data/pe/icons/public//ClickUp_Down.png", 0, 0,
                          "/mnt/Data/pe/icons/public//ClickUp_Disable.png", false);
    down_btn = new myButton(this, 0, 230, 68, 20, 20,
                            "/mnt/Data/pe/icons/public//ClickDown.png",
                            "/mnt/Data/pe/icons/public//ClickDown_Down.png", 0, 0,
                            "/mnt/Data/pe/icons/public//ClickDown_Disable.png", true);
    next_btn = new hjxButton(this, 0, "/mnt/Data/pe/icons/public//Next.png",
                             "/mnt/Data/pe/icons/public//Next_Down.png", 0);
    exit_btn = new hjxButton(this, "next", "/mnt/Data/pe/icons/public//Exit.png",
                             "/mnt/Data/pe/icons/public//Exit_Down.png", 0);
    sound_btn = new myButton(this, 0, 15, 12, 18, 14,
                             "/mnt/Data/pe/icons/public//PlaySound.png",
                             "/mnt/Data/pe/icons/public//PlaySound_Down.png", 0, 0,
                             "/mnt/Data/pe/icons/public//PlaySound_Disable.png", true);
    up_btn->setGeometry(230, 36, 20, 20);
    down_btn->setGeometry(230, 68, 20, 20);
    next_btn->setGeometry(255, 64, 58, 27);
    exit_btn->setGeometry(255, 35, 58, 27);
    connect(exit_btn, SIGNAL(clicked(void*)), this, SLOT(close_base_ap(void *)));
    connect(next_btn, SIGNAL(clicked(void*)), this, SLOT(refresh_label(void *)));
    connect(sound_btn, SIGNAL(clicked(void*)), this, SLOT(pe_playsound(void *)));
    connect(this, SIGNAL(base_main_close()), this, SLOT(close_base_demo()));
    connect(down_btn, SIGNAL(clicked(void*)), this, SLOT(NextPage()));
    connect(up_btn, SIGNAL(clicked(void*)), this, SLOT(LastPage()));
    picture_loaded = false;
    Init_base_view();
    painter = new QPainter(this);
    painter->end();
    QRect r = paintRect();
    int x = r.x();
    int y = r.y();
    int w = r.width();
    int h = r.height();
    pixmap_buf = new QPixmap(r.size());
    pixmap_buf->fill(this, r.topLeft());
    pix_painter = new QPainter(pixmap_buf, this);
    pix_painter->end();
    color.setRgb(128, 128, 255);
    connect(this, SIGNAL(mouse_release()), SLOT(show_result()));
    wordqueue = &queue;
    word_num = wordqueue->getWordNum();
    word_index = 0;
    main_word = "";
    QString word;
    QString unused;
    main_word = wordqueue->getWord(word_index);
    word = wordqueue->getWord(word_index);
    if (word.length() > 12) {
        word_index++;
        main_word = wordqueue->getWord(word_index);
        word = wordqueue->getWord(word_index);
    }
    explan = wordqueue->getExplanation(word_index);
    QTextFormat::StringToStringList(explan, m_strExplan, 212, "noah", 16);
    page = 0;
    if (m_strExplan.count() < 3) {
        down_btn->set_enable(false);
        up_btn->set_enable(false);
    }
    printf("m_strExplan.count():==%d\n", m_strExplan.count());
    word.append(wordqueue->getPhon(word_index));
    word_label->setText(word);
    move_timer = new QTimer(this);
    connect(move_timer, SIGNAL(timeout()), this, SLOT(ChangeMove()));
    show_timer = new QTimer(this);
    connect(show_timer, SIGNAL(timeout()), this, SLOT(ShowWord()));
    if (wordqueue->canSound(word_index)) {
        sound_btn->set_enable(true);
        wordqueue->playSound(word_index);
    } else {
        sound_btn->set_enable(false);
    }
    connect(this, SIGNAL(play_right_sound()), SLOT(app_play_right_sound()));
    connect(this, SIGNAL(play_fail_sound()), SLOT(app_play_fail_sound()));
    connect(this, SIGNAL(stop_play_sound()), SLOT(app_stop_play_sound()));
}

BaseGameWindow::~BaseGameWindow()
{
    if (pix_painter->isActive())
        pix_painter->end();
    if (painter->isActive())
        painter->end();
    delete pixmap_buf;
    delete painter;
    delete pix_painter;
    delete move_timer;
    delete up_btn;
    delete down_btn;
    delete next_btn;
    delete exit_btn;
    delete sound_btn;
    delete back_pix;
    delete readygo_pix;
    delete right_pix;
    delete error_pix;
    delete ball_pix0;
    delete ball_pix1;
    delete ball_pix2;
    delete ball_pix3;
    delete bang_pix0;
    delete bang_pix1;
}

void BaseGameWindow::app_play_fail_sound()
{
    QPetSoundPlayer::PlaySound(5, true);
}

void BaseGameWindow::app_stop_play_sound()
{
    QPetSoundPlayer::StopPlay();
}

void BaseGameWindow::refresh_label(void *data)
{
    move_timer->stop();
    show_timer->stop();
    if (answer_right == false)
        wordqueue->markAnswerStatus(word_index, 0, false);
    else
        wordqueue->markAnswerStatus(word_index, 1, false);
    if (state != 0) {
        update();
        need_update = true;
        puts("next btn resed!!!");
    }
    Init_base_view();
    do_next_word();
    if (need_update) {
        update();
        need_update = false;
    }
}

hjxButton::hjxButton(QWidget *parent, const char *name, const char *normal, const char *down,
                     void *data)
    : QWidget(parent, name)
{
    this->data = data;
    pix_normal = 0;
    pix_down = 0;
    if (normal) {
        pix_normal = new QPixmap(QString(normal));
        setBackgroundPixmap(*pix_normal);
    }
    if (down)
        pix_down = new QPixmap(QString(down));
}

hjxButton::~hjxButton()
{
    delete pix_normal;
    delete pix_down;
}

void hjxButton::mouseReleaseEvent(QMouseEvent *e)
{
    switch (e->button()) {
    case LeftButton:
        if (pix_normal)
            setBackgroundPixmap(*pix_normal);
        emit clicked(data);
        break;
    }
}

void BaseGameWindow::Init_base_view()
{
    input_done = false;
    unknown_ed = false;
    answer_right = false;
    unknown_ef = false;
    state = 0;
    aiming = false;
    mouse_x = 0;
    mouse_y = 0;
    rand_num = 0;
    stop_index = -1;
    locked = false;
    ready_pressed = false;
    ball_x = 137;
    ball_y = 180;
    text_x = 142;
    text_y = 210;
    anim_count = 0;
    first_come = false;
    need_update = false;
    if (!picture_loaded)
        load_picture();
    srand(time(0));
    rand_num = rand();
}

void BaseGameWindow::mousePressEvent(QMouseEvent *e)
{
    if (state == 0) {
        word_label->show();
        QPoint p;
        p = mapToGlobal(QPoint(e->x(), e->y()));
        if (e->x() >= 85 && e->x() <= 204 && e->y() >= 140 && e->y() <= 170)
            ready_pressed = true;
    }
    if (state == 1) {
        QPoint p;
        int x = 0;
        int n = 0;
        int unused;
        p = mapToGlobal(QPoint(e->x(), e->y()));
        printf("e->y()的数值 %d\n", p.y());
        x = e->x();
        if (x < 0)
            n = -1;
        if (x >= 0 && x < 31)
            n = 0;
        if (x > 30 && x < 63)
            n = 1;
        if (x > 62 && x < 95)
            n = 2;
        if (x > 94 && x < 127)
            n = 3;
        if (x > 126 && x < 160)
            n = 4;
        if (x > 159 && x < 191)
            n = 5;
        if (x > 190 && x < 223)
            n = 6;
        if (x > 222 && x < 255)
            n = 7;
        if (x > 254 && x < 285)
            n = 8;
        if (x > 284 && x < 320)
            n = 9;
        if (x > 319)
            n = -1;
        QRect r(10, 150, 300, 20);
        locked = false;
        ready_pressed = false;
        deal_input_word();
        pix_painter->begin(pixmap_buf);
        pix_painter->drawPixmap(0, 0, *back_pix);
        pix_painter->drawPixmap(180, 193, *bang_pix0);
        pix_painter->drawPixmap(137, 180, *ball_pix0);
        pix_painter->end();
        if (e->button() == LeftButton) {
            mouse_x = e->x();
            mouse_y = e->y();
            if (mouse_y >= 210) {
                aiming = true;
                aim_too_high = false;
            } else {
                if (mouse_y < 111) {
                    aiming = true;
                    aim_too_high = true;
                } else {
                    aiming = true;
                    aim_too_high = false;
                    if (mouse_x == 158) {
                        painter->begin(this);
                        QColor c(0, 0, 0);
                        c.setRgb(255, 0, 0);
                        painter->setPen(c);
                        painter->drawPixmap(paint_rect.left(), paint_rect.top(), *pixmap_buf);
                        painter->end();
                    } else {
                        painter->begin(this);
                        QColor c(0, 0, 0);
                        c.setRgb(255, 0, 0);
                        painter->setPen(c);
                        int bx = 0;
                        bx = 158 - (158 - mouse_x) * 70 / (210 - mouse_y);
                        if (bx < 10 || bx > 310) {
                            painter->drawPixmap(paint_rect.left(), paint_rect.top(),
                                                *pixmap_buf);
                        } else {
                            /* Vendor quirk: the picture is chosen by the gap
                             * under the press x (n), not by the aimed gap;
                             * n = -1 reads before ball_direct. */
#ifndef __mips__
                            if (n < 0)
                                n = 0;
#endif
                            QPixmap ball((QString(ball_direct[n])));
                            painter->drawPixmap(paint_rect.left(), paint_rect.top(),
                                                *pixmap_buf);
                            painter->drawPixmap(stay_x_temp[n], 140, ball);
                        }
                        painter->end();
                    }
                }
            }
        }
        draw_game_word();
    }
    if (state == 4) {
        ball_x = 137;
        ball_y = 180;
        text_x = 142;
        text_y = 210;
        QPoint p;
        p = mapToGlobal(QPoint(e->x(), e->y()));
        if (e->x() >= 113 && e->x() <= 142 && e->y() >= 156 && e->y() <= 175) {
            locked = true;
            rand_num = rand();
            state = 1;
            QString word;
            QString unused;
            if (word_index >= word_num) {
                puts("all word have down!");
                return;
            } else {
                main_word = wordqueue->getWord(word_index);
                word = wordqueue->getWord(word_index);
                word.append(wordqueue->getPhon(word_index));
                word_label->setText(word);
                pix_painter->begin(pixmap_buf);
                pix_painter->drawPixmap(0, 0, *back_pix);
                pix_painter->drawPixmap(180, 193, *bang_pix0);
                pix_painter->drawPixmap(137, 180, *ball_pix0);
                pix_painter->end();
                bitBlt(this, paint_rect.x(), paint_rect.y(), pixmap_buf, 0, 0,
                       paint_rect.width(), paint_rect.height());
                update();
            }
        }
        if (e->x() >= 170 && e->x() <= 198 && e->y() >= 156 && e->y() <= 175) {
            word_index++;
            if (word_index + 1 >= word_num) {
                locked = true;
                state = 0;
                wordqueue->record();
                delete this;
            } else {
                locked = true;
                word_label->show();
                wordqueue->markAnswerStatus(word_index, 0, true);
            }
        }
    }
}

void BaseGameWindow::mouseMoveEvent(QMouseEvent *e)
{
    int i;
    int j;
    QRect r(10, 150, 300, 20);
    deal_input_word();
    if (!aiming == false && aim_too_high == false) {
        mouse_x = e->x();
        mouse_y = e->y();
        pix_painter->begin(pixmap_buf);
        pix_painter->drawPixmap(180, 193, *bang_pix0);
        pix_painter->drawPixmap(137, 180, *ball_pix0);
        pix_painter->end();
        pix_painter->begin(pixmap_buf);
        QColor c(0, 0, 0);
        c.setRgb(110, 0, 0);
        pix_painter->setPen(c);
        for (i = 0; page * 2 + i < m_strExplan.count() && i < 2; i++)
            pix_painter->drawText(16, i * 18 + 38, 212, 19, AlignLeft | AlignTop,
                                  m_strExplan[page * 2 + i]);
        pix_painter->end();
        pix_painter->begin(pixmap_buf);
        QColor c2(0, 0, 0);
        c2.setRgb(1, 55, 164);
        pix_painter->setPen(c2);
        for (i = 0; i <= word_len; i++) {
            QFont font(QString("noah"), 24, 50, false);
            font.setBold(true);
            pix_painter->setFont(font);
            if (i < cut_index)
                pix_painter->drawText(i * 32 + 27, 135, QString(show_word[i]), 1);
            else
                pix_painter->drawText(i * 32 + 27, 135, QString(show_word[cut_count + i]), 1);
        }
        for (j = 0; j < cut_count; j++)
            pix_painter->drawText(j * 16 + 142, 210, QString(show_word[cut_index + j]), 1);
        pix_painter->end();
        if (mouse_y >= 210) {
            aiming = true;
            painter->begin(this);
            QColor c3(0, 0, 0);
            c3.setRgb(255, 0, 0);
            painter->drawPixmap(paint_rect.left(), paint_rect.top(), *pixmap_buf);
            painter->setPen(c3);
            painter->end();
        } else {
            aiming = true;
            if (mouse_x == 158) {
                painter->begin(this);
                QColor c3(0, 0, 0);
                c3.setRgb(255, 0, 0);
                painter->drawPixmap(paint_rect.left(), paint_rect.top(), *pixmap_buf);
                painter->setPen(c3);
                painter->end();
            } else {
                painter->begin(this);
                QColor c3(0, 0, 0);
                c3.setRgb(255, 0, 0);
                int x = 0;
                x = 158 - (158 - mouse_x) * 70 / (210 - mouse_y);
                if (x < 0)
                    stop_index = -1;
                if (x >= 0 && x < 31)
                    stop_index = 0;
                if (x > 30 && x < 63)
                    stop_index = 1;
                if (x > 62 && x < 95)
                    stop_index = 2;
                if (x > 94 && x < 127)
                    stop_index = 3;
                if (x > 126 && x < 160)
                    stop_index = 4;
                if (x > 159 && x < 191)
                    stop_index = 5;
                if (x > 190 && x < 223)
                    stop_index = 6;
                if (x > 222 && x < 255)
                    stop_index = 7;
                if (x > 254 && x < 285)
                    stop_index = 8;
                if (x > 284 && x < 320)
                    stop_index = 9;
                if (x > 319)
                    stop_index = -1;
                if (x < 10 || x > 310) {
                    painter->drawPixmap(paint_rect.left(), paint_rect.top(), *pixmap_buf);
                    painter->setPen(c3);
                } else {
                    painter->drawPixmap(paint_rect.left(), paint_rect.top(), *pixmap_buf);
                    painter->setPen(c3);
                    QPixmap ball((QString(ball_direct[stop_index])));
                    painter->drawPixmap(stay_x_temp[stop_index], 140, ball);
                }
                painter->end();
            }
        }
        draw_game_word();
    }
}

void BaseGameWindow::mouseReleaseEvent(QMouseEvent *e)
{
    if (state == 0 && ready_pressed) {
        state = 1;
        word_label->hide();
        update();
    } else if (!locked) {
    if (aiming == true && aim_too_high == false && state == 1) {
        QRect r(10, 150, 300, 20);
        deal_input_word();
        pix_painter->begin(pixmap_buf);
        pix_painter->drawPixmap(180, 193, *bang_pix0);
        pix_painter->end();
        if (e->button() == LeftButton) {
            mouse_x = e->x();
            mouse_y = e->y();
            int x = 0;
            x = 158 - (158 - mouse_x) * 70 / (210 - mouse_y);
            aiming = false;
            if (mouse_y >= 210) {
                stop_index = -1;
            } else {
                if (x < 0)
                    stop_index = -1;
                if (x >= 0 && x < 31)
                    stop_index = 0;
                if (x > 30 && x < 63)
                    stop_index = 1;
                if (x > 62 && x < 95)
                    stop_index = 2;
                if (x > 94 && x < 127)
                    stop_index = 3;
                if (x > 126 && x < 160)
                    stop_index = 4;
                if (x > 159 && x < 191)
                    stop_index = 5;
                if (x > 190 && x < 223)
                    stop_index = 6;
                if (x > 222 && x < 255)
                    stop_index = 7;
                if (x > 254 && x < 285)
                    stop_index = 8;
                if (x > 284 && x < 320)
                    stop_index = 9;
                if (x > 319)
                    stop_index = -1;
            }
            if (cut_index == stop_index)
                answer_right = true;
            if (abs(cut_index - stop_index) == 1) {
                if (show_word[cut_index] == show_word[stop_index])
                    answer_right = true;
            }
            if (stop_index != -1) {
                state = 3;
                text_x = 142;
                text_y = 210;
                move_timer->start(100);
            } else {
                state = 1;
            }
        }
    }
    }
}

void BaseGameWindow::paintTraft()
{
    QPainter p(this);
    p.drawPixmap(0, 0, *pixmap_buf);
    p.end();
    paintpixmapbak();
}

void BaseGameWindow::paintpixmapbak()
{
    int i;
    int j;
    int k;
    int result;
    int l;
    int a;
    int b;
    int c1;
    int d;
    int e;
    int f;
    deal_input_word();
    pix_painter->begin(pixmap_buf);
    pix_painter->drawPixmap(0, 0, *back_pix);
    pix_painter->drawPixmap(180, 193, *bang_pix1);
    if (ball_y < 181 && ball_y > 169)
        pix_painter->drawPixmap(ball_x, ball_y, *ball_pix0);
    if (ball_y < 170 && ball_y > 159)
        pix_painter->drawPixmap(ball_x, ball_y, *ball_pix1);
    if (ball_y < 160 && ball_y > 149)
        pix_painter->drawPixmap(ball_x, ball_y, *ball_pix2);
    if (ball_y < 150 && ball_y > 139)
        pix_painter->drawPixmap(ball_x, ball_y, *ball_pix3);
    /* Vendor quirk: begin() again while the painter is still active (Qt
     * warns and ignores it). */
    pix_painter->begin(pixmap_buf);
    QColor c(0, 0, 0);
    c.setRgb(110, 0, 0);
    pix_painter->setPen(c);
    for (i = 0; page * 2 + i < m_strExplan.count() && i < 2; i++)
        pix_painter->drawText(16, i * 18 + 38, 212, 19, AlignLeft | AlignTop,
                              m_strExplan[page * 2 + i]);
    pix_painter->end();
    pix_painter->begin(pixmap_buf);
    QFont font(QString("noah"), 24, 50, false);
    font.setBold(true);
    QColor c2(0, 0, 0);
    c2.setRgb(1, 55, 164);
    pix_painter->setPen(c2);
    pix_painter->setFont(font);
    for (i = 0; i <= word_len; i++) {
        if (i < cut_index)
            pix_painter->drawText(i * 32 + 27, 135, QString(show_word[i]), 1);
        else
            pix_painter->drawText(i * 32 + 27, 135, QString(show_word[cut_count + i]), 1);
    }
    if (state == 3 || state == 4 || state == 7 || state == 9) {
        for (j = 0; j < cut_count; j++)
            pix_painter->drawText(text_x + j * 16 + 5, text_y,
                                  QString(show_word[cut_index + j]), 1);
    } else {
        for (j = 0; j < cut_count; j++)
            pix_painter->drawText(j * 16 + 142, 210, QString(show_word[cut_index + j]), 1);
    }
    if (state == 7) {
        word_label->show();
        if (anim_count >= 0 && anim_count < 10) {
            pix_painter->end();
            QColor c3(0, 0, 0);
            c3.setRgb(255, 150, 150);
            pix_painter->begin(pixmap_buf);
            pix_painter->setPen(c3);
            QFont font3(QString("noah"), 16, 50, false);
            font3.setBold(true);
            pix_painter->setFont(font3);
            for (k = 0; k <= word_len; k++)
                pix_painter->drawText(k * 20 + 50, 185, QString(show_word[k]), 1);
            anim_count++;
        }
        if (anim_count > 9 && anim_count < 20) {
            pix_painter->end();
            QColor c3(0, 0, 0);
            c3.setRgb(255, 100, 100);
            pix_painter->begin(pixmap_buf);
            pix_painter->setPen(c3);
            QFont font3(QString("noah"), 24, 50, false);
            font3.setBold(true);
            pix_painter->setFont(font3);
            for (k = 0; k <= word_len; k++)
                pix_painter->drawText(k * 22 + 50, 190, QString(show_word[k]), 1);
            anim_count++;
        }
        if (anim_count > 19 && anim_count < 50) {
            pix_painter->end();
            QColor c3(0, 0, 0);
            c3.setRgb(255, 0, 0);
            pix_painter->begin(pixmap_buf);
            pix_painter->setPen(c3);
            QFont font3(QString("noah"), 24, 50, false);
            font3.setBold(true);
            pix_painter->setFont(font3);
            for (k = 0; k <= word_len; k++)
                pix_painter->drawText(k * 22 + 50, 190, QString(show_word[k]), 1);
            pix_painter->drawPixmap(140, 187, *right_pix);
            anim_count++;
            if (anim_count == 30)
                emit play_right_sound();
            if (anim_count >= 50) {
                if (anim_count == 50) {
                    emit stop_play_sound();
                    if (wordqueue->canSound(word_index)) {
                        sound_btn->set_enable(true);
                        wordqueue->playSound(word_index);
                    } else {
                        sound_btn->set_enable(false);
                        printf("There isn't data for this Word:%d\n", word_index);
                    }
                }
                result = wordqueue->markAnswerStatus(word_index, 1, true);
                anim_count = 0;
                answer_right = false;
                ball_x = 137;
                ball_y = 180;
                text_x = 142;
                text_y = 210;
                if (result == 2) {
                    do_next_word();
                    update();
                }
            }
        }
    }
    if (state == 9) {
        word_label->show();
        if (anim_count >= 0 && anim_count < 10) {
            pix_painter->end();
            QColor c3(0, 0, 0);
            c3.setRgb(90, 90, 90);
            pix_painter->begin(pixmap_buf);
            pix_painter->setPen(c3);
            QFont font3(QString("noah"), 16, 50, false);
            font3.setBold(true);
            pix_painter->setFont(font3);
            if (word_len >= 11) {
                for (l = 0; l <= word_len; l++) {
                    if (stop_index == l) {
                        for (a = 0; a < cut_count; a++)
                            pix_painter->drawText((l + a) * 20 + 50, 185,
                                                  QString(show_word[cut_index + a]), 1);
                    }
                    if (l < stop_index) {
                        if (l < cut_index)
                            pix_painter->drawText(l * 20 + 50, 185, QString(show_word[l]), 1);
                        else
                            pix_painter->drawText(l * 20 + 50, 185,
                                                  QString(show_word[cut_count + l]), 1);
                    }
                    if (l > stop_index) {
                        if (l <= cut_index + cut_count - 1) {
                            if (l == cut_index + cut_count - 1) {
                                puts("in if  i == cut_index+cut_count-1 ");
                                if (stop_index < cut_index)
                                    pix_painter->drawText(l * 20 + 70, 185,
                                                          QString(show_word[l + 1]), 1);
                                pix_painter->drawText(l * 20 + 90, 185,
                                                      QString(show_word[l + 2]), 1);
                                first_come = false;
                            } else if (first_come == false) {
                                first_come = true;
                            } else {
                                pix_painter->drawText(l * 20 + 70, 185,
                                                      QString(show_word[l - cut_count + 1]), 1);
                            }
                        } else {
                            pix_painter->drawText((cut_count + l) * 20 + 30, 185,
                                                  QString(show_word[cut_count + l - 1]), 1);
                        }
                    }
                }
            } else {
                for (l = 0; l <= word_len; l++) {
                    if (stop_index == l) {
                        for (b = 0; b < cut_count; b++)
                            pix_painter->drawText((l + b) * 20 + 50, 185,
                                                  QString(show_word[cut_index + b]), 1);
                    }
                    if (l < stop_index) {
                        if (l < cut_index)
                            pix_painter->drawText(l * 20 + 50, 185, QString(show_word[l]), 1);
                        else
                            pix_painter->drawText(l * 20 + 50, 185,
                                                  QString(show_word[cut_count + l]), 1);
                    }
                    if (l > stop_index) {
                        if (l <= cut_index + cut_count - 1) {
                                pix_painter->drawText(l * 20 + 50, 185,
                                                      QString(show_word[l - cut_count]), 1);
                                puts("in if ");
                                if (l == cut_index + cut_count - 1) {
                                    pix_painter->drawText(l * 20 + 70, 185,
                                                          QString(show_word[l + 1]), 1);
                                    pix_painter->drawText(l * 20 + 90, 185,
                                                          QString(show_word[l + 2]), 1);
                                }
                        } else {
                            pix_painter->drawText((cut_count + l) * 20 + 30, 185,
                                                  QString(show_word[cut_count + l - 1]), 1);
                        }
                    }
                }
            }
            anim_count++;
        }
        if (anim_count > 9 && anim_count < 20) {
            pix_painter->end();
            QColor c3(0, 0, 0);
            c3.setRgb(50, 50, 50);
            pix_painter->begin(pixmap_buf);
            pix_painter->setPen(c3);
            QFont font3(QString("noah"), 24, 50, false);
            font3.setBold(true);
            pix_painter->setFont(font3);
            if (word_len >= 11) {
                for (l = 0; l <= word_len; l++) {
                    if (stop_index == l) {
                        for (c1 = 0; c1 < cut_count; c1++) {
                            puts("stop_index==i");
                            pix_painter->drawText((l + c1) * 20 + 50, 185,
                                                  QString(show_word[cut_index + c1]), 1);
                        }
                    }
                    if (l < stop_index) {
                        if (l < cut_index)
                            pix_painter->drawText(l * 20 + 50, 185, QString(show_word[l]), 1);
                        else
                            pix_painter->drawText(l * 20 + 50, 185,
                                                  QString(show_word[cut_count + l]), 1);
                    }
                    if (l > stop_index) {
                        if (l <= cut_index + cut_count - 1) {
                            if (l == cut_index + cut_count - 1) {
                                if (stop_index < cut_index)
                                    pix_painter->drawText(l * 20 + 70, 185,
                                                          QString(show_word[l + 1]), 1);
                                pix_painter->drawText(l * 20 + 90, 185,
                                                      QString(show_word[l + 2]), 1);
                                first_come = false;
                            } else if (first_come == false) {
                                puts(" first_come =0 ");
                                first_come = true;
                            } else {
                                pix_painter->drawText(l * 20 + 70, 185,
                                                      QString(show_word[l - cut_count + 1]), 1);
                            }
                        } else {
                            pix_painter->drawText((cut_count + l) * 20 + 30, 185,
                                                  QString(show_word[cut_count + l - 1]), 1);
                        }
                    }
                }
            } else {
                for (l = 0; l <= word_len; l++) {
                    if (stop_index == l) {
                        for (d = 0; d < cut_count; d++)
                            pix_painter->drawText((l + d) * 20 + 50, 185,
                                                  QString(show_word[cut_index + d]), 1);
                    }
                    if (l < stop_index) {
                        if (l < cut_index)
                            pix_painter->drawText(l * 20 + 50, 185, QString(show_word[l]), 1);
                        else
                            pix_painter->drawText(l * 20 + 50, 185,
                                                  QString(show_word[cut_count + l]), 1);
                    }
                    if (l > stop_index) {
                        if (l <= cut_index + cut_count - 1) {
                                pix_painter->drawText(l * 20 + 50, 185,
                                                      QString(show_word[l - cut_count]), 1);
                                if (l == cut_index + cut_count - 1) {
                                    pix_painter->drawText(l * 20 + 70, 185,
                                                          QString(show_word[l + 1]), 1);
                                    pix_painter->drawText(l * 20 + 90, 185,
                                                          QString(show_word[l + 2]), 1);
                                }
                        } else {
                            pix_painter->drawText((cut_count + l) * 20 + 30, 185,
                                                  QString(show_word[cut_count + l - 1]), 1);
                        }
                    }
                }
            }
            anim_count++;
        }
        if (anim_count > 19 && anim_count < 50) {
            pix_painter->end();
            QColor c3(0, 0, 0);
            c3.setRgb(0, 0, 0);
            pix_painter->begin(pixmap_buf);
            pix_painter->setPen(c3);
            QFont font3(QString("noah"), 24, 50, false);
            font3.setBold(true);
            pix_painter->setFont(font3);
            if (word_len >= 11) {
                for (l = 0; l <= word_len; l++) {
                    if (stop_index == l) {
                        for (e = 0; e < cut_count; e++)
                            pix_painter->drawText((l + e) * 20 + 50, 185,
                                                  QString(show_word[cut_index + e]), 1);
                    }
                    if (l < stop_index) {
                        if (l < cut_index) {
                            pix_painter->drawText(l * 20 + 50, 185, QString(show_word[l]), 1);
                            puts("i<stop_index ,i < cut_index");
                        } else {
                            pix_painter->drawText(l * 20 + 50, 185,
                                                  QString(show_word[cut_count + l]), 1);
                            puts("i<stop_index ,i >= cut_index");
                        }
                    }
                    if (l > stop_index) {
                        if (l <= cut_index + cut_count - 1) {
                            if (l == cut_index + cut_count - 1) {
                                puts("in if  i == cut_index+cut_count-1 ");
                                if (stop_index < cut_index)
                                    pix_painter->drawText(l * 20 + 70, 185,
                                                          QString(show_word[l + 1]), 1);
                                pix_painter->drawText(l * 20 + 90, 185,
                                                      QString(show_word[l + 2]), 1);
                                first_come = false;
                            } else {
                                puts("in else  i < cut_index+cut_count-1 ");
                                if (first_come == false) {
                                    puts(" first_come =0 ");
                                    first_come = true;
                                } else {
                                    pix_painter->drawText(l * 20 + 70, 185,
                                                          QString(show_word[l - cut_count + 1]), 1);
                                    puts(" first_come =1 ");
                                }
                            }
                        } else {
                            pix_painter->drawText((cut_count + l) * 20 + 30, 185,
                                                  QString(show_word[cut_count + l - 1]), 1);
                            puts("in else i > cut_index+cut_count-1");
                        }
                    }
                }
            } else {
                for (l = 0; l <= word_len; l++) {
                    if (stop_index == l) {
                        for (f = 0; f < cut_count; f++)
                            pix_painter->drawText((l + f) * 20 + 50, 185,
                                                  QString(show_word[cut_index + f]), 1);
                    }
                    if (l < stop_index) {
                        if (l < cut_index)
                            pix_painter->drawText(l * 20 + 50, 185, QString(show_word[l]), 1);
                        else
                            pix_painter->drawText(l * 20 + 50, 185,
                                                  QString(show_word[cut_count + l]), 1);
                    }
                    if (l > stop_index) {
                        if (l <= cut_index + cut_count - 1) {
                                pix_painter->drawText(l * 20 + 50, 185,
                                                      QString(show_word[l - cut_count]), 1);
                                if (l == cut_index + cut_count - 1) {
                                    pix_painter->drawText(l * 20 + 70, 185,
                                                          QString(show_word[l + 1]), 1);
                                    pix_painter->drawText(l * 20 + 90, 185,
                                                          QString(show_word[l + 2]), 1);
                                }
                        } else {
                            pix_painter->drawText((cut_count + l) * 20 + 30, 185,
                                                  QString(show_word[cut_count + l - 1]), 1);
                        }
                    }
                }
            }
            pix_painter->drawPixmap(140, 185, *error_pix);
            anim_count++;
            if (anim_count == 30)
                emit play_fail_sound();
            if (anim_count >= 50) {
                if (anim_count == 50)
                    emit stop_play_sound();
                int ret = wordqueue->markAnswerStatus(word_index, 0, true);
                anim_count = 0;
                answer_right = false;
                ball_x = 137;
                ball_y = 180;
                text_x = 142;
                text_y = 210;
                if (ret == 2) {
                    do_next_word();
                    update();
                }
                if (ret == 0) {
                    first_come = false;
                    locked = true;
                    rand_num = rand();
                    state = 0;
                    QString word;
                    QString unused2;
                    if (word_index < word_num) {
                        main_word = wordqueue->getWord(word_index);
                        word = wordqueue->getWord(word_index);
                        word.append(wordqueue->getPhon(word_index));
                        word_label->setText(word);
                        word_label->show();
                        pix_painter->begin(pixmap_buf);
                        pix_painter->drawPixmap(0, 0, *back_pix);
                        pix_painter->drawPixmap(180, 193, *bang_pix0);
                        pix_painter->drawPixmap(137, 180, *ball_pix0);
                        pix_painter->end();
                        bitBlt(this, paint_rect.x(), paint_rect.y(), pixmap_buf, 0, 0,
                               paint_rect.width(), paint_rect.height());
                        update();
                    } else {
                        return;
                    }
                }
            }
        }
    }
    pix_painter->end();
}

void BaseGameWindow::deal_input_word()
{
    show_word = "";
    QColor c(0, 0, 0);
    char buf[20] = { 0 };
    const char *src = main_word.data();
    strcpy(buf, src);
    word_len = strlen(buf);
    if (word_len < 11) {
        cut_count = 1;
        cut_index = rand_num % (unsigned int)word_len;
    }
    if (word_len == 11) {
        cut_index = rand_num % (unsigned int)(word_len - 1);
        cut_count = 2;
    }
    if (word_len == 12) {
        cut_index = rand_num % (unsigned int)(word_len - 2);
        cut_count = 3;
    }
    show_word.append(QString(buf));
    if (word_len > 12) {
        rand_num = rand();
        wordqueue->markAnswerStatus(word_index, 0, false);
        do_next_word();
    }
}

void BaseGameWindow::draw_game_word()
{
    int i;
    int j;
    painter->begin(this);
    QColor c(0, 0, 0);
    c.setRgb(110, 0, 0);
    painter->setPen(c);
    for (i = 0; page * 2 + i < m_strExplan.count() && i < 2; i++)
        painter->drawText(16, i * 18 + 38, 212, 19, AlignLeft | AlignTop,
                          m_strExplan[page * 2 + i]);
    painter->end();
    painter->begin(this);
    QFont font(QString("noah"), 24, 50, false);
    font.setBold(true);
    QColor c2(0, 0, 0);
    c2.setRgb(1, 55, 164);
    painter->setPen(c2);
    painter->setFont(font);
    for (i = 0; i <= word_len; i++) {
        if (i < cut_index)
            painter->drawText(i * 32 + 27, 135, QString(show_word[i]), 1);
        else
            painter->drawText(i * 32 + 27, 135, QString(show_word[cut_count + i]), 1);
    }
    if (state == 3 || state == 4) {
        for (j = 0; j < cut_count; j++)
            painter->drawText(text_x + j * 16 + 5, text_y, QString(show_word[cut_index + j]), 1);
    } else {
        for (j = 0; j < cut_count; j++)
            painter->drawText(j * 16 + 142, 210, QString(show_word[cut_index + j]), 1);
    }
    painter->end();
}

void BaseGameWindow::LastPage()
{
    if (page != 0) {
        page--;
        if (page == 0) {
            up_btn->set_enable(false);
            down_btn->set_enable(true);
        }
        update();
    }
}

void BaseGameWindow::show_result()
{
    if (state == 2) {
        state = 6;
        wordqueue->markAnswerStatus(word_index, 1, true);
        state = 0;
        ball_x = 137;
        ball_y = 180;
        text_x = 142;
        text_y = 210;
        first_come = false;
    }
}

void BaseGameWindow::do_next_word()
{
    word_index++;
    state = 0;
    QString word;
    QString unused;
    QString explan;
    if (word_index >= word_num) {
        puts("bf wordqueue->record()");
        wordqueue->record();
        puts("af wordqueue->record()");
        emit base_main_close();
        puts("af emit base_main_close();");
        return;
    } else {
        main_word = wordqueue->getWord(word_index);
        word = wordqueue->getWord(word_index);
        if (word.length() > 12) {
            puts("main_word.length()>=13;");
            word_index++;
            main_word = wordqueue->getWord(word_index);
            word = wordqueue->getWord(word_index);
        }
        word.append(wordqueue->getPhon(word_index));
        word_label->setText(word);
        word_label->show();
        explanation = wordqueue->getExplanation(word_index);
        page = 0;
        explan = wordqueue->getExplanation(word_index);
        QTextFormat::StringToStringList(explan, m_strExplan, 212, "noah", 16);
        if (m_strExplan.count() < 3) {
            down_btn->set_enable(false);
            up_btn->set_enable(false);
        } else {
            down_btn->set_enable(true);
        }
        if (wordqueue->canSound(word_index))
            sound_btn->set_enable(true);
        else
            sound_btn->set_enable(false);
        pix_painter->begin(pixmap_buf);
        pix_painter->drawPixmap(0, 0, *back_pix);
        pix_painter->drawPixmap(180, 193, *bang_pix0);
        pix_painter->drawPixmap(137, 180, *ball_pix0);
        pix_painter->end();
        update(16, 16, 212, 80);
        ready_pressed = false;
        QTimer::singleShot(0, this, SLOT(play_word_sound()));
    }
}

void BaseGameWindow::close_base_demo()
{
    QTimer::singleShot(5, this, SLOT(realDestroy()));
}

void BaseGameWindow::play_word_sound()
{
    if (wordqueue->canSound(word_index)) {
        wordqueue->stopSound();
        sound_btn->set_enable(true);
        wordqueue->playSound(word_index);
    } else {
        sound_btn->set_enable(false);
        printf("There isn't data for this Word:%d\n", word_index);
    }
}

QWidget *exe_basegame(WordQueue &queue)
{
    qWarning("Exe Shot Game");
    BaseGameWindow *w = new BaseGameWindow(queue, 0, 0, 0);
    w->resize(320, 240);
    w->show();
    return w;
}
