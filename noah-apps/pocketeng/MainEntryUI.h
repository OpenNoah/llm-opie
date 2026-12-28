#ifndef MAINENTRYUI_H
#define MAINENTRYUI_H

#include <qstring.h>
#include <qtimer.h>

#include "NMFullscreenDialog.h"

class MainEntryControl;
class VIcon2Button;

// The first page: enter or quit
class MainEntryUI : public NMFullscreenDialog
{
    Q_OBJECT
public:
    MainEntryUI(MainEntryControl *control);
    ~MainEntryUI();

protected slots:
    void setFocusWnd();

private slots:
    void procClickedOnBtnEnter();
    void PlayBGMusic();
    void StopBGMusic();
    void StartPlay();

protected:
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e);
    bool event(QEvent *e);

private:
    QString m_home;
    QTimer m_timer;
    VIcon2Button *m_enter;
    VIcon2Button *m_quit;
    MainEntryControl *m_control;
};

#endif
