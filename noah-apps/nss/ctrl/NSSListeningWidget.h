#ifndef NSSLISTENINGWIDGET_H
#define NSSLISTENINGWIDGET_H

#include <qlist.h>
#include "NSSExerciseBase.h"

class QTimer;
class QVBoxLayout;
class NSSPLayMp3;
class NSSPushButton;

// Questions about a recording that can be played a limited number of times.
class NSSListeningWidget : public NSSExerciseBase
{
    Q_OBJECT
public:
    NSSListeningWidget( QWidget *parent );
    ~NSSListeningWidget();

    virtual void setContent( void *data );
    virtual void setStat( int state );
    virtual void setExamWidth( int width );
    virtual void setExamEnabled( bool on );
    void setPlayNumber( int number );

private slots:
    void playmp3();
    void showYuanwen();
    void testplaymp3();
    void playstattChanged( int state );
    void otherplaying();
    void playfinished();

private:
    void initUI();
    void changePlayBt();

    QString                m_mp3File;
    QString                m_text;
    NSSPushButton         *m_pPlay;
    NSSPushButton         *m_pShowText;
    int                    m_number;        // so often it can still be played
    QList<NSSExerciseBase> m_questions;
    QVBoxLayout           *m_pLayout;
    int                    m_playState;     // NSSPLayMp3::PlayState
    QTimer                *m_pTimer;
    bool                   m_bStarting;

    static NSSPLayMp3 *m_mp3player;
};

#endif
