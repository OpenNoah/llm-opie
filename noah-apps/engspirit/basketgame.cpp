/*
 * basketgame.cpp: the basketball word game, bas_hjxButton and
 * BasketGameWindow (vendor TU 0x570ae0..0x58bcc8; a copy-and-modify of the
 * base game TU, basegamewindow.cpp). Functions in vendor address order. The TU
 * includes <iostream> (static init at 0x570e98). Unexported (never
 * referenced) functions have guessed names.
 *
 * cur_status (vendor name) drives the game: 20 waiting for the start
 * button, 0 letter column moving (first "?"), 1 ball flying, 6/10 second or
 * third "?" (long words), 8/9/11 ball flying for those, 14/15 word card,
 * 2 right, 3 wrong, 5 finished.
 */
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qlabel.h>
#include <qtimer.h>
#include <qpalette.h>
#include <qcolor.h>
#include <qregion.h>
#include <qfont.h>

#include "basketgame.h"
#include "mybutton.h"
#include "wordqueue.h"
#include "qpetsoundplayer.h"
#include "qtextformat.h"

void BasketGameWindow::unknown_570ae0()
{
}

void BasketGameWindow::bas_exit_btn_btn_click()
{
    delete this;
}

void bas_hjxButton::mousePressEvent(QMouseEvent *e)
{
    switch (e->button()) {
    case LeftButton:
        if (pix_down)
            setBackgroundPixmap(*pix_down);
        break;
    }
}

void BasketGameWindow::close_basket_demo()
{
    QTimer::singleShot(5, this, SLOT(realDestroy()));
}

void BasketGameWindow::NextPage()
{
    if (explain_list.count() > page * 2 + 2) {
        page++;
        up_btn->set_enable(true);
        down_btn->set_enable(false);
    }
    paintTraft();
}

BasketGameWindow::BasketGameWindow(WordQueue &queue, QWidget *parent, const char *name,
                                   WFlags f)
    : NMQWidget(parent, name, f)
{
    QString explain;
    setGeometry(0, 0, 320, 240);
    pix_back = new QPixmap(QString("/mnt/Data/pe/icons/basket//baseball_back.png"));
    setBackgroundPixmap(*pix_back);
    word_label = new QLabel(QString(""), this);
    word_label->setGeometry(45, 10, 270, 20);
    word_label->setBackgroundOrigin(WindowOrigin);
    word_label->setBackgroundPixmap(*pix_back);
    QPalette pal;
    QColor c(0, 0, 0);
    c.setRgb(110, 0, 0);
    pal.setColor(QColorGroup::Foreground, c);
    word_label->setPalette(pal);
    up_btn = new myButton(this, 0, 230, 36, 20, 20, "/mnt/Data/pe/icons/public//ClickUp.png",
                          "/mnt/Data/pe/icons/public//ClickUp_Down.png", 0, 0,
                          "/mnt/Data/pe/icons/public//ClickUp_Disable.png", false);
    down_btn = new myButton(this, 0, 230, 68, 20, 20, "/mnt/Data/pe/icons/public//ClickDown.png",
                            "/mnt/Data/pe/icons/public//ClickDown_Down.png", 0, 0,
                            "/mnt/Data/pe/icons/public//ClickDown_Disable.png", true);
    next_btn = new bas_hjxButton(this, 0, "/mnt/Data/pe/icons/public//Next.png",
                                 "/mnt/Data/pe/icons/public//Next_Down.png", 0);
    exit_btn = new bas_hjxButton(this, "next", "/mnt/Data/pe/icons/public//Exit.png",
                                 "/mnt/Data/pe/icons/public//Exit_Down.png", 0);
    sound_btn = new myButton(this, 0, 15, 12, 18, 14, "/mnt/Data/pe/icons/public//PlaySound.png",
                             "/mnt/Data/pe/icons/public//PlaySound_Down.png", 0, 0,
                             "/mnt/Data/pe/icons/public//PlaySound_Disable.png", true);
    next_btn->setGeometry(255, 64, 58, 27);
    exit_btn->setGeometry(255, 35, 58, 27);
    connect(exit_btn, SIGNAL(clicked(void*)), this, SLOT(close_base_ap(void *)));
    connect(next_btn, SIGNAL(clicked(void*)), this, SLOT(refresh_label(void *)));
    connect(sound_btn, SIGNAL(clicked(void*)), this, SLOT(pe_playsound(void *)));
    connect(this, SIGNAL(basket_main_close()), this, SLOT(close_basket_demo()));
    connect(down_btn, SIGNAL(clicked(void*)), this, SLOT(NextPage()));
    connect(up_btn, SIGNAL(clicked(void*)), this, SLOT(LastPage()));
    pic_loaded = false;
    Init_basket_view();
    move_timer = new QTimer(this);
    connect(move_timer, SIGNAL(timeout()), this, SLOT(ChangeMove()));
    ball_timer = new QTimer(this);
    connect(ball_timer, SIGNAL(timeout()), this, SLOT(BasketballMove()));
    connect(this, SIGNAL(word_down()), SLOT(show_result()));
    wordqueue = &queue;
    word_num = wordqueue->getWordNum();
    word_index = 0;
    cur_word = "";
    QString word;
    QString s;
    cur_word = wordqueue->getWord(word_index);
    word = wordqueue->getWord(word_index);
    word.append(wordqueue->getPhon(word_index));
    explain = wordqueue->getExplanation(word_index);
    QTextFormat::StringToStringList(explain, explain_list, 212, "noah", 16);
    page = 0;
    if (explain_list.count() < 3) {
        down_btn->set_enable(false);
        up_btn->set_enable(false);
    }
    word_label->setText(word);
    QRect r = paintRect();
    pix_buffer = new QPixmap(r.size());
    pix_buffer->fill(this, r.topLeft());
    win_painter = new QPainter(this);
    win_painter->end();
    buf_painter = new QPainter(pix_buffer, this);
    if (wordqueue->canSound(word_index)) {
        sound_btn->set_enable(true);
        wordqueue->playSound(word_index);
    } else {
        sound_btn->set_enable(false);
        printf("There isn't data for this Word:%d\n", word_index);
    }
    word_timer = new QTimer(this);
    connect(word_timer, SIGNAL(timeout()), this, SLOT(ShowWord()));
}

BasketGameWindow::~BasketGameWindow()
{
    if (buf_painter->isActive())
        buf_painter->end();
    if (win_painter->isActive())
        win_painter->end();
    if (up_btn != NULL)
        delete up_btn;
    if (down_btn != NULL)
        delete down_btn;
    if (next_btn != NULL)
        delete next_btn;
    if (exit_btn != NULL)
        delete exit_btn;
    if (sound_btn != NULL)
        delete sound_btn;
    if (word_label != NULL)
        delete word_label;
    if (move_timer != NULL)
        delete move_timer;
    if (ball_timer != NULL)
        delete ball_timer;
    if (word_timer != NULL)
        delete word_timer;
    if (win_painter != NULL)
        delete win_painter;
    if (buf_painter != NULL)
        delete buf_painter;
    if (pix_back != NULL)
        delete pix_back;
    if (pix_readygo != NULL)
        delete pix_readygo;
    if (pix_right != NULL)
        delete pix_right;
    if (pix_error != NULL)
        delete pix_error;
    if (pix_ball_gate != NULL)
        delete pix_ball_gate;
    if (pix_selectrect != NULL)
        delete pix_selectrect;
    if (pix_move != NULL)
        delete pix_move;
    if (pix_handleft != NULL)
        delete pix_handleft;
    if (pix_handright != NULL)
        delete pix_handright;
    if (pix_basketball != NULL)
        delete pix_basketball;
    puts("调用析构函数");
}

void BasketGameWindow::refresh_label(void *p)
{
    QString s1;
    QString s2;
    QString s3;
    move_timer->stop();
    ball_timer->stop();
    word_timer->stop();
    if (length < 5) {
        if (right_count == 1)
            wordqueue->markAnswerStatus(word_index, 1, false);
        else
            wordqueue->markAnswerStatus(word_index, 0, false);
    } else if (length >= 5 && length <= 10) {
        if (right_count == 2)
            wordqueue->markAnswerStatus(word_index, 1, false);
        else
            wordqueue->markAnswerStatus(word_index, 0, false);
    } else if (length > 10) {
        if (right_count == 3)
            wordqueue->markAnswerStatus(word_index, 1, false);
        else
            wordqueue->markAnswerStatus(word_index, 0, false);
    }
    word_label->show();
    if (cur_status != 20) {
        paintTraft();
        next_pressed = true;
        puts("next btn resed!!!");
    }
    cur_status = 20;
    do_next_word();
    paintTraft();
    next_pressed = false;
}

bas_hjxButton::bas_hjxButton(QWidget *parent, const char *name, const char *normal,
                             const char *down, void *d)
    : QWidget(parent, name)
{
    data = d;
    pix_normal = NULL;
    pix_down = NULL;
    if (normal != NULL) {
        pix_normal = new QPixmap(QString(normal));
        setBackgroundPixmap(*pix_normal);
    }
    if (down != NULL)
        pix_down = new QPixmap(QString(down));
}

void BasketGameWindow::unknown_570c30(void *p)
{
}

void BasketGameWindow::LastPage()
{
    if (page != 0) {
        page--;
        if (page == 0) {
            up_btn->set_enable(false);
            down_btn->set_enable(true);
        }
        paintTraft();
    }
}

QWidget *exe_basketgame(WordQueue &queue)
{
    qWarning("Exe Shot Game");
    BasketGameWindow *w = new BasketGameWindow(queue, 0, 0, 0);
    w->resize(320, 240);
    w->show();
    return w;
}

