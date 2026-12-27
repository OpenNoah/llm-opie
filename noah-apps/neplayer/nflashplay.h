/*
 * nflashplay.h: NFlashPlay, the window of the player.
 */
#ifndef NFLASHPLAY_H
#define NFLASHPLAY_H

#include <qwidget.h>

/* NM_WPARAM and NM_LPARAM (nmal.h): may hold a pointer */
#ifdef _WIN64
typedef unsigned long long NFP_PARAM;
#else
typedef unsigned long NFP_PARAM;
#endif

/* the vendor's type for a character: signed */
typedef short WORD;

/* RE: a message parameter, as wide as a pointer: NM_WPARAM and NM_LPARAM */
#ifdef _WIN64
#define NFP_PARAM unsigned long long
#else
#define NFP_PARAM unsigned long
#endif

class IMHWFrame;
class QPixmap;
class fillBlank;
class popKeyboard;
class wordTaxis;

/* Messages the player's libraries send to the window; type() of the QCustomEvent */
enum {
    NFP_FINISHED = 1001,        /* the movie is over: the program ends */
    NFP_SHOW_HANDWRITE = 1012,
    NFP_HIDE_HANDWRITE = 1013,
    NFP_ADD_CHILD = 1014,       /* NFP_CHILD: keys of this widget go to a function */
    NFP_REMOVE_CHILD = 1015,
    NFP_CAPTURE_WORD = 1016,    /* NFP_WORD: look a word up */
    NFP_KEYBOARD = 1017,        /* the kind of keyboard */
    NFP_DEFAULT_KEYBOARD = 1018,
    NFP_VOLUME = 1019,
    NFP_HELP = 1020,            /* the name of the page */
    NFP_FILL_BLANK = 1021,      /* NFP_EXERCISE */
    NFP_WORD_TAXIS = 1022,
    NFP_TEXT = 1500,            /* on to the engine as 1016 */
    NFP_COMMAND = 1501          /* on to the engine as command 1015 */
};

typedef bool (*NFP_KEYFUNC)(QEvent *);

/* data() of the messages */
typedef struct {
    QWidget *widget;
    NFP_KEYFUNC func;
} NFP_CHILD;
typedef struct {
    const char *text;           /* GBK */
    QRect *rect;
} NFP_WORD;
typedef struct {
    const char *text;
    const char *result;
} NFP_EXERCISE;

#define NFP_CHILDREN 10

class NFlashPlay : public QWidget
{
    Q_OBJECT
public:
    NFlashPlay(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NFlashPlay();

    int ConstructNeplayer();
    int DestructNeplayer();
    int playLesson(unsigned char *file, unsigned long offset, unsigned long length, unsigned long type);
    int playLesson(QString &file);
    void QuitNeplayer();
    void PutMessage(QWidget *w, unsigned long message, NFP_PARAM wParam, NFP_PARAM lParam);

public slots:
    void closeIME(int);
    void slotAddChar(WORD);

protected:
    bool event(QEvent *);
    bool eventFilter(QObject *, QEvent *);
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);
    void mouseMoveEvent(QMouseEvent *);
    void keyPressEvent(QKeyEvent *);
    void keyReleaseEvent(QKeyEvent *);
    void paintEvent(QPaintEvent *);
    void customEvent(QCustomEvent *);

private:
    QWidget *m_child[NFP_CHILDREN];
    NFP_KEYFUNC m_childFunc[NFP_CHILDREN];
    IMHWFrame *m_hwFrame;
    QPixmap *m_screen;          /* the last picture of a video */
    int m_pressY;               /* not used */
    int m_releaseY;
    fillBlank *m_fillBlank;
    wordTaxis *m_wordTaxis;
    popKeyboard *m_keyboard;
};

#endif
