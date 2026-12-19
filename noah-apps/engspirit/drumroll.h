/*
 * drumroll.h: the drum game's scrolling beat strip (vendor TU
 * 0x58e1a8..0x5929c8, moc TU 0x6a0f80..0x6a16f0).
 */
#ifndef DRUMROLL_H
#define DRUMROLL_H

#include <qwidget.h>
#include <qstring.h>
#include <string>
#include <vector>

class QTimer;
class QPixmap;

/* size 12: one letter on the strip */
struct RollString
{
    int time;                       /* +0x0 ms from the start of the song */
    QChar ch;                       /* +0x4 */
    int type;                       /* +0x8 drum picture 1..3 */

    RollString();
};

/* size 192 */
class QDrumRoll : public QWidget
{
    Q_OBJECT
public:
    QDrumRoll(QWidget *parent, const char *name);
    ~QDrumRoll();
    bool IsEnd();
    int ClickDrum(QChar &c);
    void Clear();
    void StopRoll();
    void paintRoll();
    void StartRoll();
    void SetRollString(const QString &word, const std::string &ti, const std::string &mp3);
protected slots:
    void paintEvent(QPaintEvent *e);
    void OnTimer();
signals:
    void FinishedPlay();
private:
    std::vector<RollString> rolls;  /* +0x9c */
    QTimer *timer;                  /* +0xa8 30 ms tick */
    int cur_time;                   /* +0xac ms since StartRoll() */
    QPixmap *drums[3];              /* +0xb0 Drum/1..3.png */
    std::string mp3;                /* +0xbc the song */
};

#endif
