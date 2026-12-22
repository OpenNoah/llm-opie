/*
 * nk2dictmmap.h: read-only file mapping helpers of the NK2 framework (C linkage; the
 * same code as libTTS's _DictMMap* functions, with the map fields in another order).
 * Function names are the vendor's, the struct and parameter names ours.
 */
#ifndef NK2DICTMMAP_H
#define NK2DICTMMAP_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct NK2DictMap {
    unsigned int length;        /* bytes available at data */
    char *data;                 /* mapped data from the requested offset on */
    void *base;                 /* mmap result (page aligned), 0 when not mapped */
} NK2DictMap;

void *NK2_DictMMapFdLength(int fd, NK2DictMap *map, unsigned int length, int offset);
void *NK2_DictMMapFd(int fd, NK2DictMap *map);
void *NK2_DictMMap(const char *path, NK2DictMap *map);
void NK2_UnmapDict(NK2DictMap *map);

#ifdef __cplusplus
}
#endif

#endif
