// The settings of the handwriting input: a page each for time, line width and colour.
#ifndef HANDWRITINGSETTING_H
#define HANDWRITINGSETTING_H

#include <qframe.h>

class MyColorView;
class MyWidthView;
class NMPushButton;
class NMRadiosView;
class NMTapButton;
class QWidgetStack;

class HandWritingSetting : public QFrame
{
    Q_OBJECT
public:
    HandWritingSetting( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~HandWritingSetting();

protected:
    bool eventFilter( QObject *o, QEvent *e );

public slots:
    void slotProcTapTimeClicked();
    void slotProcTapWidthClicked();
    void slotProcTapColorClicked();
    void slotProcApplyClicked();
    void slotProcConfirmClicked();
    void slotProcCancelClicked();
    void slotProcTimeClicked( int index );
    void slotProcWidthClicked( int index );
    void slotProcColorClicked( int index );

private:
    void initConfig();
    void applyAllChanged();

    NMRadiosView *m_timeView;
    MyWidthView *m_widthView;
    MyColorView *m_colorView;
    QWidgetStack *m_stack;
    NMTapButton *m_timeTab;
    NMTapButton *m_widthTab;
    NMTapButton *m_colorTab;
    NMPushButton *m_apply;
    NMPushButton *m_ok;
    NMPushButton *m_cancel;
    int m_time;                 // these are indexes
    int m_width;
    int m_color;
};

#endif