void BasketGameWindow::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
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

void BasketGameWindow::realDestroy()
{
    move_timer->stop();
    ball_timer->stop();
    word_timer->stop();
    delete this;
}

const char *BasketGameWindow::get_input_text()
{
    return "abb";
}

void BasketGameWindow::ShowWord()
{
    paintTraft();
    if (show_count > 49) {
        show_count = 0;
        word_timer->stop();
    }
}

void BasketGameWindow::ChangeMove()
{
    move_y -= 2;
    move_step += 2;
    if (move_y < 121) {
        move_y = 227;
        move_step = 0;
    }
    paintTraft();
}

bas_hjxButton::~bas_hjxButton()
{
    delete pix_normal;
    delete pix_down;
}

void bas_hjxButton::mouseReleaseEvent(QMouseEvent *e)
{
    switch (e->button()) {
    case LeftButton:
        if (pix_normal)
            setBackgroundPixmap(*pix_normal);
        emit clicked(data);
        break;
    }
}

void BasketGameWindow::BasketballMove()
{
    QRegion r(ballmoveRect());
    QRegion r2(ball_basket_area_Rect());
    QRect rc = ballmoveRect();
    r = r.unite(QRegion(rc));
    paintTraft();
}

void BasketGameWindow::ball_btn_click()
{
}

QRect BasketGameWindow::ball_area_Rect() const
{
    QRect r(160, 20, 300, 140);
    return r;
}

void BasketGameWindow::paintTraft()
{
    paintpixmapbak();
    win_painter->begin(this);
    win_painter->drawPixmap(0, 0, *pix_buffer);
    win_painter->end();
}

void BasketGameWindow::load_picture()
{
    pix_readygo = new QPixmap(QString("/mnt/Data/pe/icons/public//readygo.png"));
    pix_right = new QPixmap(QString("/mnt/Data/pe/icons/public//right.png"));
    pix_error = new QPixmap(QString("/mnt/Data/pe/icons/public//error.png"));
    pix_ball_gate = new QPixmap(QString("/mnt/Data/pe/icons/basket//ball_gate.png"));
    pix_selectrect = new QPixmap(QString("/mnt/Data/pe/icons/basket//selectrect.png"));
    pix_move = new QPixmap(QString("/mnt/Data/pe/icons/basket//move.png"));
    pix_handleft = new QPixmap(QString("/mnt/Data/pe/icons/basket//handleft.png"));
    pix_handright = new QPixmap(QString("/mnt/Data/pe/icons/basket//handright.png"));
    pix_basketball = new QPixmap(QString("/mnt/Data/pe/icons/basket//basketball.png"));
    pic_loaded = true;
}

QRect BasketGameWindow::ball_basket_area_Rect() const
{
    QRect r(50, 20, 100, 140);
    return r;
}

QRect BasketGameWindow::move_area_Rect() const
{
    QRect r(281, 124, 15, 100);
    return r;
}

void BasketGameWindow::mousePressEvent(QMouseEvent *e)
{
    QPoint p;
    p = mapToGlobal(QPoint(e->x(), e->y()));
    printf("游戏状态cur_status %d\n", cur_status);
    if (cur_status == 20) {
        word_label->show();
        QPoint p2;
        p2 = mapToGlobal(QPoint(e->x(), e->y()));
        if (e->x() >= 85 && e->x() <= 204 && e->y() >= 140 && e->y() <= 170)
            start_pressed = true;
    }
    if (cur_status == 0) {
        if (e->x() >= 125 && e->x() <= 152 && e->y() >= 205 && e->y() <= 237) {
            shooting = true;
            move_timer->stop();
            ball_timer->start(100);
            cur_status = 1;
            stop_index = move_stop_position();
            if (stop_index == stop_index_r) {
                is_right = true;
                right_count++;
            }
            update();
        }
    }
    if (cur_status == 6) {
        if (e->x() >= 125 && e->x() <= 152 && e->y() >= 205 && e->y() <= 237) {
            shooting = true;
            flag_140 = false;
            move_timer->stop();
            ball_timer->start(100);
            if (length > 4 && length < 11)
                cur_status = 8;
            if (length > 10)
                cur_status = 9;
            ball_y = 200;
            stop_index = move_stop_position();
            printf("mousePressEvent stop_index的数值 =%d\n", stop_index);
            printf("mousePressEvent stop_index_r  =%d\n", stop_index_r);
            if (stop_index == stop_index_r) {
                is_right = true;
                right_count++;
                if (length > 4 && length < 11)
                    right2 = true;
                if (length > 10)
                    right3a = true;
            }
            update();
        }
    }
    if (cur_status == 10) {
        if (e->x() >= 125 && e->x() <= 152 && e->y() >= 205 && e->y() <= 237) {
            shooting = true;
            flag_140 = false;
            move_timer->stop();
            ball_timer->start(100);
            if (length > 10)
                cur_status = 11;
            ball_y = 200;
            stop_index = move_stop_position();
            printf("mousePressEvent stop_index的数值 =%d\n", stop_index);
            printf("mousePressEvent stop_index_r  =%d\n", stop_index_r);
            if (stop_index == stop_index_r) {
                is_right = true;
                right_count++;
                if (length > 4 && length < 11)
                    right2 = true;
                if (length > 10)
                    right3b = true;
            }
            update();
        }
    }
    if (cur_status == 3) {
        QPoint p3;
        p3 = mapToGlobal(QPoint(e->x(), e->y()));
        printf("p.x()的数值 %d\n", p3.x());
        printf("e->y()的数值 %d\n", p3.y());
        if (e->x() >= 113 && e->x() <= 142 && e->y() >= 156 && e->y() <= 175) {
            Init_basket_view();
            word_timer->stop();
            cur_status = 20;
            move_timer->start(100);
            word_label->show();
            rand();
        }
        if (e->x() >= 170 && e->x() <= 198 && e->y() >= 156 && e->y() <= 175) {
            Init_basket_view();
            word_timer->stop();
            wordqueue->markAnswerStatus(word_index, 0, true);
            word_label->show();
        }
    }
}

QRect BasketGameWindow::paintRect() const
{
    QRect r(0, 0, 320, 240);
    return r;
}

void BasketGameWindow::pe_playsound(void *p)
{
    if (wordqueue->canSound(word_index)) {
        sound_btn->set_enable(true);
        wordqueue->playSound(word_index);
    } else {
        sound_btn->set_enable(false);
        printf("There isn't data for this Word:%d\n", word_index);
    }
}

QRect BasketGameWindow::moveRect()
{
    QRect r(281, 224, 15, 20);
    move_y -= 1;
    move_step += 1;
    if (move_y < 124) {
        move_y = 214;
        move_step = 0;
    }
    r.moveCenter(QPoint(move_x + 7, move_y + 10));
    return r;
}

int BasketGameWindow::move_stop_position()
{
    if (move_y > 200 && move_y < 227)
        stop_index = 3;
    if (move_y > 174 && move_y < 201)
        stop_index = 2;
    if (move_y > 146 && move_y < 175)
        stop_index = 1;
    if (move_y > 120 && move_y < 147)
        stop_index = 0;
    printf("move_y的数值 %d\n", move_y);
    return stop_index;
}

void BasketGameWindow::paintEvent(QPaintEvent *e)
{
    if (use_paint)
        paintTraft();
}

void BasketGameWindow::deal_input_word()
{
    char alpha[26] = {0};
    char src[27] = "abcdefghijklmnopqrstuvwxyz";
    char word[20] = {0};
    const char *p = cur_word.data();
    char v[4] = {0};
    int unused;                     /* never used; vendor frame slot */
    int i;
    word_show = "";
    word_buff_v = "";
    QString tip("请按输入键开始");
    if (need_rand) {
        rand_v = rand();
        started = true;
        need_rand = false;
        update();
    }
    if (started)
        word_show = "";
    strcpy(word, p);
    strcpy(alpha, src);
    length = strlen(word);
    if (length < 6) {
        level = 1;
        index_17c = rand_v % length;
        instead_index0 = rand_v % length;
        index_e4 = rand_v % length;
        word_show.append(word);
        for (i = 0; i < 4; i++) {
            letter_index = (i * 10 + rand_r) % 26;
            stop_index_r = rand_r & 3;
            if (stop_index_r == i)
                v[i] = word[instead_index0];
            else if (word[instead_index0] == alpha[letter_index])
                v[i] = alpha[letter_index + 1];
            else
                v[i] = alpha[letter_index];
        }
        word_buff_v.append(v);
    }
    if (length > 5 && length < 11) {
        index_17c = rand_v & 7;
        level = 2;
        instead_index0 = rand_v % length;
        index_e4 = rand_v % length;
        rand_v = rand() % length;
        if (instead_index0 == rand_v) {
            rand_v++;
            if (rand_v == length)
                rand_v = 0;
        }
        instead_index1 = rand_v;
        if (instead_index0 > instead_index1) {
            swap_tmp = instead_index0;
            instead_index0 = instead_index1;
            instead_index1 = swap_tmp;
        }
        index_f8 = rand_v;
        printf("instead_index0 = %d\n", instead_index0);
        printf("instead_index1 = %d\n", instead_index1);
        word_show.append(word);
        for (i = 0; i < 4; i++) {
            letter_index = (i * 10 + rand_r) % 26;
            stop_index_r = rand_r & 3;
            if (stop_index_r == i)
                v[i] = word[instead_index0];
            else if (word[instead_index0] == alpha[letter_index])
                v[i] = alpha[letter_index + 1];
            else
                v[i] = alpha[letter_index];
        }
        word_buff_v.append(v);
    }
    if (length > 10) {
        index_17c = rand_v % length;
        level = 3;
        instead_index0 = rand_v % length;
        index_e4 = rand_v % length;
        rand_v = rand() % length;
        if (instead_index0 == rand_v) {
            rand_v++;
            if (rand_v == length)
                rand_v = 0;
        }
        instead_index1 = rand_v;
        while (1) {
            rand_v = rand() % length;
            if (rand_v != instead_index0 && rand_v != instead_index1) {
                puts("in deal word length>= 11 ");
                puts("完成 确保 第三个 ？的位置 和前两个不同 ");
                instead_index2 = rand_v;
                break;
            }
            puts("确保 第三个 ？的位置 和前两个不同 ");
        }
        if (instead_index0 > instead_index1) {
            swap_tmp = instead_index0;
            instead_index0 = instead_index1;
            instead_index1 = swap_tmp;
        }
        if (instead_index0 > instead_index2) {
            swap_tmp = instead_index0;
            instead_index0 = instead_index2;
            instead_index2 = swap_tmp;
        }
        if (instead_index0 < instead_index2 && instead_index2 < instead_index1) {
            swap_tmp = instead_index1;
            instead_index1 = instead_index2;
            instead_index2 = swap_tmp;
        }
        index_f8 = rand_v;
        word_show.append(word);
        for (i = 0; i < 4; i++) {
            letter_index = (i * 10 + rand_r) % 26;
            stop_index_r = rand_r & 3;
            if (stop_index_r == i)
                v[i] = word[instead_index0];
            else if (word[instead_index0] == alpha[letter_index])
                v[i] = alpha[letter_index + 1];
            else
                v[i] = alpha[letter_index];
        }
        word_buff_v.append(v);
    }
    word_dealt = true;
}

