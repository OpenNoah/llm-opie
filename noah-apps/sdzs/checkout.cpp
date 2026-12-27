// checkout(): is a package complete and one of the vendor's? (libprecise compares its data with
// the last 512 bytes of a picture in it.)

#include <qstring.h>
#include <stdio.h>
#include <string.h>
#include "kpspublic.h"
#include "readzip.h"

static int s_dataOffset;

int ek_noahReadDiy(void *file, unsigned long offset, unsigned long size, unsigned char *buffer,
                   unsigned long *done)
{
    FILE *f = (FILE *)file;
    fseek(f, 0, SEEK_END);
    unsigned long length = ftell(f);
    if (length < offset)
        return 0;
    if (length < offset + size)
        *done = length - offset;
    else
        *done = size;
    fseek(f, offset + s_dataOffset, SEEK_SET);
    fread(buffer, *done, 1, f);
    return 1;
}

bool checkout(QString path)
{
    bool ok = false;
    CReadZip zip(path.local8Bit());
    int dataOffset, dataSize, pictureOffset, pictureSize;
    if (!zip.init())
        return ok;
    if (zip.search_file("/topic.math/data", &dataOffset, &dataSize) != 0)
        return ok;
    if (zip.search_file("/src/photo/body/9845$#32.png", &pictureOffset, &pictureSize) != 0)
        return ok;
    unsigned char picture[512];
    memset(picture, 0, sizeof(picture));
    FILE *f = fopen(path.local8Bit(), "rb");
    if (f) {
        fseek(f, pictureOffset, SEEK_SET);
#ifndef __mips__
        // Vendor: a larger picture runs over the buffer
        if (pictureSize < 0 || pictureSize > (int)sizeof(picture))
            pictureSize = sizeof(picture);
#endif
        fread(picture, 1, pictureSize, f);
        s_dataOffset = dataOffset;
        int r = noah_check_Data_And_512png(picture, ek_noahReadDiy, f, dataSize);
        fclose(f);
        if (r == 0)
            ok = true;
    }
    return ok;
}
