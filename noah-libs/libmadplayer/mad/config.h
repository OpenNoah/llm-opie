/*
 * config.h for libmad 0.15.1b as built into the NP1501 libmadplayer.so.
 *
 * Hand-written (no configure is run): it reproduces the configure results for a
 * mipsel-linux host. The vendor's mad_build string is "NDEBUG FPM_MIPS ASO_INTERLEAVE2
 * ASO_ZEROCHECK", so the build uses -DNDEBUG -DFPM_MIPS -DASO_INTERLEAVE2 -DASO_ZEROCHECK
 * (see the Makefile) and no OPT_* definitions. HAVE_FORK/HAVE_PIPE/HAVE_WAITPID enable the
 * asynchronous decoder (USE_ASYNC), which the vendor's undefined symbols (fork, pipe,
 * waitpid, dup2, sigaction) require.
 */
#define HAVE_ASSERT_H 1
#define HAVE_ERRNO_H 1
#define HAVE_FCNTL 1
#define HAVE_FCNTL_H 1
#define HAVE_FORK 1
#define HAVE_INTTYPES_H 1
#define HAVE_LIMITS_H 1
#define HAVE_PIPE 1
#define HAVE_STDINT_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRING_H 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_SYS_WAIT_H 1
#define HAVE_UNISTD_H 1
#define HAVE_WAITPID 1
#define STDC_HEADERS 1
#define SIZEOF_INT 4
#define SIZEOF_LONG 4
#define SIZEOF_LONG_LONG 8
