// A button of the panel, painted by itself.

#include <qlayout.h>
#include <qpushbutton.h>

#include "dmsgeometry.h"
#include "dmspanelpushbutton.h"
#include "mylabel.h"

void DMSPanelPushbutton::initUI()
{
    QHBoxLayout *layout = new QHBoxLayout(this);
    MyLabel *label = new MyLabel(this);
    label->setBackgroundColor(Qt::yellow);
    label->setFixedWidth(10);
    label->setFixedHeight(20);
    layout->addWidget(label);
    m_156 = new QPushButton(this);
    m_156->setToggleButton(true);
    m_156->setFocusPolicy(QWidget::NoFocus);
    m_156->setFixedHeight(24);
    layout->addWidget(m_156);
    setFixedHeight(26);
}

DMSPanelPushbutton::~DMSPanelPushbutton()
{
}

DMSPanelPushbutton::DMSPanelPushbutton(QWidget *parent, const char *name, WFlags wFlags)
    : QWidget(parent, name)
{
    m_160 = 0;
    m_164 = 0;
    QFont font2(font());
    font2.setPointSize(12);
    setFont(font2);
    clearWFlags(WStyle_Title);
    initUI();
    m_168 = true;
}

void DMSPanelPushbutton::mouseMoveEvent(QMouseEvent *e)
{
    if (!e || !m_168)
        return;
    QWidget::mouseMoveEvent(e);
    move(e->globalPos().x() - m_160 + x(), e->globalPos().y() - m_164 + y());
    int n = e->globalPos().x();
    m_164 = e->globalPos().y();
    m_160 = n;
}

void DMSPanelPushbutton::mousePressEvent(QMouseEvent *e)
{
    if (!e || !m_168)
        return;
    QWidget::mousePressEvent(e);
    int n = e->globalPos().x();
    m_164 = e->globalPos().y();
    m_160 = n;
}

// The width is reckoned with 6 pixels for a letter and 12 for a Chinese character.
void DMSPanelPushbutton::setButtonText(QString str)
{
    int n = 0;
    int len = str.length();
    for (int i = 0; i < len; i++) {
        ushort c = str.at(i).unicode();
        if (c == 0)
            break;
        if (c < 128)
            n++;
        else
            n += 2;
    }
    m_156->setText(str);
    m_156->setFixedWidth(n * 6 + 12);
    setFixedWidth(n * 6 + 22);
}
