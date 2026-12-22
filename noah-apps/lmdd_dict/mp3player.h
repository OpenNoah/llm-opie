/*
 * mp3player.h: PROVISIONAL local declarations of libmadplayer's player
 * state functions that lmdd_dict calls (C linkage, exported by
 * libmadplayer), until a library header has them (requested). Types as
 * defined in libmadplayer's mp3wrap.c; lmdd_dict ignores the results.
 */
#ifndef MP3PLAYER_H
#define MP3PLAYER_H

extern "C" {

int IsMp3OnIdle(void);          /* non-zero: no MP3 playing */
int StopMp3(void);
int DestroyMp3(void);

}

#endif
