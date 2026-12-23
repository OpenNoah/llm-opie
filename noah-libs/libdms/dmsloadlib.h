#ifndef DMSLOADLIB_H
#define DMSLOADLIB_H

#include "dmstypes.h"

class DMSLoadLib
{
public:
    static void unloadso();
    static char *dmsCreateGifFromEq(char *);
    static bool loadsoMitex();
    static int dmsTTS_GetCurrentState();
    static int dmsTTS_Init(signed char *);
    static int dmsTTS_PlaySound(tagPlayMode *, const signed char *);
    static int dmsTTS_PlaySoundAdd(tagPlayMode *, const signed char *);
    static int dmsTTS_PlayStop();
    static int dmsTTS_PlayPause();
    static int dmsTTS_PlayResume();
    static bool loadsoTTS();

    static void *m_pMitexLibHandle;
    static void *m_pTTSLibHandle;
};

#endif
