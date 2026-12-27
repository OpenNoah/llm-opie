// NK2_NOH_FileIsType: is a file a package of read? A small relative of the function in nk2public.

#ifndef READNOH_H
#define READNOH_H

struct tagDataPackInfo {
    char path[256];                 // RE: vendor: only the first four characters
    char name[256];                 // of the package, at most 18 characters
    int type;                       // always 100
    int titleSize;                  // the picture of the package
    char *title;
};

int NK2_NOH_FileIsType(const char *file, tagDataPackInfo *info);

#endif
