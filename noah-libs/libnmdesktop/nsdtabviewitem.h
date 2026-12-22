/*
 * libnmdesktop -- NSDTabViewItem: one entry of the NSDTabView wheel (the page name it stands
 * for, a caption and a picture). Reconstructed from the vendor plugin (notes 42); sizeof 24
 * on the vendor ABI (NSDTabView::insertTab's operator new).
 */
#ifndef NSDTABVIEWITEM_H
#define NSDTABVIEWITEM_H

#include <qpixmap.h>
#include <qstring.h>

class NSDTabViewItem
{
public:
    NSDTabViewItem( const QString &name, const QPixmap &pix, const QString &text );
    ~NSDTabViewItem();

    QString name;                           // 0 compared by NSDTabView::slotShowWA
    QString text;                           // 4
    QPixmap pix;                            // 8
};

#endif // NSDTABVIEWITEM_H
