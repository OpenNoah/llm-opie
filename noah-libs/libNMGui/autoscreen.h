/*
 * autoscreen.h: AutoScreen (libNMGui), which reads an NMQTextView aloud page
 * by page through a TTSPlayer the application provides. It polls libTTS's
 * TTS_GetCurrentState (loaded with dlopen) every 2 seconds; when the engine
 * is idle it scrolls one page and speaks the newly visible text, and at the
 * bottom it emits finishAutoScreen(). Member names are ours; sizeof 56.
 */
#ifndef AUTOSCREEN_H
#define AUTOSCREEN_H

#include <qobject.h>
#include <qstring.h>
#include <qpoint.h>

class QTimer;
class NMQTextView;

/* Implemented by the application (no symbols in the library: the vtable is
   emitted where it is used). */
class TTSPlayer
{
public:
    virtual void playTTS( QString text, bool first ) = 0;
};

/* libTTS's TTS_GetCurrentState through dlopen/dlsym: 0 when idle, -1 if
   the library or the symbol cannot be loaded. */
int dl_TTS_GetCurrentState();
/* Closes libTTS; TRUE if it was not open or was closed. */
bool ttsfunc_dlclose();

class AutoScreen : public QObject
{
    Q_OBJECT
public:
    AutoScreen();
    ~AutoScreen();
    void procScrollScreen( NMQTextView *view, TTSPlayer *player );
    void stopTimer();

signals:
    void finishAutoScreen();

public slots:
    void doAutoScreen();

private:
    QString getVisibleTxt( QPoint start );
#ifdef NOAH_HOST_PORT
    QString getVisibleTxt( QPoint start, int contentsY );
    void preloadNext();
#endif

    NMQTextView *m_view;            /* +0x24 */
    QPoint m_end;                   /* +0x28 the end of the text spoken so far
                                       (contents coordinates) */
    TTSPlayer *m_player;            /* +0x30 */
    QTimer *m_timer;                /* +0x34 2 s -> doAutoScreen */
};

#endif
