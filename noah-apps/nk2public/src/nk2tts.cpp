// NK2TTS (see nk2tts.h). Vendor object 11, first part (0x439c70..0x43a550).

#include "nk2tts.h"

#include <qstring.h>
// RE: the vendor object has a copy of QGList's vtable and count(): it includes a header that
// pulls in qglist.h (which one is not known; this one does)
#include <qdir.h>
#include <config.h>

#include <stdlib.h>
#include <unistd.h>

pthread_mutex_t access_thread_state = PTHREAD_MUTEX_INITIALIZER;

static QString s_ttsResource = QString(getenv("OPIEDIR")) + "/data/tts/Resource.dat";

NK2TTS::~NK2TTS()
{
}

bool NK2TTS::isPlaying()
{
    return TTS_GetCurrentState() == 1 || TTS_GetCurrentState() == 2;
}

int NK2TTS::speak(const char *text)
{
    if (isPlaying())
        return -1;
    if (!text)
        return -1;
    if (TTS_PlaySound(&m_param, text) == 3)
        return 0;
    m_speaking = TRUE;
    do {
        pthread_mutex_lock(&access_thread_state);
        if (TTS_GetCurrentState() != 1) {
            pthread_mutex_unlock(&access_thread_state);
            break;
        }
        pthread_mutex_unlock(&access_thread_state);
        usleep(50000);
    } while (m_speaking);
    m_speaking = FALSE;
    return 1;
}

void NK2TTS::stop()
{
    pthread_mutex_lock(&access_thread_state);
    if (isPlaying())
        TTS_PlayStop();
    pthread_mutex_unlock(&access_thread_state);
}

void NK2TTS::loadConfig()
{
    Config cfg("tts", Config::User);
    cfg.setGroup("config");
    m_param.volume = cfg.readNumEntry("Volume", 0);
    m_param.speed = cfg.readNumEntry("VoiceSpeed", 0);
    m_param.tone = cfg.readNumEntry("VoiceTone", 0);
    m_param.language = cfg.readNumEntry("Language", 0);
    m_param.role = cfg.readNumEntry("Role", 0);
}

NK2TTS::NK2TTS()
{
    m_speaking = FALSE;
    TTS_Init(s_ttsResource.latin1());
    loadConfig();
}
