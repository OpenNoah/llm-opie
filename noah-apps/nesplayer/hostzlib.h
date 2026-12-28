/* hostzlib.h - included before FCE Ultra's sources in host builds: it calls
 * gzgetc() with a void *, which zlib's macro of today doesn't take. */
#include <zlib.h>
#undef gzgetc
