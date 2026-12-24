/*
 * ctselcname.cpp: ctSelCName (see ctselcname.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <qfont.h>
#include <qimage.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qpe/resource.h>
#include "ctpublic.h"
#include "ctselcnametbl.h"
#include "ctselcname.h"

ctSelCName::ctSelCName(QWidget *parent, const char *name, bool modal, WFlags f)
    : NMQDialog(parent, name, modal, f, TRUE)
{
    NOAH_VIEW_SCALED(this)
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("课程选择"));
    clearWFlags(WStyle_Minimize);
    setFont(QFont("noah", 12));
    setFixedSize(320, 214);
    QPixmap pixmap = ctLoadPixmap("coursegbg.png");
    setBackgroundPixmap(pixmap);
    QImage image = Resource::loadImage("np1000/CourseTable/btnbg");
    QPixmap button;
    button.convertFromImage(image.smoothScale(54, 26));

    m_pTable = new ctSelCNameTbl(this);
    m_pOk = new QPushButton(tr("确认"), this);
    m_pCancel = new QPushButton(tr("取消"), this);
    m_pOk->setFixedSize(54, 26);
    m_pOk->setBackgroundPixmap(button);
    m_pCancel->setFixedSize(54, 26);
    m_pCancel->setBackgroundPixmap(button);
    m_pOk->setFocusPolicy(NoFocus);
    m_pCancel->setFocusPolicy(NoFocus);

    m_pButtonLayout = new QHBoxLayout();
    m_pButtonLayout->setAlignment(AlignRight);
    m_pButtonLayout->addWidget(m_pOk);
    m_pButtonLayout->addSpacing(20);
    m_pButtonLayout->addWidget(m_pCancel);
    m_pLayout = new QVBoxLayout(this, 3, 0);
    m_pLayout->setMargin(8);
    m_pLayout->addWidget(m_pTable);
    m_pLayout->addSpacing(3);
    m_pLayout->addLayout(m_pButtonLayout);

    connect(m_pOk, SIGNAL(clicked()), this, SLOT(procClickOK()));
    connect(m_pCancel, SIGNAL(clicked()), this, SLOT(procClickEsc()));
    connect(m_pTable, SIGNAL(tblKeyPress(INT32 )), this, SLOT(procTblKeyPress(INT32 )));
    m_pTable->setFocus();
}

ctSelCName::~ctSelCName()
{
    if (m_pButtonLayout)
        delete m_pButtonLayout;
}

void ctSelCName::setSelected(const QString &course)
{
    m_pTable->setSelected(course);
}

void ctSelCName::procClickOK()
{
    QString course = m_pTable->text(m_pTable->currentRow(), m_pTable->currentColumn());
    close();
    emit ctSelCNameRet(course);
}

void ctSelCName::procClickEsc()
{
    close();
    emit ctSelCNameRet("");
}

void ctSelCName::procTblKeyPress(INT32 key)
{
    switch (key) {
    case Key_Enter:
        procClickOK();
        // no break (vendor bug): after the course an empty one is sent, too
    case Key_Escape:
        procClickEsc();
        break;
    }
}
