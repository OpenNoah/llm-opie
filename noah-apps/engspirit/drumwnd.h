/*
 * drumwnd.h: the drum game window (vendor TU 0x5929c8..0x595e30, moc TU
 * 0x6a16f0..0x6a1f40).
 */
#ifndef DRUMWND_H
#define DRUMWND_H

#include <qwidget.h>
#include <qstring.h>
#include <qstringlist.h>

#include "colortextchain.h"
#include "gamemusiclist.h"

class QPixmap;
class QDrumRoll;
class QPetContentRatioBtn;
class myButton;
class WordQueue;

/* size 264 */
class DrumMainWnd : public QWidget
{
    Q_OBJECT
public:
    DrumMainWnd(WordQueue &queue, QWidget *parent, const char *name);
    ~DrumMainWnd();
    void RepaintUI(int result);
    void RandomRollString(const QString &word);
    void RefreshWord();
    void InitWord(WordQueue *queue);
    void InitUI();
    void ClickDrum();
protected:
    void paintEvent(QPaintEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
private slots:
    void RatioChange(int pos);
    void Start();
    void FinishedPlay();
    void ExitBtnClick();
    void NextBtnClick();
    void PlaySound();
private:
    QString word;                   /* +0x9c */
    QString phon;                   /* +0xa0 */
    QStringList explanation;        /* +0xa4 */
    QString example;                /* +0xa8 the example sentence, ASCII part */
    QString unused;                 /* +0xac */
    QDrumRoll *roll;                /* +0xb0 */
    DrumColorTextChain chain;       /* +0xb4 the example with blanks */
    QPixmap *results[4];            /* +0xd8 cool, good, bad, miss */
    GameMusicList music;            /* +0xe8 */
    WordQueue *queue;               /* +0xf4 */
    int cur;                        /* +0xf8 current word */
    int count;                      /* +0xfc number of words */
    QPetContentRatioBtn *ratio;     /* +0x100 explanation pager */
    myButton *sound_btn;            /* +0x104 */
};

/* exe_drumgame() is declared in wordqueue.h. */

#endif
