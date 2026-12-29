/*
 * balancewnd.cpp: BalanceWnd, the balance-beam word game (vendor TU
 * 0x613cf0..0x61de9c; static-init pair of <iostream> and PixBarrier at
 * 0x613e44..0x614184). Function order follows the vendor's addresses.
 */
#include <qapplication.h>
#include <qtimer.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qfont.h>
#include <qpen.h>
#include <qcolor.h>
#include <qevent.h>
#include <qcstring.h>
#include <qpe/qcopenvelope_qws.h>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "balancewnd.h"
#include "wordqueue.h"
#include "mybutton.h"
#include "qtextformat.h"
#include "qpetsoundplayer.h"
#include "startwin.h"
#include "petrole.h"
#include <qlist.h>      /* the vendor TU emitted QGList::count() (its .pdr, notes 17) */

using namespace std;

QString PixBarrier[4][2] = {
    { "wood1.png", "wood2.png" },
    { "stone1.png", "stone2.png" },
    { "hammer1.png", "hammer2.png" },
    { "bomb1.png", "bomb2.png" },
};

BalanceWnd::BalanceWnd(WordQueue &q, QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    int i = 0;
    T_smart_role *role = pet;
    myButton *btn;

    setCaption(tr("main window"));
    setGeometry(0, 0, 320, 240);
    hand.load(QString("/mnt/Data/pe/icons/balance/hand.png"));
    beam_bg.load(QString("/mnt/Data/pe/icons/balance/beam_bg.png"));
    frame.load(QString("/mnt/Data/pe/icons/balance/frame.png"));
    eraser[0].load(QString("/mnt/Data/pe/icons/balance/eraser1.png"));
    eraser[1].load(QString("/mnt/Data/pe/icons/balance/eraser2.png"));
    eraser[2].load(QString("/mnt/Data/pe/icons/balance/eraser3.png"));
    pet_op[0].load(QString("/mnt/Data/pe/icons/balance/pet_op0.png"));
    pet_op[1].load(QString("/mnt/Data/pe/icons/balance/pet_op1.png"));
    pet_op[2].load(QString("/mnt/Data/pe/icons/balance/pet_op2.png"));
    peng.load(QString("/mnt/Data/pe/icons/balance/peng.png"));
    for (i = 0; i < 4; i++) {
        char path[256];
        strcpy(path, "/mnt/Data/pe/icons");
        strcat(path, "/walk_animation/");
        strcat(path, role->walk_pic[3][i]);
        walk[i].load(QString(path));
    }

    sound_btn = new myButton(this, 0, 249, 5,
                             "/mnt/Data/pe/icons/balance/sound.png",
                             "/mnt/Data/pe/icons/balance/sound_press.png", 0,
                             "/mnt/Data/pe/icons/balance/sound_enable.png", true);
    connect(sound_btn, SIGNAL(clicked()), this, SLOT(Sound()));
    sound_btn->setFocusPolicy(NoFocus);

    btn = new myButton(this, 0, 272, 5, 22, 23,
                       "/mnt/Data/pe/icons/balance/help.png",
                       "/mnt/Data/pe/icons/balance/help_press.png", 0, 64, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(Help()));
    btn->setFocusPolicy(NoFocus);

    btn = new myButton(this, 0, 295, 5, 22, 23,
                       "/mnt/Data/pe/icons/balance/quit.png",
                       "/mnt/Data/pe/icons/balance/quit_press.png", 0, 64, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(Quit()));
    btn->setFocusPolicy(NoFocus);

    btn = new myButton(this, 0, 221, 29, 19, 19,
                       "/mnt/Data/pe/icons/balance/explan_next.png",
                       "/mnt/Data/pe/icons/balance/explan_next_press.png", 0, 64, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(NextPage()));
    btn->setFocusPolicy(NoFocus);

    setBackgroundMode(NoBackground);
    resize(320, 240);
    buffer = new QPixmap(320, 240);
    timer = new QTimer();
    connect(timer, SIGNAL(timeout()), this, SLOT(TimeOut()));
    queue = &q;
    word_index = 0;
    switch (queue->getDifficulty()) {
    case 0:
        extra_letters = 1;
        break;
    case 1:
        extra_letters = 2;
        break;
    default:
        extra_letters = 3;
        break;
    }
    setFocusPolicy(StrongFocus);
    setFocus();
    Run();
}

void BalanceWnd::Destory()
{
    delete this;
}

void BalanceWnd::SetEraserClear()
{
    eraser_state = 0;
}

