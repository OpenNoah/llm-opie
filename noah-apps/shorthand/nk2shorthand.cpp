#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include "nk2shorthand.h"

#include <iostream>
#include <unistd.h>
#include <qdatetime.h>
#include <qdir.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qimage.h>
#include <qlayout.h>
#include <qlistview.h>
#include <qmessagebox.h>
#include "nk2shorthandbrower.h"
#include "nk2shorthandedit.h"

void NK2ShortHand::editFile()
{
    QListViewItem *item = m_pListView->selectedItem();
#ifndef __mips__
    if (!item)
        return;                 // the vendor's program does not check it
#endif
    QString name = item->text(0);
    NK2ShortHandEdit *edit = new NK2ShortHandEdit(name, this, "newHamdEdit");
    connect(edit, SIGNAL( addFile( QString &) ), this, SLOT( addFile( QString &) ));
    edit->exec(false);
    if (edit)
        delete edit;
}

NK2ShortHand::~NK2ShortHand()
{
    if (m_pBrower) {
        delete m_pBrower;
        m_pBrower = 0;
    }
}

void NK2ShortHand::initFileList()
{
    QString path("/mnt/UsrDisk/工具/");
    QString filter = QString("*") + ".shd";
    QDir dir(tr(path));
    if (!dir.exists()) {
        dir.mkdir(tr(path));
        dir.mkdir(tr(path + "/速记秘书/"));
    }
    QDir fileDir(tr(path + "/速记秘书/"));
    if (!fileDir.exists())
        fileDir.mkdir(tr(path + "/速记秘书/"));
    QDir::setCurrent(tr(path + "/速记秘书/"));
    if (!fileDir.isReadable()) {
        qWarning("------NK2ShortHand::initFileList()------Path:: %s .", dir.absPath().latin1());
        std::cout << "------NK2ShortHand::initFileList()------dir is not Readable!!!" << std::endl;
    } else {
        const QFileInfoList *list = fileDir.entryInfoList(filter, QDir::Files | QDir::Hidden, QDir::Time);
        if (list) {
            QFileInfoListIterator it(*list);
            QFileInfo *info;
            while ((info = it.current())) {
                QListViewItem *item = new QListViewItem(m_pListView);
                QString name = info->fileName();
                QDate date = info->lastModified().date();
                QString dateText = QString::number(date.year()) + "-" + ("0" + QString::number(date.month())).right(2)
                                   + "-" + ("0" + QString::number(date.day())).right(2);
                QTime time = info->lastModified().time();
                item->setText(0, name);
                item->setText(1, dateText);
                item->setText(2, time.toString());
                ++it;
            }
        } else
            qWarning("------NK2ShortHand::initFileList()------No find map files!!!");
    }
}

void NK2ShortHand::initUI()
{
    NOAH_VIEW_SCALED(this)
    m_pListView = new QListView(this, "file list");
    m_pListView->setVScrollBarMode(QScrollView::AlwaysOn);
    m_pListView->addColumn(tr("名称"), 146);
    m_pListView->addColumn(tr("日期"), 80);
    m_pListView->addColumn(tr("时间"), 70);
    m_pListView->setAllColumnsShowFocus(TRUE);
    m_pListView->setShowSortIndicator(TRUE);
    initFileList();
    m_pListView->setCurrentItem(m_pListView->firstChild());
    m_pBrower = 0;
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->addWidget(m_pListView);
    layout->setResizeMode(QLayout::FreeResize);
    connect(m_pListView, SIGNAL( clicked( QListViewItem * ) ), this, SLOT( browerFile(QListViewItem *) ));
    connect(m_pListView, SIGNAL( returnPressed(QListViewItem *) ), this, SLOT( browerFile(QListViewItem *) ));
    showMaximized();
    setSizePolicy(QSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed));
}

void NK2ShortHand::ButtonClicked(WindowDecorationInterface::Button b)
{
    bool empty = isEmptyList();
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (!empty)
            deleteFile();
        break;
    case WindowDecorationInterface::ExtraB:
        if (!empty)
            editFile();
        break;
    case WindowDecorationInterface::ExtraC:
        newFile();
        break;
    }
}

