#ifndef QEMBED_H
#define QEMBED_H

// np1501: pictures of this program; they are read from the disk

#include <qimage.h>

// $OPIEDIR/pics/np1000/artist/images/NAME.png
QImage qembed_findImage(const char* name);

QImage qembed_findImage_utility(const char* name);

#endif // QEMBED_H
