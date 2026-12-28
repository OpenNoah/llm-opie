// The icons of the title bar once more, an older state, put into the program with Qt's qembed. Nobody asks for them:
// GetButtonImage() reads the files.
#ifdef __mips__
#include <qimage.h>
#include <stdlib.h>
#include <string.h>

// The pictures are the vendor's: gamepics.py reads them from the firmware when the program is built.
#include "gamepics_p.h"

struct EmbedImage {
    int width, height, depth;
    const unsigned char *data;
    int numColors;
    const QRgb *colorTable;
    bool alpha;
    const char *name;
};

static EmbedImage embed_image_vec[] = {
    { 20, 20, 32, (const unsigned char *)add_a_data, 0, 0, FALSE, "add_a" },
    { 20, 20, 32, (const unsigned char *)add_b_data, 0, 0, FALSE, "add_b" },
    { 20, 20, 32, (const unsigned char *)auto_add_a_data, 0, 0, FALSE, "auto_add_a" },
    { 20, 20, 32, (const unsigned char *)auto_add_b_data, 0, 0, FALSE, "auto_add_b" },
    { 20, 20, 32, (const unsigned char *)clear_a_data, 0, 0, FALSE, "clear_a" },
    { 20, 20, 32, (const unsigned char *)clear_b_data, 0, 0, FALSE, "clear_b" },
    { 20, 20, 32, (const unsigned char *)delete_a_data, 0, 0, FALSE, "delete_a" },
    { 20, 20, 32, (const unsigned char *)delete_b_data, 0, 0, FALSE, "delete_b" },
};

int cmpEmbedImage(const void *a, const void *b)
{
    const EmbedImage *ea = (const EmbedImage *)a;
    const EmbedImage *eb = (const EmbedImage *)b;
    return strcmp(ea->name, eb->name);
}

QImage qembed_findImage(const char *name)
{
    EmbedImage key;
    key.name = name;
    EmbedImage *r = (EmbedImage *)bsearch(&key, embed_image_vec, sizeof(embed_image_vec) / sizeof(EmbedImage),
                                          sizeof(EmbedImage), cmpEmbedImage);
    if (r) {
        QImage img((uchar *)r->data, r->width, r->height, r->depth, (r->width * r->depth + 31) / 32 * 4,
                   (QRgb *)r->colorTable, r->numColors, QImage::BigEndian);
        if (r->alpha)
            img.setAlphaBuffer(TRUE);
        return img;
    }
    return QImage();
}
#endif
