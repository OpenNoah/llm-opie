#include <qlayout.h>
#include <qpalette.h>
#include "mybutton.h"
#include "mycombobox.h"

MyComboBox::MyComboBox(QWidget *parent, const char *name)
    : QLabel(parent, name)
{
    setFrameStyle(QFrame::Box | QFrame::Plain);
    setLineWidth(1);
    setFocusPolicy(StrongFocus);
    QPalette pal(palette());
    pal.setColor(QColorGroup::Foreground, QColor(167, 172, 176));
    pal.setColor(QColorGroup::Background, QColor(221, 225, 230));
    setPalette(pal);
    m_button = new MyButton(this);
    m_button->setFixedSize(15, 16);
    m_button->setFocusPolicy(NoFocus);
    m_button->setFlat(true);
    m_text = new QLabel(this);
    m_text->setFixedHeight(18);
    m_text->installEventFilter(this);
    pal.setColor(QColorGroup::Foreground, Qt::black);
    m_text->setPalette(pal);
    m_layout = new QHBoxLayout(this, 3, 0);
    m_layout->addWidget(m_text);
    m_layout->addWidget(m_button);
    m_layout->setResizeMode(QLayout::FreeResize);
    connect(m_button, SIGNAL(clicked()), this, SLOT(carryOutBut()));
}

void MyComboBox::keyPressEvent(QKeyEvent *e)
{
    if (e) {
        if (e->key() == Key_Return || e->key() == Key_Enter)
            carryOutBut();
        else
            QWidget::keyPressEvent(e);
    }
}

MyComboBox::~MyComboBox()
{
    delete m_layout;
    m_layout = 0;
    delete m_text;
    m_text = 0;
    delete m_button;
    m_button = 0;
}

void MyComboBox::setBackgroundPixmap(const QPixmap &pixmap)
{
    QWidget::setBackgroundPixmap(pixmap);
    m_text->setBackgroundPixmap(pixmap);
}

void MyComboBox::mouseReleaseEvent(QMouseEvent *)
{
    qDebug("line width %d", lineWidth());
    carryOutBut();
}

void MyComboBox::carryOutBut()
{
    emit sigDispList();
}

bool MyComboBox::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::MouseButtonRelease) {
        mouseReleaseEvent((QMouseEvent *)e);
        return true;
    }
    return QLabel::eventFilter(o, e);
}

void MyComboBox::setText(const QString &text)
{
    m_text->setText(text);
}

void MyComboBox::focusInEvent(QFocusEvent *)
{
    setLineWidth(2);
}

void MyComboBox::focusOutEvent(QFocusEvent *)
{
    setLineWidth(1);
}
