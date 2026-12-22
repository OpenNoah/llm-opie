/*
 * libnmdesktop -- NSDIconAreaViewItem: one launcher icon (the AppLnk it stands for and its
 * 60x66 icon image). Reconstructed from the vendor plugin (notes 42); sizeof 8 on the
 * vendor ABI (the apps' operator new).
 */
#ifndef NSDICONAREAVIEWITEM_H
#define NSDICONAREAVIEWITEM_H

#include <qimage.h>
#include <qstring.h>
#include <qpe/applnk.h>

class NSDIconAreaViewItem
{
public:
    NSDIconAreaViewItem( const AppLnk *app );
    ~NSDIconAreaViewItem();

    // 1 = sub-directory icon, 2 = extended application, 3 = game, 0 = application
    // (AppLnk::orgType(), lower case: "subdirectory", "extendapp", "gameapp")
    int appType();
    QString subDir();
    void execute();
    void drawImageInTransparentBg( const QImage &img, QImage &bgImg, int x, int y );

    const AppLnk *pApp;
    QImage img;
};

#endif // NSDICONAREAVIEWITEM_H
