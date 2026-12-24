// The window that puts the device back to the factory settings.
#ifndef ORGSETTINGS_H
#define ORGSETTINGS_H

#include <nmqwidget.h>

class NMPushButton;

class OrgSettings : public NMQWidget
{
    Q_OBJECT
public:
    OrgSettings( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~OrgSettings();

protected:
    bool eventFilter( QObject *o, QEvent *e );
    void paintEvent( QPaintEvent *e );

public slots:
    void clickedOk();

private slots:
    void resetNp1000();

private:
    void execOneCmd( const char *command );

    NMPushButton *m_ok;
    NMPushButton *m_cancel;
    bool m_busy;
    bool m_rebooting;
};

#endif
