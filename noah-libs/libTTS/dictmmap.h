/*
 * dictmmap.h: libTTS's read-only file mapping helpers (exported by the vendor library;
 * names are the vendor's, the struct and parameter names ours).
 */
#ifndef DICTMMAP_H
#define DICTMMAP_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct DictMap {
    char *data;                 /* mapped data from the requested offset on */
    unsigned int length;        /* bytes available at data */
    void *base;                 /* mmap result (page aligned), 0 when not mapped */
} DictMap;

void *_DictMMapFdLength(int fd, DictMap *map, unsigned int length, int offset);
void *_DictMMapFd(int fd, DictMap *map);
void *_DictMMap(const char *path, DictMap *map);
void _UnmapDict(DictMap *map);

#ifdef __cplusplus
}
#endif

#endif
