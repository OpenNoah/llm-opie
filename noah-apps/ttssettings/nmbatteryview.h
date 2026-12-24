// The speed page: a slider from slow to fast.
#ifndef NMBATTERYVIEW_H
#define NMBATTERYVIEW_H

#include <qwidget.h>

class QPainter;
class QSlider;

class NMBatteryView : public QWidget
{
    Q_OBJECT
public:
    NMBatteryView( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~NMBatteryView();
    int value();
    void setValue( int value );

protected:
    void paintEvent( QPaintEvent *e );

private slots:
    void showBattery();
    void updateStatus();

private:
    void initialize();
    void paintContent( QPainter &p );

    QSlider *m_slider;
};

#endif
