/*
 * eraserwordview.cpp: eraser_word_view, the word card of the eraser game
 * (vendor TU 0x51fa60..0x523cd0; includes <iostream>, static init at
 * 0x51fb38). Functions in vendor address order.
 */
#ifdef NOAH_HOST_PORT
#include <qguardedptr.h>
#endif
#include <iostream>
#include <qpainter.h>
#include <qpixmap.h>
#include <qcolor.h>
#include <qtimer.h>
#include <qtextcodec.h>

#include "eraserwordview.h"
#include "wordqueue.h"
#include "qtextformat.h"
#include <qlist.h>      /* the vendor TU emitted QGList::count() (its .pdr, notes 17) */

using namespace std;

void eraser_word_view::keyPressEvent(QKeyEvent *e)
{
}

void eraser_word_view::eraser_buttonShow(int show)
{
    buttons_enabled = show;
}

void eraser_word_view::mousePressEvent(QMouseEvent *e)
{
    int x = e->pos().x();
    int y = e->pos().y();
    if (x > 256 && x < 314 && y > 34 && y < 61) {
        if (pix_exit_down.isNull())
            pix_exit_down.load("/mnt/Data/pe/icons/public/Exit_Down.png");
        exit_down = 1;
    } else if (x > 256 && x < 314 && y > 62 && y < 89) {
        if (pix_next_down.isNull())
            pix_next_down.load("/mnt/Data/pe/icons/public/Next_Down.png");
        next_down = 1;
    } else if (x > 230 && x < 250 && y > 35 && y < 55) {
        if (pix_up_down.isNull())
            pix_up_down.load("/mnt/Data/pe/icons/public/ClickUp_Down.png");
        up_down = 1;
    } else if (x > 230 && x < 250 && y > 68 && y < 88) {
        if (pix_down_down.isNull())
            pix_down_down.load("/mnt/Data/pe/icons/public/ClickDown_Down.png");
        down_down = 1;
    } else if (x > 15 && x < 33 && y > 12 && y < 26) {
        if (pix_sound_down.isNull())
            pix_sound_down.load("/mnt/Data/pe/icons/public/PlaySound_Down.png");
        sound_down = 1;
    }
    update();
    press_x = x;
    press_y = y;
}

QRect eraser_word_view::paintRect() const
{
    QRect r(0, 0, 340, 91);
    return r;
}

void eraser_word_view::button_up()
{
    cout << endl << " **eraser** button_up " << endl;
    if (line_index != 0)
        line_index--;
}

void eraser_word_view::button_down()
{
    cout << endl << " **eraser** button_down " << endl;
    if (explain_list.count() > line_index * 2 + 2)
        line_index++;
}

eraser_word_view::eraser_word_view(WordQueue *queue, QWidget *parent, const char *name,
                                   WFlags f)
    : QWidget(parent, name)
{
    setBackgroundMode(NoBackground);
    QTextCodec *codec = QTextCodec::codecForName("GBK");    /* Vendor quirk: unused */
    main_wnd = parent;
    wordqueue = queue;
    next_pressed = 0;
    explain = "";
    buttons_enabled = 1;
    word_visible = 1;
    sound_down = 0;
    up_down = 0;
    down_down = 0;
    exit_down = 0;
    next_down = 0;
    Init_word_list();
    QRect r = paintRect();
    pix_buffer = new QPixmap(r.size());
    pix_buffer->fill(white);
    pix_paint = new QPixmap(r.size());
    pix_paint->fill(white);
    Init_pixmap();
    bitBlt(pix_paint, 0, 0, &pix_back, 0, 0, pix_back.size().width(),
           pix_back.size().height());
    bitBlt(pix_buffer, 0, 0, pix_paint, 0, 0, pix_paint->size().width(),
           pix_paint->size().height());
    QTimer::singleShot(100, this, SLOT(eraser_word_audio()));
    word_show(word_index);
    cout << endl << " **eraser** wordview ok! " << endl;
}

eraser_word_view::~eraser_word_view()
{
    cout << endl << " **eraser** ==== eraser_word_view::~eraser_word_view ==== " << endl;
    delete pix_paint;
    delete pix_buffer;
}

void eraser_word_view::paintEvent(QPaintEvent *e)
{
    bitBlt(pix_paint, 0, 0, pix_buffer, 0, 0, pix_buffer->size().width(),
           pix_buffer->size().height());
    QColor text_color(128, 0, 0);
    QColor word_color(40, 0, 40);
    QPainter p(pix_paint);
    p.setPen(word_color);
    if (word_visible == 1)
        p.drawText(36, 26, wordqueue->getWord(word_index) + wordqueue->getPhon(word_index));
    for (int i = 0; line_index * 2 + i < explain_list.count() && i < 2; i++) {
        p.setPen(text_color);
        p.drawText(16, i * 16 + 38, 212, 19, AlignLeft | AlignTop,
                   explain_list[line_index * 2 + i]);
    }
    if (sound_down == 0)
        p.drawPixmap(15, 12, pix_sound);
    else
        p.drawPixmap(15, 12, pix_sound_down);
    if (up_down == 0)
        p.drawPixmap(230, 35, pix_up);
    else
        p.drawPixmap(230, 35, pix_up_down);
    if (down_down == 0)
        p.drawPixmap(230, 68, pix_down);
    else
        p.drawPixmap(230, 68, pix_down_down);
    if (exit_down == 0)
        p.drawPixmap(256, 34, pix_exit);
    else
        p.drawPixmap(256, 34, pix_exit_down);
    if (next_down == 0)
        p.drawPixmap(256, 62, pix_next);
    else
        p.drawPixmap(256, 62, pix_next_down);
    bitBlt(this, rect.x(), rect.y(), pix_paint, 0, 0, pix_paint->size().width(),
           pix_paint->size().height());
}