void BasketGameWindow::Init_basket_view()
{
    need_rand = false;
    started = false;
    is_right = false;
    flag_13b = false;
    cur_status = 20;
    shooting = false;
    move_x = 281;
    move_y = 227;
    ball_x = 120;
    ball_y = 200;
    rand_v = 0;
    rand_r = 0;
    stop_index = 0;
    index_17c = 0;
    level = 0;
    right2 = false;
    right3a = false;
    start_pressed = false;
    next_pressed = false;
    length = 0;
    instead_index0 = 0;
    letter_index = 0;
    index_e4 = 0;
    stop_index_r = 0;
    flag_13e = false;
    move_step = 0;
    ball_up = false;
    flag_140 = false;
    word_dealt = false;
    right3b = false;
    use_paint = true;
    flag_146 = false;
    count_150 = 0;
    show_count = 0;
    flag_148 = false;
    flag_149 = false;
    flag_14a = false;
    flag_14b = false;
    third_done = false;
    right_count = 0;
    if (!pic_loaded)
        load_picture();
    srand(time(0));
    rand_v = rand();
    rand_r = rand();
}

/* Vendor quirk: every "length >= 13" test below draws words of 13 or more
 * letters at x + 30 and shorter ones at x + 10 (the vendor code branches to
 * the x + 10 case when length < 13). */
