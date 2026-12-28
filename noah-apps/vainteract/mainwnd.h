#ifndef MAINWND_H
#define MAINWND_H

#include <qapplication.h>
#include <qbrush.h>
#include <qevent.h>
#include <qfile.h>
#include <qimage.h>
#include <qlist.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qrect.h>
#include <qtextcodec.h>
#include <string.h>
#include <sys/time.h>
#include "nmqwidget.h"
#include "qbtnbar.h"

class playList;
class wordTaxis;
class fillBlank;

enum PLAY_TYPE { PLAY_CURRENT, PLAY_PREVIOUS, PLAY_NEXT, PLAY_OPEN };

/* What the timer does; the numbers left out are not used */
enum mp4_cmd {
    CMD_REPLAY = 3,             // hear the own voice
    CMD_RECORD = 4,
    CMD_REPEAT = 15,            // the sentence again
    CMD_REPEAT_AB = 16,
    CMD_RECORD_END = 17,
    CMD_REPLAY_END = 18,
    CMD_PERSONATE = 19,         // the sentence was played: record
    CMD_PLAY = 20,
    CMD_CONTINUE = 21,
    CMD_OPEN = 22,
    CMD_NONE = 23
};

/* What was interrupted by a pause */
enum PAUSE_STATE { PAUSE_REPEAT, PAUSE_AB, PAUSE_PERSONATE, PAUSE_PLAY, PAUSE_NONE };

enum { RECORD_NONE, RECORD_RUN, RECORD_PAUSE, REPLAY_RUN, REPLAY_PAUSE };

/* PlayMp4MediaFileA(): all of the screen or a rectangle */
enum { MODE_FULL = 4, MODE_RECT = 5 };

/* A sentence; times in 0.1 s. The first line is English, the second Chinese */
struct SUBTITLE_INFO
{
    unsigned int start;
    unsigned int end;
    QString text;
};

class mainWnd : public NMQWidget
{
    Q_OBJECT
public:
    mainWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~mainWnd();

    bool PlayMP4(PLAY_TYPE type);
    void PauseMP4();
    int StopMP4(int redraw);
    int Setvolume(int vol);
    void setvolMute(bool on);
    void setMP4playPos(int pos);
    void setMP4playAB(int a, int b);
    int readPlayPos();
    void setFullScreen(bool full);
    void run_dallycmd(mp4_cmd cmd);
    void OutputMsg(const QRect &r, const QPixmap &background, const QString &s, int align, const QColor &color,
                   int size);

    int GetButtonIntervalWidth(WindowDecorationInterface::Button);
    QImage GetButtonImage(WindowDecorationInterface::Button, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button);
    QString GetButtonTip(WindowDecorationInterface::Button);

    void playFile(const char *name)
    {
#ifdef __mips__
        strcpy(file, name);
#else
        file[0] = 0;
        strncat(file, name, sizeof(file) - 1);
#endif
        char *p = strstr(file, ".srt");
        if (p)
            strcpy(p, ".avi");
        QString s = QTextCodec::codecForName("gbk")->toUnicode(file);
        if (QFile::exists(s)) {
            cmd = CMD_PLAY;
            cmdTimer = startTimer(500);
        }
    }
    void openList()
    {
        cmd = CMD_OPEN;
        cmdTimer = startTimer(5);
    }

    int volume;
    QString skinPath;
    char file[260];
    struct timeval lastTime;    // of Escape in an exercise; not used
    bool hasSubtitle;
    bool playNext;              // the next file follows
    int unused1;
    mp4_cmd cmd;
    int playTimer;
    int cmdTimer;
    int study;                  // 1: an exercise is open
    bool filter;                // no input yet

public slots:
    void testdsp();

protected:
    bool eventFilter(QObject *, QEvent *);
    void timerEvent(QTimerEvent *);
    void paintEvent(QPaintEvent *);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *);
#endif
    void mouseReleaseEvent(QMouseEvent *);
    void mouseDoubleClickEvent(QMouseEvent *);
    void closeEvent(QCloseEvent *);

private:
    bool commandPlay(char *name);
    void run_btncmd();
    bool initSubtitleFile(const char *name, int &start, int &size, int &key);
    bool loadSubtitle();
    SUBTITLE_INFO *findSubtitle(int time);
    void updateSubtitle();
    bool enterWordTaxis();
    bool enterFillBlank();
    void enterRepeatPlay();
    bool enterPersonate();
    void Recordenter();
    void Recordstop(bool);
    void Replayenter();
    void Replaystop();

    QTextCodec *codec;
    QBtnBar *btnBar;
    mp4_status state;
    int playMode;
    bool mute;
    int total;                  // 0.1 s
    int position;
    int language;               // of the subtitle: 0 all, 1 first line, 2 the others
    QString text;               // the subtitle shown
    PAUSE_STATE pauseState;
    bool recordPending;
    QPixmap hintPixmap;         // behind the messages
    QRect hintRect;
    char recordFile[260];
    int savedPos;               // not used
    int unused2;
    int recordTime;             // s
    int fileStart;              // of a film with subtitles in one file
    int fileSize;
    int fileKey;
    int repeats;
    bool inactive;
    struct timeval startTime;   // of recording, replaying or a pause after it
    int recordState;
    playList *list;
    wordTaxis *taxis;
    fillBlank *blank;
    int unused3;
    QFile subtitleFile;
    QList<SUBTITLE_INFO> subtitles;
    QImage unusedImage;
    int unused4;
    SUBTITLE_INFO *current;
#ifdef NOAH_HOST_PORT
    QString hint;               // shown over the film
#endif
    QBrush brush;               // not used
    QPainter painter;
    QRect textRect;
    QRect filmRect;             // not used
    QRect unusedRect;
    int unused5;
    int aPos;                   // the repeated part, 0.1 s
    int bPos;
};

#endif
