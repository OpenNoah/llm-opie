// NK2TTS: reads text aloud with the TTS engine (libTTS), with the user's "tts" settings.
//
// Reconstructed from the HandBookcase binary.

#ifndef NK2TTS_H
#define NK2TTS_H

#include <pthread.h>
#include "tts.h"

// Guards the engine's state queries; defined here (an exported global of the app).
extern pthread_mutex_t access_thread_state;

class NK2TTS
{
public:
    NK2TTS();
    ~NK2TTS();

    bool isPlaying();
    void stop();
    // Speaks text (GBK) and waits until done. 1: spoken, 0: the engine refused,
    // -1: already speaking or no text.
    int speak(const char *text);

private:
    void loadConfig();

    TTSParam m_param;
    bool m_speaking;
};

#endif // NK2TTS_H
