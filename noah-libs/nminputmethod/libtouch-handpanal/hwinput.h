/*
 * libtouch-handpanal.so (NP1501 plugins/nminputmethod): the handwriting input method.
 *
 * HWinput is the 295x110 touch keyboard at the bottom of the screen: nine candidate slots
 * with the page arrows, keys for the character set (Chinese, letters, digits, symbols), a
 * writing panel (HWWidget), hide, Backspace, Space and Enter; the full-screen key switches
 * to a second layout that covers the screen, with a larger panel and the last characters
 * entered above it. A character written goes to the Hanwang recogniser (HWRecognize() in
 * 3rdParty/libchshw.so); its candidates fill the slots. The first one is sent by itself
 * when the next character is begun (or a key is pressed). In the Chinese set a character
 * picked brings up its associations (the libnmime_pinyin engine's lianXiang.mb), and they
 * can be picked in turn.
 *
 * QCop messages (channel QPE/handwrite): charFeedback(QString), setDefaultLowerEng(),
 * restoreDefaultSettings(), hideFullScreenWidget(): see qcopReceive().
 *
 * HWinputQWS is installed as the server's input method while the keyboard is shown, and
 * passes the hardware keys to HWinput::filter(): F2 switches input methods; other keys
 * hide the keyboard.
 *
 * The keys are T_NMSoftKeymap tables, ended by key 0xffff. Like the vendor's, the tables
 * are in this header, so every file including it has its own copy (and its own static
 * initialiser); only hwinput.cpp's copy is used.
 */
#ifndef HWINPUT_H
#define HWINPUT_H

#include <qwidget.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qstringlist.h>
#include <qtimer.h>
#include <qlabel.h>
#include <qwindowsystem_qws.h>
// This one and <qlabel.h> are not used by this header (see ../libtouch-bushou/businput.h).
#include <qpe/qpeapplication.h>
#include "chshw.h"

class HWWidget;

// Key codes of the keys that are not keyboard keys.
#define KEY_HIDE        0xf018  // hides the keyboard
#define KEY_CHINESE     0xf01e  // the character set keys: one of them is down
#define KEY_ALPHA       0xf01f
#define KEY_LOWER       0xf020  // no key: setDefaultLowerEng()
#define KEY_SYMBOL      0xf021
#define KEY_DIGIT       0xf022
#define KEY_FULL        0xf023  // full screen on/off
#define KEY_PANEL       0xf024  // the place of the writing panel
#define KEY_PANEL_FULL  0xf026  // and of the full-screen one
#define KEY_CAND0       0xf032  // the candidate slots, KEY_CAND0 + 0..8
#define KEY_FUNC        0xf050  // the associations' slots, + 0..9: no key has these codes
#define KEY_PAGEUP      0xf05c
#define KEY_PAGEDOWN    0xf05d

typedef struct {
    QRect rect;
    QPixmap *pm[3];     // down, up, gray (shared: the pictures of entry 0)
    bool pressed;       // drawn down while the pen is on it
    bool toggled;       // drawn down (toggleKey())
    bool enabled;       // otherwise drawn grayed out; not clickable
    ushort key;
} T_NMSoftKeymap;

