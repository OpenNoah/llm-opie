#ifndef NSSLINELABEL_H
#define NSSLINELABEL_H

#include <iostream>
#include "mycdqlabel.h"

// Where a line begins or ends.
struct NSSLinePoint
{
    NSSLinePoint()
    {
        id = "";
        name = "";
        x = -1;
        y = -1;
    }

    QString id;
    QString name;
    double  x;
    double  y;
};

// One of the texts that are joined by lines.
class NSSLineLabel : public MyCDQLabel
{
    Q_OBJECT
public:
    NSSLineLabel( int type, QWidget *parent, const char *name = 0 );
    ~NSSLineLabel();

    void setLabelPoint( int x, int y );
    void setLabelId( QString id );
    QString getLabelId();
    void setLabelName( QString name );
    QString getLabelName();
    void setTextColor( const QColor &color );
    NSSLinePoint getPoint() { return m_point; }

signals:
    void clicked();

protected:
    virtual void mouseReleaseEvent( QMouseEvent *e );

private:
    NSSLinePoint m_point;
};

#endif
