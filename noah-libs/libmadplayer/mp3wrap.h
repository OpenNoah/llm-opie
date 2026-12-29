/*
 * mp3wrap.h - state shared by the NP1501 player wrapper (mp3wrap.c) and the
 * vendor-patched madplay code (madplay/player.c).
 *
 * In the vendor's build the wrapper and player.c are one unit and this state is static;
 * see mp3wrap.c. Built as two units it is hidden, so that the exports stay the same.
 */
#ifndef MP3WRAP_H
# define MP3WRAP_H

# define MP3_HIDDEN __attribute__((visibility("hidden")))

/* The vendor's command byte is not volatile (its unit is built with -O0). */
# if __GNUC__ > 4 || defined(__clang__)
#  define MP3_VOLATILE volatile
# else
#  define MP3_VOLATILE
# endif

/* Player modes (mp3_mode). */
enum {
  MP3_MODE_FILE_PLAIN = 0,	/* playmp3()/playABmp3(): input from the file, read() */
  MP3_MODE_FILE_RANGE = 1,	/* PlayMP3_File()/PlayMp3File(): XOR-keyed range of a file */
  MP3_MODE_BUFFER     = 2	/* PlayMP3_Buf()/playMp3Buf(): XOR-keyed memory buffer */
};

/* In-memory input (mode 2). Field offsets follow the vendor block (B-0x4854). */
struct mp3_membuf {
  unsigned char *data;
  unsigned int pos;
  unsigned int len;
  unsigned int pad_;
};

/* Ranged file input (mode 1). Field offsets follow the vendor block (B-0x4844). */
struct mp3_filerange {
  unsigned int consumed;	/* bytes already decoded from the range */
  unsigned int start;		/* first byte of the range in the file */
  unsigned int length;		/* range length in bytes */
  unsigned char key;		/* XOR key applied to every input byte */
};

/* Command byte written by the wrapper, consumed by madplay's control code (tty_filter
 * replacement). 0 means no pending command. Values: 'p' pause/continue, 'q' stop,
 * 'r' seek. */
# ifdef MP3WRAP_IN_PLAYER
#  define MP3_STATE static	/* one unit, like the vendor's: see mp3wrap.c */
# else
#  define MP3_STATE
extern MP3_VOLATILE signed char mp3_cmd MP3_HIDDEN;
extern int mp3_mode MP3_HIDDEN;
extern struct mp3_membuf mp3_membuf MP3_HIDDEN;
extern struct mp3_filerange mp3_range MP3_HIDDEN;
# endif

#endif
