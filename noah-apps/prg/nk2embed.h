#ifndef NK2EMBED_H
#define NK2EMBED_H

// The pictures of the NK2 pop-ups and of NK2SpinBox, built in with Qt's qembed. Each object that includes
// this header gets a copy. nk2embed_p.h has the pictures; nk2pics.py reads them from the firmware when the
// program is built.

#include <qcstring.h>
#include <qdict.h>
#include <qpixmap.h>
#include <qstring.h>
#include <string.h>

#ifdef NOAH_HOST_PORT
// The firmware has the same pictures as files; so nothing of the vendor's is built in.
#include <qimage.h>
#include <qpainter.h>
#include <qpe/qpeapplication.h>
static inline QPixmap nk2LoadPixmap(const QString &name)
{
    QPixmap pm;
    const QString file = name == "bg_popup_small" ? QString("vainteract/skin1/msgbackpix") : "nk2pub/" + name;
    pm.convertFromImage(QImage(QPEApplication::qpeDir() + "pics/np1000/" + file + ".png"));
    QPixmap whole(pm.size());           // the file's corners are transparent
    whole.fill();
    QPainter p(&whole);
    p.drawPixmap(0, 0, pm);
    p.end();
    return whole;
}
#else

#include "nk2embed_p.h"

static const struct Embed {
    unsigned int         size;
    const unsigned char *data;
    const char          *name;
} embed_vec[] = {
    { 48718, bg_popup_large_bmp_data, "bg_popup_large.bmp" },
    { 32310, bg_popup_small_bmp_data, "bg_popup_small.bmp" },
    { 822, left_bmp_data, "left.bmp" },
    { 824, left_clk_bmp_data, "left_clk.bmp" },
    { 824, left_gry_bmp_data, "left_gry.bmp" },
    { 822, right_bmp_data, "right.bmp" },
    { 824, right_clk_bmp_data, "right_clk.bmp" },
    { 824, right_gry_bmp_data, "right_gry.bmp" },
    { 0, 0, 0 }
};

// As qembed writes it.
inline static const QByteArray &qembed_findData(const char *name)
{
    static QDict<QByteArray> dict;
    QByteArray *ba = dict.find(name);
    if (!ba) {
        for (int i = 0; embed_vec[i].data; i++) {
            if (0 == strcmp(embed_vec[i].name, name)) {
                ba = new QByteArray;
                ba->setRawData((char *)embed_vec[i].data, embed_vec[i].size);
                dict.insert(name, ba);
                break;
            }
        }
        if (!ba) {
            static QByteArray dummy;
            return dummy;
        }
    }
    return *ba;
}

// The built-in picture name, else name.bmp, else name.png.
static inline QPixmap nk2LoadPixmap(const QString &name)
{
    QString file(name);
    QString ext = name.right(4);
    if (ext != ".bmp" && ext != ".png") {
        ext = "";
        file += QString(".bmp");
    }
    QPixmap pm(qembed_findData(file.ascii()));
    if (pm.isNull() && ext.isEmpty()) {
        file = name + ".png";
        pm.loadFromData(qembed_findData(file.ascii()));
    }
    return pm;
}

#endif // NOAH_HOST_PORT

#endif // NK2EMBED_H
