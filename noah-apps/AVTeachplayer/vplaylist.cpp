#include "vplaylist.h"
#include <qheader.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <iostream>
#include <stdio.h>
#include <string.h>

VPlayList::VPlayList(QWidget *parent, const char *name, WFlags f)
    : QListView(parent, name, f)
{
    maximum = 0;
    number = 0;
    setAllColumnsShowFocus(true);
    addColumn(tr("Start"), 0);
    addColumn(tr("End"), 0);
    addColumn(tr("Name"));
    clicked = currentItem();
    setSorting(-1, false);
    clearWFlags(WStyle_Minimize);
    connect(this, SIGNAL(doubleClicked( QListViewItem *)), this, SLOT(play(QListViewItem * )));
    connect(this, SIGNAL(clicked ( QListViewItem *)), this, SLOT(clickplay(QListViewItem * )));
    connect(this, SIGNAL(returnPressed ( QListViewItem *)), this, SLOT(clickplay(QListViewItem * )));
}

VPlayList::~VPlayList()
{
    clear();
}

void VPlayList::set_list(QVector<T_LISTCON> list)
{
    QTextCodec *codec = QTextCodec::codecForName("gbk");
    clear();
    int n = list.size();
    for (int i = n - 1; i >= 0; i--) {
        printf("==suxc:str_TimeStart= %s\n", list[i]->timeStart.ascii());
        printf("==suxc:str_TimeEnd= %s\n", list[i]->timeEnd.ascii());
        printf("==suxc: %s\n", list[i]->name.ascii());
        new QListViewItem(this, list[i]->timeStart, list[i]->timeEnd, codec->toUnicode(list[i]->name.latin1()));
    }
}

/* The part that is chosen, or the first one */
bool VPlayList::getCurFile(T_LISTCON *file)
{
    QListViewItem *item = currentItem();
    maximum = childCount();
    if (maximum == 0) {
        QMessageBox::information(0, tr("file hint"), tr("VPlayList is nil"), tr("ok"));
        return false;
    }
    if (!item) {
        item = firstChild();
        if (!item)
            return false;
        setCurrentItem(firstChild());
        setSelected(firstChild(), true);
    }
    file->timeStart = item->text(0);
    file->timeEnd = item->text(1);
    file->name = QTextCodec::codecForName("gb2312")->fromUnicode(item->text(2));
    setCurrentItem(item);
    int n = childCount();
    QListViewItem *it = firstChild();
    number = 1;
    for (int i = 1; i < n; i++) {
        if (item == it)
            break;
        it = it->nextSibling();
        number = i + 1;
    }
    return true;
}

void VPlayList::getmaxnum(int &current, int &max)
{
    maximum = childCount();
    current = number;
    max = maximum;
    printf("yecy VPlayList max n=%d, cur=%d\n", maximum, number);
}

bool VPlayList::previous()
{
    QListViewItem *item = currentItem();
    if (item) {
        item = item->itemAbove();
        if (item) {
            setCurrentItem(item);
            return true;
        }
    }
    return false;
}

bool VPlayList::next()
{
    QListViewItem *item = currentItem();
    if (item) {
        item = item->nextSibling();
        if (item) {
            setCurrentItem(item);
            return true;
        }
    }
    return false;
}

bool VPlayList::first()
{
    QListViewItem *item = firstChild();
    if (item) {
        setCurrentItem(item);
        return true;
    }
    return false;
}

QString VPlayList::getItemTimeStart(QListViewItem *item)
{
    return item->text(0);
}

QListViewItem *VPlayList::findItem(QString &timeStart)
{
    int n = childCount();
    QListViewItem *item = firstChild();
    for (int i = 0; i < n; i++) {
        if (strcmp(timeStart.latin1(), getItemTimeStart(item).latin1()) == 0)
            break;
        item = item->nextSibling();
    }
    return item;
}

void VPlayList::closeEvent(QCloseEvent *e)
{
    e->accept();
}

void VPlayList::play(QListViewItem *)
{
    emit play();
}

/* The second click on the same part plays it */
void VPlayList::clickplay(QListViewItem *item)
{
    if (!item || childCount() == 0)
        return;
    if (item == clicked) {
        if (childCount() != 0)
            play(item);
    } else {
        clicked = item;
    }
}

void VPlayList::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Return:
    case Key_Enter:
        play(0);
        break;
    }
}
