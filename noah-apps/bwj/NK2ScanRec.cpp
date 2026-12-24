#include <stdlib.h>
#include <qimage.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qpe/qpeapplication.h>
#include "NK2ScanRec.h"
#include "petextview.h"

NK2ScanRec::NK2ScanRec(const QStringList &data, QWidget *parent, const char *name, bool modal, WFlags f,
                       bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    clearWFlags(WStyle_Minimize);
    setName("NK2ScanRec");
    qt_vendor_reserved = TRUE;
    m_text = formatData2ScanText(data);
    SetCustomButtons(3);
    m_view = new PETextView(m_text, "", 0, 284, 284, this);
    m_layout = new QVBoxLayout(this, 0, 0);
    m_layout->setAlignment(AlignTop);
    m_layout->addWidget(m_view);
    m_view->setFocus();
}

NK2ScanRec::~NK2ScanRec()
{
}

QString NK2ScanRec::formatData2ScanText(const QStringList &data)
{
    QString s("");
    if (!data[0].isEmpty())
        s = s + tr("日期: ") + data[0] + '\n';
    if (!data[1].isEmpty())
        s = s + tr("主题: ") + data[1] + '\n';
    if (!data[2].isEmpty())
        s = s + tr("内容: ") + data[2];
    return s;
}

void NK2ScanRec::toNK2NewRec()
{
    close();
    emit NK2ScanRecKey(New);
}

void NK2ScanRec::toNK2AmendRec()
{
    close();
    emit NK2ScanRecKey(Amend);
}

void NK2ScanRec::toNK2DelRec()
{
    QMessageBox box(tr("删除"), tr("要删除记录吗？"), QMessageBox::Warning, QMessageBox::Yes,
                    QMessageBox::No | QMessageBox::Default | QMessageBox::Escape, 0, this);
    box.setButtonText(QMessageBox::Yes, tr("是"));
    box.setButtonText(QMessageBox::No, tr("否"));
    if (box.exec() == QMessageBox::Yes) {
        close();
        emit NK2ScanRecKey(Delete);
    }
}

void NK2ScanRec::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        toNK2DelRec();
        break;
    case WindowDecorationInterface::ExtraB:
        toNK2AmendRec();
        break;
    case WindowDecorationInterface::ExtraC:
        toNK2NewRec();
        break;
    }
}

QString NK2ScanRec::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("删除");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("修改");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("添加");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

#define ICON(name) (QString(getenv("OPIEDIR")) + "/pics/np1000/pimimages/titleicon/" + name)

QImage NK2ScanRec::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QImage image;
    bool pressed = (state & 1) && (state & 2);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        image = QImage(pressed ? ICON("delete_clk.png") : ICON("delete.png"));
        break;
    case WindowDecorationInterface::ExtraB:
        image = QImage(pressed ? ICON("edit_clk.png") : ICON("edit.png"));
        break;
    case WindowDecorationInterface::ExtraC:
        image = QImage(pressed ? ICON("add_clk.png") : ICON("add.png"));
        break;
    }
    return image;
}
