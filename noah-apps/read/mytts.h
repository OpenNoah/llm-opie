// nkMyTTS: reads a text or what a text view shows aloud, with the user's "tts" settings.

#ifndef MYTTS_H
#define MYTTS_H

#include <qobject.h>
#include <qstring.h>
#include <nmqtextview.h>
#include <autoscreen.h>
#include "tts.h"

#define TTS_MAX_LEN 102400

class nkMyTTS : public QObject, public TTSPlayer
{
    Q_OBJECT
public:
    nkMyTTS();
    ~nkMyTTS();

    /* 0: started; -5: no text; else the engine's error */
    int soundStart(char *text);
    int soundStart(QString text);
    void soundStop();
    bool TTSIsPlaying();
    /* Reads the view aloud and scrolls it along */
    void sendToAutoScreen(NMQTextView *view);
    virtual void playTTS(QString text, bool first);

public slots:
    void playIsOver();

private:
    void nkCreateTTs();             // reads the settings
    void richTxtToTxt(unsigned char *src, unsigned char *dst);  // without the "<br>"

    AutoScreen *m_auto;             // +40
    TTSParam m_param;               // +44
    bool m_playing;                 // +64
};

#endif
