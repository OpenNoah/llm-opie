// The page for the colour: a palette of 4 x 5.
#ifndef MYCOLORVIEW_H
#define MYCOLORVIEW_H

#include <qcolor.h>
#include <qwidget.h>

class QPainter;

class MyColorView : public QWidget
{
    Q_OBJECT
public:
    MyColorView( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~MyColorView();
    void initConfig( int index );

signals:
    void clicked( int index );

protected:
    void paintEvent( QPaintEvent *e );
    void mouseReleaseEvent( QMouseEvent *e );
    void keyPressEvent( QKeyEvent *e );

private:
    void paintContent( QPainter &p );

    int m_index;
};

extern QColor colorArray[20];

#endif
