// YccDirBrowse (see yccdirbrowse.h).

#include <iostream>
#include "yccdirbrowse.h"
#include <string.h>
#include <qlistview.h>
#include <qheader.h>
#include <qlayout.h>
#include "yccpublic.h"
#include "yccfileread.h"
#include "yccfilebrowse.h"
#include "mylistview.h"

YccDirBrowse::YccDirBrowse(QWidget *parent, char *title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    m_top = TRUE;
    m_back = FALSE;
    m_dir = 0;
    SetCustomButtons(1);
#ifdef __mips__
    strcpy(m_title, title);
#else
    m_title[0] = 0;
    strncat(m_title, title, sizeof(m_title) - 1);           // vendor: no check
#endif
    m_layout = new QVBoxLayout(this);
    m_view = new MYListView(this);
    m_layout->addWidget(m_view);
    m_view->addColumn(tr("名称"), 20);
    m_view->addColumn(tr("大小"), 280);
    m_view->addColumn("", 40);
    m_view->addColumn("", 40);
    m_view->setAllColumnsShowFocus(TRUE);
    m_view->setVScrollBarMode(QScrollView::AlwaysOn);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setCurrentItem(m_view->firstChild());
    m_view->header()->hide();
    connect(m_view, SIGNAL(clicked( QListViewItem * )), this, SLOT(clickListViewItem( QListViewItem * )));
    connect(m_view, SIGNAL(returnPressed ( QListViewItem * )), this, SLOT(clickListViewItem( QListViewItem * )));
    init();
    showMaximized();
}

YccDirBrowse::~YccDirBrowse()
{
}

void YccDirBrowse::init()
{
    setCaption(YCC_GBK(m_title));
    if (!yccFR.createDirData())
        return;
    initListView();
}

void YccDirBrowse::initListView()
{
    QPixmap pix;
    QListViewItem *item = NULL;
    m_view->clear();
    if (m_top) {
        for (unsigned int i = 0; i < tdd.num; i++) {
            if (item == NULL)
                item = new QListViewItem(m_view);
            else
                item = new QListViewItem(m_view, item);
            if (tdd.sub[i].num != 1)
                YCC_LOAD(pix, "folder.png");
            else
                YCC_LOAD(pix, "txt.png");
            item->setPixmap(0, pix);
            item->setText(1, YCC_GBK(tdd.name[i]));
            item->setText(2, QString::number(tdd.sub[i].offset[0]));
            item->setText(3, QString::number(i));
        }
        if (m_back)
            m_back = FALSE;
        else
            m_view->setSelected(m_view->firstChild(), TRUE);
    } else {
        YCC_LOAD(pix, "txt.png");
        for (unsigned int i = 0; i < tdd.sub[m_dir].num; i++) {
            if (item == NULL)
                item = new QListViewItem(m_view);
            else
                item = new QListViewItem(m_view, item);
            item->setPixmap(0, pix);
            item->setText(1, YCC_GBK(tdd.sub[m_dir].name[i]));
            item->setText(2, QString::number(tdd.sub[m_dir].offset[i]));
            item->setText(3, QString::number(i));
        }
        m_view->setSelected(m_view->firstChild(), TRUE);
    }
    YCC_REPAINT_TITLE();
}

void YccDirBrowse::clickListViewItem(QListViewItem *item)
{
    if (!item)
        return;
    bool ok = TRUE;
    int file = item->text(2).toInt(&ok);
    int i = item->text(3).toInt(&ok);
    if (m_top)
        m_dir = i;
    if (m_top && tdd.sub[m_dir].num != 1) {
        m_top = FALSE;
        initListView();
    } else {
        startFileBrowse(file - 1, item->text(1));
    }
}

void YccDirBrowse::startFileBrowse(int index, QString title)
{
    YccFileBrowse dlg(index, this, title, FALSE, 1, FALSE);
    dlg.setName("zsdShowMain");
    dlg.exec(FALSE);
}

void YccDirBrowse::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape) {
        if (m_top) {
            close();
        } else {
            m_top = TRUE;
            m_back = TRUE;
            initListView();
            QListViewItemIterator it(m_view);
            it += m_dir;
            m_view->setCurrentItem(it.current());
            m_view->setSelected(it.current(), TRUE);
            YCC_REPAINT_TITLE();
        }
    } else {
        QDialog::keyPressEvent(e);
    }
}

QImage YccDirBrowse::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString name;
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (!m_top)
            name += state & QWSButton::MouseOver && state & QWSButton::Clicked ? "up_clk.png" : "up.png";
        else
            name += "up_gry.png";
        break;
    default:
        break;
    }
    return QImage(YCC_PIC(name));
}

void YccDirBrowse::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (!m_top) {
            m_top = TRUE;
            m_back = TRUE;
            initListView();
            QListViewItemIterator it(m_view);
            it += m_dir;
            m_view->setCurrentItem(it.current());
            m_view->setSelected(it.current(), TRUE);
        }
        YCC_REPAINT_TITLE();
        break;
    default:
        break;
    }
}
