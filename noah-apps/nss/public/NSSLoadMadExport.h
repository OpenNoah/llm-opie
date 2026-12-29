#ifndef NSSLOADMADEXPORT_H
#define NSSLOADMADEXPORT_H

#include <qobject.h>
#include <qstring.h>

class QTimer;

// Plays a recording with libmadplayer, which is loaded when the first player is made.
class NSSPLayMp3 : public QObject
{
    Q_OBJECT
public:
    enum PlayState { STOPPED, PAUSED, PLAYING, DESTROYED };

    NSSPLayMp3();
    ~NSSPLayMp3();

    void addRef();
    void removeRef();
    int getState() const { return state; }
    int getRefCount() const { return refcount; }
    bool isOnIdle();
    void playmp3( const QString &file, int times );
    void pausemp3();
    void continuemp3();
    void stopmp3();
    void destorymp3();

    static int     refcount;
    static void   *sohandle;
    static bool    initMp3Ok;
    static QTimer *m_chechTimer;
    static int     state;               // PlayState

signals:
    void mp3playover();
    void otherplay();

private slots:
    void playover();
};

// The functions of libmadplayer without a player.
class NSSLoadMadExport
{
public:
    static bool openMadExportHandle();
    static bool InitMp3();
    static int StopMp3();
    static int IsMp3OnIdle();
    static int repeatPlaymp3( const char *file, int times );
    static int DestroyMp3();
    static int PauseMp3Play();
    static int ContinueMp3Play();

    static void *m_handle;
    static bool  m_ok;
};

#endif