void BalanceWnd::NextPage()
{
    if (explanation.count() > page * 2 + 2)
        page++;
    else
        page = 0;
}

int BalanceWnd::GetPixsWideOfword()
{
    int i;
    int w = 0;
    t_WordItem item;
    for (i = 0; i < items.size(); i++) {
        item = items.at(i);
        w += item.pix.width();
    }
    return w;
}

int BalanceWnd::GetPos(int x, int y)
{
    int i;
    int wide;
    int h;
    int left;
    int top;
    t_WordItem item;
    /* Vendor quirk: top is set but the tests use the literal 178. */
    top = 178;
    left = 28;
    wide = GetPixsWideOfword();
    h = items.at(0).pix.height();
    if (x >= left && y >= 178 && x <= left + wide && y <= h + 178) {
        for (i = 0; i < items.size(); i++) {
            item = items.at(i);
            left += item.pix.width();
            if (left > x)
                break;
        }
        return i;
    }
    return -1;
}

void BalanceWnd::paintEvent(QPaintEvent *)
{
    PaintUi();
}

BalanceWnd::~BalanceWnd()
{
    if (timer != NULL)
        delete timer;
    if (buffer != NULL)
        delete buffer;
}

void BalanceWnd::Help()
{
    timer->stop();
    T_help *help = help_show2("[平衡木]");
    connect(help, SIGNAL(destroyed()), this, SLOT(HelpExit()));
}

void BalanceWnd::Quit()
{
    queue->stopSound();
    timer->stop();
    queue->record();
    delete this;
}

void BalanceWnd::TimeOut()
{
    tick++;
    far_x = barrier_x0 - distance * tick / tick_max;
    near_x = barrier_x0 - pet_len - distance * tick / tick_max;
    if (state == 0) {
        if (tick == 16) {
            show_hand = 0;
            PaintUi();
            tick = 1;
            state = 1;
        } else {
            /* (the vendor's range tests compile like one-case-range
             * switches: addiu/sltiu, no default) */
            switch (tick) {
            case 7 ... 13:
                show_hand = 1;
                hand_x = tick + 30;
                hand_y = 128;
                show_mode = 1;
            }
            switch (tick) {
            case 12 ... 14:
                show_hand = 1;
                hand_x = near_x + 5;
                hand_y = walk_y - 20;
                show_hand = 1;
                barrier_state = 2;
            }
            switch (tick) {
            case 15 ... 17:
                hand_x = far_x + 5;
                hand_y = op_y - 20;
                barrier_state = 1;
            }
        }
        far_x = barrier_x0;
        near_x = barrier_x0 - pet_len;
    } else if (state != 0) {
        if (tick <= tick_max) {
            bg_x = bg_x0 + distance * tick / tick_max;
        } else {
            timer->stop();
            state = 2;
            CheckWord();
            if (items.size() == word.length()) {
                eraser_state = 0;
            } else {
                eraser_state = 2;
                show_mode = 2;
                PaintUi();
            }
            usleep(10);
            eraser_state = 0;
            PaintUi();
            word_index++;
            QTimer::singleShot(500, this, SLOT(Run()));
        }
    }
    repaint();
}

void BalanceWnd::Run()
{
    QString expl;
    int r;
    int n = queue->getWordNum();
    if (word_index >= n) {
        QTimer::singleShot(0, this, SLOT(Quit()));
    } else {
        if (word_index == 0) {
            bg_x = 0;
            bg_x0 = 0;
            bg_step = 10;
        } else if (word_index >= 1 && word_index < n - 1) {
            bg_x0 = 79;
        } else if (word_index == n - 1) {
            bg_x0 = 327;
        }
        word.remove(0, word.length());
        letters.remove(0, letters.length());
        state = 0;
        barrier_state = 0;
        show_mode = 0;
        expl = queue->getExplanation(word_index);
        word = queue->getWord(word_index);
        QTextFormat::StringToStringList(expl, explanation, 190, "noah", 16);
        SetWordsList();
        walk_x = 24;
        walk_y = 130 - walk[0].height();
        op_x = 53;
        op_y = 88 - pet_op[0].height();
        tick = 0;
        tick2 = 0;
        selected = -1;
        page = 0;
        tick_max = 70;
        hit_played = 0;
        srand(time(0));
        r = rand();
        barrier[0].load("/mnt/Data/pe/icons/balance/" + PixBarrier[r % 4][0]);
        barrier[1].load("/mnt/Data/pe/icons/balance/" + PixBarrier[r % 4][1]);
        pet_len = pet_op[0].width() - walk[0].width() + 29;
        barrier_x0 = 305 - barrier[1].width();
        barrier_x1 = barrier_x0 - pet_len;
        far_x = barrier_x0;
        far_y = 88 - barrier[1].height();
        near_x = far_x - pet_len;
        near_y = 130 - barrier[0].height();
        distance = barrier_x0 - (op_x + pet_op[0].width());
        timer->start(100);
        if (queue->canSound(word_index)) {
            queue->playSound(word_index);
            sound_btn->set_enable(true);
        } else {
            sound_btn->set_enable(false);
            printf("There isn't data for this Word:%d\n", word_index);
        }
    }
}

