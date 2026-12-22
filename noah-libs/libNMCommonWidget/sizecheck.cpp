/*
 * sizecheck.cpp: compile-time check that the classes of the apps' header
 * (nmcommonwidget.h) are large enough for the library's real ones. The apps allocate
 * and derive from the public classes, the library's constructors fill in the
 * real ones: with 4-byte pointers both sizes must be the vendor's, with 8-byte
 * pointers the public one must not be smaller. The padding there is twice the
 * vendor's size, enough because no member more than doubles.
 *
 * Generates no code and is not linked into the library; "make sizecheck"
 * (part of "make check") compiles it for the target and for the host. The
 * public classes are renamed, as both headers use the same names.
 * The enumerations are declared once, by nmcommonwidget.h.
 */
#define NMCOMMONDEFS_H
#define NMInputWidget PublicNMInputWidget
#define NMListBox PublicNMListBox
#define NMWndFooter PublicNMWndFooter
#define NMIcon3Button PublicNMIcon3Button
#define NMMainfunWidget PublicNMMainfunWidget
#include "nmcommonwidget.h"
#undef NMInputWidget
#undef NMListBox
#undef NMWndFooter
#undef NMIcon3Button
#undef NMMainfunWidget

#include "nminputwidget.h"
#include "nmlistbox.h"
#include "nmwndfooter.h"
#include "nmicon3button.h"
#include "nmmainfunwidget.h"

#define SIZECHECK(cls, vendor) \
    typedef char cls##SizeCheck[sizeof(void *) == 4 \
        ? (sizeof(cls) == vendor && sizeof(Public##cls) == vendor ? 1 : -1) \
        : (sizeof(Public##cls) >= sizeof(cls) ? 1 : -1)]

SIZECHECK(NMInputWidget, 164);
SIZECHECK(NMListBox, 200);
SIZECHECK(NMWndFooter, 160);
SIZECHECK(NMIcon3Button, 184);
SIZECHECK(NMMainfunWidget, 240);
