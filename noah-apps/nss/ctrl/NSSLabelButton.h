#ifndef NSSLABELBUTTON_H
#define NSSLABELBUTTON_H

#include <qregion.h>
#include "NSSPushButton.h"

// A round button with a number of four digits, each at a place of its own.
class NSSLabelButton : public NSSPushButton
{
    Q_OBJECT
public:
    NSSLabelButton( const QPixmap &normal, const QPixmap &hit, QWidget *parent = 0, const char *name = 0 );
    NSSLabelButton( QWidget *parent = 0, const char *name = 0, WFlags flags = 0 );
    ~NSSLabelButton();

    void setNumberRects( const QRect &r0, const QRect &r1, const QRect &r2, const QRect &r3 );
    void setNumber( int number );
    void setHitRegion( const QRegion &region );

protected:
    virtual void paintEvent( QPaintEvent *e );
    virtual bool hitButton( const QPoint &pos ) const;

private:
    QRegion m_region;
    QRect   m_rects[4];
    int     m_number;
};

#endif
