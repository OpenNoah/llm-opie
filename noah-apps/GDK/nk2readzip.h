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
#include "nk2types.h"

struct NK2ZipEntry {
    nk2_ulong32 nameOffset;     // into the name table
    nk2_ulong32 offset;
    nk2_ulong32 size;
};

struct NK2ZipInfo {
    nk2_ulong32 count;          // index entries
    nk2_ulong32 infoOffset, infoSize;           // info.cfg
    nk2_ulong32 titleOffset, titleSize;         // title.gif
    nk2_ulong32 cfsOffset, cfsSize;             // topic.index/_0.cfs
    nk2_ulong32 segmentsOffset, segmentsSize;   // topic.index/segments
    nk2_ulong32 indexSize;      // index + name table + header
};

// The header at the end of the pack, as stored.
struct NK2ZipFileHead {
    char magic[4];
    nk2_ulong32 version;
    NK2ZipInfo info;
};

// The header as kept.
struct NK2ZipHead {
    char magic[8];
    nk2_ulong32 version;
    char versionEnd[4];
    NK2ZipInfo info;
};

class NK2ReadZip
{
public:
    NK2ReadZip(const char *file, const char *key);
    virtual ~NK2ReadZip();

    int findFile(const char *name, unsigned long *offset, unsigned long *size);
#ifdef __LP64__
    // The same for the fields of a record.
    int findFile(const char *name, nk2_ulong32 *offset, nk2_ulong32 *size)
    {
        unsigned long o, s;
        if (!findFile(name, &o, &s))
            return 0;
        *offset = o;
        *size = s;
        return 1;
    }
#endif
    int readFile(const char *name, char **buf, unsigned long *size);
    int readFile(unsigned long offset, unsigned long *size, char **buf);
    // At most *size bytes into buf.
    int readFile(unsigned long offset, unsigned long *size, void *buf);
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
    nk2_ulong32 m_kpTextOffset;         // the last readKpTextSize() query
    unsigned long m_kpTextSize;
};

#endif // NK2READZIP_H
