#ifndef NSSEXOUTLINE_H
#define NSSEXOUTLINE_H

#include <qlist.h>
#include <qpixmap.h>
#include <qstring.h>
#include <qwidget.h>

// A head line that shows and hides the widgets below it.
class NSSEXOutline : public QWidget
{
    Q_OBJECT
public:
    NSSEXOutline( const QPixmap &back, const QPixmap &icon, const QPixmap &open, const QPixmap &close, QWidget *parent );
    ~NSSEXOutline();

    void setTitle( const QString &title );
    void addChildWidget( QWidget *widget );
    void removeChildWidget( QWidget *widget );
    void setOpen( bool on );
    bool isOpen() const;
    void setId( int id ) { m_id = id; }

signals:
    void clicked( int );

protected:
    void reserved();
    virtual void paintEvent( QPaintEvent *e );
    virtual void resizeEvent( QResizeEvent *e );
    virtual void mousePressEvent( QMouseEvent *e );

private:
    bool           m_bOpen;
    QPixmap        m_open;
    QPixmap        m_close;
    QString        m_title;
    QPixmap        m_back;
    QPixmap        m_icon;
    QList<QWidget> m_children;
    int            m_id;
};

#endif
