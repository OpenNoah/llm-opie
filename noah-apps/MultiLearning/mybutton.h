// MyButton: a button of three pictures (normal, pressed, disabled).

#ifndef MYBUTTON_H
#define MYBUTTON_H

#include <qbutton.h>
#include <qimage.h>
#include <qstring.h>

class MyButton : public QButton
{
public:
    MyButton(const QString &normal, const QString &pressed, const QString &disabled,
             QWidget *parent = 0, const char *name = 0);

protected:
    void drawButton(QPainter *p);

private:
    QImage m_normal;
    QImage m_pressed;
    QImage m_disabled;
    QString m_text;                 // RE: never used
};

#endif
