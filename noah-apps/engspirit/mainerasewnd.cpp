/*
 * mainerasewnd.cpp: MainEraserWindow and exe_erasergame (vendor TU
 * 0x51e0e0..0x51fa60; the TU includes <iostream>, static init at 0x51e0e0).
 * Functions in vendor address order.
 */
#include <iostream>
#include <qpainter.h>
#include <qpixmap.h>
#include <qstring.h>

#include "mainerasewnd.h"
#include "eraserwordview.h"
#include "eraserbasview.h"
#include "wordqueue.h"

using namespace std;

void MainEraserWindow::paintEvent(QPaintEvent *e)
{
    QPainter p(&pix_back);
    bitBlt(&pix_back, 0, 0, pix_buffer, 0, 0, pix_buffer->size().width(),
           pix_buffer->size().height());
    bitBlt(this, 0, 0, &pix_back, 0, 0, pix_back.size().width(), pix_back.size().height());
}

MainEraserWindow::~MainEraserWindow()
{
    cout << endl << " **eraser** ==== MainEraserWindow::~MainEraserWindow ==== " << endl;
    delete word_view;
    delete bas_view;
    delete pix_buffer;
}

MainEraserWindow::MainEraserWindow(WordQueue &queue, QWidget *parent, const char *name,
                                   WFlags f)
    : NMQWidget(parent, name, f)
{
    setBackgroundMode(NoBackground);
    setGeometry(0, 0, 320, 240);
    wordqueue = &queue;
    unknown_d4 = 0;
    pix_buffer = new QPixmap(320, 240);
    pix_buffer->fill(white);
    pix_back.load("/mnt/Data/pe/icons/eraser/backdrop.png");
    word_view = new eraser_word_view(wordqueue, this, 0, 0);
    word_view->setGeometry(0, 0, 320, 91);
    bas_view = new eraser_bas_view(wordqueue, 0, this, 0, 0);
    bitBlt(pix_buffer, 0, 0, &pix_back, 0, 0, pix_back.size().width(),
           pix_back.size().height());
    connect(word_view, SIGNAL(eraser_word_next(int)), bas_view, SLOT(eraser_area_word_next(int)));
    connect(word_view, SIGNAL(eraser_word_again()), bas_view, SLOT(eraser_game_again()));
    connect(bas_view, SIGNAL(eraser_cancel(int, int)), word_view, SLOT(next_btn_click(int, int)));
    connect(bas_view, SIGNAL(eraser_right_show(int, int)), word_view,
            SLOT(next_btn_click(int, int)));
    connect(bas_view, SIGNAL(button_eraser_show(int)), word_view, SLOT(eraser_buttonShow(int)));
    connect(bas_view, SIGNAL(eraser_word_show(int)), word_view, SLOT(error_wordShow(int)));
}

MainEraserWindow *exe_erasergame(WordQueue &queue)
{
    MainEraserWindow *w = new MainEraserWindow(queue, 0, 0, 17);
    qWarning("##Word num:%d", queue.getWordNum());
    w->showMaximized();
    return w;
}
