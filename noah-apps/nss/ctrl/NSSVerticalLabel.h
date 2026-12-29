#ifndef NSSVERTICALLABEL_H
#define NSSVERTICALLABEL_H

#include <qcolor.h>
#include <qlabel.h>

// A vertical line.
class NSSVerticalLabel : public QLabel
{
    Q_OBJECT
public:
    NSSVerticalLabel( QWidget *parent, const char *name = 0 );
    ~NSSVerticalLabel();

    void setLineColor( const QColor &color );

signals:
    void clicked();

protected:
    virtual void drawContents( QPainter *p );

private:
    QColor m_color;
};

#endif
