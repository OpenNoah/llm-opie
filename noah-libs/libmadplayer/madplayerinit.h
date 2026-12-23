/*
 * madplayerinit.h: libmadplayer's InitMp3, used by multinational. Not in
 * madplayer.h, for the reason given in madplayerbuf.h.
 */
#ifndef MADPLAYERINIT_H
#define MADPLAYERINIT_H

extern "C" {

int InitMp3(void);              /* 1: ready, 0: no semaphore */

}

#endif
