// A button of pictures.
#ifndef MYBUTTON_H
#define MYBUTTON_H

#include <qpixmap.h>
#include <qpushbutton.h>

class MyButton : public QPushButton
{
public:
    MyButton( const QString &normal, const QString &down, const QString &disabled, const QString &text, QWidget *parent = 0, const char *name = 0 );

protected:
    void drawButton( QPainter *p );

private:
    QPixmap m_normal;
    QPixmap m_disabled;
    QPixmap m_down;
    QString m_text;
};

#endif
