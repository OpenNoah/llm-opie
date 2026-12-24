// A directory of the data file. Reconstructed from the vendor's binary.
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <iostream>
#include <stdio.h>
#include <qapplication.h>
#include <qheader.h>
#include <qlayout.h>
#include <qlistview.h>
#include "formdirview.h"
#include "dir.h"
#include "driver.h"
#include "formpictureview.h"
#include "formtextview.h"
#include "formview.h"

// The vendor's slip: modal is not passed on.
NK2FormDirView::NK2FormDirView(NK2Driver *driver, NK2Dir *dir, QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, true, f, hasTaskBar)
{
    NOAH_VIEW_SCALED(this)
    m_driver = driver;
    m_dir = dir;
    setCaption(tr("公式学习"));
    clearWFlags(WStyle_Minimize);
    qApp->installEventFilter(this);
    SetCustomButtons(0);
    qt_vendor_reserved = true;
    initUI();
}

NK2FormDirView::~NK2FormDirView()
{
    m_open = false;
    delete m_item;
    m_item = 0;
    delete m_list;
    m_list = 0;
    m_driver->leaveCurrDir();
}

void NK2FormDirView::initUI()
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    m_list = new QListView(this);
    m_list->setSorting(-1);
#line 112 "formdirview.cpp"     // the vendor's line number goes into the binary
    CHECK_PTR(m_list);
    layout->addWidget(m_list);
    m_list->addColumn(tr("文件夹名称"), 300);
    m_list->setAllColumnsShowFocus(true);
    m_list->setHScrollBarMode(QScrollView::AlwaysOff);
    m_list->setVScrollBarMode(QScrollView::AlwaysOn);
    m_item = 0;
    int sum = m_dir->getCurrDirItemSum();
    m_data = m_driver->getDirData();
    QString str;
    for (int i = 0; i < sum; i++) {
        m_item = new QListViewItem(m_list);
        str = " " + QString::number(sum - i) + "." + m_data->at(sum - i - 1);
        m_item->setText(0, tr(str.latin1()));
        m_item->setText(2, QString::number(sum - i));
    }
    connect(m_list, SIGNAL(clicked( QListViewItem * )), this, SLOT(loadDir()));
    m_list->setCurrentItem(m_list->firstChild());
    m_list->header()->hide();
    m_open = false;
}

void NK2FormDirView::ButtonClicked(WindowDecorationInterface::Button)
{
}

void NK2FormDirView::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Enter && !m_open)
        loadDir();
    else
        QDialog::keyPressEvent(e);
}

void NK2FormDirView::loadDir()
{
    QListViewItem *item = m_list->currentItem();
    int index = item->text(2).toInt();
    dealFormulaDir(index - 1);
}

void NK2FormDirView::dealFormulaDir(int index)
{
    m_dir = m_driver->getCurrDir();
    m_dir->setSelectCurrIndex(index);
    int mark = m_dir->getNextDirMarker();
    printf("NK2FormDirView::mark : %d\n", mark);
    switch (mark) {
    case 0: {
        int addr = m_dir->getNextDirAddr();
        m_driver->enterIntoNewDir(addr);
        m_dir = m_driver->getCurrDir();
        NK2FormDirView *w = new NK2FormDirView(m_driver, m_dir, this, "mainWindow", true, 0);
        w->showMaximized();
        w->exec(false);
        delete w;
        break;
    }
    case 1: {
        m_open = true;
        NK2FormView *w = new NK2FormView(m_driver, m_dir, this, "mainWindow", true, 0);
        w->showMaximized();
        w->exec(false);
        delete w;
        m_open = false;
        break;
    }
    case 2: {
        m_open = true;
        NK2FormPictureView *w = new NK2FormPictureView(m_driver, m_dir, this, "mainWindow", true, 0);
        w->showMaximized();
        w->exec(false);
        delete w;
        m_open = false;
        break;
    }
    case 3: {
        m_open = true;
        NK2FormTextView *w = new NK2FormTextView(m_driver, m_dir, this, "mainWindow", true, 0);
        w->showMaximized();
        w->exec(false);
        delete w;
        m_open = false;
        break;
    }
    }
}