static T_NMSoftKeymap s_tKeymap_trans[] = {
    { QRect( 25, 0, 295, 110 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 42, 83, 37, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_PAGEDOWN },
    { QRect( 118, 83, 37, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_PAGEUP },
    { QRect( 42, 2, 37, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 },
    { QRect( 80, 2, 37, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 1 },
    { QRect( 118, 2, 37, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 2 },
    { QRect( 42, 29, 37, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 3 },
    { QRect( 80, 29, 37, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 4 },
    { QRect( 118, 29, 37, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 5 },
    { QRect( 42, 56, 37, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 6 },
    { QRect( 80, 56, 37, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 7 },
    { QRect( 118, 56, 37, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 8 },
    { QRect( 262, 2, 31, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_HIDE },
    { QRect( 2, 2, 39, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CHINESE },
    { QRect( 2, 29, 39, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_ALPHA },
    { QRect( 2, 56, 39, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_DIGIT },
    { QRect( 2, 83, 39, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_SYMBOL },
    { QRect( 80, 83, 37, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_FULL },
    { QRect( 262, 29, 31, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Backspace },
    { QRect( 262, 56, 31, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Space },
    { QRect( 262, 83, 31, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Enter },
    { QRect( 156, 2, 105, 106 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_PANEL },
    { QRect( 0, 0, 1, 1 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_PANEL_FULL },
    { QRect( 0, 0, 0, 0 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0xffff }
};

// The full-screen layout.
static T_NMSoftKeymap s_tKeymap_trans_full[] = {
    { QRect( 0, 0, 320, 240 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 296, 213, 24, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_PAGEDOWN },
    { QRect( 1, 213, 24, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_PAGEUP },
    { QRect( 26, 213, 29, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 },
    { QRect( 56, 213, 29, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 1 },
    { QRect( 86, 213, 29, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 2 },
    { QRect( 116, 213, 29, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 3 },
    { QRect( 146, 213, 29, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 4 },
    { QRect( 176, 213, 29, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 5 },
    { QRect( 206, 213, 29, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 6 },
    { QRect( 236, 213, 29, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 7 },
    { QRect( 266, 213, 29, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 8 },
    { QRect( 288, 0, 43, 24 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_HIDE },
    { QRect( 0, 1, 39, 24 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CHINESE },
    { QRect( 40, 1, 39, 24 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_ALPHA },
    { QRect( 80, 1, 39, 24 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_DIGIT },
    { QRect( 120, 1, 39, 24 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_SYMBOL },
    { QRect( 160, 1, 29, 24 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Backspace },
    { QRect( 192, 1, 29, 24 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Space },
    { QRect( 224, 1, 29, 24 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Enter },
    { QRect( 256, 1, 29, 24 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_FULL },
    { QRect( 0, 0, 1, 1 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_PANEL },
    { QRect( 0, 26, 320, 160 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_PANEL_FULL },
    { QRect( 0, 0, 0, 0 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0xffff }
};

// The recogniser's state.
struct HWContext {
    int flag;                   // its first byte is set to 1; not read
    int pointNum;
    ushort *candidates;         // HWR_Candidates
    char *phrase;               // HWR_Phrase; not used
    int state;                  // 0 none, 2 recognising, 3 candidates shown
    THWAttribute *attr;
    SamplePoint *points;        // the character written (HWWidget's)
};

class HWinput : public QWidget
{
    Q_OBJECT
public:
    HWinput( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~HWinput();

    void resetState();
    virtual bool filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat );

public slots:
    void writingStart();
    void writingEnd( SamplePoint *points, int count );
    void show();
    void hide();
    void ShowHandWrite( bool );

protected slots:
    void InvertSelectArea();
    void UnInvertSelectArea();
    void sendKeyEvent( ushort unicode, ushort keycode, ushort modifiers, bool isPress, bool autoRepeat );
    void updateCandidateRegion();
    void releasePics( bool );
    void slotSearchByChar( int );
    void slotUpdate( int );
    void qcopReceive( const QCString &msg, const QByteArray &data );
    void slotConfirmDefChar();

signals:
    void inputMethodChanged( const QString &, const int );
    void keyPress( ushort, ushort, ushort, bool, bool );
    void ResetHWarea();
    void SDrawLine( const QPoint &, const QPoint & );
    void signalSearchByChar( int );
    void signalUpdate( int );
    void signalSetLeftBg( QPixmap * );
    void signalSetRightBg( QPixmap * );
    void signalSetFullBg( QPixmap * );

protected:
    void paintEvent( QPaintEvent * );
    void mousePressEvent( QMouseEvent * );
    void mouseReleaseEvent( QMouseEvent * );
    void mouseMoveEvent( QMouseEvent * );
    void keyPressEvent( QKeyEvent * );
    void resizeEvent( QResizeEvent * );

private:
    void selectIM( const QString & );
    void SetDefaultCandidate();
    bool XYinRect( int &x, int &y, const QRect &r );
    void charFeedback( QString );
    void screenFormatUpdate( int );
    void initHandPanal();
    void initHanWang();
    ushort CheckClickArea( int x, int y );
    void initPics();
    void drawKeyPixmap( QPainter *p, T_NMSoftKeymap *key );
    void toggleKey( ushort key, bool on );
    void DrawKeyboard( QPainter &p );
    void DrawCandidate( QPainter &p, bool );
    void updateCandidatesBar();
    void leafCandidate( bool next );
    void subCandidatePage();
    void addCandidatePage();
    void DrawFunction( int );
    void candidateClicked( int index );
    void associateClicked( int index );
    void findAssociates( const QString &s );
    void Recognize();
    void HWReset( bool full );

    HWContext *m_hw;
    ushort m_curKey;            // set, not read
    ushort m_pressedKey;
    int m_unused;
    QPoint m_unusedPoint;
    HWWidget *m_panel;          // the writing panels
    HWWidget *m_panelFull;
    QPixmap m_pix1, m_pix2, m_pix3;     // not used
    QPixmap m_panelBg;          // the panels' parts of the keyboard picture
    QPixmap m_panelFullBg;
    QPixmap m_pix4, m_pix5, m_pix6, m_pix7;     // not used
    QPainter m_keyPainter;      // begun on the widget; only its pen is used
    QPainter m_painter;         // not begun
    QStringList m_candList;     // the candidates, one character each
    QString m_phrase;           // the associations' character
    int m_selected;             // the candidate slot last clicked
    int m_unused2;
    int m_pageStart;            // the candidates of the page shown
    int m_pageEnd;
    int m_style;                // 1: full screen
    int m_screenFlag;           // 0; 1 would select the "_e" pictures and layout
    T_NMSoftKeymap *m_pKeymap;
    T_NMSoftKeymap *m_pKeymapList[2][2];    // [m_screenFlag][m_style]; [1] is not set
    T_NMSoftKeymap *m_pCandKey;     // the slot of the first candidate
    T_NMSoftKeymap *m_pFuncKey;
    T_NMSoftKeymap *m_pPageUpKey;
    T_NMSoftKeymap *m_pPageDownKey;
    bool m_bLianXiang;          // the candidates are associations
    char *m_pDic;               // the recogniser's dictionary
    int m_imeState;             // the last IM event sent (QWSServer::IMCompose, IMEnd)
    ushort m_rangeKey;          // the character set key that is down
    int m_unused3;
    int m_savedRange;           // for restoreDefaultSettings()
    ushort m_savedRangeKey;
    bool m_bSaved;
    QString m_history;          // the last 12 characters entered and a "|" (full screen)
    QTimer m_timer;             // slotConfirmDefChar(); never started
};

class HWinputQWS : public QWSInputMethod
{
public:
    void reset();
    bool filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat );
};

#endif
