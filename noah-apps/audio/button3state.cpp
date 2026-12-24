#include "button3state.h"

#include <qpainter.h>

button3State::button3State(QWidget *parent, const char *name, WFlags f)
    : QLabel(parent, name, f), normalImage(""), clickedImage(""), grayImage("")
{
    enabled = true;
}

button3State::~button3State()
{
}

void button3State::setImage(const QString &normal, const QString &clicked, const QString &gray)
{
    normalImage = QImage(QString(PICTURES) + normal);
    if (!clicked.isEmpty())
        clickedImage = QImage(QString(PICTURES) + clicked);
    if (!gray.isEmpty())
        grayImage = QImage(QString(PICTURES) + gray);
}

void button3State::mouseReleaseEvent(QMouseEvent *)
{
    if (!enabled)
        return;
    if (!normalImage.isNull()) {
        QPainter p(this);
        p.drawImage(0, 0, normalImage);
    }
    emit released();
}

void button3State::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    if (!enabled && !grayImage.isNull())
        p.drawImage(0, 0, grayImage);
    else
        p.drawImage(0, 0, normalImage);
}

void button3State::setEnabled(bool on)
{
    enabled = on;
    repaint();
}

void button3State::mousePressEvent(QMouseEvent *)
{
    if (!enabled)
        return;
    if (!clickedImage.isNull()) {
        QPainter p(this);
        p.drawImage(0, 0, clickedImage);
    }
    emit pressed();
}

// not called
bool button3State::isEnabled()
{
    return enabled;
}
