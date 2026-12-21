/*
 * dictmmap.c: read-only mmap of a resource file (libTTS maps Resource.dat with it).
 */
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include "dictmmap.h"

/* Maps length bytes from offset on (clipped to the file size); returns the data pointer
   or 0. */
void *_DictMMapFdLength(int fd, DictMap *map, unsigned int length, int offset)
{
    struct stat st;
    int rem, start, len;
    unsigned int size;
    char *p;

    if (fd == -1)
        return 0;
    rem = offset % getpagesize();
    fstat(fd, &st);
    start = offset - rem;
    len = rem + length;
    /* Vendor quirk: the test is inverted. When the requested range fits in the file the
       rest of the file is mapped; when it does not, the requested length is mapped past
       the end of the file. map->length is clamped to length below either way. */
    if (start + len < st.st_size)
        size = st.st_size - start;
    else
        size = len;
    map->length = size;
    p = mmap(0, size, PROT_READ, MAP_PRIVATE, fd, start);
    map->base = p;
    /* Vendor quirk: compares with 0, not MAP_FAILED. */
    if (p == 0)
        return 0;
    map->data = p + rem;
    map->length -= rem;
    if (length < map->length)
        map->length = length;
    return map->data;
}

void *_DictMMapFd(int fd, DictMap *map)
{
    struct stat st;

    if (fd == -1)
        return 0;
    fstat(fd, &st);
    _DictMMapFdLength(fd, map, st.st_size, 0);
    return map->base;
}

void *_DictMMap(const char *path, DictMap *map)
{
    int fd = open(path, O_RDONLY, 0);

    _DictMMapFd(fd, map);
    /* Vendor quirk: also closes fd -1 when open failed. */
    close(fd);
    return map->base;
}

void _UnmapDict(DictMap *map)
{
    if (map->base)
        munmap(map->base, map->length);
}
