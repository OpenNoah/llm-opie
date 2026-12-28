#ifndef VPLAYER_H
#define VPLAYER_H

#include <qlabel.h>
#include <qpainter.h>
#include <qpixmap.h>
#include "nmqdialog.h"
#include "qbtnbar.h"
#include "vplaylist.h"
#include "vtitlebar.h"

enum PLAY_TYPE { PLAY_CURRENT, PLAY_PREVIOUS, PLAY_NEXT, PLAY_OPEN };
enum mp4_cmd { CMD_PLAY = 1, CMD_OPEN = 3, CMD_NONE = 4 };

struct T_PLAY_PARAMETER
{
    char *fileName;
    int fileType;               // 1: *.avy, the longer key
    int offset;                 // of the film in the file
    QVector<T_LISTCON> list;
};

/* The film of a lesson, full screen */
class VPlayer : public NMQDialog
{
    Q_OBJECT
public:
    VPlayer(T_PLAY_PARAMETER *param, QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0);
    ~VPlayer();

    void initFirstPlay(QString &timeStart);
    bool PlayMP4(PLAY_TYPE type);
    void PauseMP4();
    int StopMP4(int redraw);
    bool SetPlayervolume(int vol);
    void setvolMute(bool on);
    void setMP4playPos(int pos);

public slots:
    int testdsp();

private slots:
    void playCurVido();

protected:
    bool eventFilter(QObject *, QEvent *);
    void timerEvent(QTimerEvent *);
    void mouseReleaseEvent(QMouseEvent *);
    void mouseDoubleClickEvent(QMouseEvent *);
    void keyPressEvent(QKeyEvent *);
    void paintEvent(QPaintEvent *);
    void closeEvent(QCloseEvent *);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *);
#endif

private:
    void getKeyAndVLen();
    int bytesChar2Int(char a, char b);
    int timeString2Int(const QString &time);
    int curTimeLabPlayingPos();
    int curTimeLabTotalTime();
    bool commandPlay(T_LISTCON *file);
    void run_dallycmd(mp4_cmd cmd);
    void run_btncmd();

public:
    QString skinPath;
    int playMode;
    int playTimer;
    int cmdTimer;
    int seekTimer;
    T_LISTCON *file;            // the part that plays
    mp4_cmd cmd;
    int volume;
    mp4_status state;
    int total;                  // 1/10 s
    bool playNext;
    bool mute;
    bool pausedByOther;
    bool inactive;
    int oldVolume;
    int timeStart;              // of the part, 1/10 s
    VTitleBar *titleBar;
    QBtnBar *btnBar;
    VPlayList *list;
    int unused1;
    QLabel *waitLabel;
    bool filter;
    QPixmap picture;            // of the film, while it pauses
#ifndef NOAH_HOST_PORT          // it would keep the window's first surface
    QPainter unusedPainter;
#endif
    T_PLAY_PARAMETER *param;
    int length;
    char *keyFile;
    int fileType;
#ifdef NOAH_HOST_PORT
    QByteArray key;             // of the film: it goes into no file
#endif
};

#endif
