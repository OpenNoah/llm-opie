// CReadZip: reads a package (library libprecise): what this program uses of it.

#ifndef READZIP_H
#define READZIP_H

#include <vector>

struct tagFolderItem {
    int isFile;
    char name[256];
    int offset;
    int size;
};

class CReadZip
{
public:
    CReadZip(const char *file);
    virtual ~CReadZip();
    int init();                     // reads the index; 0: not a package
    int isValid();
    /* 0: found */
    int search_file(const char *name, int *offset, int *size);
    /* Everything below the folder. 0: done, 4: there is none */
    int getFolderList(const char *folder, std::vector<tagFolderItem> *items);

    char magic[4];                  // "NOAH", "TEST", "HIST", "GEOG", "POLI" or "BIOL"
    int m_version;                  // RE: name guessed
    int fileCount;
    int infoOffset, infoSize;       // text with "name=..."
    int titleOffset, titleSize;     // picture
    int cfsOffset, cfsSize;
    int segmentsOffset, segmentsSize;
    int indexSize;                  // index, names and header at the end of the file
    char *fileName;
    char *index;
    char *names;
    int error;                      // 0: a package
    int subject;                    // 0 "NOAH", "TEST"; history 1, geography 2, politics 3, biology 4
};

typedef int (*ReadDiyFunc)(void *file, unsigned long offset, unsigned long size, unsigned char *buffer,
                           unsigned long *done);
extern "C" int noah_check_Data_And_512png(unsigned char *key, ReadDiyFunc read, void *file, int size);

#endif
