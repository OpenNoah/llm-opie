// The buttons at the bottom of the dialogs.
#ifndef BOTTOMZONE_H
#define BOTTOMZONE_H

#include <qwidget.h>

class NMPushButton;

enum { ButtonApply, ButtonOk, ButtonCancel };

class BottomZone : public QWidget
{
    Q_OBJECT
public:
    BottomZone( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~BottomZone();

signals:
    void clicked( int button );

public slots:
    void slotProcApplyClicked();
    void slotProcConfirmClicked();
    void slotProcCancelClicked();

private:
    NMPushButton *m_apply;
    NMPushButton *m_ok;
    NMPushButton *m_cancel;
};

#endif
