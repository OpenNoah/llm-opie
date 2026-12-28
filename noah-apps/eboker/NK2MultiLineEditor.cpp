#include <stdlib.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qmultilineedit.h>
#include "NK2MultiLineEditor.h"

NK2MultiLineEditor::NK2MultiLineEditor(const QString &text, QWidget *parent, const char *name, bool modal,
                                       WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    qt_vendor_reserved = TRUE;
    clearWFlags(WStyle_ContextHelp | WStyle_Minimize);
    setFont(QFont("times", 16));
    SetCustomButtons(1);
    m_edit = new QMultiLineEdit(this);
    m_edit->setMaxLength(300);
    m_edit->setFrameStyle(QFrame::NoFrame);
    m_edit->setWordWrap(QMultiLineEdit::WidgetWidth);
    m_edit->setWrapPolicy(QMultiLineEdit::Anywhere);
    m_edit->setText(text);
    m_edit->setEdited(FALSE);
    m_edit->setDefInputMethods(0x381f, 8);
    m_layout = new QVBoxLayout(this);
    m_layout->addWidget(m_edit);
}

void NK2MultiLineEditor::closeEvent(QCloseEvent *e)
{
    if (m_edit->edited()) {
        QMessageBox box(tr("提示"), tr("记录已更改,是否保存?"), QMessageBox::Information, QMessageBox::Yes,
                        QMessageBox::No, QMessageBox::Cancel | QMessageBox::Default | QMessageBox::Escape, this);
        box.setButtonText(QMessageBox::Yes, tr("是"));
        box.setButtonText(QMessageBox::No, tr("否"));
        box.setButtonText(QMessageBox::Cancel, tr("取消"));
        switch (box.exec()) {
        case QMessageBox::Yes:
            e->accept();
            setResult(Accepted);
            break;
        case QMessageBox::No:
            e->accept();
            setResult(Rejected);
            break;
        default:
            e->ignore();
            break;
        }
    } else {
        e->accept();
        setResult(Rejected);
    }
}

QString NK2MultiLineEditor::GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const
{
    QString path = QString(getenv("OPIEDIR")) + "/pics/np1000/bokepic/";
    bool pressed = (state & 1) && (state & 2);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        path += pressed ? "save_clk.png" : "save.png";
        break;
    }
    return path;
}

QString NK2MultiLineEditor::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("确定");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

NK2MultiLineEditor::~NK2MultiLineEditor()
{
}

QString NK2MultiLineEditor::text() const
{
    return m_edit->text();
}

void NK2MultiLineEditor::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    if (e->key() == Key_Escape)
        close();
    else
        QDialog::keyPressEvent(e);
}

void NK2MultiLineEditor::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        accept();
        break;
    }
}
