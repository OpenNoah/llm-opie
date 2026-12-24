// button3state.h: button3State, a button with pictures for normal, pressed and disabled.
// audio has another version with QImage; the order of the slots in memory is not the same.
#ifndef ACSYNC_BUTTON3STATE_H
#define ACSYNC_BUTTON3STATE_H

#include <qlabel.h>
#include <qpixmap.h>

class button3State : public QLabel
{
    Q_OBJECT
public:
    button3State( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~button3State();

    void setPixmap( const char *normal, const char *pressed = 0, const char *disabled = 0 );
    void setPixmap( const QString &normal, const QString &pressed, const QString &disabled );
    void setPixmap( const QPixmap &normal, const QPixmap &pressed, const QPixmap &disabled );
    void setEnable( bool on );
    bool isEnabled();

signals:
    void pressed();
    void released();

protected:
    void mousePressEvent( QMouseEvent * );
    void mouseReleaseEvent( QMouseEvent * );
    void paintEvent( QPaintEvent * );

private:
    bool m_enabled;
    QPixmap m_normal;
    QPixmap m_pressed;
    QPixmap m_disabled;
};

#endif
