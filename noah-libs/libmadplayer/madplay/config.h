/*
 * config.h for madplay 0.15.2b as built into the NP1501 libmadplayer.so.
 *
 * Hand-written (no configure is run). The vendor's madplay_build string is
 * "DEBUG AUDIO_DEFAULT=audio_oss ENABLE_NLS", so the Makefile builds with -DDEBUG,
 * -DAUDIO_DEFAULT=audio_oss and ENABLE_NLS (set here). The vendor imports glibc's
 * getopt_long, strcasecmp, strncasecmp, gettext, mmap, madvise, termios and OSS
 * ioctl, which these HAVE_* settings select; the madplay copies of getopt and
 * strcasecmp are not built.
 */
#define PACKAGE "madplay"
#define VERSION "0.15.2b"
/* The vendor's bindtextdomain() argument: a path relative to the vendor build tree. */
#define LOCALEDIR "../mp3decoder/mipsel/share/locale"
#define ENABLE_NLS 1

#define HAVE_ASSERT_H 1
#define HAVE_ERRNO_H 1
#define HAVE_FCNTL_H 1
#define HAVE_LOCALECONV 1
#define HAVE_MADVISE 1
#define HAVE_MMAP 1
#define USE_MMAP 1
#define HAVE_STRCASECMP 1
#define HAVE_STRNCASECMP 1
#define HAVE_SYS_SOUNDCARD_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_TERMIOS_H 1
#define HAVE_UNISTD_H 1
#define STDC_HEADERS 1
