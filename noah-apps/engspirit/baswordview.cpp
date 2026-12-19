/*
 * baswordview.cpp: baswordview (vendor TU 0x58bcd0..0x58d128), a copy of the
 * base game's wordview with placeholder texts. Its constructor is not
 * exported (nothing creates one).
 */
#include <stdio.h>
#include <qlabel.h>
#include <qpushbutton.h>
#include <qtextview.h>

#include "baswordview.h"

void baswordview::mousePressEvent(QMouseEvent *e)
{
}

void baswordview::mouseReleaseEvent(QMouseEvent *e)
{
}

void baswordview::paintEvent(QPaintEvent *e)
{
}

void baswordview::keyPressEvent(QKeyEvent *e)
{
}

void baswordview::next_btn_click()
{
    word_label->setText(tr("banana"));
    phon_label->setText(tr("[benana]"));
    explain_view->setText(tr(""));
    explain_view->append(tr("a fruit can be eat"));
    puts("next_btn_btn_click");
}

baswordview::~baswordview()
{
    delete next_btn;
}

baswordview::baswordview(void *unknown, QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    word_label = new QLabel("apple", this);
    word_label->setGeometry(0, 0, 35, 15);
    phon_label = new QLabel("[apple]", this);
    phon_label->setGeometry(0, 15, 50, 20);
    pic_label = new QLabel("pic", this);
    pic_label->setGeometry(60, 15, 30, 20);
    explain_view = new QTextView(this);
    explain_view->setMinimumSize(90, 100);
    explain_view->setGeometry(2, 40, 90, 100);
    explain_view->append("a is the first word ssdsgfs");
    explain_view->setHScrollBarMode(QScrollView::AlwaysOff);
    explain_view->setVScrollBarMode(QScrollView::AlwaysOff);
    explain_view->releaseKeyboard();
    next_btn = new QPushButton(tr("next"), this);
    next_btn->setGeometry(50, 150, 40, 20);
    connect(next_btn, SIGNAL(clicked()), this, SLOT(next_btn_click()));
    puts("wordview ok ");
}
