/*
 * libnmdesktop -- NSDesktop: the np1000-style desktop qpe loads from this plugin
 * (createNMDesktop). The status bar on top, the page wheel (NSDTabView) and the icon pages
 * (NSDIconAreaView) below it, plus the hidden sub-menu, launch animation and task list
 * windows. Reconstructed from the vendor plugin (notes 42); sizeof 188 on the vendor ABI
 * (createNMDesktop's operator new).
 */
#ifndef NSDESKTOP_H
#define NSDESKTOP_H

#include <nmdesktopbase.h>
// (these includes are not all used here: they reproduce the vendor's local-constant
// numbering in the moc object, notes 42)
#include <qlayout.h>

class QVBoxLayout;
class QHBoxLayout;
class QKeyEvent;
class DesktopBar;
class NSDTabView;
class NSDIconAreaView;
class NSDSubMenuView;
class NSDAnimateView;
class NSDAppListView;

class NSDesktop : public NMDesktopBase
{
    Q_OBJECT
public:
    NSDesktop( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~NSDesktop();

    void newView( const QString &name, const QPixmap &pix, const QString &text );
    void applicationAdded( const QString &type, const AppLnk &app );
    void setStatusIcon( int type, int value );
    // 0 launched from the desktop, 1 started elsewhere, 2 launching, 3 launched,
    // 4 close the animation now (NSDAnimateView::startAnimate / NSDAppListView::setTask)
    void setTask( const AppLnk &app, int status );
    void resetDesktopBg();

    void initAllPointNULL();
    void initUI();
    void DestroyPlaySound();

protected slots:
    void showSubWindow( const QString &dir );
    void showAppList();

signals:
    void clickStatusIcon( int, int );

protected:
    void keyPressEvent( QKeyEvent * );

public:
    QVBoxLayout *pVLayout;                  // 156 bar over the rest
    QHBoxLayout *pHLayout;                  // 160 wheel beside the icon pages
    DesktopBar *pDesktopBar;                // 164
    NSDTabView *pTabView;                   // 168
    NSDIconAreaView *pIconAreaView;         // 172
    NSDSubMenuView *pSubMenuView;           // 176 top level, hidden
    NSDAnimateView *pAnimateView;           // 180 top level, hidden
    NSDAppListView *pAppListView;           // 184 top level, hidden
};

#endif // NSDESKTOP_H
