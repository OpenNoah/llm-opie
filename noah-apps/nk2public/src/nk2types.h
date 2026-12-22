// The 32-bit fields of the data pack records (nk2noh.h, nk2readzip.h).

#ifndef NK2TYPES_H
#define NK2TYPES_H

// The vendor source has unsigned long. The records are read from the pack files, so the
// fields must stay 32 bits wide where long is not. NK2_PRI32: the printf conversion the
// vendor prints them with (signed).
// Macros, not a typedef: one more declaration changes gcc 4.1's register allocation in
// the files that include this (np1501 notes 21 and 41, "Declaration-count effect").
#ifdef __LP64__
#define nk2_ulong32 unsigned int
#define NK2_PRI32 "%d"
#else
#define nk2_ulong32 unsigned long
#define NK2_PRI32 "%ld"
#endif

#endif // NK2TYPES_H
