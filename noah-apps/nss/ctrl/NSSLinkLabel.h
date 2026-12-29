#ifndef NSSLINKLABEL_H
#define NSSLINKLABEL_H

#include <qsize.h>
#include <qstring.h>
#include <qwidget.h>

// A line of text that brings another widget of the same scroll view to the top.
class NSSLinkLabel : public QWidget
{
public:
    NSSLinkLabel( QWidget *parent );
    ~NSSLinkLabel();

    void setText( const QString &text, QWidget *target );
    virtual QSize sizeHint() const;

protected:
    virtual void paintEvent( QPaintEvent *e );
    virtual void mousePressEvent( QMouseEvent *e );

private:
    void gotoMove();

    QWidget *m_pTarget;
    QString  m_text;
    QSize    m_reserved;
};

#endif
