#ifndef NSSOVERLAPBUTTON_H
#define NSSOVERLAPBUTTON_H

#include <qlist.h>
#include <qpixmap.h>
#include <qregion.h>
#include <qwidget.h>

// One of several pictures that cover each other, the one with the focus moves up.
class NSSOverlapButton : public QWidget
{
    Q_OBJECT
public:
    NSSOverlapButton( const QPixmap &pm, QWidget *parent = 0, const char *name = 0, uint flags = 0 );
    ~NSSOverlapButton();

    void setId( int id ) { m_id = id; }
    void setRegion( const QRegion &region ) { m_region = region; }
    void setRaise( int raise ) { m_raise = raise; }

signals:
    void clicked( int );
    void enter( int );

protected:
    virtual void paintEvent( QPaintEvent *e );
    virtual void mousePressEvent( QMouseEvent *e );
    virtual void mouseMoveEvent( QMouseEvent *e );
    virtual void mouseReleaseEvent( QMouseEvent *e );
    virtual void keyReleaseEvent( QKeyEvent *e );
    virtual void focusInEvent( QFocusEvent *e );
    virtual void focusOutEvent( QFocusEvent *e );

private:
    void clearBrother();
    void paintBrother();
    QList<QWidget> getBrothers( QWidget *widget );

    QPixmap m_pixmap;
    int     m_id;
    QRegion m_region;
    int     m_raise;
};

#endif
