#ifndef MAINWND_H
#define MAINWND_H

#include <qpainter.h>
#include <string.h>
#include "nmqwidget.h"
#include "qbtnbar.h"

class playList;

enum PLAY_TYPE { PLAY_CURRENT, PLAY_PREVIOUS, PLAY_NEXT, PLAY_OPEN };
enum mp4_cmd { CMD_PLAY = 1, CMD_OPEN = 3, CMD_NONE = 4 };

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
    void run_dallycmd(mp4_cmd cmd);

    void playFile(const char *name)
    {
#ifdef __mips__
        strcpy(file, name);
#else
        file[0] = 0;
        strncat(file, name, sizeof(file) - 1);
#endif
        cmd = CMD_PLAY;
        cmdTimer = startTimer(50);
    }
    void openList()
    {
        cmd = CMD_OPEN;
        cmdTimer = startTimer(5);
    }

    QBtnBar *btnBar;
    playList *list;
    int unused;
    bool filter;                // no input yet
    QString skinPath;

public slots:
    void testdsp();

protected:
    bool eventFilter(QObject *, QEvent *);
    void timerEvent(QTimerEvent *);
    void paintEvent(QPaintEvent *);
    void keyPressEvent(QKeyEvent *);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *);
#endif
    void mouseReleaseEvent(QMouseEvent *);
    void mouseDoubleClickEvent(QMouseEvent *);
    void closeEvent(QCloseEvent *);

private:
    int commandPlay(char *name);
    void run_btncmd();

    int playMode;
    int playTimer;
    int cmdTimer;
    int seekTimer;
    char file[256];
    mp4_cmd cmd;
    int volume;
    mp4_status state;
    int total;                  // 0.1 s
public:
    bool playNext;              // the next file follows
private:
    bool mute;
    bool pausedByOther;         // while another window is active
    bool inactive;
    int readTimer;
    int oldVolume;
    QPainter unusedPainter;
};

#endif
