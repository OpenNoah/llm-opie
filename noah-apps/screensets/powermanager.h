// The screen settings: contrast and backlight, and the background picture.
// RE: made from the power settings, with the old name of the class.
#ifndef POWERMANAGER_H
#define POWERMANAGER_H

#include <qframe.h>

class NMImageSets;
class NMLedSets;
class NMPushButton;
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
    void keyReleaseEvent( QKeyEvent *e );
    bool eventFilter( QObject *o, QEvent *e );

private slots:
    void goLedSets();
    void goDesktopBgSets();
    void goThemeSets();         // empty
    void procCancel();
    void procOK();
    void procApply();

private:
    void initialize();

    NMLedSets *m_ledSets;
    NMImageSets *m_imageSets;
    QWidgetStack *m_stack;
    NMTapButton *m_ledTab;
    NMTapButton *m_bgTab;
    NMPushButton *m_apply;
    NMPushButton *m_ok;
    NMPushButton *m_cancel;
};

#endif
