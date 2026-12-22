/*
 * dictmmap.c: maps a dictionary file (the last object of the library; no
 * engine uses it).
 */
#include "engine.h"

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

/* Maps length bytes from offset on. Returns map->data, 0 on failure.
   Vendor quirk: the mapping reaches to the end of the file if length bytes
   fit in it, and is not cut there if they do not (so map->length can go
   past the end). */
void *_DictMMapFdLength(int fd, struct DictMap *map, size_t length, off_t offset)
{
    struct stat st;
    int delta;
    int len;

    if (fd == -1)
        return 0;
    delta = offset % getpagesize();
    fstat(fd, &st);
    offset -= delta;
    if (offset + delta + (int)length < st.st_size)
        len = st.st_size - offset;
    else
        len = delta + length;
    map->length = len;
    /* Vendor quirk: a failed mmap (-1) is not noticed: only 0 is tested. */
    map->base = mmap(0, len, PROT_READ, MAP_PRIVATE, fd, offset);
    if (map->base == 0)
        return 0;
    map->data = (char *)map->base + delta;
    map->length -= delta;
    if (map->length > length)
        map->length = length;
    return map->data;
}

/* The whole file. Returns the mapping. */
void *_DictMMapFd(int fd, struct DictMap *map)
{
    struct stat st;

    if (fd == -1)
        return 0;
    fstat(fd, &st);
    _DictMMapFdLength(fd, map, st.st_size, 0);
    return map->base;
}

void *_DictMMap(const char *file, struct DictMap *map)
{
    int fd;

    fd = open(file, O_RDONLY, 0);
    _DictMMapFd(fd, map);
    close(fd);
    return map->base;
}

/* Vendor quirk: unmaps length bytes, not the offset within the first page
   that _DictMMapFdLength took off it. */
void _UnmapDict(struct DictMap *map)
{
    if (map->base)
        munmap(map->base, map->length);
}
