// A day: today and the day chosen are marked.
#ifndef MYLABEL_H
#define MYLABEL_H

#include <qlabel.h>

class MyLabel : public QLabel
{
    Q_OBJECT
public:
    MyLabel( QWidget *parent = 0, const char *name = 0 );
    void drawSpecial( bool focus );
    void drawUsual();

protected:
    void paintEvent( QPaintEvent *e );

private:
    bool m_special;
    bool m_focus;
};

#endif
