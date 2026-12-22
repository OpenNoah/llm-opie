/*
 * mybutton.h: MyButton, a 19x19 picture button (184 bytes; no Q_OBJECT).
 * Nothing in the library uses it.
 */
#ifndef MYBUTTON_H
#define MYBUTTON_H

#include <qbutton.h>
#include <qimage.h>

class MyButton : public QButton
{
public:
    MyButton(const QString &normal, const QString &down, const QString &disabled,
             QWidget *parent = 0, const char *name = 0);
protected:
    virtual void drawButton(QPainter *p);
private:
    QImage m_normal;                /* +0xac */
    QImage m_down;                  /* +0xb0 */
    QImage m_disabled;              /* +0xb4 */
};

#endif
