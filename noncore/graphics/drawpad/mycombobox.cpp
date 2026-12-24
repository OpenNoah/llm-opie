#include "mycombobox.h"

#include "mybutton.h"

#include <iostream>

#include <qlabel.h>

MyComboBox::MyComboBox(QWidget* parent)
    : QComboBox(parent)
{
    m_pFrame = new QLabel(this);
    m_pFrame->setBackgroundMode(PaletteBase);
    m_pFrame->installEventFilter(this);
    m_pFrame->setFrameStyle(QFrame::Panel | QFrame::Plain);
    m_pFrame->setLineWidth(1);
    QPalette framePal(m_pFrame->palette());
    framePal.setColor(QColorGroup::Foreground, QColor(43, 76, 166));
    m_pFrame->setPalette(framePal);

    m_pText = new QLabel(this);
    m_pText->installEventFilter(this);
    m_pText->setAlignment(AlignLeft);
    if (hasFocus()) {
        QPalette pal;
        pal.setColor(QColorGroup::Foreground, QColor(255, 255, 255));
        pal.setColor(QColorGroup::Background, QColor(115, 173, 239));
        m_pText->setPalette(pal);
    } else {
        QPalette pal;
        pal.setColor(QColorGroup::Foreground, QColor(0, 0, 0));
        pal.setColor(QColorGroup::Background, QColor(255, 255, 255));
        m_pText->setPalette(pal);
    }

    m_pButton = new MyButton("down0", "down1", QString::null, "", this);
    m_pButton->setFocusPolicy(NoFocus);
    connect(m_pButton, SIGNAL(clicked()), this, SLOT(openList()));
    connect(this, SIGNAL(activated(int)), this, SLOT(dispText(int)));
}

MyComboBox::~MyComboBox()
{
    if (m_pButton)
        delete m_pButton;
    m_pButton = 0;
    if (m_pFrame)
        delete m_pFrame;
    m_pFrame = 0;
    if (m_pText)
        delete m_pText;
    m_pText = 0;
}

void MyComboBox::resizeEvent(QResizeEvent*)
{
    int w = width();
    int h = height();
    m_pFrame->setGeometry(0, 0, w, h);
    m_pText->setGeometry(2, 2, w - 25, h - 4);
    m_pButton->setGeometry(w - 18, 2, 16, h - 4);
}

void MyComboBox::dispText(int index)
{
    setCurrentItem(index);
}

void MyComboBox::openList()
{
    popup();
}

void MyComboBox::setCurrentItem(int index)
{
    m_pText->setText(text(index));
    QComboBox::setCurrentItem(index);
}

bool MyComboBox::eventFilter(QObject* o, QEvent* e)
{
    if (e->type() == QEvent::MouseButtonPress) {
        if (o == m_pFrame || o == m_pText) {
            popup();
            return true;
        } else
            return QComboBox::eventFilter(o, e);
    }
    return QComboBox::eventFilter(o, e);
}

void MyComboBox::focusInEvent(QFocusEvent*)
{
    QPalette pal;
    pal.setColor(QColorGroup::Foreground, QColor(255, 255, 255));
    pal.setColor(QColorGroup::Background, QColor(115, 173, 239));
    m_pText->setPalette(pal);
}

void MyComboBox::focusOutEvent(QFocusEvent*)
{
    QPalette pal;
    pal.setColor(QColorGroup::Foreground, QColor(0, 0, 0));
    pal.setColor(QColorGroup::Background, QColor(255, 255, 255));
    m_pText->setPalette(pal);
}

void MyComboBox::keyPressEvent(QKeyEvent* e)
{
    if (e) {
        if (e->key() == Key_Enter || e->key() == Key_Return)
            popup();
        QComboBox::keyPressEvent(e);
    }
}
