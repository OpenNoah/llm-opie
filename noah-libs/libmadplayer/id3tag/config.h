/*
 * config.h for libid3tag 0.15.1b as built into the NP1501 libmadplayer.so.
 *
 * Hand-written (no configure is run). zlib is not used: the vendor imports no
 * compress/uncompress symbols, so HAVE_ZLIB_H stays undefined.
 */
#define HAVE_ASSERT_H 1
#define HAVE_FTRUNCATE 1
#define HAVE_UNISTD_H 1
#define STDC_HEADERS 1
