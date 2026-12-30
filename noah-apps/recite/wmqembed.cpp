/*
 * wmqembed.cpp: the files built into the program with Qt's qembed, its function renamed.
 *
 * Vendor quirk: the four files are not pictures. Each is the output of an earlier run of qembed (C source, with a PNG
 * picture of the menu in it as numbers) that got the name of a .bmp file. No code asks for them.
 *
 * Reconstructed from the vendor binary.
 */
#include <qcstring.h>
#include <qdict.h>
#include "wmglobal.h"
#include "wmqembed_p.h"

static struct Embed {
    unsigned int size;
    const unsigned char *data;
    const char *name;
} embed_vec[] = {
    { sizeof(dui_menu_historylist_bmp_data), dui_menu_historylist_bmp_data, "dui_menu_historylist.bmp" },
    { sizeof(dui_menu_newwords_bmp_data), dui_menu_newwords_bmp_data, "dui_menu_newwords.bmp" },
    { sizeof(dui_menu_recite_bmp_data), dui_menu_recite_bmp_data, "dui_menu_recite.bmp" },
    { sizeof(dui_menu_reviewlist_bmp_data), dui_menu_reviewlist_bmp_data, "dui_menu_reviewlist.bmp" },
    { 0, 0, 0 }
};

const QByteArray &WMqembed_findData(const char *name)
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