void BasketGameWindow::paintpixmapbak()
{
    /* Loop counters: i for the letters/candidates, e0..e10 for the
     * explanation lines of each state (separate variables in the vendor). */
    int i;
    int e0;
    int e1;
    int e2;
    int e3;
    int e4;
    int e5;
    int e6;
    int e7;
    int e8;
    int e9;
    int e10;
    if (word_dealt == false) {
        deal_input_word();
    }
    buf_painter->begin(pix_buffer);
    QColor c18c(0, 0, 0);
    c18c.setRgb(128, 128, 255);
    buf_painter->drawPixmap(0, 0, *pix_back);
    buf_painter->end();
    if (cur_status == 20) {
        buf_painter->begin(pix_buffer);
        QColor c184(0, 0, 0);
        c184.setRgb(110, 0, 0);
        buf_painter->setPen(c184);
        for (e0 = 0; page * 2 + e0 < explain_list.count() && e0 < 2; e0++)
            buf_painter->drawText(16, e0 * 18 + 38, 212, 19, AlignLeft | AlignTop, explain_list[page * 2 + e0]);
        buf_painter->drawPixmap(281, 124, *pix_selectrect);
        buf_painter->drawPixmap(120, 200, *pix_basketball);
        buf_painter->drawPixmap(91, 203, *pix_handleft);
        buf_painter->drawPixmap(85, 140, *pix_readygo);
        buf_painter->end();
    }
    if (cur_status == 0) {
        buf_painter->begin(pix_buffer);
        QColor c17c(0, 0, 0);
        c17c.setRgb(110, 0, 0);
        buf_painter->setPen(c17c);
        for (e1 = 0; page * 2 + e1 < explain_list.count() && e1 < 2; e1++)
            buf_painter->drawText(16, e1 * 18 + 38, 212, 19, AlignLeft | AlignTop, explain_list[page * 2 + e1]);
        buf_painter->end();
        c18c.setRgb(22, 120, 201);
        buf_painter->begin(pix_buffer);
        buf_painter->setPen(c18c);
        QFont f174(QString("noah"), 24, 50, false);
        f174.setBold(true);
        buf_painter->setFont(f174);
        buf_painter->drawPixmap(103, 110, *pix_ball_gate);
        if (length < 6) {
            for (i = 0; i <= length; i++) {
                if (instead_index0 == i) {
                    if ((count_150 >= 0) && (count_150 < 4)) {
                        buf_painter->end();
                        QColor c170(0, 0, 0);
                        c170.setRgb(255, 0, 0);
                        buf_painter->begin(pix_buffer);
                        buf_painter->setPen(c170);
                        QFont f168(QString("noah"), 24, 50, false);
                        f168.setBold(true);
                        buf_painter->setFont(f168);
                        flag_146 = true;
                        count_150++;
                    }
                    if ((count_150 > 3) && (count_150 < 8)) {
                        buf_painter->end();
                        QColor c164(0, 0, 0);
                        c164.setRgb(22, 120, 201);
                        buf_painter->begin(pix_buffer);
                        buf_painter->setPen(c164);
                        QFont f15c(QString("noah"), 24, 50, false);
                        f15c.setBold(true);
                        buf_painter->setFont(f15c);
                        flag_146 = false;
                        count_150++;
                        if (count_150 > 7) {
                            count_150 = 0;
                        }
                    }
                    buf_painter->drawText(i * 19 + 110, 190, QString("?"), 1);
                    buf_painter->drawText(i * 19 + 110, 190, QString("_"), 1);
                } else {
                    buf_painter->end();
                    c17c.setRgb(22, 120, 201);
                    buf_painter->begin(pix_buffer);
                    buf_painter->setPen(c17c);
                    QFont f158(QString("noah"), 24, 50, false);
                    f158.setBold(true);
                    buf_painter->setFont(f158);
                    buf_painter->drawText(i * 19 + 110, 190, QString(word_show[i]), 1);
                }
            }
        }
        if ((length > 5) && (length < 11)) {
            for (i = 0; i <= length; i++) {
                if (instead_index0 == i) {
                    if ((count_150 >= 0) && (count_150 < 4)) {
                        buf_painter->end();
                        QColor c154(0, 0, 0);
                        c154.setRgb(255, 0, 0);
                        buf_painter->begin(pix_buffer);
                        buf_painter->setPen(c154);
                        QFont f14c(QString("noah"), 24, 50, false);
                        f14c.setBold(true);
                        buf_painter->setFont(f14c);
                        flag_146 = true;
                        count_150++;
                    }
                    if ((count_150 > 3) && (count_150 < 8)) {
                        buf_painter->end();
                        QColor c148(0, 0, 0);
                        c148.setRgb(22, 120, 201);
                        buf_painter->begin(pix_buffer);
                        buf_painter->setPen(c148);
                        QFont f140(QString("noah"), 24, 50, false);
                        f140.setBold(true);
                        buf_painter->setFont(f140);
                        flag_146 = false;
                        count_150++;
                        if (count_150 > 7) {
                            count_150 = 0;
                        }
                    }
                    buf_painter->drawText(i * 19 + 70, 190, QString("?"), 1);
                    buf_painter->drawText(i * 19 + 70, 190, QString("_"), 1);
                } else if (instead_index1 == i) {
                    buf_painter->end();
                    c17c.setRgb(22, 120, 201);
                    buf_painter->begin(pix_buffer);
                    buf_painter->setPen(c17c);
                    QFont f13c(QString("noah"), 24, 50, false);
                    f13c.setBold(true);
                    buf_painter->setFont(f13c);
                    buf_painter->drawText(i * 19 + 70, 190, QString("?"), 1);
                    buf_painter->drawText(i * 19 + 70, 190, QString("_"), 1);
                } else {
                    buf_painter->end();
                    c17c.setRgb(22, 120, 201);
                    buf_painter->begin(pix_buffer);
                    buf_painter->setPen(c17c);
                    QFont f138(QString("noah"), 24, 50, false);
                    f138.setBold(true);
                    buf_painter->setFont(f138);
                    buf_painter->drawText(i * 19 + 70, 190, QString(word_show[i]), 1);
                }
            }
        }
        if (length > 10) {
            for (i = 0; i <= length; i++) {
                if (instead_index0 == i) {
                    if ((count_150 >= 0) && (count_150 < 4)) {
                        buf_painter->end();
                        QColor c134(0, 0, 0);
                        c134.setRgb(255, 0, 0);
                        buf_painter->begin(pix_buffer);
                        buf_painter->setPen(c134);
                        QFont f12c(QString("noah"), 24, 50, false);
                        f12c.setBold(true);
                        buf_painter->setFont(f12c);
                        flag_146 = true;
                        count_150++;
                    }
                    if ((count_150 > 3) && (count_150 < 8)) {
                        buf_painter->end();
                        QColor c128(0, 0, 0);
                        c128.setRgb(22, 120, 201);
                        buf_painter->begin(pix_buffer);
                        buf_painter->setPen(c128);
                        QFont f120(QString("noah"), 24, 50, false);
                        f120.setBold(true);
                        buf_painter->setFont(f120);
                        flag_146 = false;
                        count_150++;
                        if (count_150 > 7) {
                            count_150 = 0;
                        }
                    }
                    if (length >= 13) {
                        buf_painter->drawText(i * 19 + 10, 190, QString("?"), 1);
                        buf_painter->drawText(i * 19 + 10, 190, QString("_"), 1);
                    } else {
                        buf_painter->drawText(i * 19 + 30, 190, QString("?"), 1);
                        buf_painter->drawText(i * 19 + 30, 190, QString("_"), 1);
                    }
                } else if ((instead_index1 == i) || (instead_index2 == i)) {
                    buf_painter->end();
                    c17c.setRgb(22, 120, 201);
                    buf_painter->begin(pix_buffer);
                    buf_painter->setPen(c17c);
                    QFont f11c(QString("noah"), 24, 50, false);
                    f11c.setBold(true);
                    buf_painter->setFont(f11c);
                    if (length >= 13) {
                        buf_painter->drawText(i * 19 + 10, 190, QString("?"), 1);
                        buf_painter->drawText(i * 19 + 10, 190, QString("_"), 1);
                    } else {
                        buf_painter->drawText(i * 19 + 30, 190, QString("?"), 1);
                        buf_painter->drawText(i * 19 + 30, 190, QString("_"), 1);
                    }
                } else {
                    buf_painter->end();
                    c17c.setRgb(22, 120, 201);
                    buf_painter->begin(pix_buffer);
                    buf_painter->setPen(c17c);
                    QFont f118(QString("noah"), 24, 50, false);
                    f118.setBold(true);
                    buf_painter->setFont(f118);
                    if (length >= 13) {
                        buf_painter->drawText(i * 19 + 10, 190, QString(word_show[i]), 1);
                    } else {
                        buf_painter->drawText(i * 19 + 30, 190, QString(word_show[i]), 1);
                    }
                }
            }
        }
        buf_painter->drawPixmap(move_x, move_y, *pix_move, 0, 0, 26, move_step);
        buf_painter->drawPixmap(281, 124, *pix_selectrect);
        for (i = 0; i < 4; i++) {
            buf_painter->drawText(283, i * 25 + 124, 24, 26, 36, QString(word_buff_v[i]), 1, 0, 0);
        }
        if (shooting == false) {
            buf_painter->drawPixmap(120, 200, *pix_basketball);
            buf_painter->drawPixmap(91, 203, *pix_handleft);
        }
        buf_painter->end();
    }
    if (((cur_status == 1) || (cur_status == 2)) || (cur_status == 5)) {
        buf_painter->begin(pix_buffer);
        QColor c114(0, 0, 0);
        c114.setRgb(110, 0, 0);
        buf_painter->setPen(c114);
        for (e2 = 0; page * 2 + e2 < explain_list.count() && e2 < 2; e2++)
            buf_painter->drawText(16, e2 * 18 + 38, 212, 19, AlignLeft | AlignTop, explain_list[page * 2 + e2]);
        buf_painter->end();
        c18c.setRgb(22, 120, 201);
        buf_painter->begin(pix_buffer);
        buf_painter->setPen(c18c);
        QFont f10c(QString("noah"), 24, 50, false);
        f10c.setBold(true);
        buf_painter->setFont(f10c);
        buf_painter->drawPixmap(91, 200, *pix_handright);
        if (length < 6) {
            for (i = 0; i <= length; i++) {
                if (instead_index0 == i) {
                    buf_painter->drawText(i * 19 + 110, 190, QString(word_buff_v[stop_index]), 1);
                } else {
                    buf_painter->drawText(i * 19 + 110, 190, QString(word_show[i]), 1);
                }
            }
        }
        if ((length > 5) && (length < 11)) {
            flag_148 = true;
            for (i = 0; i <= length; i++) {
                if (instead_index0 == i) {
                    buf_painter->drawText(i * 19 + 70, 190, QString(word_buff_v[stop_index]), 1);
                } else if (instead_index1 == i) {
                    buf_painter->drawText(i * 19 + 70, 190, QString("?"), 1);
                } else {
                    buf_painter->drawText(i * 19 + 70, 190, QString(word_show[i]), 1);
                }
            }
        }
        if (length > 10) {
            flag_149 = true;
            for (i = 0; i <= length; i++) {
                if (instead_index0 == i) {
                    if (length >= 13) {
                        buf_painter->drawText(i * 19 + 10, 190, QString(word_buff_v[stop_index]), 1);
                    } else {
                        buf_painter->drawText(i * 19 + 30, 190, QString(word_buff_v[stop_index]), 1);
                    }
                } else if ((instead_index1 == i) || (instead_index2 == i)) {
                    if (length >= 13) {
                        buf_painter->drawText(i * 19 + 10, 190, QString("?"), 1);
                    } else {
                        buf_painter->drawText(i * 19 + 30, 190, QString("?"), 1);
                    }
                } else if (length >= 13) {
                    buf_painter->drawText(i * 19 + 10, 190, QString(word_show[i]), 1);
                } else {
                    buf_painter->drawText(i * 19 + 30, 190, QString(word_show[i]), 1);
                }
            }
        }
        buf_painter->end();
        buf_painter->begin(pix_buffer);
        buf_painter->drawPixmap(103, 110, *pix_ball_gate);
        if (stop_index == stop_index_r) {
            is_right = true;
            if ((is_right != false) && (flag_13b == false)) {
                flag_13b = true;
            }
            if (flag_140 != false) {
                buf_painter->drawPixmap(ball_x, ball_y, *pix_basketball);
                buf_painter->drawPixmap(103, 110, *pix_ball_gate);
            } else {
                buf_painter->drawPixmap(103, 110, *pix_ball_gate);
                buf_painter->drawPixmap(ball_x, ball_y, *pix_basketball);
            }
        } else {
            if ((is_right == false) && (flag_13b == false)) {
                flag_13b = true;
            }
            buf_painter->drawPixmap(ball_x, ball_y, *pix_basketball);
        }
        buf_painter->drawPixmap(move_x, move_y, *pix_move, 0, 0, 26, move_step);
        if (shooting != false) {
            buf_painter->drawPixmap(91, 200, *pix_handright);
        }
        buf_painter->end();
        c18c.setRgb(22, 120, 201);
        buf_painter->begin(pix_buffer);
        buf_painter->setPen(c18c);
        QFont f108(QString("noah"), 24, 50, false);
        f108.setBold(true);
        buf_painter->setFont(f108);
        for (i = 0; i < 4; i++) {
            buf_painter->drawText(283, i * 25 + 124, 24, 26, 36, QString(word_buff_v[i]), 1, 0, 0);
        }
        buf_painter->end();
    }
    if (((cur_status == 14) && (show_count >= 0)) && (show_count < 50)) {
        show_count++;
        word_label->show();
        buf_painter->begin(pix_buffer);
        if (stop_index == stop_index_r) {
            is_right = true;
            if (flag_140 != false) {
                buf_painter->drawPixmap(ball_x, ball_y, *pix_basketball);
                buf_painter->drawPixmap(103, 110, *pix_ball_gate);
            } else {
                buf_painter->drawPixmap(103, 110, *pix_ball_gate);
                buf_painter->drawPixmap(ball_x, ball_y, *pix_basketball);
            }
        }
        buf_painter->drawPixmap(move_x, move_y, *pix_move, 0, 0, 26, move_step);
        if (shooting != false) {
            buf_painter->drawPixmap(91, 200, *pix_handright);
        }
        buf_painter->end();
        buf_painter->begin(pix_buffer);
        QColor c104(0, 0, 0);
        c104.setRgb(110, 0, 0);
        buf_painter->setPen(c104);
        for (e3 = 0; page * 2 + e3 < explain_list.count() && e3 < 2; e3++)
            buf_painter->drawText(16, e3 * 18 + 38, 212, 19, AlignLeft | AlignTop, explain_list[page * 2 + e3]);
        buf_painter->drawPixmap(210, 185, *pix_right);
        buf_painter->end();
        c18c.setRgb(22, 120, 201);
        buf_painter->begin(pix_buffer);
        buf_painter->setPen(c18c);
        QFont ffc(QString("noah"), 24, 50, false);
        ffc.setBold(true);
        buf_painter->setFont(ffc);
        buf_painter->drawPixmap(91, 200, *pix_handright);
        if (length < 6) {
            for (i = 0; i <= length; i++) {
                if (instead_index0 == i) {
                    buf_painter->drawText(i * 19 + 110, 190, QString(word_buff_v[stop_index]), 1);
                } else {
                    buf_painter->drawText(i * 19 + 110, 190, QString(word_show[i]), 1);
                }
            }
        }
        if ((length > 5) && (length < 11)) {
            for (i = 0; i <= length; i++) {
                buf_painter->drawText(i * 19 + 70, 190, QString(word_show[i]), 1);
            }
        }
        if (length > 10) {
            if (length >= 13) {
                for (i = 0; i <= length; i++) {
                    buf_painter->drawText(i * 19 + 10, 190, QString(word_show[i]), 1);
                }
            } else {
                for (i = 0; i <= length; i++) {
                    buf_painter->drawText(i * 19 + 30, 190, QString(word_show[i]), 1);
                }
            }
        }
        for (i = 0; i < 4; i++) {
            buf_painter->drawText(283, i * 25 + 124, 24, 26, 36, QString(word_buff_v[i]), 1, 0, 0);
        }
        buf_painter->end();
        if (show_count == 30) {
            QPetSoundPlayer::PlaySound(4, 1);
        }
        if (show_count == 50) {
            QPetSoundPlayer::StopPlay();
            if (wordqueue->canSound(word_index)) {
                sound_btn->set_enable(true);
                wordqueue->playSound(word_index);
            } else {
                sound_btn->set_enable(false);
                printf("There isn't data for this Word:%d\n", word_index);
            }
            cur_status = 2;
            emit word_down();
        }
    }
    if (((cur_status == 15) && (show_count >= 0)) && (show_count < 50)) {
        show_count++;
        word_label->show();
        buf_painter->begin(pix_buffer);
        buf_painter->drawPixmap(103, 110, *pix_ball_gate);
        if (stop_index == stop_index_r) {
            is_right = true;
            if ((is_right != false) && (flag_13b == false)) {
                flag_13b = true;
            }
            buf_painter->drawPixmap(ball_x, ball_y, *pix_basketball);
            buf_painter->drawPixmap(103, 110, *pix_ball_gate);
        } else {
            if ((is_right == false) && (flag_13b == false)) {
                flag_13b = true;
            }
            buf_painter->drawPixmap(ball_x, ball_y, *pix_basketball);
        }
        buf_painter->drawPixmap(move_x, move_y, *pix_move, 0, 0, 26, move_step);
        if (shooting != false) {
            buf_painter->drawPixmap(91, 203, *pix_handleft);
        }
        buf_painter->drawPixmap(210, 191, *pix_error);
        buf_painter->end();
        buf_painter->begin(pix_buffer);
        QColor cf8(0, 0, 0);
        cf8.setRgb(110, 0, 0);
        buf_painter->setPen(cf8);
        for (e4 = 0; page * 2 + e4 < explain_list.count() && e4 < 2; e4++)
            buf_painter->drawText(16, e4 * 18 + 38, 212, 19, AlignLeft | AlignTop, explain_list[page * 2 + e4]);
        buf_painter->end();
        c18c.setRgb(22, 120, 201);
        buf_painter->begin(pix_buffer);
        QFont ff0(QString("noah"), 24, 50, false);
        ff0.setBold(true);
        buf_painter->setFont(ff0);
        buf_painter->setPen(c18c);
        buf_painter->drawPixmap(91, 203, *pix_handleft);
        if (length < 6) {
            for (i = 0; i <= length; i++) {
                if (instead_index0 == i) {
                    buf_painter->drawText(i * 19 + 110, 190, QString(word_buff_v[stop_index]), 1);
                } else {
                    buf_painter->drawText(i * 19 + 110, 190, QString(word_show[i]), 1);
                }
            }
        }
        if ((length > 5) && (length < 11)) {
            if (flag_148 != false) {
                for (i = 0; i <= length; i++) {
                    if (instead_index0 == i) {
                        buf_painter->drawText(i * 19 + 70, 190, QString(word_buff_v[stop_index]), 1);
                    } else if (instead_index1 == i) {
                        buf_painter->drawText(i * 19 + 70, 190, QString("?"), 1);
                    } else {
                        buf_painter->drawText(i * 19 + 70, 190, QString(word_show[i]), 1);
                    }
                }
            } else {
                for (i = 0; i <= length; i++) {
                    if (instead_index1 == i) {
                        buf_painter->drawText(i * 19 + 70, 190, QString(word_buff_v[stop_index]), 1);
                    } else {
                        buf_painter->drawText(i * 19 + 70, 190, QString(word_show[i]), 1);
                    }
                }
            }
        }
        if (length > 10) {
            if (flag_149 != false) {
                for (i = 0; i <= length; i++) {
                    if (instead_index0 == i) {
                        if (length >= 13) {
                            buf_painter->drawText(i * 19 + 10, 190, QString(word_buff_v[stop_index]), 1);
                        } else {
                            buf_painter->drawText(i * 19 + 30, 190, QString(word_buff_v[stop_index]), 1);
                        }
                    } else if ((instead_index1 == i) || (instead_index2 == i)) {
                        if (length >= 13) {
                            buf_painter->drawText(i * 19 + 10, 190, QString("?"), 1);
                        } else {
                            buf_painter->drawText(i * 19 + 30, 190, QString("?"), 1);
                        }
                    } else if (length >= 13) {
                        buf_painter->drawText(i * 19 + 10, 190, QString(word_show[i]), 1);
                    } else {
                        buf_painter->drawText(i * 19 + 30, 190, QString(word_show[i]), 1);
                    }
                }
            }
            if (flag_14a != false) {
                for (i = 0; i <= length; i++) {
                    if (instead_index1 == i) {
                        if (length >= 13) {
                            buf_painter->drawText(i * 19 + 10, 190, QString(word_buff_v[stop_index]), 1);
                        } else {
                            buf_painter->drawText(i * 19 + 30, 190, QString(word_buff_v[stop_index]), 1);
                        }
                    } else if (instead_index2 == i) {
                        if (length >= 13) {
                            buf_painter->drawText(i * 19 + 10, 190, QString("?"), 1);
                        } else {
                            buf_painter->drawText(i * 19 + 30, 190, QString("?"), 1);
                        }
                    } else if (length >= 13) {
                        buf_painter->drawText(i * 19 + 10, 190, QString(word_show[i]), 1);
                    } else {
                        buf_painter->drawText(i * 19 + 30, 190, QString(word_show[i]), 1);
                    }
                }
            }
            if (flag_14b != false) {
                for (i = 0; i <= length; i++) {
                    if (instead_index2 == i) {
                        if (length >= 13) {
                            buf_painter->drawText(i * 19 + 10, 190, QString(word_buff_v[stop_index]), 1);
                        } else {
                            buf_painter->drawText(i * 19 + 30, 190, QString(word_buff_v[stop_index]), 1);
                        }
                    } else if (length >= 13) {
                        buf_painter->drawText(i * 19 + 10, 190, QString(word_show[i]), 1);
                    } else {
                        buf_painter->drawText(i * 19 + 30, 190, QString(word_show[i]), 1);
                    }
                }
            }
        }
        buf_painter->end();
        c18c.setRgb(22, 120, 201);
        buf_painter->begin(pix_buffer);
        QFont fec(QString("noah"), 24, 50, false);
        fec.setBold(true);
        buf_painter->setFont(fec);
        buf_painter->setPen(c18c);
        for (i = 0; i < 4; i++) {
            buf_painter->drawText(283, i * 25 + 124, 24, 26, 36, QString(word_buff_v[i]), 1, 0, 0);
        }
        buf_painter->end();
        if (show_count == 30) {
            QPetSoundPlayer::PlaySound(5, 1);
        }
        if (show_count == 50) {
            QPetSoundPlayer::StopPlay();
            cur_status = 3;
            emit word_down();
        }
    }
    if (cur_status == 6) {
        buf_painter->begin(pix_buffer);
        QColor ce8(0, 0, 0);
        ce8.setRgb(110, 0, 0);
        buf_painter->setPen(ce8);
        for (e5 = 0; page * 2 + e5 < explain_list.count() && e5 < 2; e5++)
            buf_painter->drawText(16, e5 * 18 + 38, 212, 19, AlignLeft | AlignTop, explain_list[page * 2 + e5]);
        buf_painter->end();
        c18c.setRgb(22, 120, 201);
        buf_painter->begin(pix_buffer);
        buf_painter->setPen(c18c);
        QFont fe0(QString("noah"), 24, 50, false);
        fe0.setBold(true);
        buf_painter->setFont(fe0);
        buf_painter->drawPixmap(103, 110, *pix_ball_gate);
        if (length < 6) {
            for (i = 0; i <= length; i++) {
                if (instead_index0 == i) {
                    buf_painter->drawText(i * 19 + 110, 190, QString("?"), 1);
                } else {
                    buf_painter->drawText(i * 19 + 110, 190, QString(word_show[i]), 1);
                }
            }
        }
        if ((length > 5) && (length < 11)) {
            for (i = 0; i <= length; i++) {
                if (instead_index1 == i) {
                    if ((count_150 >= 0) && (count_150 < 4)) {
                        buf_painter->end();
                        QColor cdc(0, 0, 0);
                        cdc.setRgb(255, 0, 0);
                        buf_painter->begin(pix_buffer);
                        buf_painter->setPen(cdc);
                        QFont fd4(QString("noah"), 24, 50, false);
                        fd4.setBold(true);
                        buf_painter->setFont(fd4);
                        flag_146 = true;
                        count_150++;
                    }
                    if ((count_150 > 3) && (count_150 < 8)) {
                        buf_painter->end();
                        QColor cd0(0, 0, 0);
                        cd0.setRgb(22, 120, 201);
                        buf_painter->begin(pix_buffer);
                        buf_painter->setPen(cd0);
                        QFont fc8(QString("noah"), 24, 50, false);
                        fc8.setBold(true);
                        buf_painter->setFont(fc8);
                        flag_146 = false;
                        count_150++;
                        if (count_150 > 7) {
                            count_150 = 0;
                        }
                    }
                    buf_painter->drawText(i * 19 + 70, 190, QString("?"), 1);
                    buf_painter->drawText(i * 19 + 70, 190, QString("_"), 1);
                } else {
                    buf_painter->end();
                    ce8.setRgb(22, 120, 201);
                    buf_painter->begin(pix_buffer);
                    buf_painter->setPen(ce8);
                    QFont fc4(QString("noah"), 24, 50, false);
                    fc4.setBold(true);
                    buf_painter->setFont(fc4);
                    buf_painter->drawText(i * 19 + 70, 190, QString(word_show[i]), 1);
                }
            }
        }
        if (length > 10) {
            for (i = 0; i <= length; i++) {
                if (instead_index1 == i) {
                    if ((count_150 >= 0) && (count_150 < 4)) {
                        buf_painter->end();
                        QColor cc0(0, 0, 0);
                        cc0.setRgb(255, 0, 0);
                        buf_painter->begin(pix_buffer);
                        buf_painter->setPen(cc0);
                        QFont fb8(QString("noah"), 24, 50, false);
                        fb8.setBold(true);
                        buf_painter->setFont(fb8);
                        flag_146 = true;
                        count_150++;
                    }
                    if ((count_150 > 3) && (count_150 < 8)) {
                        buf_painter->end();
                        QColor cb4(0, 0, 0);
                        cb4.setRgb(22, 120, 201);
                        buf_painter->begin(pix_buffer);
                        buf_painter->setPen(cb4);
                        QFont fac(QString("noah"), 24, 50, false);
                        fac.setBold(true);
                        buf_painter->setFont(fac);
                        flag_146 = false;
                        count_150++;
                        if (count_150 > 7) {
                            count_150 = 0;
                        }
                    }
                    if (length >= 13) {
                        buf_painter->drawText(i * 19 + 10, 190, QString("?"), 1);
                        buf_painter->drawText(i * 19 + 10, 190, QString("_"), 1);
                    } else {
                        buf_painter->drawText(i * 19 + 30, 190, QString("?"), 1);
                        buf_painter->drawText(i * 19 + 30, 190, QString("_"), 1);
                    }
                } else if (instead_index2 == i) {
                    buf_painter->end();
                    ce8.setRgb(22, 120, 201);
                    buf_painter->begin(pix_buffer);
                    buf_painter->setPen(ce8);
                    QFont fa8(QString("noah"), 24, 50, false);
                    fa8.setBold(true);
                    buf_painter->setFont(fa8);
                    if (length >= 13) {
                        buf_painter->drawText(i * 19 + 10, 190, QString("?"), 1);
                        buf_painter->drawText(i * 19 + 10, 190, QString("_"), 1);
                    } else {
                        buf_painter->drawText(i * 19 + 30, 190, QString("?"), 1);
                        buf_painter->drawText(i * 19 + 30, 190, QString("_"), 1);
                    }
                } else {
                    buf_painter->end();
                    ce8.setRgb(22, 120, 201);
                    buf_painter->begin(pix_buffer);
                    buf_painter->setPen(ce8);
                    QFont fa4(QString("noah"), 24, 50, false);
                    fa4.setBold(true);
                    buf_painter->setFont(fa4);
                    if (length >= 13) {
                        buf_painter->drawText(i * 19 + 10, 190, QString(word_show[i]), 1);
                    } else {
                        buf_painter->drawText(i * 19 + 30, 190, QString(word_show[i]), 1);
                    }
                }
            }
        }
        buf_painter->drawPixmap(move_x, move_y, *pix_move, 0, 0, 26, move_step);
        buf_painter->drawPixmap(281, 124, *pix_selectrect);
        for (i = 0; i < 4; i++) {
            buf_painter->drawText(283, i * 25 + 124, 24, 26, 36, QString(word_buff_v[i]), 1, 0, 0);
        }
        if (shooting == false) {
            buf_painter->drawPixmap(120, 200, *pix_basketball);
            buf_painter->drawPixmap(91, 203, *pix_handleft);
        }
        buf_painter->end();
    }
    if (cur_status == 9) {
        buf_painter->begin(pix_buffer);
        QColor ca0(0, 0, 0);
        ca0.setRgb(110, 0, 0);
        buf_painter->setPen(ca0);
        for (e6 = 0; page * 2 + e6 < explain_list.count() && e6 < 2; e6++)
            buf_painter->drawText(16, e6 * 18 + 38, 212, 19, AlignLeft | AlignTop, explain_list[page * 2 + e6]);
        buf_painter->end();
        c18c.setRgb(22, 120, 201);
        buf_painter->begin(pix_buffer);
        buf_painter->setPen(c18c);
        QFont f98(QString("noah"), 24, 50, false);
        f98.setBold(true);
        buf_painter->setFont(f98);
        buf_painter->drawPixmap(103, 110, *pix_ball_gate);
        if (length < 6) {
            for (i = 0; i <= length; i++) {
                if (instead_index0 == i) {
                    buf_painter->drawText(i * 19 + 110, 190, QString("?"), 1);
                } else {
                    buf_painter->drawText(i * 19 + 110, 190, QString(word_show[i]), 1);
                }
            }
        }
        if ((length > 5) && (length < 11)) {
            for (i = 0; i <= length; i++) {
                buf_painter->drawText(i * 19 + 70, 190, QString(word_show[i]), 1);
            }
        }
        if (length > 10) {
            flag_149 = false;
            flag_14a = true;
            for (i = 0; i <= length; i++) {
                if (instead_index1 == i) {
                    if (length >= 13) {
                        buf_painter->drawText(i * 19 + 10, 190, QString(word_buff_v[stop_index]), 1);
                    } else {
                        buf_painter->drawText(i * 19 + 30, 190, QString(word_buff_v[stop_index]), 1);
                    }
                } else if (instead_index2 == i) {
                    if (length >= 13) {
                        buf_painter->drawText(i * 19 + 10, 190, QString("?"), 1);
                    } else {
                        buf_painter->drawText(i * 19 + 30, 190, QString("?"), 1);
                    }
                } else if (length >= 13) {
                    buf_painter->drawText(i * 19 + 10, 190, QString(word_show[i]), 1);
                } else {
                    buf_painter->drawText(i * 19 + 30, 190, QString(word_show[i]), 1);
                }
            }
        }
        buf_painter->drawPixmap(move_x, move_y, *pix_move, 0, 0, 26, move_step);
        buf_painter->drawPixmap(281, 124, *pix_selectrect);
        for (i = 0; i < 4; i++) {
            buf_painter->drawText(283, i * 25 + 124, 24, 26, 36, QString(word_buff_v[i]), 1, 0, 0);
        }
        if (shooting != false) {
            buf_painter->drawPixmap(91, 200, *pix_handright);
        }
        if (flag_140 != false) {
            buf_painter->drawPixmap(ball_x, ball_y, *pix_basketball);
            buf_painter->drawPixmap(103, 110, *pix_ball_gate);
        } else {
            buf_painter->drawPixmap(103, 110, *pix_ball_gate);
            buf_painter->drawPixmap(ball_x, ball_y, *pix_basketball);
        }
        buf_painter->end();
    }
    if (cur_status == 11) {
        buf_painter->begin(pix_buffer);
        QColor c94(0, 0, 0);
        c94.setRgb(110, 0, 0);
        buf_painter->setPen(c94);
        for (e7 = 0; page * 2 + e7 < explain_list.count() && e7 < 2; e7++)
            buf_painter->drawText(16, e7 * 18 + 38, 212, 19, AlignLeft | AlignTop, explain_list[page * 2 + e7]);
        buf_painter->end();
        c18c.setRgb(22, 120, 201);
        buf_painter->begin(pix_buffer);
        buf_painter->setPen(c18c);
        QFont f8c(QString("noah"), 24, 50, false);
        f8c.setBold(true);
        buf_painter->setFont(f8c);
        buf_painter->drawPixmap(103, 110, *pix_ball_gate);
        if (length < 6) {
            for (i = 0; i <= length; i++) {
                if (instead_index0 == i) {
                    buf_painter->drawText(i * 19 + 110, 190, QString("?"), 1);
                } else {
                    buf_painter->drawText(i * 19 + 110, 190, QString(word_show[i]), 1);
                }
            }
        }
        if ((length > 5) && (length < 11)) {
            for (i = 0; i <= length; i++) {
                buf_painter->drawText(i * 19 + 70, 190, QString(word_show[i]), 1);
            }
        }
        if (length > 10) {
            flag_14b = true;
            flag_14a = false;
            for (i = 0; i <= length; i++) {
                if (instead_index2 == i) {
                    if (length >= 13) {
                        buf_painter->drawText(i * 19 + 10, 190, QString(word_buff_v[stop_index]), 1);
                    } else {
                        buf_painter->drawText(i * 19 + 30, 190, QString(word_buff_v[stop_index]), 1);
                    }
                } else if (length >= 13) {
                    buf_painter->drawText(i * 19 + 10, 190, QString(word_show[i]), 1);
                } else {
                    buf_painter->drawText(i * 19 + 30, 190, QString(word_show[i]), 1);
                }
            }
        }
        buf_painter->drawPixmap(move_x, move_y, *pix_move, 0, 0, 26, move_step);
        buf_painter->drawPixmap(281, 124, *pix_selectrect);
        for (i = 0; i < 4; i++) {
            buf_painter->drawText(283, i * 25 + 124, 24, 26, 36, QString(word_buff_v[i]), 1, 0, 0);
        }
        if (shooting != false) {
            buf_painter->drawPixmap(91, 200, *pix_handright);
        }
        if (flag_140 != false) {
            buf_painter->drawPixmap(ball_x, ball_y, *pix_basketball);
            buf_painter->drawPixmap(103, 110, *pix_ball_gate);
        } else {
            buf_painter->drawPixmap(103, 110, *pix_ball_gate);
            buf_painter->drawPixmap(ball_x, ball_y, *pix_basketball);
        }
        buf_painter->end();
    }
    if (cur_status == 8) {
        flag_148 = false;
        buf_painter->begin(pix_buffer);
        QColor c88(0, 0, 0);
        c88.setRgb(110, 0, 0);
        buf_painter->setPen(c88);
        for (e8 = 0; page * 2 + e8 < explain_list.count() && e8 < 2; e8++)
            buf_painter->drawText(16, e8 * 18 + 38, 212, 19, AlignLeft | AlignTop, explain_list[page * 2 + e8]);
        buf_painter->end();
        c18c.setRgb(22, 120, 201);
        buf_painter->begin(pix_buffer);
        buf_painter->setPen(c18c);
        QFont f80(QString("noah"), 24, 50, false);
        f80.setBold(true);
        buf_painter->setFont(f80);
        buf_painter->drawPixmap(103, 110, *pix_ball_gate);
        if (length < 6) {
            for (i = 0; i <= length; i++) {
                if (instead_index0 == i) {
                    buf_painter->drawText(i * 19 + 110, 190, QString("?"), 1);
                } else {
                    buf_painter->drawText(i * 19 + 110, 190, QString(word_show[i]), 1);
                }
            }
        }
        if ((length > 5) && (length < 11)) {
            for (i = 0; i <= length; i++) {
                if (instead_index1 == i) {
                    buf_painter->drawText(i * 19 + 70, 190, QString(word_buff_v[stop_index]), 1);
                } else {
                    buf_painter->drawText(i * 19 + 70, 190, QString(word_show[i]), 1);
                }
            }
        }
        buf_painter->drawPixmap(move_x, move_y, *pix_move, 0, 0, 26, move_step);
        buf_painter->drawPixmap(281, 124, *pix_selectrect);
        for (i = 0; i < 4; i++) {
            buf_painter->drawText(283, i * 25 + 124, 24, 26, 36, QString(word_buff_v[i]), 1, 0, 0);
        }
        if (shooting != false) {
            buf_painter->drawPixmap(91, 200, *pix_handright);
        }
        if (flag_140 != false) {
            buf_painter->drawPixmap(ball_x, ball_y, *pix_basketball);
            buf_painter->drawPixmap(103, 110, *pix_ball_gate);
        } else {
            buf_painter->drawPixmap(103, 110, *pix_ball_gate);
            buf_painter->drawPixmap(ball_x, ball_y, *pix_basketball);
        }
        buf_painter->end();
    }
    if (cur_status == 10) {
        buf_painter->begin(pix_buffer);
        QColor c7c(0, 0, 0);
        c7c.setRgb(110, 0, 0);
        buf_painter->setPen(c7c);
        for (e9 = 0; page * 2 + e9 < explain_list.count() && e9 < 2; e9++)
            buf_painter->drawText(16, e9 * 18 + 38, 212, 19, AlignLeft | AlignTop, explain_list[page * 2 + e9]);
        buf_painter->end();
        c18c.setRgb(22, 120, 201);
        buf_painter->begin(pix_buffer);
        buf_painter->setPen(c18c);
        QFont f74(QString("noah"), 24, 50, false);
        f74.setBold(true);
        buf_painter->setFont(f74);
        buf_painter->drawPixmap(103, 110, *pix_ball_gate);
        if (length < 6) {
            for (i = 0; i <= length; i++) {
                if (instead_index0 == i) {
                    buf_painter->drawText(i * 19 + 110, 190, QString("?"), 1);
                } else {
                    buf_painter->drawText(i * 19 + 110, 190, QString(word_show[i]), 1);
                }
            }
        }
        if ((length > 5) && (length < 11)) {
            for (i = 0; i <= length; i++) {
                buf_painter->drawText(i * 19 + 70, 190, QString(word_show[i]), 1);
            }
        }
        if (length > 10) {
            for (i = 0; i <= length; i++) {
                if (instead_index2 == i) {
                    if ((count_150 >= 0) && (count_150 < 4)) {
                        buf_painter->end();
                        QColor c70(0, 0, 0);
                        c70.setRgb(255, 0, 0);
                        buf_painter->begin(pix_buffer);
                        buf_painter->setPen(c70);
                        QFont f68(QString("noah"), 24, 50, false);
                        f68.setBold(true);
                        buf_painter->setFont(f68);
                        flag_146 = true;
                        count_150++;
                    }
                    if ((count_150 > 3) && (count_150 < 8)) {
                        buf_painter->end();
                        QColor c64(0, 0, 0);
                        c64.setRgb(22, 120, 201);
                        buf_painter->begin(pix_buffer);
                        buf_painter->setPen(c64);
                        QFont f5c(QString("noah"), 24, 50, false);
                        f5c.setBold(true);
                        buf_painter->setFont(f5c);
                        flag_146 = false;
                        count_150++;
                        if (count_150 > 7) {
                            count_150 = 0;
                        }
                    }
                    if (length >= 13) {
                        buf_painter->drawText(i * 19 + 10, 190, QString("?"), 1);
                        buf_painter->drawText(i * 19 + 10, 190, QString("_"), 1);
                    } else {
                        buf_painter->drawText(i * 19 + 30, 190, QString("?"), 1);
                        buf_painter->drawText(i * 19 + 30, 190, QString("_"), 1);
                    }
                } else {
                    buf_painter->end();
                    c7c.setRgb(22, 120, 201);
                    buf_painter->begin(pix_buffer);
                    buf_painter->setPen(c7c);
                    QFont f58(QString("noah"), 24, 50, false);
                    f58.setBold(true);
                    buf_painter->setFont(f58);
                    if (length >= 13) {
                        buf_painter->drawText(i * 19 + 10, 190, QString(word_show[i]), 1);
                    } else {
                        buf_painter->drawText(i * 19 + 30, 190, QString(word_show[i]), 1);
                    }
                }
            }
        }
        buf_painter->drawPixmap(move_x, move_y, *pix_move, 0, 0, 26, move_step);
        buf_painter->drawPixmap(281, 124, *pix_selectrect);
        for (i = 0; i < 4; i++) {
            buf_painter->drawText(283, i * 25 + 124, 24, 26, 36, QString(word_buff_v[i]), 1, 0, 0);
        }
        if (shooting == false) {
            buf_painter->drawPixmap(120, 200, *pix_basketball);
            buf_painter->drawPixmap(91, 203, *pix_handleft);
        }
        buf_painter->end();
    }
    if (cur_status == 3) {
        buf_painter->begin(pix_buffer);
        QColor c54(0, 0, 0);
        c54.setRgb(110, 0, 0);
        buf_painter->setPen(c54);
        for (e10 = 0; page * 2 + e10 < explain_list.count() && e10 < 2; e10++)
            buf_painter->drawText(16, e10 * 18 + 38, 212, 19, AlignLeft | AlignTop, explain_list[page * 2 + e10]);
        buf_painter->end();
        c18c.setRgb(22, 120, 201);
        buf_painter->begin(pix_buffer);
        QFont f4c(QString("noah"), 24, 50, false);
        f4c.setBold(true);
        buf_painter->setFont(f4c);
        buf_painter->setPen(c18c);
        buf_painter->drawPixmap(91, 203, *pix_handleft);
        if (length < 6) {
            for (i = 0; i <= length; i++) {
                if (instead_index0 == i) {
                    buf_painter->drawText(i * 19 + 110, 190, QString(word_buff_v[stop_index]), 1);
                } else {
                    buf_painter->drawText(i * 19 + 110, 190, QString(word_show[i]), 1);
                }
            }
        }
        if ((length > 5) && (length < 11)) {
            for (i = 0; i <= length; i++) {
                if (instead_index0 == i) {
                    buf_painter->drawText(i * 19 + 70, 190, QString(word_buff_v[stop_index]), 1);
                } else {
                    buf_painter->drawText(i * 19 + 70, 190, QString(word_show[i]), 1);
                }
            }
        }
        if (length > 10) {
            for (i = 0; i <= length; i++) {
                if (instead_index0 == i) {
                    if (length >= 13) {
                        buf_painter->drawText(i * 19 + 10, 190, QString(word_buff_v[stop_index]), 1);
                    } else {
                        buf_painter->drawText(i * 19 + 30, 190, QString(word_buff_v[stop_index]), 1);
                    }
                } else if (length >= 13) {
                    buf_painter->drawText(i * 19 + 10, 190, QString(word_show[i]), 1);
                } else {
                    buf_painter->drawText(i * 19 + 30, 190, QString(word_show[i]), 1);
                }
            }
        }
        for (i = 0; i < 4; i++) {
            buf_painter->drawText(283, i * 25 + 124, 24, 26, 36, QString(word_buff_v[i]), 1, 0, 0);
        }
        buf_painter->end();
        buf_painter->begin(pix_buffer);
        buf_painter->drawPixmap(103, 110, *pix_ball_gate);
        if (stop_index == stop_index_r) {
            is_right = true;
            if ((is_right != false) && (flag_13b == false)) {
                flag_13b = true;
            }
            buf_painter->drawPixmap(ball_x, ball_y, *pix_basketball);
            buf_painter->drawPixmap(103, 110, *pix_ball_gate);
        } else {
            if ((is_right == false) && (flag_13b == false)) {
                flag_13b = true;
            }
            buf_painter->drawPixmap(ball_x, ball_y, *pix_basketball);
        }
        buf_painter->drawPixmap(move_x, move_y, *pix_move, 0, 0, 26, move_step);
        if (shooting != false) {
            buf_painter->drawPixmap(91, 203, *pix_handleft);
        }
        buf_painter->end();
    }
    buf_painter->begin(pix_buffer);
    buf_painter->drawPixmap(281, 124, *pix_selectrect);
    buf_painter->end();
    c18c.setRgb(22, 120, 201);
    if (cur_status != 20) {
        buf_painter->begin(pix_buffer);
        QFont f48(QString("noah"), 24, 50, false);
        f48.setBold(true);
        buf_painter->setFont(f48);
        buf_painter->setPen(c18c);
        for (i = 0; i < 4; i++) {
            buf_painter->drawText(283, i * 25 + 124, 24, 26, 36, QString(word_buff_v[i]), 1, 0, 0);
        }
        buf_painter->end();
    }
}

