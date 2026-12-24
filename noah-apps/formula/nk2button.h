#ifndef NK2BUTTON_H
#define NK2BUTTON_H

#include <qpixmap.h>
#include <qpushbutton.h>
#include <qstring.h>

class QTextCodec;

// A button with two pictures and a text.
class NK2Button : public QPushButton
{
    Q_OBJECT
public:
    NK2Button(QPixmap &normal, QPixmap &pressed, QString text, QWidget *parent = 0, const char *name = 0);
    ~NK2Button();

signals:
    void clicked();

protected:
    void drawButton(QPainter *p);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);

private:
    QPixmap m_normal;
    QPixmap m_pressed;
    QString m_text;
    QTextCodec *m_codec;
};

#endif