void BalanceWnd::SetWordsList()
{
    letters = word;
    items.clear();
    int i;
    for (i = 1; i <= extra_letters; i++) {
        char c = rand() % 26 + 'a';
        letters.insert(rand() % letters.length(), c);
    }
    for (i = 0; i < letters.length(); i++) {
        t_WordItem item;
        QChar ch;
        ch = letters.at(i);
        item.letter.append(ch);
        if (ch.latin1() >= 'a' && ch.latin1() <= 'z') {
            item.pix.load(QString("/mnt/Data/pe/icons/balance/") + QString("small/")
                          + QString(ch) + QString(".png"));
        } else if (ch.latin1() >= 'A' && ch.latin1() <= 'Z') {
            item.pix.load(QString("/mnt/Data/pe/icons/balance/") + QString("big/")
                          + QString(ch.lower()) + QString(".png"));
        } else {
            item.pix.load(QString("/mnt/Data/pe/icons/balance/") + QString("small/")
                          + QString("_") + QString(ch) + QString("_.png"));
        }
        items.push_back(item);
    }
}

void BalanceWnd::CheckWord()
{
    if (letters.compare(word) == 0) {
        result = 1;
        barrier_state = 3;
        queue->markAnswerStatus(word_index, 1, false);
        qWarning("******* right *********\n");
    } else {
        result = 2;
        barrier_state = 2;
        queue->markAnswerStatus(word_index, 0, false);
    }
}

void BalanceWnd::Sound()
{
    if (queue->canSound(word_index))
        queue->playSound(word_index);
    else
        qWarning("There isn't data for this Word:%d\n", word_index);
}

void BalanceWnd::PaintUi()
{
    QPainter p(this);
    QPainter bp(buffer);
    QFont font(QString("noah"), 24);
    QPen green;
    QPen red;
    font.setBold(true);
    red.setColor(QColor(255, 0, 0));
    green.setColor(QColor(0, 255, 0));
    bp.drawPixmap(0, 10, beam_bg, bg_x, 0, 320, beam_bg.height());
    if (state == 1 || state == 2) {
        bp.drawPixmap(walk_x, walk_y, walk[(tick / 2) % 4]);
        bp.drawPixmap(op_x, op_y, pet_op[(tick / 2) % 3]);
    } else {
        bp.drawPixmap(walk_x, walk_y, walk[0]);
        bp.drawPixmap(op_x, op_y, pet_op[0]);
    }
    if (barrier_state == 2) {
        if (tick >= tick_max) {
            if (QPetSoundPlayer::IsIdle() == true && hit_played == 0) {
                QPetSoundPlayer::PlaySound("balance_hit.mp3", true);
                cout << "play  peng" << endl;
                hit_played = -1;
            }
            bp.drawPixmap(near_x, near_y, peng);
        } else {
            bp.drawPixmap(near_x, near_y, barrier[0]);
        }
    } else if (barrier_state == 3) {
        if (tick >= tick_max) {
            if (QPetSoundPlayer::IsIdle() == true && hit_played == 0) {
                QPetSoundPlayer::PlaySound("balance_hit.mp3", true);
                cout << "play  peng" << endl;
                hit_played = -1;
            }
            bp.drawPixmap(far_x, far_y, peng);
        } else {
            bp.drawPixmap(far_x, far_y, barrier[1]);
        }
    } else if (barrier_state == 1) {
        bp.drawPixmap(near_x, near_y, barrier[0]);
        bp.drawPixmap(far_x, far_y, barrier[1]);
    }
    bp.drawPixmap(0, 0, frame);

    int i;
    for (i = 0; page * 2 + i < explanation.count() && i < 2; i++)
        bp.drawText(19, i * 16 + 11, 190, 19, AlignLeft | AlignTop,
                    explanation[page * 2 + i]);

    int x = 28;
    if (show_mode == 1) {
        for (i = 0; i < items.size(); i++) {
            bp.drawPixmap(x, 178, items.at(i).pix);
            x += items.at(i).pix.width();
        }
    }
    if (show_mode == 2) {
        bp.setFont(font);
        if (result == 1)
            bp.setPen(green);
        else
            bp.setPen(red);
        bp.drawText(x, 178, 200, 80, AlignLeft | AlignTop | SingleLine, word);
    }
    if (eraser_state == 1 && state == 1)
        bp.drawPixmap(eraser_x, eraser_y, eraser[0]);
    if (eraser_state == 2 && state == 2) {
        if (result == 1) {
            eraser_x = near_x + 5;
            eraser_y = near_y - 20;
            bp.drawPixmap(eraser_x, eraser_y, eraser[1]);
            QTimer::singleShot(50, this, SLOT(SetEraserClear()));
        }
        if (result == 2) {
            eraser_x = far_x + 5;
            eraser_y = far_y - 20;
            bp.drawPixmap(eraser_x, eraser_y, eraser[2]);
            QTimer::singleShot(50, this, SLOT(SetEraserClear()));
        }
    }
    if (show_hand == 1)
        bp.drawPixmap(hand_x, hand_y, hand);
    bp.end();
    p.drawPixmap(0, 0, *buffer);
}

