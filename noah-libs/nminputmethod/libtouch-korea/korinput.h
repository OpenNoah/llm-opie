/*
 * libtouch-korea.so (NP1501 plugins/nminputmethod): the Korean input method.
 *
 * korInput is the 274x110 touch keyboard at the bottom of the screen: a bar with the
 * syllable being typed and a hide button, and three rows of the two-set (dubeolsik)
 * layout with Backspace, Space, Shift and Enter. The keys go to the libnmime_korea engine
 * (Kor_keyProc()) as Latin letters, upper case with Shift. The syllable so far is shown in
 * the bar (the only candidate); when the engine starts the next one, the finished syllable
 * is sent to the focus widget as IM events. A touch on the bar's syllable or Space sends
 * it as well. Shift applies to one key; while it is on, the keys without a doubled letter
 * are grayed out (setUpBarsChars()).
 *
 * Copy-paste of the other plugins' source (see ../libtouch-pinyin, ../libtouch-bushou):
 * the vendor kept the paging code, which this keyboard has no keys for, and m_keyWidget,
 * which is never created.
 *
 * korInputQWS is installed as the server's input method while the keyboard is
 * shown, and passes the hardware keys to korInput::filter(): F2 switches input
 * methods; other keys hide the keyboard.
 *
 * The keys are T_NMSoftKeymap tables, ended by key 0xffff. Like the vendor's,
 * the tables are in this header, so every file including it has its own copy
 * (and its own static initialiser); only korinput.cpp's copy is used.
 */
#ifndef KORINPUT_H
#define KORINPUT_H

#include <qwidget.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qstringlist.h>
#include <qwindowsystem_qws.h>
// Not used by this header: the vendor's included it, as the moc file's temporary
// numbering (staticMetaObject's C.227...) shows; gcc 4.1's code choices follow it.
#include <qpe/qpeapplication.h>

class keyWidget;

// Key codes of the keys that are not keyboard keys.
#define KEY_HIDE        0xf018  // hides the keyboard
#define KEY_CAND0       0xf032  // the candidate slots, KEY_CAND0 + 0..7 (the table has one)
#define KEY_FUNC        0xf050  // looked up by initPics(); no key has it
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

