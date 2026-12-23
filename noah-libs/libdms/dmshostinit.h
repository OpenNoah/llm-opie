#ifndef DMSHOSTINIT_H
#define DMSHOSTINIT_H

/* The vendor's functions often return structures with members they never set (whatever was on the stack or the heap
 * before). The device build keeps that. Everywhere else such members are 0: declarations of local structures end in
 * HOST_ZERO, and malloc() clears the memory. Its sprintf() buffers are too short for numbers of many digits:
 * HOST_TEXT(n) is longer than the vendor's n there. LAST_INDEX(n): a point on a curve without points takes element
 * -1; 0 there. Include after the system headers. */

#ifdef __mips__
#define HOST_ZERO
#define HOST_TEXT(n) (n)
#define LAST_INDEX(n) ((n) - 1)
#else
#define HOST_ZERO = {0}
#define HOST_TEXT(n) 2000     // four numbers of up to 311 characters
#define LAST_INDEX(n) ((n) > 0 ? (n) - 1 : 0)
#define malloc(n) calloc(1, (n))
#endif

#endif