int BalanceWnd::GetPosX(int n)
{
    int i;
    int x = 0;
    t_WordItem item;
    for (i = 0; i < n; i++) {
        item = items.at(i);
        x += item.pix.width();
    }
    return x + 28;
}

bool BalanceWnd::event(QEvent *e)
{
    int x;
    int y;
    QMouseEvent *me = (QMouseEvent *)e;
    x = me->pos().x();
    y = me->pos().y();

    if (e->type() == QEvent::WindowActivate) {
        QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
    } else if (e->type() == QEvent::KeyPress) {
        QKeyEvent *ke = (QKeyEvent *)e;
        puts("key press.");
        if (ke->key() == Key_Escape)
            return true;
    } else if (e->type() == QEvent::KeyRelease) {
        QKeyEvent *ke = (QKeyEvent *)e;
        puts("key release.");
        if (ke->key() == Key_Escape) {
            QTimer::singleShot(0, this, SLOT(Quit()));
            return true;
        }
    } else if (e->type() == QEvent::MouseButtonRelease) {
        if (selected >= 0) {
            items.erase(items.begin() + selected);
            letters.remove(selected, 1);
            PaintUi();
            eraser_state = 0;
        }
        if (state == 1 && items.size() == word.length()) {
            state = 2;
            eraser_state = 2;
            CheckWord();
            PaintUi();
            show_mode = 2;
            timer->stop();
            timer->start(10);
        }
        eraser_state = 0;
        selected = -1;
    } else if (e->type() == QEvent::MouseButtonPress) {
        if (state == 1) {
            if (x > 18 && x < 305 && y > 174 && y < 227) {
                eraser_state = 1;
                eraser_x = x - 10;
                eraser_y = y - 10;
            }
            if (selected == -1)
                selected = GetPos(x, y);
        }
    } else if (e->type() == QEvent::MouseMove) {
        if (eraser_state == 1) {
            int left = 0;
            int w;
            int h;
            /* Vendor quirk: cw and ch stay uninitialised when x is outside
             * the selected tile. */
#ifdef __mips__
            int cw;
            int ch;
#else
            int cw = 0;
            int ch = 0;
#endif
            eraser_x = x - 10;
            eraser_y = y - 10;
            /* Vendor quirk: item is never used. */
            t_WordItem item;
            if (x >= 28 && x <= GetPixsWideOfword() + 28 && y >= 178
                && y <= items.at(0).pix.height() + 178) {
                if (selected == -1 && state == 1)
                    selected = GetPos(x, y);
                left = GetPosX(selected);
                w = items.at(selected).pix.width();
                h = items.at(selected).pix.height();
                if (x > left && x <= left + w) {
                    cw = left + w - x;
                    ch = h - y + 178;
                }
                QPainter p(&items.at(selected).pix);
                p.drawPixmap(x - left, y - 178, frame, x, y, cw, ch);
                p.end();
            }
        }
    }
    return QWidget::event(e);
}

void BalanceWnd::HelpExit()
{
    timer->start(100);
}

QWidget *exeBalance(WordQueue &queue)
{
    qWarning("Exe Balance Game");
    BalanceWnd *w = new BalanceWnd(queue, 0, 0, Qt::WType_TopLevel | Qt::WStyle_Customize);
    w->show();
    return w;
}
