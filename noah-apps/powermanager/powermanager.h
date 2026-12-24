// The power settings: when the screen goes off, when the device goes off, the battery.
#ifndef POWERMANAGER_H
#define POWERMANAGER_H

#include <qframe.h>

class NMBatteryView;
class NMPushButton;
class NMRadiosView;
class NMTapButton;
class QWidgetStack;

class PowerManager : public QFrame
{
    Q_OBJECT
public:
    static QString appName() { return QString::fromLatin1( "PowerManager" ); }
    PowerManager( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );

protected:
    void paintEvent( QPaintEvent *e );
    bool eventFilter( QObject *o, QEvent *e );

private slots:
    void goScreenSet();         // the screen page
    void goShutdownSet();       // the switch-off page
    void goBatterySat();        // the battery page
    void procCancel();
    void procOK();
    void procApply();

private:
    void initialize();
    void initConfig();
    void applyAllChanged();

    NMRadiosView *m_screen;
    NMRadiosView *m_shutdown;
    NMBatteryView *m_battery;
    QWidgetStack *m_stack;
    NMTapButton *m_screenTab;
    NMTapButton *m_shutdownTab;
    NMTapButton *m_batteryTab;
    NMPushButton *m_apply;
    NMPushButton *m_ok;
    NMPushButton *m_cancel;
};

#endif
