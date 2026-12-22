#ifndef VLMBACKPIXMAPSET_H
#define VLMBACKPIXMAPSET_H

/* vlmBackPixmapSet: the 设置底图 dialog, an NK2Dialog. Skeleton: only the members other units use so far; the
 * class is reconstructed in vlmbackpixmapset.cpp. */

#include "nk2dialog.h"
#include "vlmcanvasview.h"   /* BACKGROUND_PIXMAP_STYLE */

class vlmBackPixmapSet : public NK2Dialog
{
public:
    vlmBackPixmapSet(QWidget* parent = 0, const char* name = 0);
    ~vlmBackPixmapSet();

    int getType();
    QString getFileName();

    char m_reserved236[512 - 236];   /* layout pending */
};

#endif /* VLMBACKPIXMAPSET_H */
