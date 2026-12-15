/*
 * mp3wrap.h - state shared by the NP1501 player wrapper (mp3wrap.c) and the
 * vendor-patched madplay code (madplay/player.c).
 *
 * RE: in the vendor binary these objects are not exported; the madplay code reads the
 * command byte and the in-memory/ranged input descriptors directly. They are declared
 * hidden here so the reconstruction exports the same names as the vendor library.
 */
#ifndef MP3WRAP_H
# define MP3WRAP_H

# define MP3_HIDDEN __attribute__((visibility("hidden")))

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
extern volatile signed char mp3_cmd MP3_HIDDEN;
extern int mp3_mode MP3_HIDDEN;
extern struct mp3_membuf mp3_membuf MP3_HIDDEN;
extern struct mp3_filerange mp3_range MP3_HIDDEN;

#endif
