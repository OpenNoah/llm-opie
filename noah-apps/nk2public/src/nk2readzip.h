// NK2ReadZip: reads files out of a book data pack. The pack is mapped read-only; it
// starts like a zip ("PK\3\4") and ends with a 48-byte header (magic = the pack's key,
// the file count, the places of four special files, the size of the index). The index
// before it is a sorted array of {name offset, data offset, size} and the '\r'-separated
// file names. Some files are encrypted (tqcrypt), relative to /topic.math/data.
//
// Reconstructed from the HandBookcase binary; error codes in lastError() are the
// vendor's numbers.

#ifndef NK2READZIP_H
#define NK2READZIP_H

#include "nk2dictmmap.h"

struct NK2ZipEntry {
    unsigned long nameOffset;   // into the name table
    unsigned long offset;
    unsigned long size;
};

struct NK2ZipInfo {
    unsigned long count;        // index entries
    unsigned long infoOffset, infoSize;         // info.cfg
    unsigned long titleOffset, titleSize;       // title.gif
    unsigned long cfsOffset, cfsSize;           // topic.index/_0.cfs
    unsigned long segmentsOffset, segmentsSize; // topic.index/segments
    unsigned long indexSize;    // index + name table + header
};

// The header at the end of the pack, as stored.
struct NK2ZipFileHead {
    char magic[4];
    unsigned long version;
    NK2ZipInfo info;
};

// The header as kept.
struct NK2ZipHead {
    char magic[8];
    unsigned long version;
    char versionEnd[4];
    NK2ZipInfo info;
};

class NK2ReadZip
{
public:
    NK2ReadZip(const char *file, const char *key);
    virtual ~NK2ReadZip();

    int findFile(const char *name, unsigned long *offset, unsigned long *size);
    int readFile(const char *name, char **buf, unsigned long *size);
    int readFile(unsigned long offset, unsigned long *size, char **buf);
    int readFileAndDecrypt(unsigned long offset, unsigned long *size, char **buf);
    int readKpText(unsigned long offset, char **text, unsigned long *size);
    int readKpTextSize(unsigned long offset, unsigned long *size);
    long getDecryptOffset();

private:
    bool init();
    int loadHead();
    int loadData();
    int isSpecialFile(const char *name, unsigned long *offset, unsigned long *size);
    void mseek(long offset, long whence);
    unsigned long mread(void *buf, unsigned long len);

public:
    // The NOH layer (nk2noh.cpp) reads m_file, m_size, m_head.magic and m_error directly.
    char *m_file;
    char *m_names;
    char m_key[5];
    unsigned long m_size;
    NK2ZipHead m_head;
    NK2ZipEntry *m_entries;
    int m_error;
    NK2DictMap *m_map;
    char *m_pos;
    unsigned long m_decryptOffset;     // -1: the pack has no /topic.math/data
    unsigned long m_kpTextOffset;       // the last readKpTextSize() query
    unsigned long m_kpTextSize;
};

#endif // NK2READZIP_H
