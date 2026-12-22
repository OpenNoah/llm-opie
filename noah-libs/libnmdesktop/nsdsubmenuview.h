/*
 * libnmdesktop -- NSDSubMenuView: the window of a desktop sub-menu (the applications of
 * one apps2/ sub-directory, or the extended applications). Reconstructed from the vendor
 * plugin (notes 42); sizeof 252 on the vendor ABI (NSDesktop::initUI's operator new).
 */
#ifndef NSDSUBMENUVIEW_H
#define NSDSUBMENUVIEW_H

#include <nmqwidget.h>
#include <qlist.h>
#include <qstring.h>
#include <qpe/applnk.h>

#include "nsdsubiconareaview.h"

class QVBoxLayout;

class NSDSubMenuView : public NMQWidget
{
    Q_OBJECT
public:
    NSDSubMenuView( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~NSDSubMenuView();

    void setDir( const QString &dir );
    void applicationAdded( const QString &id, const AppLnk &app );
    void setBgPixmap();
    void resetDesktopBg();

protected:
    void keyPressEvent( QKeyEvent * );
#ifdef NOAH_HOST_RESIZE
    void resizeEvent( QResizeEvent * );
#endif
    void closeEvent( QCloseEvent * );

public:
    NSDSubIconAreaView *pSubIAView;         // 200
    AppLnkSet *pAppLnkSet;                  // 204 the sub-menu's applications
    AppLnk *pDirLnk;                        // 208 its .directory (icon, caption)
    QList<QString> strList;                 // 212 (never used)
    QString strDir;                         // 244
    QVBoxLayout *pLayout;                   // 248
};

#endif // NSDSUBMENUVIEW_H