QRect BasketGameWindow::ballmoveRect()
{
    QRect r(120, 120, 44, 44);
    ball_y -= 5;
    if (ball_up)
        ball_y += 10;
    if (is_right) {
        paintTraft();
        if (ball_y < 60 && ball_up == false) {
            ball_up = true;
            flag_140 = true;
        }
        if (ball_y > 120 && ball_up) {
            ball_timer->stop();
            if (flag_13e == false) {
                if (length < 6)
                    cur_status = 14;
                if (length > 5 && length < 11 && right2 == false) {
                    cur_status = 6;
                    is_right = false;
                    move_x = 281;
                    move_y = 224;
                    move_step = 0;
                    move_timer->start(100);
                    shooting = false;
                    char alpha[26] = {0};
                    char src[27] = "abcdefghijklmnopqrstuvwxyz";
                    char word[20] = {0};
                    const char *p = cur_word.data();
                    char v[4] = {0};
                    word_buff_v = "";
                    strcpy(word, p);
                    strcpy(alpha, src);
                    rand_r = rand();
                    for (int i = 0; i < 4; i++) {
                        letter_index = (i * 10 + rand_r) % 26;
                        stop_index_r = rand_r & 3;
                        printf("第二次产生word_buff_v stop_index_r = %d\n", stop_index_r);
                        if (stop_index_r == i)
                            v[i] = word[instead_index1];
                        else if (word[instead_index1] == alpha[letter_index])
                            v[i] = alpha[letter_index + 1];
                        else
                            v[i] = alpha[letter_index];
                    }
                    word_buff_v.append(v);
                }
                if (length > 10) {
                    if (right2 == false && right3a == false) {
                        cur_status = 6;
                        is_right = false;
                        move_x = 281;
                        move_y = 224;
                        move_step = 0;
                        move_timer->start(100);
                        shooting = false;
                        char alpha[26] = {0};
                        char src[27] = "abcdefghijklmnopqrstuvwxyz";
                        char word[20] = {0};
                        const char *p = cur_word.data();
                        char v[4] = {0};
                        word_buff_v = "";
                        strcpy(word, p);
                        strcpy(alpha, src);
                        rand_r = rand();
                        for (int i = 0; i < 4; i++) {
                            letter_index = (i * 10 + rand_r) % 26;
                            stop_index_r = rand_r & 3;
                            printf("length>=11 第二次产生word_buff_v stop_index_r = %d\n", stop_index_r);
                            if (stop_index_r == i)
                                v[i] = word[instead_index1];
                            else if (word[instead_index1] == alpha[letter_index])
                                v[i] = alpha[letter_index + 1];
                            else
                                v[i] = alpha[letter_index];
                        }
                        word_buff_v.append(v);
                    }
                    if (right3a && third_done == false) {
                        third_done = true;
                        cur_status = 10;
                        is_right = false;
                        move_x = 281;
                        move_y = 224;
                        move_step = 0;
                        move_timer->start(100);
                        shooting = false;
                        char alpha[26] = {0};
                        char src[27] = "abcdefghijklmnopqrstuvwxyz";
                        char word[20] = {0};
                        const char *p = cur_word.data();
                        char v[4] = {0};
                        word_buff_v = "";
                        strcpy(word, p);
                        strcpy(alpha, src);
                        rand_r = rand();
                        printf("length>=11 第三次产生word_buff_v stop_index_r = %d\n", stop_index_r);
                        for (int i = 0; i < 4; i++) {
                            letter_index = (i * 10 + rand_r) % 26;
                            stop_index_r = rand_r & 3;
                            if (stop_index_r == i)
                                v[i] = word[instead_index2];
                            else if (word[instead_index2] == alpha[letter_index])
                                v[i] = alpha[letter_index + 1];
                            else
                                v[i] = alpha[letter_index];
                        }
                        word_buff_v.append(v);
                    }
                }
            }
            paintTraft();
            if (length < 6)
                word_timer->start(50);
            if (length > 5 && length < 11 && right2) {
                cur_status = 14;
                word_timer->start(50);
                puts(" in ballmoverect length>=6 &&(length<=10显示单词卡片");
                right2 = false;
            }
            if (length > 10 && right3b) {
                cur_status = 14;
                paintTraft();
                move_timer->stop();
                word_timer->start(50);
                puts(" in ballmoverect length>=11显示单词卡片");
                right2 = false;
            }
            ball_up = false;
        }
    } else {
        ball_x -= 3;
        if (ball_y < 120) {
            ball_timer->stop();
            if (flag_13e == false) {
                cur_status = 15;
                word_timer->start(50);
            }
            paintTraft();
        }
    }
    r.moveCenter(QPoint(ball_x + 22, ball_y + 22));
    return r;
}

