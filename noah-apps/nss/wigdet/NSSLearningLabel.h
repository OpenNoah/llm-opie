#ifndef NSSLEARNINGLABEL_H
#define NSSLEARNINGLABEL_H

#include <iostream>
#include <qcolor.h>
#include <qpixmap.h>
#include "mycdqlabel.h"

// A label with a picture and a line around or below the text.
class NSSLearningLabel : public MyCDQLabel
{
    Q_OBJECT
public:
    enum Line { NOLINE, RECTANGLE, TITLE, UNDERLINE };

    NSSLearningLabel( QWidget *parent = 0, const char *name = 0 );
    ~NSSLearningLabel();

    void setImage( QString name );
    QPixmap getImage();
    void setLabelColor( const QColor &color );
    void setLine( int line );
    void adjust();

signals:
    void clicked();

protected:
    virtual void mouseReleaseEvent( QMouseEvent *e );
    virtual void drawContents( QPainter *p );

private:
    QColor  m_color;
    int     m_line;
    QString m_reserved;
    QPixmap m_image;
};

#endif
