#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include "nk2shorthandbrower.h"

#include <iostream>
#include <qimage.h>
#include <qlayout.h>
#include <qpe/global.h>
#include "nk2shorthandedit.h"
#include "nk2shorthandtextview.h"

void NK2ShortHandBrower::deletefile()
{
    m_command = 2;
    close();
}

void NK2ShortHandBrower::initUI()
{
    NOAH_VIEW_SCALED(this)
    m_command = 0;
    m_pTextView = new NK2ShortHandTextView(m_fileName, this, "text brower");
    m_pTextView->setReadOnly(true);
    m_pTextView->setFocus();
    m_pStatus = new NK2ShortHandStatus(false, this);
    connect(m_pTextView, SIGNAL( sendPageInfoSignal(char,char) ), m_pStatus, SLOT( setPageInfo(char,char) ));
    m_pStatus->setPageInfo(m_pTextView->getCurPage(), m_pTextView->getPageNum());
    m_pLayout = new QVBoxLayout(this);
    m_pLayout->addWidget(m_pTextView);
    m_pLayout->addWidget(m_pStatus);
    m_pLayout->setResizeMode(QLayout::FreeResize);
    showMaximized();
    setFixedSize(320, 214);
    setSizePolicy(QSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed));
}

void NK2ShortHandBrower::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        deletefile();
        break;
    case WindowDecorationInterface::ExtraB:
        editfile();
        break;
    }
}

QImage NK2ShortHandBrower::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path(PicPath);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        path += QString((state & 1) && (state & 2) ? "delf_CLK.png" : "delf.png");
        break;
    case WindowDecorationInterface::ExtraB:
        path += QString((state & 1) && (state & 2) ? "editf_CLK.png" : "editf.png");
        break;
    }
    return QImage(path);
}

int NK2ShortHandBrower::getCommand() const
{
    return m_command;
}

QString NK2ShortHandBrower::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("删除");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("编辑");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void NK2ShortHandBrower::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_D:
        deletefile();
        break;
    case Key_E:
        editfile();
        break;
    default:
        QDialog::keyPressEvent(e);
        break;
    }
}

NK2ShortHandBrower::~NK2ShortHandBrower()
{
    if (m_pStatus)
        delete m_pStatus;
    m_pStatus = 0;
    if (m_pTextView)
        delete m_pTextView;
    m_pTextView = 0;
    if (m_pLayout)
        delete m_pLayout;
    m_pLayout = 0;
}

NK2ShortHandBrower::NK2ShortHandBrower(QString &fileName, QWidget *parent, const char *name)
    : NMQDialog(parent, name, true), m_fileName(fileName)
{
    setFont(QFont("times", 16));
    setCaption(tr("浏览--") + fileName.left(fileName.length() - 4));
    qt_vendor_reserved = TRUE;
    setName("viewhelp");
    setWFlags(WStyle_ContextHelp);
    clearWFlags(WStyle_Minimize);
    Global::hideInputMethod();
    SetCustomButtons(2);
    initUI();
}

void NK2ShortHandBrower::editfile()
{
    m_command = 1;
    close();
}