/* Not identical: the vendor's then-block ends with a "b" to the epilogue
 * right after it (an empty else that survived to RTL). No plain C++ form
 * tried (empty else, else return, goto, label, do/while(0), switch/break,
 * dead locals) reproduces it; only inline asm would. */
void BasketGameWindow::mouseReleaseEvent(QMouseEvent *e)
{
    if (cur_status == 20 && start_pressed) {
        cur_status = 0;
        move_timer->start(100);
        word_label->hide();
        update();
    } else {
    }
}

void BasketGameWindow::close_base_ap(void *p)
{
    move_timer->stop();
    ball_timer->stop();
    word_timer->stop();
    if (length < 5) {
        if (right_count == 1)
            wordqueue->markAnswerStatus(word_index, 1, false);
        else
            wordqueue->markAnswerStatus(word_index, 0, false);
    } else if (length >= 5 && length <= 10) {
        if (right_count == 2)
            wordqueue->markAnswerStatus(word_index, 1, false);
        else
            wordqueue->markAnswerStatus(word_index, 0, false);
    } else if (length > 10) {
        if (right_count == 3)
            wordqueue->markAnswerStatus(word_index, 1, false);
        else
            wordqueue->markAnswerStatus(word_index, 0, false);
    }
    wordqueue->record();
    delete this;
}

