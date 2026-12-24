// The speech settings: a page for the voice and one for the speed.
// RE: the vendor made this from the power settings and kept the names.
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
    void goScreenSet();         // the voice page
    void goShutdownSet();       // not used
    void goBatterySat();        // the speed page
    void procCancel();
    void procOK();
    void procApply();

private:
    void initialize();
    void initConfig();
    void applyAllChanged();

    NMRadiosView *m_roles;
    NMBatteryView *m_speedView;
    QWidgetStack *m_stack;
    NMTapButton *m_roleTab;
    NMTapButton *m_speedTab;
    NMPushButton *m_apply;
    NMPushButton *m_ok;
    NMPushButton *m_cancel;
    int m_speed;                // 0..10
    int m_role;                 // 0 woman, 1 man
};

#endif
