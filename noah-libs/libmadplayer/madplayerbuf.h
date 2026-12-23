/*
 * madplayerbuf.h: libmadplayer's player for an mp3 in memory, used by
 * cartondic. Not in madplayer.h: one declaration more there changes gcc 4.1's
 * code for lmdd_dict's LmddDisplay::closeEvent, which is identical to the
 * vendor's without it.
 */
#ifndef MADPLAYERBUF_H
#define MADPLAYERBUF_H

extern "C" {

/* Plays an mp3 in memory (copied) from start to end seconds; every byte is
 * xored with key. -1: something is playing, or no memory. */
int PlayMP3_Buf(unsigned char *data, unsigned int len, int start, int end, unsigned char key);

}

#endif
