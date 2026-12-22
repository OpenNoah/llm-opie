/*
 * engine.h: what libDictEngine's own sources share. Not for the apps:
 * dictengine.h and the other headers here are C++ and declare the exports
 * from the callers' side; the engines are C.
 *
 * Helpers (sources in ../libNETEngine: the same units are linked into the
 * NETEngine libraries; prototypes in nethelp.h): headword.c (PreprocHeadword,
 * WordCmp, StartsWith, FuzzySearchInit/FuzzyMatch, the sort option),
 * decode.c (bit streams, ReadVar..., unzip_*), huffman.c.
 */
#ifndef ENGINE_H
#define ENGINE_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "nethelp.h"

/* dictmmap.c: a read-only mapping of (part of) a dictionary file. No other
   object of the library uses it. */
struct DictMap {
    char *data;                 /* +0 the requested offset */
    size_t length;              /* +4 bytes from data */
    void *base;                 /* +8 the page-aligned mapping (0: none) */
};

void *_DictMMapFdLength(int fd, struct DictMap *map, size_t length, off_t offset);
void *_DictMMapFd(int fd, struct DictMap *map);
void *_DictMMap(const char *file, struct DictMap *map);
void _UnmapDict(struct DictMap *map);

#endif
