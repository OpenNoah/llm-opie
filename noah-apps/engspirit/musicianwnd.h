/*
 * musicianwnd.h: the piano game window (vendor TU 0x59fd80..0x5a73f8, moc TU
 * 0x6a1f40..0x6a2960).
 */
#ifndef MUSICIANWND_H
#define MUSICIANWND_H

#include <qwidget.h>
#include <qstring.h>
#include <qstringlist.h>
#include <vector>

#include "colortextchain.h"
#include "gamemusiclist.h"
#include "timeinfochain.h"

class QTimer;
class QPianoKey;
class QPetContentRatioBtn;
class myButton;
class WordQueue;

/* size 332 */
class MusicianMainWnd : public QWidget
{
    Q_OBJECT
public:
    MusicianMainWnd(WordQueue &queue, QWidget *parent, const char *name);
    ~MusicianMainWnd();
    bool IsPlaying();
    bool IsAllRight();
    void StartManualPlay();
    void SetPianoKey();
    void InitUI();
    void PaintUI();
    void RefreshWord();
    void InitWord(WordQueue *queue);
    void InputEnd();
    void StopManualPlay();
protected:
    void mousePressEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
private slots:
    void RatioChange(int pos);
    void Start();
    void ExitBtnClick();
    void NextBtnClick();
    void DoNext();
    void PlayBtnClick();
    void OnTimer();
    void OnMp3CheckTimer();
    void OnPianoKey(int key, QChar c);
    void PlaySound();
private:
    QTimer *play_timer;             /* +0x9c replays the keys pressed (10 ms) */
    QPianoKey *piano;               /* +0xa0 */
    QTimer *mp3_timer;              /* +0xa4 waits for the song to end */
    QString word;                   /* +0xa8 */
    QString phon;                   /* +0xac */
    QStringList explanation;        /* +0xb0 */
    QString relation;               /* +0xb4 "同音词" etc., or empty */
    MusicianColorTextChain chain;   /* +0xb8 the word: colours of the keys */
    MusicianColorTextChain input;   /* +0xdc the letters played */
    int cur_pos;                    /* +0x100 position in chain, -1 at the end */
    GameMusicList music;            /* +0x104 */
    std::vector<TimeInfo> times;    /* +0x110 the song's notes */
    int music_idx;                  /* +0x11c index in music */
    std::vector<int> keys;          /* +0x120 keys pressed */
    WordQueue *queue;               /* +0x12c */
    int cur;                        /* +0x130 current word */
    int count;                      /* +0x134 number of words */
    int unused;                     /* +0x138 */
    int tick;                       /* +0x13c play_timer ticks */
    int play_idx;                   /* +0x140 next key to replay */
    QPetContentRatioBtn *ratio;     /* +0x144 explanation pager */
    myButton *sound_btn;            /* +0x148 */
};

/* exe_pianogame() is declared in wordqueue.h. */

#endif