void BasketGameWindow::show_result()
{
    QPainter p(this);
    if (cur_status == 3) {
        int r = wordqueue->markAnswerStatus(word_index, 0, true);
        if (r == 2) {
            do_next_word();
            word_label->show();
            update();
        }
        if (r == 0) {
            Init_basket_view();
            word_timer->stop();
            cur_status = 20;
            move_timer->stop();
            word_label->show();
            update();
            word_label->show();
            paintTraft();
            move_timer->stop();
        }
    }
    if (cur_status == 2) {
        cur_status = 5;
        int r = wordqueue->markAnswerStatus(word_index, 1, true);
        if (r == 2) {
            do_next_word();
            word_label->show();
            paintTraft();
        }
    }
}

void BasketGameWindow::do_next_word()
{
    QString explain;
    flag_140 = false;
    QString s;
    QString s2;
    QString s3;
    flag_148 = false;
    flag_149 = false;
    flag_14a = false;
    flag_14b = false;
    third_done = false;
    word_index++;
    if (word_index >= word_num) {
        puts("in do_next_word func all word have down!");
        if (cur_status == 5) {
            cur_status = 20;
            ball_timer->stop();
            if (buf_painter->isActive())
                buf_painter->end();
            if (win_painter->isActive())
                win_painter->end();
            use_paint = false;
            printf("paintpixmapbak游戏状态use_paint %d\n", use_paint);
        }
        wordqueue->record();
        puts("af wordqueue->record()");
        emit basket_main_close();
        puts("af emit basket_main_close();");
        return;
    } else {
        puts("all word have down af return!");
        s = wordqueue->getWord(word_index);
        s.append(wordqueue->getPhon(word_index));
        cur_word = wordqueue->getWord(word_index);
        word_label->setText(s);
        page = 0;
        explain = wordqueue->getExplanation(word_index);
        QTextFormat::StringToStringList(explain, explain_list, 212, "noah", 16);
        if (explain_list.count() < 3) {
            down_btn->set_enable(false);
            up_btn->set_enable(false);
        } else {
            down_btn->set_enable(true);
        }
        Init_basket_view();
        word_timer->stop();
        cur_status = 20;
        move_timer->stop();
        update(16, 16, 212, 80);
        QTimer::singleShot(0, this, SLOT(play_word_sound()));
    }
}

void BasketGameWindow::play_word_sound()
{
    if (wordqueue->canSound(word_index)) {
        wordqueue->stopSound();
        sound_btn->set_enable(true);
        wordqueue->playSound(word_index);
    } else {
        sound_btn->set_enable(false);
        printf("There isn't data for this Word:%d2008-7-17 14:38:14\n", word_index);
    }
}
