/*
 * wmreviewlist.cpp: WMReviewList (see wmreviewlist.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <string.h>
#include <qlistview.h>
#include <qheader.h>
#include <qmessagebox.h>
#include <qpainter.h>
#include <qimage.h>
#include <qevent.h>
#include "wmreviewlist.h"
#include "wmwordrecite.h"
#include "wmglobal.h"

QImage WMReviewList::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    QString s;
    bool pressed = (state & QWSButton::MouseOver) && (state & QWSButton::Clicked);
    s += "/pics/np1000/dict/";
    if (pressed) {
        switch (button) {
        case WindowDecorationInterface::ExtraA:
            s += "clear_clk.png";
            break;
        case WindowDecorationInterface::ExtraB:
            s += "delete_clk.png";
            break;
        }
    } else {
        switch (button) {
        case WindowDecorationInterface::ExtraA:
            s += "clear.png";
            break;
        case WindowDecorationInterface::ExtraB:
            s += "delete.png";
            break;
        }
    }
    return QImage(g_WM_ptGlobalVar->opieDir + s);
}

QString WMReviewList::GetButtonTip(WindowDecorationInterface::Button button)
{
    QString s = "";
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        s = QObject::tr("delete all");
        break;
    case WindowDecorationInterface::ExtraB:
        s = QObject::tr("delete this");
        break;
    default:
        s = NMTitleButtonsInterface::GetButtonTip(button);
        break;
    }
    return s;
}

bool WMReviewList::event(QEvent *e)
{
#ifdef NOAH_HOST_PORT
    /* A group that was studied from here is no longer on the list. */
    if (e->type() == QEvent::WindowActivate && isVisible() && GetReviewCount() != m_num) {
        initReview();
        return NMQDialog::event(e);
    }
#endif
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close();
            break;
        case Key_Enter:
            procClicked(m_list->currentItem());
            break;
        }
    }
    return NMQDialog::event(e);
}

/* Study the group again. A new window each time (vendor); all go with this one, their parent. */
void WMReviewList::procClicked(QListViewItem *item)
{
    if (item != 0) {
        int index = item->text(0).toInt();
        WMItem which;
        memset(&which, 0, sizeof(which));
        which = m_items[index];
        g_WM_ptGlobalVar->setting->grade = which.grade;
        g_WM_ptGlobalVar->setting->group = which.group;
        m_recite = new WMWordRecite(this);
        m_recite->showMaximized();
    }
}

void WMReviewList::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        procDeleteAll();
        break;
    case WindowDecorationInterface::ExtraB:
        procDelete();
        break;
    }
}

void WMReviewList::procDeleteAll()
{
    if (QMessageBox::information(0, "", QObject::tr("Delete all?"), QMessageBox::Yes, QMessageBox::No) == QMessageBox::Yes) {
        qDebug("Rainleaf********************Delete All!\n");
        userRemoveAllReview();
        initReview();
    }
}

void WMReviewList::procDelete()
{
    if (QMessageBox::information(0, "", QObject::tr("Delete this?"), QMessageBox::Yes, QMessageBox::No) == QMessageBox::Yes) {
        QListViewItem *item = m_list->currentItem();
        qDebug("Rainleaf********************Delete this!\n");
        if (item != 0) {
            int index = item->text(0).toInt();
            WMItem which;
            memset(&which, 0, sizeof(which));
            which = m_items[index];
            WMTeam team;
            team.grade = which.grade;
            team.group = which.group;
            userRemoveReview(&team);
            initReview();
        }
    }
}

WMReviewList::WMReviewList(QWidget *parent, const char *name)
    : NMQDialog(parent, name)
{
#ifndef __mips__
    /* Not set by the vendor if the list is empty. */
    m_items = 0;
    m_recite = 0;
#endif
    setCaption(QObject::tr("Review list"));
    setName("wmreview");
    setFixedSize(320, 216);
    setBackgroundColor(QColor(white));
    WMReadUserSetting(g_WM_ptGlobalVar->setting);
    m_list = new QListView(this);
    m_list->setGeometry(0, 0, 320, 216);
    m_list->setSorting(1);
    m_list->setAllColumnsShowFocus(TRUE);
    m_list->setHScrollBarMode(QScrollView::AlwaysOff);
    m_list->setFrameStyle(QFrame::NoFrame);
    m_list->addColumn("", 0);
    m_list->addColumn("", 80);
    m_list->addColumn("", 120);
    m_list->addColumn("", 120);
    m_list->header()->hide();
    initReview();
    connect(m_list, SIGNAL(clicked(QListViewItem *)), this, SLOT(procClicked(QListViewItem *)));
    m_list->setFocus();
    SetCustomButtons(2);
    clearWFlags(WStyle_Minimize);
}

/* Reads the list again. The old m_items is not freed (vendor). */
void WMReviewList::initReview()
{
    QString date;
    QString grade;
    QString group;

#ifdef NOAH_HOST_PORT
    free(m_items);
    m_items = 0;
#endif
    m_num = GetReviewCount();
    qDebug("Rainleaf*****************m_dwReviewListNum = %ld\n", (long)m_num);
    if (m_num == 0) {
        QMessageBox::information(this, "", QObject::tr("Review list is empty!"), QObject::tr("Ok"));
        close();
        return;
    }
    m_items = (WMItem *)malloc(m_num * sizeof(WMItem));
    if (m_items == 0)
        return;
    GetReview(m_items, m_num);
    m_list->clear();
    for (unsigned short i = 0; i < m_num; i++) {
        WMItem item;
        memset(&item, 0, sizeof(item));
        item = m_items[i];
        date = QString("%1%2%3%4%5").arg(item.year).arg("/").arg(item.month).arg("/").arg(item.day);
        grade = (*g_WM_ptGlobalVar->dictName)[item.grade - 1];
        group = QString("%1%2%3%4%5%6").arg(QObject::tr("The ")).arg(item.group).arg(QObject::tr(" group"))
                .arg(QObject::tr("The ")).arg(item.times).arg(QObject::tr(" time"));
        /* The constructor puts the item into the list already (vendor). */
        QListViewItem *row = new QListViewItem(m_list, QString("%1").arg(i), date, grade, group, 0, 0, 0, 0);
        m_list->insertItem(row);
    }
    m_list->setCurrentItem(m_list->firstChild());
}

WMReviewList::~WMReviewList()
{
}

void WMReviewList::closeEvent(QCloseEvent *e)
{
    free(m_items);
    m_items = 0;
    QWidget::closeEvent(e);
}

void WMReviewList::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
    p.end();
}

#ifdef NOAH_HOST_RESIZE
/* The last column takes the room of a larger window. */
void WMReviewList::resizeEvent(QResizeEvent *e)
{
    NMQDialog::resizeEvent(e);
    m_list->setColumnWidth(3, QMAX(width() - 200, 120));
}
#endif

int WMReviewList::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}
