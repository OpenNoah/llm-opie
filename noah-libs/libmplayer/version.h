/* RE: the vendor library's version string. version.sh writes VERSION from `$(CC)
   -dumpversion' only when config.h/config.mak/Makefile change; the vendor tree kept the one
   from an earlier build with a gcc 3.3.1 cross compiler, although every object was compiled
   by gcc 4.1.2. */
#define VERSION "1.0rc1-3.3.1"
