// yccButton: a push button made of pictures, with a text (GBK in the QString) over them.

#ifndef YCCBUTTON_H
#define YCCBUTTON_H

#include <qpushbutton.h>
#include <qpixmap.h>
#include <qstring.h>

class QTextCodec;

class yccButton : public QPushButton
{
    Q_OBJECT
public:
    yccButton(QPixmap &normal, QPixmap &pressed, QString text, QWidget *parent = 0, const char *name = 0);
    yccButton(QPixmap &normal, QPixmap &pressed, QPixmap &disabled, QString text, QWidget *parent = 0, const char *name = 0);
    ~yccButton();

    void setAnotherPixmap(QPixmap &normal, QPixmap &pressed);

    QPixmap m_normal;               // +176
    QPixmap m_pressed;              // +192
    QPixmap m_disabled;             // +208

protected:
    void drawButton(QPainter *p);

private:
    QString m_text;                 // +224
    QTextCodec *m_codec;            // +228
};

#endif
