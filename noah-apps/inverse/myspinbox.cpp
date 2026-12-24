#include <qlineedit.h>
#include "myspinbox.h"
#include "mybutton.h"

MySpinBox::MySpinBox(int minValue, int maxValue, int step, QWidget *parent)
    : QSpinBox(minValue, maxValue, step, parent)
{
    setFixedHeight(26);
    setWrapping(true);
    setFrameStyle(QFrame::NoFrame);
    upButton()->hide();
    downButton()->hide();
    m_up = new MyButton("right.png", "right_clk.png", QString::null, "", this);
    m_up->setFocusPolicy(NoFocus);
    m_down = new MyButton("left.png", "left_clk.png", QString::null, "", this);
    m_down->setFocusPolicy(NoFocus);
    m_edit = editor();
    m_edit->setAlignment(AlignCenter);
    m_edit->setInputMethodEnable(false);
    m_edit->setFrame(true);
    QPalette pal(m_edit->palette());
    pal.setColor(QColorGroup::Light, QColor(167, 172, 176));
    pal.setColor(QColorGroup::Midlight, QColor(167, 172, 176));
    pal.setColor(QColorGroup::Dark, QColor(167, 172, 176));
    pal.setColor(QColorGroup::Mid, QColor(167, 172, 176));
    pal.setColor(QColorGroup::Shadow, QColor(167, 172, 176));
    pal.setColor(QColorGroup::Base, QColor(221, 225, 230));
    pal.setColor(QColorGroup::Text, QColor(Qt::black));
    m_edit->setPalette(pal);
    connect(m_up, SIGNAL(clicked()), this, SLOT(enableFocus()));
    connect(m_up, SIGNAL(clicked()), this, SLOT(stepUp()));
    connect(m_down, SIGNAL(clicked()), this, SLOT(enableFocus()));
    connect(m_down, SIGNAL(clicked()), this, SLOT(stepDown()));
}

MySpinBox::~MySpinBox()
{
    delete m_up;
    m_up = 0;
    delete m_down;
    m_down = 0;
    delete m_edit;
    m_edit = 0;
}

void MySpinBox::keyPressEvent(QKeyEvent *e)
{
    if (e) {
        if (e->key() == Key_Enter)
            updateDisplay();
        QWidget::keyPressEvent(e);
    }
}

void MySpinBox::textChanged()
{
    updateDisplay();
}

void MySpinBox::focusOutEvent(QFocusEvent *)
{
    updateDisplay();
}

void MySpinBox::resizeEvent(QResizeEvent *)
{
    int w = width();
    int h = height();
    m_up->setGeometry(w - 25, 0, 25, 26);
    m_down->setGeometry(0, 0, 25, 26);
    m_edit->setGeometry(27, 0, w - 54, h);
}

void MySpinBox::enableFocus()
{
    setFocus();
}
