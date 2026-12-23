#ifndef TVVIEWWND_H
#define TVVIEWWND_H

// TVViewWnd: the text reader. A modal, maximised window that lays the text out in lines
// (m_lines), draws a screenful in the chosen font size, colour and background, with
// the keywords (red) and the last "Find" text (blue) marked, and a bottom bar with the
// page number and Home/Prior/Next/End. A tap-and-drag selects text and offers
// "capture word" and "translate"; a double tap toggles full screen. The title bar has
// find, tts (read the screen aloud, page by page), add bookmark, option and fullscreen.

#include <nmqdialog.h>
#include <qstringlist.h>
#include <vector>
#include <pthread.h>
#include "../../libTTS/tts.h"

class QScrollBar;
class QLabel;
class QPainter;
class TVSkinButton;
struct DictMap;

// Exported globals of the vendor object (names the vendor's). m_playMode holds the
// "tts" settings that are passed to TTS_PlaySound; the other two are unused.
extern bool pthread_state;
extern TTSParam m_playMode;
extern pthread_mutex_t access_thread_mutex;

// Milliseconds since the epoch (wraps), 0 if gettimeofday fails.
long tv_get_now_time();
// Prints "<tag>:" (or "now time is:") and the current date and time (debug helper,
// unused).
void print_debug_run_time(const char *tag);

class TVViewWnd : public NMQDialog
{
    Q_OBJECT
public:
    // Shows the file at path (the caption is "txt view").
    TVViewWnd(char *path, QWidget *parent = 0, const char *name = 0);
    // Shows text (GBK) with the caption title (GBK, cut to 120 pixels), starting at the
    // line holding byte pos; keyword: blank-separated words to mark, or 0. name is not
    // used (the object is always "libTxtView_viewwnd").
    TVViewWnd(char *title, char *text, long pos, char *keyword, QWidget *parent = 0,
              const char *name = 0);
    ~TVViewWnd();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

    void LoadFile(char *path);
    // Reads the text aloud from the current screen on, screen by screen, until the end
    // or stopTTS (runs on its own thread, started by procTTSClicked).
    void startTTS();

signals:
    void selectedText(const QString &text, const QRect &rect, const QPoint &pos, bool moved);

public slots:
    void procLine(int line);
    void procDownClicked();
    void procUpClicked();
    void procPageDownClicked();
    void procPageUpClicked();
    void procHomeClicked();
    void procEndClicked();
    void procFullScreenClicked();
    void procOptionClicked();
    void procBookmarkClicked();
    void procTTSClicked();
    void procFindClicked();

private slots:
    void procTranslate(QString text);
    void procCaptureWord(const QString &text, const QRect &rect, const QPoint &pos);
    void procSelectedText(const QString &text, const QRect &rect, const QPoint &pos, bool moved);

protected:
#ifdef NOAH_HOST_RESIZE
    // A window of any size: the text laid out for its width.
    virtual void resizeEvent(QResizeEvent *e);
#endif
    virtual void closeEvent(QCloseEvent *e);
    virtual void mousePressEvent(QMouseEvent *e);
    virtual void mouseMoveEvent(QMouseEvent *e);
    virtual void mouseReleaseEvent(QMouseEvent *e);
    virtual void mouseDoubleClickEvent(QMouseEvent *e);
    virtual void keyPressEvent(QKeyEvent *e);
    virtual void paintEvent(QPaintEvent *e);
    virtual void timerEvent(QTimerEvent *e);

    void init();
    void iniMember();
    void initUI();
    void initTTS();
    void loadConfig();
    void typeset();
    int lineHeight();
    int calcLines();
    void setCurrentLine(int line);
    void drawScreen();
    void freshBottomBar();
    void setBottomBarState();
    void stopTTS();
#ifdef NOAH_HOST_PORT
    QString readingText(uint &pos, uint line);
    void readPage();
#endif
    // The text between two points of the screen: returns 0 and the first and last
    // index in *start and *end (widened to whole words), or -1. word is not used.
    int indexBetween2Point(QPoint &p1, QPoint &p2, long *start, long *end, bool word);
    QString dataBetween2Point(QPoint &p1, QPoint &p2);

private:
    QScrollBar   *m_scrollBar;
    QLabel       *m_bottomBar;
    DictMap      *m_map;            // the mapped file (path constructor)
    QPainter     *m_painter;        // on this window, for the whole lifetime
    QString       m_text;
    std::vector<unsigned long> m_lines;    // index of the first character of each line
    unsigned long m_curLine;        // first line on the screen
    unsigned long m_lastLine;       // last line on the screen
    int           m_pageLines;      // lines per screen
    int           m_textTop;        // text area: 26/304x194, full screen 0/320x240
    int           m_textWidth;
    int           m_textHeight;
    bool          m_ready;          // the layout is complete (drawScreen draws)
    bool          m_pressed;
    bool          m_moved;          // held longer than 50 ms
    bool          m_dblClicked;
    QPoint        m_pressPos;
    QPoint        m_releasePos;
    long          m_pressTime;
    long          m_moveTime;
    long          m_selStart;       // selected characters, -1: none
    long          m_selEnd;
    bool          m_fullScreen;
    bool          m_ttsRunning;
    bool          m_ttsStop;        // stopTTS asks the reading thread to stop
#ifdef NOAH_HOST_PORT
    int           m_readTimer;      // instead of the reading thread
    uint          m_readPos;        // the first character not read yet
#endif
    QStringList   m_keywords;
    uint          m_maxKeyLen;
    QString       m_findText;
    QLabel       *m_pageLabel;
    TVSkinButton *m_home;
    TVSkinButton *m_prior;
    TVSkinButton *m_next;
    TVSkinButton *m_end;
    int           m_timerId;
    int           m_ttsResult;      // 1: audio busy, 2: read
    int           m_fontSize;
    long          m_fontColor;
    int           m_background;
    bool          m_busy;           // a title button is being handled
    int           m_unused;         // never used (keeps the vendor size, 368)
};

#endif
