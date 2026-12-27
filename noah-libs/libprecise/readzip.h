/* CReadZip: finds files in a pack. A pack is a file with 48 bytes at its end: mark, version and ten numbers; before them
 * stands the index, sorted entries of three numbers (name, offset, size) and then the names, each up to '\r'.
 * nk2readzip.h of the search programs is a later form of the class. */
#ifndef READZIP_H
#define READZIP_H

#include <vector>

struct tagFolderItem {
    int isFile;
    char name[256];
    int offset;
    int size;
};

int lowhigh2highlow(unsigned char *p, int n);

class CReadZip
{
public:
    CReadZip(const char *file);
    virtual ~CReadZip();

    bool init();
    bool isValid();
    char *zipFileName();
    /* 0: found, 4: not found; else the error */
    int search_file(const char *name, int *offset, int *size);
    /* Everything below the folder. 0: done */
    int getFolderList(const char *folder, std::vector<tagFolderItem> *items);

private:
    void loadHead();
    void loadData();

    char m_mark[4];
    char m_version[4];
    int m_count;                /* of files */
    int m_info[8];              /* offset and size of four files */
    int m_indexSize;            /* with names and head */
    char *m_file;
    char *m_index;
    char *m_names;
    int m_error;                /* 2: no pack, 3: cannot be opened, 4: neither */
    int m_type;                 /* by the mark; -1: unknown */
};

#endif
