/*
 * mainlinewnd.cpp: MainLineWindow and exe_linegame (vendor TU
 * 0x52c9d0..0x530f30; includes <iostream>, static init at 0x52ca38).
 * Functions in vendor address order.
 */
#ifdef NOAH_HOST_PORT
#include <qguardedptr.h>
#endif
#include <iostream>
#include <stdio.h>
#include <string.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qcolor.h>
#include <qpen.h>
#include <qfont.h>
#include <qtimer.h>
#include <qtextcodec.h>

#include "mainlinewnd.h"
#include "linewordview.h"
#include "gamelineview.h"
#include "wordqueue.h"

using namespace std;

MainLineWindow::MainLineWindow(WordQueue &queue, QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f)
{
    setGeometry(0, 0, 320, 240);
    setBackgroundMode(NoBackground);
    wordqueue = &queue;
    result = 0;
    word_index = 0;
    word_visible = 1;
    sound_down = 0;
    exit_down = 0;
    next_down = 0;
    pix_buffer = new QPixmap(320, 240);
    pix_buffer->fill(white);
    Init_word_list();
    if (pix_back.load("/mnt/Data/pe/icons/line/_line.png")) {
    } else {
        cout << " _exit.png load error ! " << endl;
    }
    if (pix_sound.load("/mnt/Data/pe/icons/public/PlaySound.png")) {
    } else {
        cout << " PlaySound.png load error ! " << endl;
    }
    if (pix_exit.load("/mnt/Data/pe/icons/public/Exit.png")) {
    } else {
        cout << " Exit.png load error ! " << endl;
    }
    if (pix_next.load("/mnt/Data/pe/icons/public/Next.png")) {
    } else {
        cout << " Next.png load error ! " << endl;
    }
    painter = new QPainter(&pix_back, this);
    word_view = new line_word_view(wordqueue, word_index, this, 0, 0);
    word_view->setGeometry(13, 40, 105, 165);
    game_view = new game_line_view(wordqueue, word_index, this, 0, 0);
    bitBlt(pix_buffer, 0, 0, &pix_back, 0, 0, pix_back.size().width(),
           pix_back.size().height());
    connect(this, SIGNAL(line_word_next(int)), word_view, SLOT(decipher_show(int)));
    connect(this, SIGNAL(line_word_next(int)), game_view, SLOT(line_area_word_next(int)));
    connect(this, SIGNAL(main_repeat(int)), game_view, SLOT(line_repeat(int)));
    connect(game_view, SIGNAL(line_right_show(int, int, int)), this,
            SLOT(next_btn_click(int, int, int)));
    connect(game_view, SIGNAL(game_word_show(list<char *> *)), this,
            SLOT(main_word_show(list<char *> *)));
    connect(game_view, SIGNAL(right_or_error(int)), this, SLOT(main_right_error(int)));
    connect(game_view, SIGNAL(mword_show(int)), this, SLOT(cword_show(int)));
    QTimer::singleShot(100, this, SLOT(line_word_audio()));
}

void MainLineWindow::release_wnd()
{
    delete this;
}

MainLineWindow::~MainLineWindow()
{
    cout << " ==== MainLineWindow::~MainLineWindow ==== " << endl;
    delete word_view;
    delete game_view;
    delete pix_buffer;
    delete painter;
}

void MainLineWindow::Init_line()
{
    QTextCodec *codec = QTextCodec::codecForName("GBK");    /* Vendor quirk: unused */
    painter->begin(&pix_back, this);
    painter->drawPixmap(15, 12, pix_sound);
    painter->drawPixmap(7, 206, pix_exit);
    painter->drawPixmap(71, 206, pix_next);
    painter->end();
}

/* Vendor quirk: with 25 or more letters buf[25] (one past the end) gets
 * the terminating NUL. */
void MainLineWindow::main_word_show(list<char *> *letters)
{
    list<char *>::iterator it;
    int i = 0;
#ifdef __mips__
    char buf[25] = "";
#else
    char buf[26] = "";
#endif
    char *str = buf;
    for (it = letters->begin(); it != letters->end(); it++) {
#ifdef NOAH_HOST_PORT
        if (i >= 24)
            break;
#else
        if (i >= 25)
            break;
#endif
        buf[i] = **it;
        i++;
    }
    buf[i] = '\0';
    word_main = str;
    cout << "word_main = " << (const char *)word_main << endl;
    update();
}

/* Vendor quirk: after exit_btn_btn_click() (delete this) it still writes
 * the button flags and calls update(). */
void MainLineWindow::mouseReleaseEvent(QMouseEvent *e)
{
#ifdef NOAH_HOST_PORT
    QGuardedPtr<QObject> self(this);    /* 退出 and the last word delete this */
#endif
    if (press_x > 7 && press_x < 65 && press_y > 206 && press_y < 233) {
        exit_btn_btn_click();
    } else if (press_x > 71 && press_x < 129 && press_y > 206 && press_y < 412) {
        next_btn_click(word_index, -1, 0);
    } else if (press_x > 15 && press_x < 33 && press_y > 12 && press_y < 26) {
        cout << "发音: " << word_index << endl;
        if (wordqueue->canSound(word_index))
            wordqueue->playSound(word_index);
    }
#ifdef NOAH_HOST_PORT
    if (!self)
        return;
#endif
    sound_down = 0;
    exit_down = 0;
    next_down = 0;
    update();
}

