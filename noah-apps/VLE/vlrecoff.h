/* vlrecoff.h — macros for the record offsets, sizes and pointer slots in
 * VLE's data-model code, so that the vendor's MIPS arithmetic also works
 * on 64-bit builds without changing the 32-bit output. Macros only (plus
 * the record headers on 64-bit builds): no declarations, which matters to gcc
 * 4.1's output for the canvas files. Notes 16 §114. */
#ifndef VLRECOFF_H
#define VLRECOFF_H

/* 64-bit (LP64) host builds: the record layouts differ from the vendor's
 * MIPS ones, see VL_OFF32 below. */
#if defined(__LP64__) || defined(_LP64)
#define VL_HOST64 1
#endif

/* VL_DIM32(n): the size of an int view of a record array: n on 32-bit
 * builds, unsized on 64-bit ones (the records are larger there). */
#ifdef VL_HOST64
#define VL_DIM32(n)
#else
#define VL_DIM32(n) n
#endif

/* VL_ILP32(vendor, portable): `vendor` on 32-bit builds, `portable`
 * otherwise. For the places where the vendor's code reads a Qt object at
 * a fixed MIPS offset and the portable accessor changes gcc 4.1's output
 * for the whole file (VLECanvasView is sensitive to the number and order
 * of declarations and inline functions used; notes 16). The condition is
 * a constant, so gcc folds it while parsing and the 32-bit build compiles
 * exactly the vendor expression; 64-bit builds compile the accessor. */
#define VL_ILP32(vendor, portable) (sizeof(void *) == 4 ? (vendor) : (portable))

/* Record offsets and sizes. The vendor addresses the records by MIPS byte
 * offsets and int-word indices; written with these macros the same
 * arithmetic is right on 64-bit builds too, where QString and pointers
 * are 8 bytes and every later field moves.
 *
 * VL_OFF(T, m), VL_SIZE(T): byte offset of member m, size of T.
 * VL_WOFF(T, m), VL_WSIZE(T): the same in int words (the int views).
 * They fold to the same integer constants as the vendor's literals, so
 * the 32-bit output does not change; T must be visible.
 *
 * VL_OFF32(T, m, v) and friends: v is the vendor's 32-bit value. For the
 * record types of vlrecords.h in vlecanvasview.cpp and vledraw.cpp,
 * which see those types only on 64-bit builds: there the macros compute
 * the offset from T; on 32-bit builds they are v. (Making the
 * QString-holding types visible to those files changes gcc 4.1's output
 * for the whole file; notes 16 §114.) `make check` verifies every v
 * against T with the MIPS compiler (vlreccheck.sh). */
#define VL_OFF(T, m)    ((int)__builtin_offsetof(T, m))
#define VL_SIZE(T)      ((int)sizeof(T))
#define VL_WOFF(T, m)   ((int)(__builtin_offsetof(T, m) / sizeof(int)))
#define VL_WSIZE(T)     ((int)(sizeof(T) / sizeof(int)))
/* VL_SAME(A, ma, B, mb): member ma of A sits where mb of B does (for the
 * 64-bit layout checks of local record views). */
#define VL_SAME(A, ma, B, mb) (VL_OFF(A, ma) == VL_OFF(B, mb))
/* The same relative to member b, for cursors that point into a record. */
#define VL_REL(T, m, b)  (VL_OFF(T, m) - VL_OFF(T, b))
#define VL_WREL(T, m, b) (VL_WOFF(T, m) - VL_WOFF(T, b))
#ifdef VL_HOST64
#define VL_OFF32(T, m, v)   VL_OFF(T, m)
#define VL_SIZE32(T, v)     VL_SIZE(T)
#define VL_WOFF32(T, m, v)  VL_WOFF(T, m)
#define VL_WSIZE32(T, v)    VL_WSIZE(T)
#define VL_REL32(T, m, b, v)  VL_REL(T, m, b)
#define VL_WREL32(T, m, b, v) VL_WREL(T, m, b)
#define VL_PICK32(v32, v64) (v64)
#else
#define VL_OFF32(T, m, v)   (v)
#define VL_SIZE32(T, v)     (v)
#define VL_WOFF32(T, m, v)  (v)
#define VL_WSIZE32(T, v)    (v)
#define VL_REL32(T, m, b, v)  (v)
#define VL_WREL32(T, m, b, v) (v)
#define VL_PICK32(v32, v64) (v32)
#endif
/* VL_PICK32(v32, v64): the vendor expression v32 on 32-bit builds, v64
 * on 64-bit ones, chosen by the preprocessor (unlike VL_ILP32, only one
 * of them is compiled): for the pointer slots of records whose type the
 * file cannot see on 32-bit. */

/* 64-bit builds: every record type, for the VL_*32 macros above. */
#ifdef VL_HOST64
#include "vlrecords.h"
#include "vlcanvasdata.h"
#include "vlfungraph.h"
#endif

#endif /* VLRECOFF_H */
