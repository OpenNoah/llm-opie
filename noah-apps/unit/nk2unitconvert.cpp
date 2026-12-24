// The window of 单位换算 (unit). Reconstructed from the vendor's binary.
#include <iostream>
#include <qaccel.h>
#include <qfont.h>
#include <qimage.h>
#include <qpixmap.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "nk2unitconvert.h"
#include "nk2unitwidget.h"

int m_itemno;           // the kind of unit on the screen

NK2BigLabel::NK2BigLabel(QWidget *parent, const char *name, WFlags f)
    : QLabel(parent, name, f)
{
    setFocusPolicy(NoFocus);
}

void NK2BigLabel::mousePressEvent(QMouseEvent *e)
{
    if (e->button() & LeftButton)
        emit my_mousePressEvent(e->x(), e->y());
}

NK2unitConvert::NK2unitConvert(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQMainWindow(parent, name, f, hasTaskBar)
{
    qApp->installEventFilter(this);
    setCaption(tr("单位换算"));
    setFont(QFont("times", 8));
    m_itemno = 0;
    m_label = new NK2BigLabel(this);
    m_label->setGeometry(0, 0, 320, 20);
    setMyLabelBackground();
    m_widget = new NK2unitWidget(m_itemno, this);
    m_widget->setGeometry(0, 20, 320, 196);
    SetCustomButtons(true);
    SetTitleVisible(true);
    clearWFlags(WStyle_Minimize);
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Escape), this, SLOT(pressQuitWindow()));
    connect(m_label, SIGNAL(my_mousePressEvent(int,int)), this, SLOT(setLabelDifferentPicture(int,int)));
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    Global::hideInputMethod();
}

NK2unitConvert::~NK2unitConvert()
{
}

void NK2unitConvert::paintEvent(QPaintEvent *e)
{
    setFixedSize(320, 240);
    QMainWindow::paintEvent(e);
}

// The vendor's slip: setLabelDifferentPicture does nothing for the kind that is already
// in m_itemno, so the arrow keys change the kind but not the screen.
void NK2unitConvert::keyPressEvent(QKeyEvent *e)
{
    int pos[9] = { 5, 45, 85, 125, 165, 205, 245, 285, 320 };
    if (e->key() == Key_Left) {
        if (m_itemno != 0)
            m_itemno--;
        else
            m_itemno = 7;
        setLabelDifferentPicture(pos[m_itemno] + 2, 0);
    }
    if (e->key() == Key_Right) {
        if (m_itemno == 7)
            m_itemno = 0;
        else
            m_itemno++;
        setLabelDifferentPicture(pos[m_itemno] + 2, 0);
    }
    QWidget::keyPressEvent(e);
}

void NK2unitConvert::pressQuitWindow()
{
    close();
}

void NK2unitConvert::setLabelDifferentPicture(int x, int)
{
    int pos[9] = { 5, 45, 85, 125, 165, 205, 245, 285, 320 };
    int i;
    for (i = 0; i < 8; i++) {
        if (x < pos[i + 1])
            break;
    }
    if (m_itemno == i)
        return;
    m_itemno = i;
    if (m_widget)
        delete m_widget;
    m_widget = 0;
    m_widget = new NK2unitWidget(m_itemno, this);
    m_widget->setGeometry(0, 20, 320, 196);
    setMyLabelBackground();
    m_widget->show();
}

void NK2unitConvert::setMyLabelBackground()
{
    switch (m_itemno) {
    case 0:
        m_label->setBackgroundPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/btl_button/pic_unit_length.png"));
        break;
    case 1:
        m_label->setBackgroundPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/btl_button/pic_unit_area.png"));
        break;
    case 2:
        m_label->setBackgroundPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/btl_button/pic_unit_volumn.png"));
        break;
    case 3:
        m_label->setBackgroundPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/btl_button/pic_unit_weight.png"));
        break;
    case 4:
        m_label->setBackgroundPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/btl_button/pic_unit_power.png"));
        break;
    case 5:
        m_label->setBackgroundPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/btl_button/pic_unit_temperate.png"));
        break;
    case 6:
        m_label->setBackgroundPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/btl_button/pic_unit_pressure.png"));
        break;
    case 7:
        m_label->setBackgroundPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/btl_button/pic_unit_energy.png"));
        break;
    default:
        m_label->setBackgroundPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/btl_button/pic_unit_length.png"));
        break;
    }
}

int NK2unitConvert::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 39;
}

int NK2unitConvert::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

QImage NK2unitConvert::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QImage image;
    switch (b) {
    case WindowDecorationInterface::ExtraA: {
        bool pressed = (state & 1) && (state & 2);
        if (pressed)
            image = QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/btl_button/" + "pic_to_f1clean_btn.png");
        else
            image = QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/btl_button/" + "pic_to_f1clean2_btn.png");
        break;
    }
    }
    return image;
}
 
void NK2unitConvert::ButtonClicked(WindowDecorationInterface::Button b)
{
    if (b == WindowDecorationInterface::ExtraA)
        m_widget->dealDigitBtnGrp(14);
}
