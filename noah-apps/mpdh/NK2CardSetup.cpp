#include <iostream>
#include <stdlib.h>
#include <qbuttongroup.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qradiobutton.h>
#include <qpe/qpeapplication.h>
#include "NK2Card.h"
#include "NK2CardSetup.h"
void NK2CardSetup::leftSetFocus(int id)
{
    m_kinds->find(id)->setFocus();
    m_kinds->setButton(id);
}

void NK2CardSetup::rightSetFocus(int id)
{
    m_numbers->find(id)->setFocus();
    m_numbers->setButton(id);
}

NK2CardSetup::~NK2CardSetup()
{
}

void NK2CardSetup::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        SaveSetup();
        break;
    }
}


NK2CardSetup::NK2CardSetup(QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    clearWFlags(WStyle_Minimize);
    qt_vendor_reserved = TRUE;
    setName("NK2CardSetup");
    SetCustomButtons(1);
    m_grid = new QGridLayout(this, 2, 2, 0, 0);
    m_grid->setAlignment(AlignTop);
    m_grid->addRowSpacing(0, 30);
    m_label = new QLabel(tr("名片类别显示："), this);
    m_label->setAlignment(AlignCenter);
    m_grid->addWidget(m_label, 0, 0);
    m_label = new QLabel(tr("第一显示号码："), this);
    m_label->setAlignment(AlignCenter);
    m_grid->addWidget(m_label, 0, 1);

    m_kinds = new QButtonGroup(this);
    m_kinds->setFrameShape(QFrame::NoFrame);
    m_layout = new QVBoxLayout(m_kinds, 0, 0);
    m_layout->setAlignment(AlignTop);
    for (int i = 0; i < CARD_KINDS; i++) {
        m_radio = new QRadioButton(qApp->translate(CARD_TABLE, cardKinds[i]), m_kinds);
        m_kinds->insert(m_radio);
        m_layout->addWidget(m_radio);
    }
    m_grid->addWidget(m_kinds, 1, 0, AlignHCenter);

    m_numbers = new QButtonGroup(this);
    m_numbers->setFrameShape(QFrame::NoFrame);
    m_layout = new QVBoxLayout(m_numbers, 0, 0);
    m_layout->setAlignment(AlignTop);
    for (int j = 0; j < CARD_NUMBERS; j++) {
        m_radio = new QRadioButton(qApp->translate(CARD_TABLE, cardNumbers[j]), m_numbers);
        m_numbers->insert(m_radio);
        m_layout->addWidget(m_radio);
    }
    m_grid->addWidget(m_numbers, 1, 1, AlignHCenter);

    m_kinds->find(i_SaveType)->setFocus();
    m_kinds->setButton(i_SaveType);
    m_numbers->setButton(i_SaveSetup);
    connect(m_kinds, SIGNAL(clicked(int )), this, SLOT(leftSetFocus(int )));
    connect(m_numbers, SIGNAL(clicked(int )), this, SLOT(rightSetFocus(int )));
}

QString NK2CardSetup::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("保存");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void NK2CardSetup::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    if (e->key() == Key_Return)
        SaveSetup();
    QDialog::keyPressEvent(e);
}

void NK2CardSetup::SaveSetup()
{
    i_SaveType = m_kinds->id(m_kinds->selected());
    i_SaveSetup = m_numbers->id(m_numbers->selected());
    close();
    emit NK2CardSetupOK(i_SaveType, i_SaveSetup);
}

#define ICON(name) (QString(getenv("OPIEDIR")) + "/pics/np1000/pimimages/titleicon/" + name)

QImage NK2CardSetup::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QImage image;
    bool pressed = (state & 1) && (state & 2);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        image = QImage(pressed ? ICON("save_clk.png") : ICON("save.png"));
        break;
    }
    return image;
}
