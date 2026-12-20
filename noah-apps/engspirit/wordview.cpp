/*
 * wordview.cpp: wordview (vendor TU 0x56f710..0x56fff8; see wordview.h).
 * The constructor (both copies, 0x56fc18 and 0x56fde8) is unexported.
 */
#include <stdio.h>
#include <qwidget.h>
#include <qlabel.h>
#include <qtextview.h>
#include <qstring.h>

#include "wordview.h"

void wordview::mousePressEvent(QMouseEvent *e)
{
}

void wordview::mouseReleaseEvent(QMouseEvent *e)
{
}

void wordview::keyPressEvent(QKeyEvent *e)
{
}

wordview::wordview(void *unknown, QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    word_label = new QLabel(QString("classroom [apple]"), this);
    word_label->setGeometry(0, 0, 35, 15);
    puts("wordview ok ");
}

wordview::~wordview()
{
}

void wordview::next_btn_click()
{
    word_label->setText(tr("banana"));
    phon_label->setText(tr("[benana]"));
    explain_view->setText(tr(""));
    explain_view->append(tr("a fruit can be eat"));
    puts("next_btn_btn_click");
}
