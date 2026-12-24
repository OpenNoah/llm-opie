// The page for the line width: four lines to choose from.
#ifndef MYWIDTHVIEW_H
#define MYWIDTHVIEW_H

#include <qwidget.h>

class NMRadioButton;
class QButtonGroup;
class QPainter;

class MyWidthView : public QWidget
{
    Q_OBJECT
public:
    MyWidthView( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~MyWidthView();
    void initConfig( int index );

signals:
    void clicked( int index );

protected:
    void paintEvent( QPaintEvent *e );

public slots:
    void slotProcGroupClicked( int index );

private:
    void paintContent( QPainter &p );

    NMRadioButton *m_radio1;
    NMRadioButton *m_radio2;
    NMRadioButton *m_radio3;
    NMRadioButton *m_radio4;
    QButtonGroup *m_group;
};

#endif
