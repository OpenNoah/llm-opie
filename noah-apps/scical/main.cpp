/*
 * SciCal -- the scientific calculator application (menu entry "Cal.", Exec=SciCal).
 *
 * Reconstructed from the vendor binary (np1501 bin/SciCal, 6 KB). The executable is a shim:
 * it prints a banner and hands control to ScicalProgram() in the vendor libscical.so, which
 * holds the calculator (the NK2* UI classes) and the expression parser in libsciparser.so.
 * The calculator itself is not in this file.
 *
 * RE: the vendor binary carries an RPATH to a build machine's SDK path; it is not
 * reproduced. The library search path is supplied at build time.
 */
#include <iostream>

// The vendor main.cpp includes a Qt header that pulls in qglist.h, so the
// vendor binary defines the weak QGList vtable/count and imports the QGList/
// QCollection virtuals. Including it here reproduces that import set (audit
// 2026-12-15: `make check` imports were short 8 names without it). It does not
// change behaviour -- the shim does not use QGList.
#include <qglist.h>

using namespace std;

extern "C++" int ScicalProgram( int argc, char **argv );

int main( int argc, char **argv )
{
    cout << "success!!" << endl;
    ScicalProgram( argc, argv );
    return 0;
}
