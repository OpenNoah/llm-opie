#ifndef DMSHOSTINIT_H
#define DMSHOSTINIT_H

/* The vendor's functions often return structures with members they never set (whatever was on the stack or the heap
 * before). The device build keeps that. Everywhere else such members are 0: declarations of local structures end in
 * HOST_ZERO, and malloc() clears the memory. Its sprintf() buffers are too short for numbers of many digits:
 * HOST_TEXT(n) is longer than the vendor's n there. LAST_INDEX(n): a point on a curve without points takes element
 * -1; 0 there. HOST_COPY(), HOST_APPEND(): strcpy() and strcat() that stop at the size of the array and take a null
 * pointer for "". HOST_DELETE: the vendor frees some arrays of numbers with delete. HOST_FREE(p): and memory from malloc(). HOST_NEW_ZERO after new double[n]:
 * elements that are used without being set are 0. HOST_NOT_ZERO(n): before a division.
 * HOST_SCALE(big, scale): the end of an axis for the largest number, in one step: the vendor counts up in an int, which
 * never ends above 2^31. HOST_NOT_FINITE(d): inf and NaN, for loops that compare with them. HOST_TEAMS(n), HOST_INDEX(n):
 * number of groups, place of a group. HOST_NEAR(n): the end of a thick upright line, just outside of the window (Qt fills
 * the screen when it is far away).
 * HOST_LIMIT(n, max): numbers that fit into an array, the vendor writes behind it. dmsInt(), dmsPix(): dmshostint.h.
 * Include after the system headers. */

#include "dmshostint.h"

#ifdef __mips__
#define HOST_ZERO
#define HOST_TEXT(n) (n)
#define LAST_INDEX(n) ((n) - 1)
#define HOST_COPY(to, from, size) strcpy(to, from)
#define HOST_APPEND(to, from, size) strcat(to, from)
#define HOST_DELETE delete
#define HOST_FREE(p) delete p
#define HOST_NEW_ZERO
#define HOST_NOT_ZERO(n) true
#define HOST_LIMIT(n, max) (n)
#define HOST_SCALE(big, scale) false
#define HOST_NOT_FINITE(d) false
#define HOST_TEAMS(n) (n)
#define HOST_INDEX(n) true
#define HOST_NEAR(n) (n)
#else
#define HOST_ZERO = {0}
#define HOST_TEXT(n) 2000     // four numbers of up to 311 characters
#define LAST_INDEX(n) ((n) > 0 ? (n) - 1 : 0)
#define HOST_COPY(to, from, size) hostCopy(to, from, size)
#define HOST_APPEND(to, from, size) hostCopy((to) + strlen(to), from, (size) - strlen(to))
#define HOST_DELETE delete[]
#define HOST_FREE(p) free(p)
#define HOST_NEW_ZERO ()
#define HOST_NOT_ZERO(n) ((n) != 0)
#define HOST_LIMIT(n, max) ((n) < (max) ? (n) : (max))
#define HOST_SCALE(big, scale) hostScale(big, scale)
#define HOST_NOT_FINITE(d) (!((d) >= -1.7976931348623157e308 && (d) <= 1.7976931348623157e308))
#define HOST_TEAMS(n) ((n) < 1 ? 1 : (n) > 10000 ? 10000 : (n))
#define HOST_INDEX(n) ((n) >= 0)
#define HOST_NEAR(n) ((n) > 8000 ? 8000 : (n) < -8000 ? -8000 : (n))

#ifdef __cplusplus
#include <math.h>
#include <string.h>

static inline bool hostScale(double big, double &scale)
{
    scale = HOST_NOT_FINITE(big) ? 1.0 : ceil(big / 10) * 10;
    return true;
}

static inline void hostCopy(char *to, const char *from, size_t size)
{
    size_t n = from ? strlen(from) : 0;
    if (n >= size)
        n = size - 1;
    if (n)
        memcpy(to, from, n);
    to[n] = 0;
}
#endif

#define malloc(n) calloc(1, (n))
#endif

#endif
