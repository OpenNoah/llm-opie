/*
 * linewordview.cpp: line_word_view, the explanation card of the line game
 * (vendor TU 0x530f30..0x5323a0; includes <iostream>, static init at
 * 0x530ff8). Functions in vendor address order.
 */
#include <iostream>
#include <stdio.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qcolor.h>

#include "linewordview.h"
#include "wordqueue.h"
#include "qtextformat.h"
#include <qlist.h>      /* the vendor TU emitted QGList::count() (its .pdr, notes 17) */

using namespace std;

void line_word_view::mousePressEvent(QMouseEvent *e)
{
    int x = e->pos().x();
    int y = e->pos().y();
    press_x = x;
    press_y = y;
}

line_word_view::line_word_view(WordQueue *queue, int index, QWidget *parent, const char *name,
                               WFlags f)
    : QWidget(parent, name)
{
    setBackgroundMode(NoBackground);
    wordqueue = queue;
    word_index = index;
    pix_buffer = new QPixmap(320, 240);
    pix_buffer->fill(white);
    pix_back.load("/mnt/Data/pe/icons/line/_line.png");
    painter = new QPainter(&pix_back, this);
    bitBlt(pix_buffer, 0, 0, &pix_back, 0, 0, pix_back.size().width(),
           pix_back.size().height());
    puts("wordview ok ");
}

line_word_view::~line_word_view()
{
    cout << " ==== line_word_view::~line_word_view ==== " << endl;
    delete pix_buffer;
    delete painter;
}

void line_word_view::paintEvent(QPaintEvent *e)
{
    QColor color(128, 0, 0);
    QPainter p(&pix_back);
    bitBlt(&pix_back, 0, 0, pix_buffer, 0, 0, pix_buffer->size().width(),
           pix_buffer->size().height());
    QString explain = wordqueue->getExplanation(word_index);
    QTextFormat::StringToStringList(explain, explain_list, 105, "noah", 16);
    for (int i = 0; i < explain_list.count(); i++) {
        p.setPen(color);
        p.drawText(15, i * 19 + 42, 105, 19, AlignLeft | AlignTop, explain_list[i]);
    }
    bitBlt(this, 0, 0, &pix_back, 13, 40, pix_back.size().width(), pix_back.size().height());
}

void line_word_view::decipher_show(int index)
{
    word_index = index;
    update();
}
