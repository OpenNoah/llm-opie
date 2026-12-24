#ifndef VLSTORAGE_H
#define VLSTORAGE_H

typedef unsigned char uchar;

struct tagVLData {
    uchar* data;    /* +0 */
    long   size;    /* +4 */
    bool   owned;   /* +8: data came from newVLData (delete[] it) */
};

class VLStorage
{
public:
    VLStorage();
    ~VLStorage();

    int  open(const char* path);
    int  save(const char* path);

    /* Borrow a caller's buffer (not freed by VLStorage). The three
     * wrappers are uncalled in the vendor; the names are ours. */
    int  setGeneralData(tagVLData* d, uchar* buf, long size);
    int  setInfoData(uchar* buf, long size);
    int  setDataData(uchar* buf, long size);
    int  setResData(uchar* buf, long size);

    /* Nobody calls it. */
    int  getResData(uchar** buf, long* size);
    int  getDataData(uchar** buf, long* size);
    int  getInfoData(uchar** buf, long* size);

    /* Write one blob to its own file. outputInfo is uncalled. */
    int  outputVLData(tagVLData* d, const char* path);
    int  outputInfo(const char* path);
    int  outputData(const char* path);
    int  outputRes(const char* path);

    /* Load one blob from a whole file. setInfoURL is uncalled. */
    int  setGeneralURL(tagVLData* d, const char* path);
    int  setInfoURL(const char* path);
    int  setDataURL(const char* path);
    int  setResURL(const char* path);

private:
    friend class VLPMainWindow;   /* procSave/openFromFile set and read m_version */
    void delVLData(tagVLData* d);
    void newVLData(tagVLData* d, long size);

    /* The header, read and written as 64 raw bytes. The offsets are
     * 32-bit in the file: `int`, not the vendor's `long` (the same on
     * MIPS; long is 8 bytes on 64-bit hosts). */
    char      m_magic[6];      /* +0  "NOAHVL" */
    uchar     m_version;       /* +6  5 from the ctor; open needs <= 4 */
    uchar     m_b7;            /* +7  1; open needs <= 1 */
    uchar     m_b8;            /* +8  0 */
    uchar     m_encrypted;     /* +9  1 when the data blob is scrambled */
    uchar     m_encVersion;    /* +10 1; open needs <= 1 */
    uchar     m_b11;           /* +11 0 */
    char      m_author[20];    /* +12 "Carl Van" after save */
    int       m_offset[4];     /* +32 info, data, res, unused (-1) */
    int       m_end;           /* +48 end of res */
    uchar     m_key;           /* +52 the vlEncrypt key, 0xff if none */
    uchar     m_reserved[11];  /* +53 0xff */

    int       m_error;         /* +64 */
    tagVLData m_res;           /* +68 */
    tagVLData m_data;          /* +80 */
    tagVLData m_info;          /* +92 */
};

extern const char* VL_ERROR_MSG[17];

int  isExistsSDCard();
long GetDiskFreeSize(const char* path);
bool CheckDiskFree(const char* path);

class QString;
class QStringList;
class QImage;
template <class T> class QValueList;

void saveDataToFile(const QString& path, QStringList& list);
void readImageFromFile(const char* path, QValueList<QImage>& list);
void saveImageToFile(const char* path, QValueList<QImage>& list);
void readDataFromFile(const QString& path, QStringList& list);

#endif /* VLSTORAGE_H */
