/*
 * mp3wrap.h - state shared by the NP1501 player wrapper (mp3wrap.c) and the
 * vendor-patched madplay code (madplay/player.c).
 *
 * RE: in the vendor binary these objects are not exported; the madplay code reads the
 * command byte and the in-memory/ranged input descriptors directly. They are declared
 * hidden here so the reconstruction exports the same names as the vendor library.
 *
 * Audit 2026-12-15 D1 (deviation kept, codegen-only): the vendor reaches these addresses
 * through the GOT local-page form (lw rX,%got(sym)(gp); lb rY,%lo(sym)(rX)), which is how
 * GCC 4.1.2 addresses FILE-STATIC variables -- so in the vendor the wrapper and player.c
 * are ONE translation unit with this state file-static (the vendor player.c assert __LINE__
 * values are ~540 higher than ours, and the wrapper functions sit immediately before
 * player_init). Reproducing that would mean moving the mp3wrap.c body into player.c, making
 * the state static and reordering ~20 functions; it changes only codegen/layout (the
 * semantics are identical), so it is not done here. get_free_mem/reclaim_mem stay a separate
 * object linked after audio_oss, as in the vendor.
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
