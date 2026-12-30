/*
 * readbin.h: CReadBin, the header of xzgl.bin.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 52); member names are ours.
 */
#ifndef READBIN_H
#define READBIN_H

#include <qstring.h>

class CReadBin
{
public:
    CReadBin(QString &file);
    CReadBin(const char *file);         /* not used (vendor) */
    ~CReadBin();

    enum { NotExist = -1, OpenFailed = -2, UnknownType = -3, BadVersion = -4 };

    static QString ErrMsg(int err);
    int setFile(const QString &file);   /* not used (vendor) */

    QString fileName() const { return m_file; }
    int error() const { return m_error; }
    int headSize() const { return m_headSize; }
    int catalogOffset() const { return m_catalogOffset; }
    int dataOffset() const { return m_dataOffset; }

private:
    int parse();

    QString m_file;             /* +0 */
    QString m_type;             /* +4 ".bin" */
    QString m_version;          /* +8 "V1.0" */
    int m_fileSize;             /* +12 */
    int m_headSize;             /* +16 */
    QString m_date;             /* +20 */
    int m_id1;                  /* +24 */
    int m_id2;                  /* +28 */
    unsigned char m_flag[4];    /* +32 */
    QString m_title;            /* +36 */
    int m_catalogOffset;        /* +40 */
    int m_dataOffset;           /* +44 */
    int m_error;                /* +48 */
};

#endif
