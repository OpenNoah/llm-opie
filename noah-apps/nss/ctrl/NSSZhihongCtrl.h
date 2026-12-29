#ifndef NSSZHIHONGCTRL_H
#define NSSZHIHONGCTRL_H

#include <qbrush.h>
#include <qcolor.h>
#include <qpen.h>
#include <qpixmap.h>
#include <qpoint.h>
#include <qpointarray.h>
#include "mynmqtextview.h"

class QTimer;

// A page of a book: turning, marking and drawing on it.
class NSSZhihongCtrl : public MyNMQTextView
{
    Q_OBJECT
public:
    enum { TURN, SELECT, HIGHLIGHT, PENCIL, ERASER };       // m_states

    NSSZhihongCtrl( QWidget *parent, const char *name = 0 );
    NSSZhihongCtrl( const QString &text, const QString &context, QWidget *parent, const char *name = 0 );
    ~NSSZhihongCtrl();

    void setStates( int states );
    int states() const { return m_states; }
    void setPencilPixmap( const QPixmap &pm );
    QPixmap getPencilPixmap() const { return m_pencil; }

public slots:
    virtual void resizeContents( int w, int h );

signals:
    void clickedType( int );
    void Scroll( int, int );
    void clickedDouble();
    void contentsizechange( int, int );

protected:
    virtual void drawContentsOffset( QPainter *p, int ox, int oy, int cx, int cy, int cw, int ch );
    virtual void viewportResizeEvent( QResizeEvent *e );
    virtual void viewportMousePressEvent( QMouseEvent *e );
    virtual void viewportMouseMoveEvent( QMouseEvent *e );
    virtual void viewportMouseReleaseEvent( QMouseEvent *e );
    virtual void viewportMouseDoubleClickEvent( QMouseEvent *e );

private slots:
    void doubletimeout();

private:
    void reserved1();
    void reserved2();
    QPointArray getRect( const QPoint &from, const QPoint &to, int width );

    int     m_states;
    QPoint  m_start;
    QPoint  m_end;
    QPoint  m_old;
    bool    m_bDrawing;
    QColor  m_color;
    QPixmap m_saved;            // what is drawn, without the line that is pulled just now
    QPixmap m_pencil;           // what is drawn
    QPen    m_pen;              // the highlighter
    QBrush  m_brush;
    bool    m_bClick;
    QPen    m_linePen;          // the pencil
    QTimer *m_pTimer;
    bool    m_bDouble;          // the pen was held down
    QPixmap m_buffer;
};

#endif
