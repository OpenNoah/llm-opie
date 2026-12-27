// nkMyTTS (see mytts.h).

#include "mytts.h"
#include <iostream>
#include <stdlib.h>
#include <string.h>
#include <qpe/config.h>

static QString s_resource = QString(getenv("OPIEDIR")) + "/data/tts/Resource.dat";

nkMyTTS::nkMyTTS()
{
    m_auto = NULL;
    m_playing = false;
    m_auto = new AutoScreen();
    connect(m_auto, SIGNAL(finishAutoScreen ()), this, SLOT(playIsOver()));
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

void nkMyTTS::playTTS(QString text, bool)
{
    if (!m_playing)
        soundStop();
    else
        soundStart(text);
}

int nkMyTTS::soundStart(QString text)
{
    char src[TTS_MAX_LEN];
    char dst[TTS_MAX_LEN];
    if (text.isEmpty())
        return 0;
    memset(src, 0, sizeof(src));
    memset(dst, 0, sizeof(dst));
#ifdef __mips__
    strcpy(src, text.local8Bit());
#else
    strncpy(src, text.local8Bit(), sizeof(src) - 1);        // vendor: no check
#endif
    richTxtToTxt((unsigned char *)src, (unsigned char *)dst);
    return soundStart(dst);
}

void nkMyTTS::sendToAutoScreen(NMQTextView *view)
{
    m_playing = true;
    m_auto->procScrollScreen(view, this);
}

int nkMyTTS::soundStart(char *text)
{
    if (!text || !*text)
        return -5;
    return TTS_PlaySound(&m_param, text);
}

void nkMyTTS::soundStop()
{
    TTS_PlayStop();
    m_auto->stopTimer();
    m_playing = false;
}

bool nkMyTTS::TTSIsPlaying()
{
    return m_playing;
}

void nkMyTTS::richTxtToTxt(unsigned char *src, unsigned char *dst)
{
    int i = 0;
    while (src[i] != 0) {
        if (src[i] > 0x80) {
            *dst++ = src[i++];
#ifndef __mips__
            if (src[i] == 0)            // half a character at the end
                break;
#endif
            *dst++ = src[i++];
        } else if (src[i] == '<' && src[i + 1] == 'b' && src[i + 2] == 'r' && src[i + 3] == '>') {
            i += 4;
        } else {
            *dst++ = src[i++];
        }
    }
}

void nkMyTTS::playIsOver()
{
    m_playing = false;
}
