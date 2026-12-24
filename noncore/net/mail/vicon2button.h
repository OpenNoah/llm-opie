/*
 * VIcon2Button -- a button that is only a picture: one for the normal and one for the pressed
 * state (np1501, buttons of the file browser).
 */
#ifndef VICON2BUTTON_H
#define VICON2BUTTON_H

#include <qwidget.h>
#include <qstring.h>
#include <qpixmap.h>

class VIcon2Button : public QWidget
{
    Q_OBJECT

public:
    VIcon2Button( QString icon, QString iconOn, QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~VIcon2Button();

signals:
    void clicked();

protected:
    void paintEvent( QPaintEvent *e );
    void mousePressEvent( QMouseEvent *e );
    void mouseReleaseEvent( QMouseEvent *e );

private:
    bool     m_pressed;
    QPixmap *m_icon;
    QPixmap *m_iconOn;
};

#endif
