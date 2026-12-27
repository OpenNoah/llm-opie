// YccErrorViewList (see yccerrorviewlist.h).

#include <iostream>
#include "yccerrorviewlist.h"
#include <qlistview.h>
#include <qlayout.h>
#include "yccpublic.h"
#include "yccfileread.h"
#include "yccanswererror.h"
#include "yccerrorviewmain.h"
#include "mylistview.h"

using namespace std;

YccErrorViewList::YccErrorViewList(QWidget *parent, char *title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    SetCustomButtons(2);
    m_layout = new QVBoxLayout(this);
    m_view = new MYListView(this);
    m_layout->addWidget(m_view);
    m_view->addColumn(YCC_GBK("语法点"), 60);
    m_view->addColumn(YCC_GBK("日期"), 80);
    m_view->addColumn(YCC_GBK("内容提示"), 170);
    m_view->addColumn("", 40);
    m_view->setAllColumnsShowFocus(TRUE);
    m_view->setVScrollBarMode(QScrollView::AlwaysOn);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setCurrentItem(m_view->firstChild());
    m_view->setSorting(3, TRUE);
    connect(m_view, SIGNAL(clicked( QListViewItem * )), this, SLOT(clickListViewItem( QListViewItem * )));
    connect(m_view, SIGNAL(returnPressed ( QListViewItem * )), this, SLOT(clickListViewItem( QListViewItem * )));
    initListView();
    showMaximized();
}

YccErrorViewList::~YccErrorViewList()
{
}

QImage YccErrorViewList::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString name;
    bool down = state & QWSButton::MouseOver && state & QWSButton::Clicked;
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (ODER.head)
            name += down ? "clear_clk.png" : "clear.png";
        else
            name += "clear_gry.png";
        break;
    case WindowDecorationInterface::ExtraB:
        if (ODER.head)
            name += down ? "delete_clk.png" : "delete.png";
        else
            name += "delete_gry.png";
        break;
    default:
        break;
    }
    return QImage(YCC_PIC(name));
}

void YccErrorViewList::ButtonClicked(WindowDecorationInterface::Button b)
{
    if ((b == WindowDecorationInterface::ExtraA || b == WindowDecorationInterface::ExtraB) && !m_view->currentItem())
        return;
    if (b == WindowDecorationInterface::ExtraA) {
        YccAnswerError box(this, "删除确认", TRUE, 1, FALSE);
        box.deleteAsk("是否确定要清空?");
        box.exec(FALSE);
        if (box.getReturn() == 2)
            deleteAll();
    } else if (b == WindowDecorationInterface::ExtraB) {
        YccAnswerError box(this, "删除确认", TRUE, 1, FALSE);
        box.deleteAsk("是否确定要删除?");
        box.exec(FALSE);
        if (box.getReturn() == 2)
            deleteOne();
    }
}

void YccErrorViewList::initListView()
{
    QString number;
    QListViewItem *item = NULL;
    m_view->clear();
    ODER.cur = ODER.head;
    setCaption(YCC_GBK("错题回顾  共" + QString::number(ODER.num) + "题"));
    if (ODER.cur) {
        for (int i = 0; i < ODER.num; i++) {
            if (item == NULL)
                item = new QListViewItem(m_view);
            else
                item = new QListViewItem(m_view, item);
            item->setText(0, YCC_GBK(ODER.cur->type));
            item->setText(1, QString::number(ODER.cur->year) + "/" + QString::number(ODER.cur->month) + "/"
                          + QString::number(ODER.cur->day));
            item->setText(2, YCC_GBK(ODER.cur->title));
            if (i < 9)
                number = "000" + QString::number(i + 1);
            else if (i < 99)
                number = "00" + QString::number(i + 1);
            else if (i < 999)
                number = "0" + QString::number(i + 1);
            else
                number = QString::number(i + 1);
            item->setText(3, number);
            ODER.cur = ODER.cur->next;
        }
        m_view->setSelected(m_view->firstChild(), TRUE);
        YCC_REPAINT_TITLE();
    }
}

void YccErrorViewList::clickListViewItem(QListViewItem *lvi)
{
    if (!lvi)
        return;
    bool ok = FALSE;
    cout << "lvi->text(3).toInt(&ok,10)==" << lvi->text(3).toInt(&ok, 10) << endl;
    YccErrorViewMain dlg(lvi->text(3).toInt(&ok, 10), this, QString::null, FALSE, 1, FALSE);
    dlg.setName("errorViewMain");
    dlg.exec(FALSE);
    initListView();
}

void YccErrorViewList::deleteAll()
{
    ODER.cur = ODER.head;
    while (ODER.cur) {
        ODER.head = ODER.cur->next;
        delete ODER.cur;
        ODER.cur = ODER.head;
    }
    ODER.head = NULL;
    ODER.num = 0;
    YCC_REPAINT_TITLE();
    ODER.changed = true;
    initListView();
}

void YccErrorViewList::deleteOne()
{
    bool ok = FALSE;
    QListViewItem *item = m_view->currentItem();
    if (!item)
        return;
    int index = item->text(3).toInt(&ok, 10);
    ODER.num--;
    ODER.cur = ODER.head;
    for (int i = 1; i < index; i++)
        ODER.cur = ODER.cur->next;
    if (ODER.head == ODER.cur) {
        if (ODER.head->next) {
            ODER.head = ODER.head->next;
            ODER.head->prev = NULL;
            delete ODER.cur;
            ODER.cur = NULL;
        } else {
            delete ODER.head;
            ODER.cur = NULL;
            ODER.head = NULL;
        }
    } else if (ODER.cur->next) {
        ODER.cur->next->prev = ODER.cur->prev;
        ODER.cur->prev->next = ODER.cur->next;
        delete ODER.cur;
        ODER.cur = NULL;
    } else {
        ODER.the_od = ODER.cur->prev;
        ODER.the_od->next = NULL;
        delete ODER.cur;
        ODER.cur = NULL;
    }
    YCC_REPAINT_TITLE();
    ODER.changed = true;
    initListView();
}
