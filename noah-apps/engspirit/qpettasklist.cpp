/*
 * qpettasklist.cpp: QPetTaskList (vendor TU 0x632780..0x633fb0). Function
 * order follows the vendor's addresses. The TU includes <iostream> (its
 * ios_base::Init object is at .bss 0x73ad30).
 */
#include <iostream>
#include <stdio.h>
#include <qtextcodec.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qcolor.h>

#include "qpettasklist.h"
#include "qpetnwfplayer.h"
#include "qmydatabase.h"
#include "graph.h"

void QPetTaskList::ExitBtnClick()
{
    delete this;
}

void QPetTaskList::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Enter:
    case Key_Menu:
    case Key_Escape:
        ExitBtnClick();
        break;
    }
}

QPetTaskList::QPetTaskList(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    InitUI();
}

void QPetTaskList::selectedTaskList(GraphListViewItem *item, int row, int column)
{
    RefreshHintList();
}

QPetTaskList::~QPetTaskList()
{
}

void QPetTaskList::InitUI()
{
    setGeometry(0, 0, 320, 240);
    QPixmap bg(QString("/mnt/Data/pe/icons/task/bg.png"));
    setBackgroundPixmap(bg);
    QPixmap slider(QString("/mnt/Data/pe/icons/public/scrollBar_slider.png"));

    task_list = new GraphListView(this);
    task_list->setGeometry(12, 87, 109, 137);
    task_list->setListBackgroundPixmap(bg, 12, 87, 109, 137);
    connect(task_list, SIGNAL(clicked(GraphListViewItem* , int , int )),
            this, SLOT(selectedTaskList(GraphListViewItem* , int , int )));
    task_list->setColumnWidth(0, 109);
    task_list->setVbarGeometry(93, 0, 16, 137);
    task_list->setVBarArrowPixmap(&bg, 105, 87, 16, 15, &bg, 105, 209, 16, 15);
    task_list->setVBarTrackPixmap(bg, 105, 87, 16, 122);
    task_list->setVBarSliderPixmap(slider, 0, 0, -1, -1);
    task_list->setForeColor(QColor(255, 250, 0));
    task_list->setHiForeColor(QColor(255, 254, 203));
    task_list->setHiBackColor(QColor(8, 2, 2));
    task_list->setLineHeight(20);
    task_list->setLineMargin(5, 0);
    task_list->setListMargin(1, 1);

    hint_list = new GraphListView(this);
    hint_list->setGeometry(121, 87, 184, 137);
    hint_list->setListBackgroundPixmap(bg, 121, 87, 184, 137);
    connect(hint_list, SIGNAL(clicked(GraphListViewItem* , int , int )),
            this, SLOT(selectedTaskHint(GraphListViewItem* , int , int )));
    hint_list->setColumnWidth(0, 184);
    hint_list->setVbarGeometry(168, 0, 16, 137);
    hint_list->setVBarArrowPixmap(&bg, 289, 87, 16, 15, &bg, 289, 209, 16, 15);
    hint_list->setVBarTrackPixmap(bg, 289, 87, 16, 122);
    hint_list->setVBarSliderPixmap(slider, 0, 0, -1, -1);
    hint_list->setForeColor(QColor(255, 250, 0));
    hint_list->setHiForeColor(QColor(255, 254, 203));
    hint_list->setHiBackColor(QColor(8, 2, 2));
    hint_list->setLineHeight(20);
    hint_list->setLineMargin(5, 0);
    hint_list->setListMargin(1, 1);

    QTextCodec *codec = QTextCodec::codecForName("GBK");
    int i;
    GraphListViewItem item(1);
    for (i = 0; i < 100; i++) {
        char key[260];
        sprintf(key, "task%d", i);
        const char *value = QMyDatabase::QueueValue(key);
        if (value == NULL)
            break;
        item.fill(0, codec->toUnicode(value));
        task_list->append(item);
    }
    task_list->setFocusIndex(0);
    RefreshHintList();

    QPixmap pix;
    pix.resize(20, 20);
    bitBlt(&pix, 0, 0, backgroundPixmap(), 286, 6, pix.width(), pix.height(), CopyROP, false);
    QPushButton *exit_btn = new QPushButton(this);
    exit_btn->setGeometry(286, 6, pix.width(), pix.height());
    exit_btn->setPixmap(pix);
    connect(exit_btn, SIGNAL(clicked()), this, SLOT(ExitBtnClick()));
    show();
}

void QPetTaskList::selectedTaskHint(GraphListViewItem *item, int row, int column)
{
    int task = task_list->getFoucsIndex();
    char key[256];
    sprintf(key, "task%d_hint%d_nwf", task, row);
    const char *value = QMyDatabase::QueueValue(key);
    if (value != NULL)
        QPetNwfPlayer::Play(value);
}

void QPetTaskList::RefreshHintList()
{
    int task = task_list->getFoucsIndex();
    hint_list->clear();
    QTextCodec *codec = QTextCodec::codecForName("GBK");
    GraphListViewItem item(1);
    for (int i = 0; i < 100; i++) {
        char key[260];
        sprintf(key, "task%d_hint%d", task, i);
        const char *value = QMyDatabase::QueueValue(key);
        if (value == NULL)
            break;
        item.fill(0, codec->toUnicode(value));
        hint_list->append(item);
        hint_list->update();
    }
    hint_list->setFocusIndex(0);
}
