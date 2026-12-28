#include "msnotesheet.h"
#include "msscrollview.h"
#include "msbutton.h"
#include "msglobal.h"
#include <qfile.h>
#include <qpopupmenu.h>
#include <qregexp.h>
#include <iostream>

MSNoteSheet *MSNoteSheet::getNewSheet(QString file, QWidget *parent)
{
    MSNoteSheet *sheet = new MSNoteSheet(parent);
    sheet->m_strFile = file;
    sheet->showMaximized();
    QString path = tr(getNotePath(true) + sheet->m_strFile);
    if (QFile::exists(path))
        sheet->loadSheet(path);
    sheet->m_pView->setDrawArg(1, 0);
    return sheet;
}

MSNoteSheet::MSNoteSheet(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    if (parent)
        setFont(parent->font());
    m_pView = new MSScrollView(this);
    m_pView->setLineWidth(1);
    m_pBar = new QWidget(this);
    m_pBar->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
    QSize btnSize(45, 25);
    m_pHeightBtn = new MSButton(m_pBar);
    m_pHeightBtn->setText(tr("加长"));
    m_pHeightBtn->setFixedSize(btnSize);
    m_pSaveBtn = new MSButton(m_pBar);
    m_pSaveBtn->setText(tr("保存"));
    m_pSaveBtn->setFixedSize(btnSize);
    m_pSaveBtn->hide();
    m_pRedBtn = new MSButton(m_pBar);
    m_pRedBtn->setText(tr("红笔"));
    m_pRedBtn->setFixedSize(btnSize);
    m_pBlueBtn = new MSButton(m_pBar);
    m_pBlueBtn->setText(tr("蓝笔"));
    m_pBlueBtn->setFixedSize(btnSize);
    m_pEraserBtn = new MSButton(m_pBar);
    m_pEraserBtn->setText(tr("橡皮"));
    m_pEraserBtn->setFixedSize(btnSize);
    m_pClearBtn = new MSButton(m_pBar);
    m_pClearBtn->setText(tr("清空"));
    m_pClearBtn->setFixedSize(btnSize);
    QSize allSize(MSGlobal::ScreenWidth, MSGlobal::ScreenHeight - 25);
    QSize barSize(MSGlobal::ScreenWidth, 32);
    QSize viewSize(MSGlobal::ScreenWidth, MSGlobal::ScreenHeight - 83);
    setFixedSize(allSize);
    m_pView->setFixedSize(viewSize);
    m_pBar->setFixedSize(barSize);
    m_pBar->move(0, viewSize.height());
    m_pSaveBtn->move(barSize.width() - 32, 2);
    int n = 1;
    m_pHeightBtn->move(m_pSaveBtn->x() - (m_pSaveBtn->width() + 6) * n++, m_pSaveBtn->y());
    m_pClearBtn->move(m_pSaveBtn->x() - (m_pSaveBtn->width() + 6) * n++, m_pSaveBtn->y());
    m_pEraserBtn->move(m_pSaveBtn->x() - (m_pSaveBtn->width() + 6) * n++, m_pSaveBtn->y());
    m_pRedBtn->move(m_pSaveBtn->x() - (m_pSaveBtn->width() + 6) * n++, m_pSaveBtn->y());
    m_pBlueBtn->move(m_pSaveBtn->x() - (m_pSaveBtn->width() + 6) * n++, m_pSaveBtn->y());
    connect(m_pHeightBtn, SIGNAL(clicked()), this, SLOT(addHeight()));
    connect(m_pClearBtn, SIGNAL(clicked()), this, SLOT(onBtnClear()));
    connect(m_pEraserBtn, SIGNAL(clicked()), this, SLOT(onBtnEraser()));
    connect(m_pRedBtn, SIGNAL(clicked()), this, SLOT(onBtnPen()));
    connect(m_pBlueBtn, SIGNAL(clicked()), this, SLOT(onBtnPen()));
    connect(m_pView, SIGNAL(ArgChanged(int,int)), this, SLOT(onDrawArgChanged(int,int)));
    setCaption(tr("草稿"));
}

MSNoteSheet::~MSNoteSheet()
{
}

void MSNoteSheet::addHeight()
{
    if (!m_pView->increaseContentHeight(50))
        showMSG(this, tr("已经达到高度极值。"), 10);
}

void MSNoteSheet::loadSheetByName(QString name)
{
    QString path = tr(getNotePath(true) + name);
    if (QFile::exists(path)) {
        loadSheet(path);
        m_strFile = name;
    }
}

void MSNoteSheet::saveSheetByName(QString name)
{
    m_pView->saveContents(tr(getNotePath(true) + name), "PNG");
}

void MSNoteSheet::loadSheet(QString file)
{
    if (m_pView->loadPixmap(file)) {
        if (file.startsWith(tr(getNotePath(true))))
            file = file.replace(QRegExp(tr(getNotePath(true))), "");
        if (file.length() > 12)
            setCaption(tr("草稿--...") + file.right(12));
        else
            setCaption(tr("草稿--") + file);
        m_pView->viewport()->repaint(true);
    } else {
        qDebug("加载草稿失败:" + file);
    }
}

void MSNoteSheet::closeEvent(QCloseEvent *e)
{
    if (m_strFile != "")
        m_pView->saveContents(tr(getNotePath(true) + m_strFile), "PNG");
    QWidget::closeEvent(e);
}

void MSNoteSheet::onBtnClear()
{
    if (showMSG(this, tr("确定清空草稿内容？"), 1) == 0) {
        m_pView->increaseContentHeight(m_pView->viewport()->height() - m_pView->contentsHeight());
        m_pView->clear();
        m_pView->reloadArg();
    }
}

int MSNoteSheet::popupMenu(QString text1, QString text2, QString text3, QString text4)
{
    QPopupMenu *menu = new QPopupMenu(this);
    menu->setFont(font());
    menu->insertItem(text1, 0);
    menu->insertItem(text2, 1);
    menu->insertItem(text3, 2);
    if (text4 != "")
        menu->insertItem(text4, 3);
    int ret = menu->exec(QCursor::pos());
    delete menu;
    return ret;
}

void MSNoteSheet::newSheet()
{
    m_pView->increaseContentHeight(m_pView->viewport()->height() - m_pView->contentsHeight());
    m_pView->clear();
    m_pView->reloadArg();
    m_strFile = "";
}

void MSNoteSheet::onBtnPen()
{
    m_pView->setDrawArg(1, sender() == m_pRedBtn ? 2 : 0);
}

void MSNoteSheet::onBtnEraser()
{
    m_pView->setDrawArg(2, 1);
}

void MSNoteSheet::onDrawArgChanged(int tool, int width)
{
    m_pRedBtn->setEnabled(true);
    m_pBlueBtn->setEnabled(true);
    m_pEraserBtn->setEnabled(true);
    if (tool == 1) {
        if (width < 2)
            m_pBlueBtn->setEnabled(false);
        else
            m_pRedBtn->setEnabled(false);
    } else if (tool == 2) {
        m_pEraserBtn->setEnabled(false);
    }
}
