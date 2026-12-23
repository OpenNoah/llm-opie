#ifndef DMSHOSTINIT_H
#define DMSHOSTINIT_H

/* The vendor's functions often return structures with members they never set (whatever was on the stack or the heap
 * before). The device build keeps that. Everywhere else such members are 0: declarations of local structures end in
 * HOST_ZERO, and malloc() clears the memory. Include after the system headers. */

#ifdef __mips__
#define HOST_ZERO
#else
#define HOST_ZERO = {0}
#define malloc(n) calloc(1, (n))
#endif

#endif
