#ifndef CCPICTURE_H
#define CCPICTURE_H

#include <qimage.h>
#include <qpixmap.h>
#include <qpe/qpeapplication.h>
#include <qstring.h>

// A picture of the calculators (prg, cas).
static inline QPixmap casPixmap(const QString &name)
{
    QString file(name);     // vendor: not used
    QPixmap pm;
    pm.convertFromImage(QImage(QPEApplication::qpeDir().append("pics/np1000/cas/") + name + ".png"));
    return pm;
}

#endif // CCPICTURE_H
