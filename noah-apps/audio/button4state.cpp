#include "button4state.h"

#include <qpainter.h>
#include "button3state.h"

button4State::button4State(QWidget *parent, const char *name, WFlags f)
    : QLabel(parent, name, f), firstImage(""), firstClickedImage(""), secondImage(""), secondClickedImage("")
{
    first = true;
}

void button4State::setImage(const QString &a, const QString &b, const QString &aClicked, const QString &bClicked)
{
    firstImage = QImage(QString(PICTURES) + a);
    secondImage = QImage(QString(PICTURES) + b);
    if (!aClicked.isEmpty())
        firstClickedImage = QImage(QString(PICTURES) + aClicked);
    if (!bClicked.isEmpty())
        secondClickedImage = QImage(QString(PICTURES) + bClicked);
}

button4State::~button4State()
{
}

void button4State::mousePressEvent(QMouseEvent *)
{
    if (first && !firstClickedImage.isNull()) {
        QPainter p(this);
        p.drawImage(0, 0, firstClickedImage);
    }
    if (!first && !secondClickedImage.isNull()) {
        QPainter p(this);
        p.drawImage(0, 0, secondClickedImage);
    }
    emit pressed();
}

void button4State::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    if (first)
        p.drawImage(0, 0, firstImage);
    else
        p.drawImage(0, 0, secondImage);
}

void button4State::mouseReleaseEvent(QMouseEvent *)
{
    first = first != true;
    repaint();
    emit released();
}

void button4State::reset(bool on)
{
    first = on;
    repaint();
}