NK2ShortHand::NK2ShortHand(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    setCaption(tr("速记秘书"));
    setName("sjhelp");
    clearWFlags(WStyle_Minimize);
    setWFlags(WStyle_ContextHelp);
    setFont(QFont("noah", 16));
    SetCustomButtons(3);
    initUI();
}

QString NK2ShortHand::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("删除");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("编辑");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("新建");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void NK2ShortHand::newFile()
{
    NK2ShortHandEdit *edit = new NK2ShortHandEdit(this, "newHamdEdit");
    connect(edit, SIGNAL( addFile( QString &) ), this, SLOT( addFile( QString &) ));
    edit->exec(false);
    if (edit)
        delete edit;
}

void NK2ShortHand::browerFile(QListViewItem *item)
{
    if (!item)
        return;
    QString name = item->text(0);
    m_pBrower = new NK2ShortHandBrower(name, this);
    m_pBrower->exec(false);
    int command = m_pBrower->getCommand();
    if (m_pBrower)
        delete m_pBrower;
    m_pBrower = 0;
    switch (command) {
    case 0:
        std::cout << "====handbrower close=====" << std::endl;
        break;
    case 1:
        editFile();
        break;
    case 2:
        deleteFile();
        break;
    default:
        std::cout << "=====abnormal close====" << std::endl;
        break;
    }
}

QImage NK2ShortHand::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path(PicPath);
    bool empty = isEmptyList();
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (!empty)
            path += QString((state & 1) && (state & 2) ? "delf_CLK.png" : "delf.png");
        else
            path += QString("delf_GRY.png");
        break;
    case WindowDecorationInterface::ExtraB:
        if (!empty)
            path += QString((state & 1) && (state & 2) ? "editf_CLK.png" : "editf.png");
        else
            path += QString("editf_GRY.png");
        break;
    case WindowDecorationInterface::ExtraC:
        path += QString((state & 1) && (state & 2) ? "newf_CLK.png" : "newf.png");
        break;
    }
    return QImage(path);
}

bool NK2ShortHand::isEmptyList() const
{
    return m_pListView->firstChild() == 0;
}

void NK2ShortHand::deleteFile()
{
    QListViewItem *item = m_pListView->selectedItem();
    if (!item)
        return;
    QString name = item->text(0);
    QString text = tr("是否要删除该文件?");
    QMessageBox box(tr("删除"), text, QMessageBox::Information, QMessageBox::Yes, QMessageBox::No, 0, this);
    box.setButtonText(QMessageBox::Yes, tr("是"));
    box.setButtonText(QMessageBox::No, tr("否"));
    if (box.exec() == QMessageBox::Yes) {
        if (item->nextSibling()) {
            m_pListView->setCurrentItem(item->nextSibling());
            m_pListView->ensureItemVisible(item->nextSibling());
        } else if (m_pListView->firstChild()) {
            m_pListView->setCurrentItem(m_pListView->firstChild());
            m_pListView->ensureItemVisible(m_pListView->firstChild());
        }
        m_pListView->takeItem(item);
        if (!QFile::remove(name))
            qWarning("----NK2Recorder::deletefileBtn():remove file fail!!----");
#ifndef NOAH_NO_SYNC
        sync();
#endif
    }
}

void NK2ShortHand::addFile(QString &fileName)
{
    QListViewItem *first = m_pListView->firstChild();
#ifdef NOAH_HOST_PORT           // a file saved again has its line already
    QListViewItem *item = m_pListView->firstChild();
    while (item && item->text(0) != fileName)
        item = item->nextSibling();
    if (!item)
        item = new QListViewItem(m_pListView);
#else
    QListViewItem *item = new QListViewItem(m_pListView);
#endif
    QFileInfo info(fileName);
    QString name = info.fileName();
    QDate date = info.lastModified().date();
    QString dateText = QString::number(date.year()) + "-" + ("0" + QString::number(date.month())).right(2) + "-"
                       + ("0" + QString::number(date.day())).right(2);
    QTime time = info.lastModified().time();
    item->setText(0, name);
    item->setText(1, dateText);
    item->setText(2, time.toString());
    m_pListView->setCurrentItem(item);
    m_pListView->ensureItemVisible(item);
}

void NK2ShortHand::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    if (e->key() == Key_Escape)
        close();
    else
        QWidget::keyPressEvent(e);
}
