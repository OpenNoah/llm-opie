#include <stdlib.h>
#include <qimage.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qpe/qpeapplication.h>
#include "NK2Card.h"
#include "NK2CardScanRec.h"
#include "petextview.h"
NK2CardScanRec::~NK2CardScanRec()
{
}


NK2CardScanRec::NK2CardScanRec(const QStringList &data, QWidget *parent, const char *name, bool modal, WFlags f,
                               bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    clearWFlags(WStyle_Minimize);
    setName("NK2CardScanRec");
    qt_vendor_reserved = TRUE;
    m_picture = data[9];
    m_text = formatData2ScanText(data);
    SetCustomButtons(3);
    creatTextView();
    m_view->setText(m_text, m_picture, 4, 210, 284);
    m_layout = new QVBoxLayout(this, 0, 0);
    m_layout->setAlignment(AlignTop);
    m_layout->addWidget(m_view);
    m_view->setFocus();
}

void NK2CardScanRec::creatTextView()
{
    m_view = new PETextView(m_text, m_picture, 0, 284, 284, this);
}

void NK2CardScanRec::toNK2CardNewRec()
{
    close();
    emit NK2CardScanRecKey(New);
}

void NK2CardScanRec::toNK2CardAmendRec()
{
    close();
    emit NK2CardScanRecKey(Amend);
}

void NK2CardScanRec::toCardDelRec()
{
    QMessageBox box(tr("删除"), tr("要删除记录吗？"), QMessageBox::Warning, QMessageBox::Yes, QMessageBox::No, 0, this);
    box.setButtonText(QMessageBox::Yes, tr("是"));
    box.setButtonText(QMessageBox::No, tr("否"));
    if (box.exec() == QMessageBox::Yes) {
        close();
        emit NK2CardScanRecKey(Delete);
    }
}

// All fields that are not empty, but not the picture.
QString NK2CardScanRec::formatData2ScanText(const QStringList &data)
{
    QString s("");
    for (int i = 0; i < CARD_FIELDS; i++) {
        if (!data[i].isEmpty() && i != 9)
        s = s + qApp->translate(CARD_TABLE, cardFields[i]) + ": " + data[i] + '\n';
    }
    s = s.remove(s.length() - 1, 1);
    return s;
}

void NK2CardScanRec::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        toCardDelRec();
        break;
    case WindowDecorationInterface::ExtraB:
        toNK2CardAmendRec();
        break;
    case WindowDecorationInterface::ExtraC:
        toNK2CardNewRec();
        break;
    }
}

QString NK2CardScanRec::GetButtonTip(WindowDecorationInterface::Button b)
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

QImage NK2CardScanRec::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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
