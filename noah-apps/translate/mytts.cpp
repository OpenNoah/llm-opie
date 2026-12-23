/*
 * mytts.cpp: nkMyTTS (see mytts.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <string.h>
#include <qstring.h>
#include <qapplication.h>
#include <config.h>
#include "mytts.h"
#ifdef NOAH_HOST_PORT
#include <unistd.h>
#endif

static QString s_resource = QString(getenv("OPIEDIR")) + "/data/tts/Resource.dat";

nkMyTTS::nkMyTTS()
{
    m_playing = FALSE;
    TTS_Init(s_resource.latin1());
    nkCreateTTs();
}

nkMyTTS::~nkMyTTS()
{
    soundStop();
}

void nkMyTTS::nkCreateTTs()
{
    memset(&m_param, 0, sizeof(m_param));
    Config cfg("tts", Config::User);
    cfg.setGroup("config");
    m_param.volume = cfg.readNumEntry("Volume", 0);
    m_param.speed = cfg.readNumEntry("VoiceSpeed", 0);
    m_param.tone = cfg.readNumEntry("VoiceTone", 0);
    m_param.language = cfg.readNumEntry("Language", 0);
    m_param.role = cfg.readNumEntry("Role", 0);
}

/* The event loop runs while the engine speaks: a second click on the button,
   Back or a closing window call soundStop from inside this loop. */
void nkMyTTS::soundStart(char *text)
{
    soundStop();
    if (!text || !*text)
        return;
    TTS_PlaySound(&m_param, text);
    m_playing = TRUE;
    for (;;) {
        if (!TTS_GetCurrentState())
            break;
        qApp->processEvents();
#ifdef NOAH_HOST_PORT
        usleep(10000);          /* not a whole CPU */
#endif
    }
    m_playing = FALSE;
}

void nkMyTTS::soundStop()
{
    if (TTS_GetCurrentState()) {
        TTS_PlayStop();
        m_playing = FALSE;
    }
}
