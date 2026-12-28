#ifndef PLCOMMON_H
#define PLCOMMON_H

#define PL_PIC "/opt/QtPalmtop/pics/np1000/pocketlistening/"
#define PL_SOUND "/opt/QtPalmtop/data/pocketlistening/"

// What the chosen words are for
enum E_PL_FunctionMode { PL_Exercise, PL_Study, PL_Test };

// libmadplayer
extern "C" {
int playmp3(const char *path);
int PlayMP3_File(const char *path, unsigned int start, unsigned int length, unsigned int from, unsigned int to,
                 unsigned char key);
int PlayMP3_Buf(unsigned char *data, unsigned int len, unsigned int start, unsigned int end, unsigned char key);
int StopMp3(void);
int IsMp3OnIdle(void);
}

#endif
