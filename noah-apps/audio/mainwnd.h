#ifndef MAINWND_H
#define MAINWND_H

#include <qfile.h>
#include <qimage.h>
#include <qlist.h>
#include <qlistview.h>
#include <qmovie.h>
#include <qpainter.h>
#include <qrect.h>
#include <qwidget.h>
#include "button3state.h"
#include "button4state.h"
#include "playerprogress.h"

class NMFileBrowser;
class searchWnd;

/* A line of the text of a song */
struct SUBTITLE_INFO
{
    unsigned long time;         // 0.1 s
    QString text;
};

enum { BUTTONS = 17 };

/* The pictures of the time */
struct TIMEIMAGES
{
    QImage background;          // of the window
    QImage digits[11];          // 0 to 9, colon
};

/* The pictures and places of a skin */
struct AUDIO
{
    const char *background;
    const char *pause;
    const char *pauseClicked;
    const char *mute;
    const char *muteClicked;
    QRect time;
    QRect totalTime;
    QRect list;
    QRect subtitle;
    const char *normal[BUTTONS];
    const char *clicked[BUTTONS];
    const char *gray[BUTTONS];
    QRect rect[BUTTONS];
};

class mainWnd : public QWidget
{
    Q_OBJECT
public:
    mainWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~mainWnd();

    QListViewItem *addItem2List(const QString &file, bool save);

public slots:
    void play(char *file, bool inList);

private slots:
    void play(QListViewItem *);
    void releasedPlay();
    void releasedStop();
    void releasedPrevious();
    void releasedNext();
    void releasedVolume();
    void releasedABSegment();
    void adjustProgress();
    void stopUpdateProgress();
    void adjustVolume(int);
    void releaseAdd();
    void releaseDelete();
    void releaseClear();
    void releaseModedown();
    void releaseSkindown();
    void releaseSearch();
    void releaseListen();
    void addItem();
    void movieUpdated(const QRect &);

protected:
    bool event(QEvent *);
    bool eventFilter(QObject *, QEvent *);
    void customEvent(QCustomEvent *);
    void timerEvent(QTimerEvent *);
    void paintEvent(QPaintEvent *);
    void keyPressEvent(QKeyEvent *);
    void keyReleaseEvent(QKeyEvent *);
    void mouseReleaseEvent(QMouseEvent *);

private:
    void initializeWnd();
    void loadPixmap(AUDIO *skin);
    void updateList(int first, bool search);
    bool getCurMp3(char *file);
    bool nextMp3();
    bool previousMp3();
    void ISMp3(char *file);
    void drawTimePixmap(const QRect &rect, const char *time);
    void setABSegmentImage();
    bool initSubtitleFile(const char *file);
    bool loadSubtitle(QFile &file);
    SUBTITLE_INFO *findSubtitle(int time);

    enum { Stopped, Playing, Paused };
    enum { Mp3, Wma, Wav };
    enum { Once = 1000, Cycle, Order, CycleAll, Random };

    unsigned int aTime;                 // the part between them is repeated; 0: not set
    unsigned int bTime;
    int state;
    bool updateProgress;
    QPainter unusedPainter;
    QListView *list;                    // columns: "seleted", "pathFile", "name", "sort"
    QListViewItem *current;
    QMovie *movie;
    NMFileBrowser *browser;
    searchWnd *search;
    struct {                            // in /Settings/audio.config
        int mode;
        char unused;
        unsigned char skin;
    } config;
    bool listen;                        // keys and mouse are locked
    TIMEIMAGES *images;
    char timeText[20];
    char totalText[20];
    int savedVolume;                    // while mute
    char currentFile[256];
    playerProgress *progress;
    button3State *exitButton;
    button3State *minimizeButton;
    button4State *playButton;
    button3State *stopButton;
    button3State *previousButton;
    button3State *nextButton;
    button4State *volumeButton;
    button3State *abButton;
    playerProgress *volume;
    button3State *addButton;
    button3State *deleteButton;
    button3State *clearButton;
    button3State *modeButton;
    button3State *skinButton;
    button3State *searchButton;
    button3State *listenButton;
    int seekTimer;
    int type;
    QWidget *widgets[BUTTONS];          // the same in the order of AUDIO
    SUBTITLE_INFO *subtitle;
    QList<SUBTITLE_INFO> subtitles;
};

#endif
