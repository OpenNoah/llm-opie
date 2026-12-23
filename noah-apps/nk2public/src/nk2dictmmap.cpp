// NK2 read-only file mapping (see nk2dictmmap.h). Vendor object 11, last part
// (0x441550..0x4417b0).

#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include "nk2dictmmap.h"
#include <qpe/noahrootfs.h>

void NK2_UnmapDict(NK2DictMap *map)
{
    if (map && map->base)
        munmap(map->base, map->length);
}

void *NK2_DictMMapFd(int fd, NK2DictMap *map)
{
    struct stat st;

    if (fd == -1)
        return 0;
    fstat(fd, &st);
    NK2_DictMMapFdLength(fd, map, st.st_size, 0);
    return map->base;
}

void *NK2_DictMMap(const char *path, NK2DictMap *map)
{
    int fd = open(NOAH_PATH_C(path), O_RDONLY, 0);

    NK2_DictMMapFd(fd, map);
    // Vendor quirk: also closes fd -1 when open failed.
    close(fd);
    return map->base;
}

// Maps length bytes from offset on (clipped to the file size); returns the data pointer
// or 0.
void *NK2_DictMMapFdLength(int fd, NK2DictMap *map, unsigned int length, int offset)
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
    // Vendor quirk: the test is inverted. When the requested range fits in the file the
    // rest of the file is mapped; when it does not, the requested length is mapped past
    // the end of the file. map->length is clamped to length below either way.
    if (start + len < st.st_size)
        size = st.st_size - start;
    else
        size = len;
    map->length = size;
    p = (char *)mmap(0, size, PROT_READ, MAP_PRIVATE, fd, start);
    map->base = p;
    // Vendor quirk: compares with 0, not MAP_FAILED.
    if (p == 0)
        return 0;
    map->data = p + rem;
    map->length -= rem;
    if (length < map->length)
        map->length = length;
    return map->data;
}
