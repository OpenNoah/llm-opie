/*
 * sizecheck.cpp: compile-time check that the classes of the apps' header
 * (readafter.h without READAFTER_LIBRARY) are large enough for the library's real ones. The apps allocate
 * and derive from the public classes, the library's constructors fill in the
 * real ones: with 4-byte pointers both sizes must be the vendor's, with 8-byte
 * pointers the public one must not be smaller. The padding there is twice the
 * vendor's size, enough because no member more than doubles.
 *
 * Generates no code and is not linked into the library; "make sizecheck"
 * (part of "make check") compiles it for the target and for the host. The
 * public classes are renamed, as both headers use the same names.
 */
#undef READAFTER_LIBRARY
#define ReadAfter PublicReadAfter
#define Mode PublicMode
#define MODE_0 PublicMODE_0
#define MODE_1 PublicMODE_1
#define MODE_2 PublicMODE_2
#include "readafter.h"
#undef ReadAfter
#undef Mode
#undef MODE_0
#undef MODE_1
#undef MODE_2

#undef READAFTER_H
#define READAFTER_LIBRARY
#include "readafter.h"

#define SIZECHECK(cls, vendor) \
    typedef char cls##SizeCheck[sizeof(void *) == 4 \
        ? (sizeof(cls) == vendor && sizeof(Public##cls) == vendor ? 1 : -1) \
        : (sizeof(Public##cls) >= sizeof(cls) ? 1 : -1)]

SIZECHECK(ReadAfter, 264);
