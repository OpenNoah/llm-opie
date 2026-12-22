/*
 * libnmdesktop -- NSDAppListView: the task manager window (the running applications as an
 * NSDTaskIconAreaView, and Switch / Kill / KillAll buttons). Reconstructed from the vendor
 * plugin (notes 42); sizeof 180 on the vendor ABI (NSDesktop::initUI's operator new).
 */
#ifndef NSDAPPLISTVIEW_H
#define NSDAPPLISTVIEW_H

#include <qwidget.h>
#include <qpe/applnk.h>

#include "nsdsubiconareaview.h"

class QVBoxLayout;
class QHBoxLayout;
class QPushButton;

class NSDAppListView : public QWidget
{
    Q_OBJECT
public:
    NSDAppListView( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~NSDAppListView();

    void initUI();
    void setBgPixmap();

public slots:
    void setTask( const AppLnk &app, int state );
    void showAppList();
    void clickedBtnSwitch();
    void clickedBtnKill();
    void clickedBtnKillAll();
    void resetDesktopBg();

signals:
    void setAppListIcon( int );

protected:
    void keyPressEvent( QKeyEvent * );
#ifdef NOAH_HOST_RESIZE
    void resizeEvent( QResizeEvent * );
#endif

public:
    QVBoxLayout *pVLayout;                  // 156
    QHBoxLayout *pHLayout;                  // 160 the button row
    NSDTaskIconAreaView *pTaskIAView;       // 164
    QPushButton *pBtnSwitch;                // 168
    QPushButton *pBtnKill;                  // 172
    QPushButton *pBtnKillAll;               // 176
};

#endif // NSDAPPLISTVIEW_H