// Entry 1 is the bar (the syllable is centred on it).
static T_NMSoftKeymap s_tKeymap_trans[] = {
    { QRect( 21, 0, 274, 110 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 3, 5, 235, 21 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 121, 29, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Y },
    { QRect( 145, 29, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_U },
    { QRect( 169, 29, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_I },
    { QRect( 1, 56, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_A },
    { QRect( 25, 56, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_S },
    { QRect( 49, 56, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_D },
    { QRect( 73, 56, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_F },
    { QRect( 97, 56, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_G },
    { QRect( 121, 56, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_H },
    { QRect( 145, 56, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_J },
    { QRect( 169, 56, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_K },
    { QRect( 193, 56, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_L },
    { QRect( 49, 83, 22, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Z },
    { QRect( 73, 83, 22, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_X },
    { QRect( 97, 83, 22, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_C },
    { QRect( 121, 83, 22, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_V },
    { QRect( 145, 83, 22, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_B },
    { QRect( 169, 83, 22, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_N },
    { QRect( 193, 83, 22, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_M },
    { QRect( 1, 29, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Q },
    { QRect( 25, 29, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_W },
    { QRect( 49, 29, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_E },
    { QRect( 73, 29, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_R },
    { QRect( 97, 29, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_T },
    { QRect( 193, 29, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_O },
    { QRect( 217, 29, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_P },
    { QRect( 241, 29, 31, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Backspace },
    { QRect( 217, 56, 55, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Space },
    { QRect( 1, 83, 47, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Shift },
    { QRect( 217, 83, 55, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Enter },
    { QRect( 241, 3, 31, 24 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_HIDE },
    { QRect( 193, 83, 22, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 },
    { QRect( 0, 0, 0, 0 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0xffff }
};

// The keys that have no other letter with Shift (entries 2..20 of s_tKeymap_trans):
// setUpBarsChars() puts their codes back from here.
#define KEYS_DIFF       19
static T_NMSoftKeymap s_tKeymap_trans_diff[KEYS_DIFF] = {
    { QRect( 121, 29, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Y },
    { QRect( 145, 29, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_U },
    { QRect( 169, 29, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_I },
    { QRect( 1, 56, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_A },
    { QRect( 25, 56, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_S },
    { QRect( 49, 56, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_D },
    { QRect( 73, 56, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_F },
    { QRect( 97, 56, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_G },
    { QRect( 121, 56, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_H },
    { QRect( 145, 56, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_J },
    { QRect( 169, 56, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_K },
    { QRect( 193, 56, 23, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_L },
    { QRect( 49, 83, 22, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Z },
    { QRect( 73, 83, 22, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_X },
    { QRect( 97, 83, 22, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_C },
    { QRect( 121, 83, 22, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_V },
    { QRect( 145, 83, 22, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_B },
    { QRect( 169, 83, 22, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_N },
    { QRect( 193, 83, 22, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_M }
};

// The other screen layout (never selected here): empty.
static T_NMSoftKeymap s_tKeymap_erect[] = {
    { QRect( 0, 320, 450, 144 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 0, 0, 0, 0 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0xffff }
};

class korInput : public QWidget, public QWSServer::KeyboardFilter
{
    Q_OBJECT
public:
    korInput( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~korInput();

    void resetState();
    bool filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat );

public slots:
    void show();
    void hide();

protected slots:
    void DrawFunction();
    void InvertSelectArea();
    void UnInvertSelectArea();
    void sendKeyEvent( ushort unicode, ushort keycode, ushort modifiers, bool isPress, bool autoRepeat );
    void updateCandidateRegion();
    void releasePics( bool );
    void setUpBarsChars( bool );
    int slotSearchByPinyin( int );
    void slotSearchByChar( int );
    void slotUpdate( int );

signals:
    void signalSetUpbars( bool );
    void signalSearchByPinyin( int );
    void signalSearchByChar( int );
    void signalUpdate( int );

protected:
    void paintEvent( QPaintEvent * );
    void mousePressEvent( QMouseEvent * );
    void mouseReleaseEvent( QMouseEvent * );
    void mouseMoveEvent( QMouseEvent * );
    void keyPressEvent( QKeyEvent * );
    void resizeEvent( QResizeEvent * );

private:
    ushort CheckClickArea( int x, int y );
    int acceptByImeEngine2( ushort key, bool isPress );
    bool acceptByImeEngine( ushort key, bool isPress );
    void initKeyEngine();
    void candidateClicked( int index );
    bool callKeyInputWidget( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat );
    void drawKeyPixmap( QPainter *p, T_NMSoftKeymap *key );
    void toggleKey( ushort key, bool on );
    void DrawKeyboard( QPainter &p );
    void DrawCandidate( QPainter &p, bool );
    void leafCandidate( bool next );
    void subCandidatePage();
    void addCandidatePage();
    void initPics();
    void HWReset( bool full );
    void updateCandidatesBar();

    ushort m_modifiers;         // 8: Shift, 0x1024: caps lock (no key here)
    ushort m_pressedKey;
    QPixmap m_buffer;           // m_painter paints on it
    QPixmap m_pix1, m_pix2;     // not used
    QPainter m_keyPainter;      // begun on the widget: the font for the candidate layout
    QPainter m_painter;
    QStringList m_pinyinList;   // the keys typed, as text (not shown)
    QStringList m_candList;     // one entry: the syllable being typed
    int m_selected;             // the candidate slot last clicked
    int m_unused;
    int m_pageStart;            // the candidates of the page shown
    int m_pageEnd;
    int m_screenFlag;           // 0; 1 would select the "_e" pictures and layout
    T_NMSoftKeymap *m_pKeymap;
    T_NMSoftKeymap *m_pKeymapList[2];   // per screen flag: [0] s_tKeymap_trans, [1] s_tKeymap_erect
    T_NMSoftKeymap *m_pCandKey;     // the slot of the first candidate
    T_NMSoftKeymap *m_pFuncKey;
    bool m_bLianXiang;          // set and cleared, not read
    keyWidget *m_keyWidget;     // never created in this plugin
};

class korInputQWS : public QWSInputMethod
{
public:
    void reset();
    bool filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat );
};

#endif
