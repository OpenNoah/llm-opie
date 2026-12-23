#ifndef DMSLOADLIB_H
#define DMSLOADLIB_H

#include "dmstypes.h"

class DMSLoadLib
{
public:
    void unloadso();
    static char *dmsCreateGifFromEq(char *);
    bool loadsoMitex();
    int dmsTTS_GetCurrentState();
    int dmsTTS_Init(signed char *);
    int dmsTTS_PlaySound(tagPlayMode *, const signed char *);
    int dmsTTS_PlaySoundAdd(tagPlayMode *, const signed char *);
    int dmsTTS_PlayStop();
    int dmsTTS_PlayPause();
    int dmsTTS_PlayResume();
    bool loadsoTTS();

    static int m_pMitexLibHandle;    // 4 bytes
    static int m_pTTSLibHandle;    // 4 bytes
};

#endif
