/*
 * mytts.h: nkMyTTS, reads text aloud with libTTS and the user's "tts"
 * settings. The vendor's grammar and read apps carry the same class; NK2TTS
 * (HandBookcase) is a later form.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 24); member names are ours.
 */
#ifndef MYTTS_H
#define MYTTS_H

#include "tts.h"

class nkMyTTS
{
public:
    nkMyTTS();
    ~nkMyTTS();

    void soundStart(char *text);        /* returns when the text is spoken or stopped */
    void soundStop();
    void nkCreateTTs();                 /* reads the settings */

    bool m_playing;             /* +0x00 */
    TTSParam m_param;           /* +0x04 */
};

#endif
