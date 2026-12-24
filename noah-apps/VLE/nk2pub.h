#ifndef NK2PUB_H
#define NK2PUB_H

/* nk2pub: the picture loaders of the NK2 widgets. The directory is a static in this header, as
 * in the vendor: every unit that includes it (all NK2Dialog users and their moc units) builds
 * and destroys its own copy. */

#include <qstring.h>
#include <qpixmap.h>
class QIconSet;
#include <stdlib.h>

#ifndef NK2PUB_NO_PATH     /* vldlk.cpp: the vendor's has no copy */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";
#endif

QPixmap  nk2LoadPixmap(const QString& name);
QIconSet nk2LoadIconSet(const QString& name);   /* nobody calls it, name ours */

#endif /* NK2PUB_H */