void eraser_word_view::eraser_word_audio()
{
    cout << endl << " **eraser** 单词发音: " << word_index << endl;
    if (wordqueue->canSound(word_index))
        wordqueue->playSound(word_index);
}

void eraser_word_view::error_wordShow(int show)
{
    word_visible = show;
    update();
}

void eraser_word_view::exit_btn_btn_click()
{
    cout << endl << " **eraser** exit_btn_btn_click " << word_sum << endl;
    wordqueue->record();
    delete main_wnd;
}

/* Vendor quirk: after the last word it deletes the main window (this
 * widget's parent, so this too) and goes on: the ret checks below still read
 * members. */
void eraser_word_view::next_btn_click(int index, int status)
{
    cout << endl << " **eraser** next_btn_btn_click !" << endl;
    int ret = -1;
    if (next_pressed == 1) {
        wordqueue->markAnswerStatus(word_index, -1, false);
        next_pressed = 0;
        word_index = index;
        if (word_index < word_sum - 1) {
            word_index++;
            QTimer::singleShot(100, this, SLOT(eraser_word_audio()));
            word_show(word_index);
            update();
            emit eraser_word_next(word_index);
        } else {
            cout << endl << " **eraser** 单词结束 " << endl;
            wordqueue->record();
            delete main_wnd;
        }
    } else {
        QTimer::singleShot(100, this, SLOT(eraser_word_audio()));
        ret = wordqueue->markAnswerStatus(index, status, true);
        word_index = index;
    }
    if (ret == 2) {
        if (word_index < word_sum - 1) {
            word_index++;
            QTimer::singleShot(100, this, SLOT(eraser_word_audio()));
            word_show(word_index);
            update();
            emit eraser_word_next(word_index);
        } else {
            cout << endl << " **eraser** 单词结束 " << endl;
            wordqueue->record();
            delete main_wnd;
        }
    } else if (ret == 0) {
        emit eraser_word_again();
        QTimer::singleShot(100, this, SLOT(eraser_word_audio()));
    }
}

void eraser_word_view::mouseReleaseEvent(QMouseEvent *e)
{
#ifdef NOAH_HOST_PORT
    QGuardedPtr<QObject> self(this);    /* 退出 and the last word delete the window */
#endif
    if (buttons_enabled == 1) {
        if (press_x > 256 && press_x < 314 && press_y > 34 && press_y < 61) {
            exit_btn_btn_click();
        } else if (press_x > 256 && press_x < 314 && press_y > 62 && press_y < 89) {
            next_pressed = 1;
            next_btn_click(word_index, -1);
        } else if (press_x > 230 && press_x < 250 && press_y > 35 && press_y < 55) {
            button_up();
        } else if (press_x > 230 && press_x < 250 && press_y > 68 && press_y < 88) {
            button_down();
        } else if (press_x > 15 && press_x < 33 && press_y > 12 && press_y < 26) {
            cout << endl << " **eraser** 发音 :" << word_index << endl;
            if (wordqueue->canSound(word_index))
                wordqueue->playSound(word_index);
        }
    }
#ifdef NOAH_HOST_PORT
    if (!self)
        return;
#endif
    sound_down = 0;
    up_down = 0;
    down_down = 0;
    exit_down = 0;
    next_down = 0;
    update();
}

void eraser_word_view::Init_pixmap()
{
    pix_back.load("/mnt/Data/pe/icons/eraser/backdrop.png");
    pix_up.load("/mnt/Data/pe/icons/public/ClickUp.png");
    pix_down.load("/mnt/Data/pe/icons/public/ClickDown.png");
    pix_exit.load("/mnt/Data/pe/icons/public/Exit.png");
    pix_next.load("/mnt/Data/pe/icons/public/Next.png");
    pix_sound.load("/mnt/Data/pe/icons/public/PlaySound.png");
}

void eraser_word_view::Init_word_list()
{
    cout << endl << " **eraser** Init_word_list " << endl;
    word_index = 0;
    word_sum = 0;
    word_sum = wordqueue->getWordNum();
    cout << endl << " **eraser** line_word_sum " << word_sum << endl;
}

void eraser_word_view::word_show(int index)
{
    explain = wordqueue->getExplanation(word_index);
    QTextFormat::StringToStringList(explain, explain_list, 212, "noah", 16);
    line_index = 0;
    explain_list.count();
}
