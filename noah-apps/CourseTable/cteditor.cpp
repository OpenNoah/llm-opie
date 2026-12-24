/*
 * cteditor.cpp: ctEditor (see cteditor.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <qimage.h>
#include <qlabel.h>
#include <qpixmap.h>
#include <qlineedit.h>
#include <nmpushbutton.h>
#include <qpe/global.h>
#include <qpe/resource.h>
#include "ctpublic.h"
#include "cteditor.h"

ctEditor::ctEditor(const QString &text, QWidget *parent, const char *name, bool modal, WFlags f)
    : NMQDialog(parent, name, modal, WStyle_Customize, TRUE), m_text(text)
{
    NOAH_VIEW_SCALED(this)
    setCaption(tr("自定义"));
    QImage image = Resource::loadImage("np1000/CourseTable/popupbg");
    QPixmap pixmap;
    pixmap.convertFromImage(image.smoothScale(206, 120));
    setBackgroundPixmap(pixmap);

    m_pLabel = new QLabel(this);
    m_pLabel->setGeometry(0, 8, 200, 24);
    m_pLabel->setBackgroundPixmap(*m_pLabel->parentWidget()->backgroundPixmap());
    m_pLabel->setBackgroundOrigin(ParentOrigin);
    m_pLabel->setAlignment(AlignCenter);
    m_pLabel->setTextFormat(RichText);
    QString title = QString("<font color=\"#%1\"><b>%2</b></font>").arg(QString("FFFFFF")).arg(tr("自定义"));
    m_pLabel->setText(title);

    m_pEdit = new QLineEdit(m_text, this);
    m_pEdit->setFrame(FALSE);
    m_pEdit->setGeometry(13, 38, 172, 23);
    m_pEdit->setDefInputMethods(0x381b, 8);
    m_pEdit->setMaxLength(6);
    m_pEdit->selectAll();

    m_pOk = new NMPushButton(tr("确定"), this, 0, 0);
    m_pOk->setGeometry(35, 75, 55, 24);
    m_pOk->setFocusPolicy(NoFocus);
    m_pCancel = new NMPushButton(tr("取消"), this, 0, 0);
    m_pCancel->setFocusPolicy(NoFocus);
    m_pCancel->setGeometry(115, 75, 55, 24);

    connect(m_pEdit, SIGNAL(returnPressed()), this, SLOT(procLineEditReturn()));
    connect(m_pOk, SIGNAL(clicked()), this, SLOT(procLineEditReturn()));
    connect(m_pCancel, SIGNAL(clicked()), this, SLOT(procLineEditEsc()));
    m_pEdit->setFocus();
}

ctEditor::~ctEditor()
{
}

void ctEditor::setText(const QString &text)
{
    m_pEdit->setText(text);
}

void ctEditor::selectAll()
{
    m_pEdit->selectAll();
}

void ctEditor::procLineEditReturn()
{
    Global::hideInputMethod();
    close();
    emit editOK(m_pEdit->text());
}

void ctEditor::procLineEditEsc()
{
    Global::hideInputMethod();
    close();
    emit editOK("");
}
