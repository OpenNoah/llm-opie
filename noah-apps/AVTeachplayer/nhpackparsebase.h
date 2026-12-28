#ifndef NHPACKPARSEBASE_H
#define NHPACKPARSEBASE_H

#include <qstring.h>

/* Texts out of a packet, as HTML. A packet has marks in its texts: 0x11 address 0x11 */
class NHPackParseBase
{
public:
    /* What saveData2File() found at an address */
    enum {
        DATA_JPG = 1, DATA_GIF = 2, DATA_NEP = 5, DATA_NEP2 = 15, DATA_LRC = 16, DATA_PIC = 17, DATA_PNG = 18
    };

    NHPackParseBase();
    ~NHPackParseBase();

    virtual int saveData2File(long addr, const char *fileName);

    QString GetOnlyOneFileName();
    QString TextToHtml(const char *text);

protected:
    QString GetOnlyOneDirName();
    QString st_string2img(QString text, QString dir, int up);

    QString strTmpDir;
};

#endif
