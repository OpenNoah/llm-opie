/*
 * libtouch-bihua.so (NP1501 plugins/nminputmethod): the stroke-count (笔画) input method.
 *
 * bihInput is the 274x110 touch keyboard at the bottom of the screen: a top row
 * with the page-up/page-down arrows around nine candidate slots and a hide button,
 * a prompt box showing the stroke count typed, and a digit keypad with Backspace,
 * Space and Enter. The digits typed (acPinyin, as text) are a stroke count; the
 * libnmime_bihua engine lists the characters with that many strokes
 * (BIHUA_GetCharsByStrokeCnt). With nothing typed the prompt "请输入笔画数:" is shown
 * as one entry that cannot be picked (m_bNoCandidates). A picked character is sent
 * to the focus widget as an IM event.
 *
 * Copy-paste of libtouch-wubi's source (see ../libtouch-wubi), which is one of
 * libtouch-pinyin's: the vendor kept the pinyin names (m_pinyinList, acPinyin,
 * slotSearchByPinyin) and the shift/caps cases, which this keyboard has no keys for.
 * libtouch-bushou is in turn a copy of this plugin (the same keypad and key code).
 *
 * bihInputQWS is installed as the server's input method while the keyboard is
 * shown, and passes the hardware keys to bihInput::filter(): a digit typed with the
 * keyboard hidden brings up libkeymode's keyWidget (the candidate bar above the
 * keyboard area); F2 switches input methods.
 *
 * The keys are a T_NMSoftKeymap table, ended by key 0xffff. Like the vendor's,
 * the table is in this header, so every file including it has its own copy
 * (and its own static initialiser); only bihinput.cpp's copy is used.
 */
#ifndef BIHINPUT_H
#define BIHINPUT_H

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
    QPixmap *pm[3];     // down, up, gray (shared: the pictures of entry 0)
    bool pressed;       // drawn down while the pen is on it
    bool toggled;       // drawn down (toggleKey())
    bool enabled;       // otherwise drawn grayed out; not clickable
    ushort key;
} T_NMSoftKeymap;

// A digit keypad: the stroke count. Entry 1 is the prompt box; the 0 key is two rows
// high, and the Space key's rect is 59 wide (it reaches past the keyboard's edge).
static T_NMSoftKeymap s_tKeymap_trans[] = {
    { QRect( 21, 0, 274, 110 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 1, 26, 59, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 3, 3, 18, 20 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_PAGEUP },
    { QRect( 220, 3, 18, 20 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_PAGEDOWN },
    { QRect( 241, 3, 31, 21 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_HIDE },
    { QRect( 89, 0, 18, 18 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 },
    { QRect( 109, 0, 18, 18 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 1 },
    { QRect( 129, 0, 18, 18 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 2 },
    { QRect( 149, 0, 18, 18 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 3 },
    { QRect( 169, 0, 18, 18 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 4 },
    { QRect( 189, 0, 18, 18 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 5 },
    { QRect( 209, 0, 18, 18 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 6 },
    { QRect( 229, 0, 18, 18 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 7 },
    { QRect( 249, 0, 18, 18 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 8 },
    { QRect( 61, 26, 59, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_1 },
    { QRect( 121, 26, 59, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_2 },
    { QRect( 181, 26, 59, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_3 },
    { QRect( 241, 26, 31, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Backspace },
    { QRect( 1, 54, 59, 54 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_0 },
    { QRect( 61, 54, 59, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_4 },
    { QRect( 121, 54, 59, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_5 },
    { QRect( 181, 54, 59, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_6 },
    { QRect( 241, 54, 59, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Space },
    { QRect( 61, 82, 59, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_7 },
    { QRect( 121, 82, 59, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_8 },
    { QRect( 181, 82, 59, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_9 },
    { QRect( 241, 82, 31, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Enter },
    { QRect( 0, 0, 0, 0 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0xffff }
};
// The vendor's other key map: one entry, not ended by 0xffff (the field that points at
// it is never read).
static T_NMSoftKeymap s_tKeymap_erect[] = {
    { QRect( 0, 0, 0, 0 ), { NULL, NULL, NULL }, FALSE, TRUE, TRUE, 0 }
};

class bihInput : public QWidget, public QWSServer::KeyboardFilter
{
    Q_OBJECT
public:
    bihInput( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~bihInput();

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
    int slotSearchByPinyin( int );
    void slotSearchByChar( int );
    void slotUpdate( int );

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
    bool m_bLianXiang;          // set after a pick, cleared by a lookup; not read
    bool m_bNoCandidates;       // acResult holds the prompt: shown as one entry, the
                                // slots do not take the pen
    keyWidget *m_keyWidget;
};

class bihInputQWS : public QWSInputMethod
{
public:
    void reset();
    bool filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat );
};

#endif
