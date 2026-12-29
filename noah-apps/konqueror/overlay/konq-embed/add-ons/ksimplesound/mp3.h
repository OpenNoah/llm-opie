// vendor: the part of the vendor's libmadplayer that is used here (noah-libs/libmadplayer/mp3wrap.c)
#ifndef MP3_H
#define MP3_H

extern "C" {
int InitMp3();
int DestroyMp3();
int StopMp3();
int playmp3( const char *path );
int repeatPlaymp3( const char *path, int times );       // -1: for ever
}

#endif
