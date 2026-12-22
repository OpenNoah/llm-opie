/*
 * libtouch-wubi.so (NP1501 plugins/nminputmethod): the wubi (五笔) input method.
 *
 * wubInput is the 274x110 touch keyboard at the bottom of the screen: a top row
 * with the code typed so far, the candidate characters of the current page
 * (between the page-up/page-down arrows) and a hide button, and three QWERTY rows
 * with Backspace, Space, Enter and the ! , 。 ? keys. Letters go to the
 * libnmime_wubi engine (NMIME_WbImeKeyApp); a picked candidate is sent to the
 * focus widget as an IM event. When the engine finds nothing it returns
 * "查无此字" ("no such character"), shown as one entry that cannot be picked
 * (m_bNoCandidates). There are no associations ("联想" is only a title string).
 *
 * Copy-paste of libtouch-pinyin's source (see ../libtouch-pinyin): the vendor kept
 * the pinyin names (m_pinyinList, slotSearchByPinyin, acPinyin) and the
 * charFeedback/qcopReceive slots, which nothing connects here (no QCopChannel).
 *
 * wubInputQWS is installed as the server's input method while the keyboard is
 * shown, and passes the hardware keys to wubInput::filter(): with the keyboard
 * hidden, typing a letter brings up libkeymode's keyWidget (the candidate bar
 * above the keyboard area) for typing wubi codes on the hardware keys; F2
 * switches input methods.
 *
 * The keys are a T_NMSoftKeymap table, ended by key 0xffff. Like the vendor's,
 * the table is in this header, so every file including it has its own copy
 * (and its own static initialiser); only wubinput.cpp's copy is used.
 */
#ifndef WUBINPUT_H
#define WUBINPUT_H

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
#define KEY_CAND0       0xf032  // the candidate slots, KEY_CAND0 + 0..10
#define KEY_FUNC        0xf050  // looked up by initPics(); no key has it
#define KEY_PAGEUP      0xf05c
#define KEY_PAGEDOWN    0xf05d

typedef struct {
    QRect rect;
    QPixmap *pm[2];     // down, up (shared: the pictures of entry 0)
    bool pressed;       // drawn down while the pen is on it
    bool toggled;       // drawn down (toggleKey())
    bool enabled;       // otherwise drawn grayed out; not clickable
    ushort key;
} T_NMSoftKeymap;

static T_NMSoftKeymap s_tKeymap_trans[] = {
    { QRect( 21, 0, 274, 110 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 0, 2, 50, 23 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 51, 3, 13, 20 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_PAGEUP },
    { QRect( 225, 3, 13, 20 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_PAGEDOWN },
    { QRect( 241, 3, 31, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_HIDE },
    { QRect( 89, 0, 18, 18 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 },
    { QRect( 109, 0, 18, 18 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 1 },
    { QRect( 129, 0, 18, 18 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 2 },
    { QRect( 149, 0, 18, 18 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 3 },
    { QRect( 169, 0, 18, 18 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 4 },
    { QRect( 189, 0, 18, 18 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 5 },
    { QRect( 209, 0, 18, 18 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 6 },
    { QRect( 229, 0, 18, 18 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 7 },
    { QRect( 249, 0, 18, 18 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 8 },
    { QRect( 1, 26, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Q },
    { QRect( 25, 26, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_W },
    { QRect( 49, 26, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_E },
    { QRect( 73, 26, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_R },
    { QRect( 97, 26, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_T },
    { QRect( 121, 26, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Y },
    { QRect( 145, 26, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_U },
    { QRect( 169, 26, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_I },
    { QRect( 193, 26, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_O },
    { QRect( 217, 26, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_P },
    { QRect( 241, 26, 31, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Backspace },
    { QRect( 1, 54, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_A },
    { QRect( 25, 54, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_S },
    { QRect( 49, 54, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_D },
    { QRect( 73, 54, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_F },
    { QRect( 97, 54, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_G },
    { QRect( 121, 54, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_H },
    { QRect( 145, 54, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_J },
    { QRect( 169, 54, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_K },
    { QRect( 193, 54, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_L },
    { QRect( 217, 54, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Exclam },
    { QRect( 241, 54, 31, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Space },
    { QRect( 1, 82, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Z },
    { QRect( 25, 82, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_X },
    { QRect( 49, 82, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_C },
    { QRect( 73, 82, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_V },
    { QRect( 97, 82, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_B },
    { QRect( 121, 82, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_N },
    { QRect( 145, 82, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_M },
    { QRect( 169, 82, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Comma },
    { QRect( 193, 82, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x3002 },   // 。 (U+3002)
    { QRect( 217, 82, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Question },
    { QRect( 241, 82, 48, 24 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Enter },
    { QRect( 0, 0, 0, 0 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0xffff }
};

// The vendor's other key map, empty in this plugin (the field that points at it is
// never read). An empty static array has no storage: the linker drops the symbol
// and resolves the reference to the start of .bss, as in the vendor's file.
static T_NMSoftKeymap s_tKeymap_erect[] = {};

class wubInput : public QWidget, public QWSServer::KeyboardFilter
{
    Q_OBJECT
public:
    wubInput( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~wubInput();

    void resetState();
    bool filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat );
    void screenFormatUpdate( int );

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
    int slotSearchByPinyin( int );
    void slotSearchByChar( int );
    void slotUpdate( int );
    void charFeedback( QString );
    void qcopReceive( const QCString &msg, const QByteArray &data );

signals:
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
    void updateCandidatesBar( bool whole );

    ushort m_modifiers;         // 8: toggled (initPics() and mouseReleaseEvent() test it)
    ushort m_pressedKey;
    QPixmap m_buffer;           // m_painter paints on it
    QPixmap m_pix1, m_pix2;     // not used
    // Drawn over the page arrows when they are let go (Up) or pressed (Down); never
    // loaded (vendor quirk kept: drawing a null pixmap draws nothing).
    QPixmap m_pageUpUp, m_pageUpDown, m_pageDownUp, m_pageDownDown;
    QPainter m_unusedPainter;   // not used
    QPainter m_painter;
    QStringList m_pinyinList;   // the pinyin typed so far (one entry)
    QStringList m_candList;     // the candidates, one character each
    int m_selected;             // the candidate slot last clicked
    int m_unused;
    int m_pageStart;            // the candidates of the page shown
    int m_pageEnd;
    int m_screenFlag;           // 0; 1 would select the "_e" pictures and layout
    T_NMSoftKeymap *m_pKeymap;
    T_NMSoftKeymap *m_pKeymapList[2];   // per screen flag: [0] s_tKeymap_trans, [1] s_tKeymap_erect
    T_NMSoftKeymap *m_pCandKey;     // the slot of the first candidate
    T_NMSoftKeymap *m_pFuncKey;
    T_NMSoftKeymap *m_pPageUpKey;
    T_NMSoftKeymap *m_pPageDownKey;
    bool m_bLianXiang;          // never set in this plugin (no associations)
    bool m_bNoCandidates;       // acResult holds no candidates (e.g. "查无此字"): shown as
                                // one entry, the slots do not take the pen
    keyWidget *m_keyWidget;
};

class wubInputQWS : public QWSInputMethod
{
public:
    void reset();
    bool filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat );
};

#endif