void MainLineWindow::mousePressEvent(QMouseEvent *e)
{
    int x = e->pos().x();
    int y = e->pos().y();
    if (x > 7 && x < 65 && y > 206 && y < 233) {
        if (pix_exit_down.isNull())
            pix_exit_down.load("/mnt/Data/pe/icons/public/Exit_Down.png");
        sound_down = 0;
        exit_down = 1;
        next_down = 0;
    } else if (x > 71 && x < 129 && y > 206 && y < 412) {
        if (pix_next_down.isNull())
            pix_next_down.load("/mnt/Data/pe/icons/public/Next_Down.png");
        sound_down = 0;
        exit_down = 0;
        next_down = 1;
    } else if (x > 15 && x < 33 && y > 12 && y < 26) {
        if (pix_sound_down.isNull())
            pix_sound_down.load("/mnt/Data/pe/icons/public/PlaySound_Down.png");
        sound_down = 1;
        exit_down = 0;
        next_down = 0;
    }
    update();
    press_x = x;
    press_y = y;
}

void MainLineWindow::main_right_error(int r)
{
    QPixmap right_pix;
    QPixmap error_pix;
    result = r;
    if (r == 2) {
        right_pix.load("/mnt/Data/pe/icons/line/right_.png");
        pix_result = right_pix;
    } else if (r == 4) {
        error_pix.load("/mnt/Data/pe/icons/line/error_.png");
        pix_result = error_pix;
    }
    update();
}

void MainLineWindow::line_word_audio()
{
    cout << "发音: " << word_index << endl;
    if (wordqueue->canSound(word_index))
        wordqueue->playSound(word_index);
}

/* Vendor quirk: after the last word it deletes the window and goes on
 * using its members. */
void MainLineWindow::next_btn_click(int index, int status, int flag)
{
    puts("next_btn_btn_click");
    int ret = -1;
    if (flag == 0) {
        wordqueue->markAnswerStatus(index, status, flag);
        word_index = index;
        word_visible = 1;
        if (word_index < word_sum - 1) {
            word_index++;
            QTimer::singleShot(100, this, SLOT(line_word_audio()));
            update();
            emit line_word_next(word_index);
        } else {
            cout << " 单词结束 " << endl;
            wordqueue->record();
            delete this;
        }
    } else {
        QTimer::singleShot(100, this, SLOT(line_word_audio()));
        ret = wordqueue->markAnswerStatus(index, status, flag);
        word_index = index;
    }
    cout << "index01 = " << ret << endl;
    if (ret == 2) {
        word_visible = 1;
        if (word_index < word_sum - 1) {
            word_index++;
            QTimer::singleShot(100, this, SLOT(line_word_audio()));
            update();
            emit line_word_next(word_index);
        } else {
            cout << " 单词结束 " << endl;
            wordqueue->record();
            delete this;
        }
    } else if (ret == 0) {
        emit main_repeat(0);
        word_visible = 1;
        QTimer::singleShot(100, this, SLOT(line_word_audio()));
    }
}

void MainLineWindow::exit_btn_btn_click()
{
    puts("exit_btn_btn_click");
    wordqueue->record();
    delete this;
}

void MainLineWindow::cword_show(int show)
{
    word_visible = show;
    update();
}

void MainLineWindow::word_show(int index)
{
    QColor color(128, 0, 0);
    QPen pen(color, 4, SolidLine);
    QPainter p(&pix_back);
    p.setPen(color);
    if (word_visible == 1)
        p.drawText(37, 26, wordqueue->getWord(word_index) + wordqueue->getPhon(word_index));
    p.setFont(QFont("noah", 24, QFont::Bold));
    p.setPen(pen);
    p.drawText(144, 226, word_main);
    if (result == 2)
        p.drawPixmap(270, 132, pix_result);
    else if (result == 4)
        p.drawPixmap(272, 134, pix_result);
}

void MainLineWindow::paintEvent(QPaintEvent *e)
{
    qWarning("Line Paint Event");
    QPainter p(&pix_back);
    bitBlt(&pix_back, 0, 0, pix_buffer, 0, 0, pix_buffer->size().width(),
           pix_buffer->size().height());
    Init_line();
    if (sound_down == 1)
        p.drawPixmap(15, 12, pix_sound_down);
    else if (exit_down == 1)
        p.drawPixmap(7, 206, pix_exit_down);
    else if (next_down == 1)
        p.drawPixmap(71, 206, pix_next_down);
    word_show(word_index);
    bitBlt(this, 0, 0, &pix_back, 0, 0, pix_back.size().width(), pix_back.size().height());
}

void MainLineWindow::Init_word_list()
{
    puts("Init_word_list");
    word_index = 0;
    word_sum = 0;
    word_sum = wordqueue->getWordNum();
    cout << " line_word_sum " << word_sum << endl;
}

QWidget *exe_linegame(WordQueue &queue)
{
    MainLineWindow *w = new MainLineWindow(queue, 0, 0, 17);
    qWarning("##Word num:%d", queue.getWordNum());
    w->showMaximized();
    return w;
}
