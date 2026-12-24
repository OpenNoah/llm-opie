// The battery page: a picture of the charge, twice a second.
#ifndef NMBATTERYVIEW_H
#define NMBATTERYVIEW_H

#include <qwidget.h>

class QPainter;
class QTimer;

class NMBatteryView : public QWidget
{
    Q_OBJECT
public:
    NMBatteryView( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~NMBatteryView();
    void setLevel( int level );

protected:
    void paintEvent( QPaintEvent *e );

private slots:
    void showBattery();
    void updateStatus();

private:
    void paintContent( QPainter &p );

    int m_value;                // only set by setLevel()
    int m_level;                // 0 to 4, 5 = no battery
    QTimer *m_timer;
    int m_charging;             // on USB
};

#endif
