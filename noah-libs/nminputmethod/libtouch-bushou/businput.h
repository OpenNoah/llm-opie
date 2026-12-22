/*
 * libtouch-bushou.so (NP1501 plugins/nminputmethod): the radical (部首) input method.
 *
 * busInput is the 274x110 touch keyboard at the bottom of the screen: a top row
 * with the page-up/page-down arrows around nine candidate slots and a hide button,
 * a prompt box, and a digit keypad with Backspace, Space and Enter. A character is
 * picked in steps (m_state):
 *   0  type the radical's stroke count; the libnmime_bushou engine lists the
 *      radicals with that many strokes (BUSHOU_GetPartByStrokeCount) -> step 2;
 *   2  pick a radical (its glyph is then kept in acPinyin) -> step 1;
 *   1  type the remaining stroke count; the engine lists the characters
 *      (BUSHOU_GetCharsByRestCount) -> step 3;
 *   3  pick a character: it is sent to the focus widget as an IM event.
 * Steps 0 and 1 show a prompt ("请输入部首画数：", "请输入余画数：") as one entry
 * that cannot be picked (m_bNoCandidates); Backspace erases a digit or goes back
 * a step. Digits and Backspace on the keypad go to acceptByImeEngine() first.
 *
 * Copy-paste of libtouch-wubi's source (see ../libtouch-wubi), which is one of
 * libtouch-pinyin's: the vendor kept the pinyin names (m_pinyinList, acPinyin,
 * slotSearchByPinyin) and the shift/caps cases, which this keyboard has no keys for.
 *
 * busInputQWS is installed as the server's input method while the keyboard is
 * shown, and passes the hardware keys to busInput::filter(): a digit typed with the
 * keyboard up brings up libkeymode's keyWidget (the candidate bar above the keyboard
 * area), which then shows the same steps; F2 switches input methods.
 *
 * The keys are a T_NMSoftKeymap table, ended by key 0xffff. Like the vendor's,
 * the table is in this header, so every file including it has its own copy
 * (and its own static initialiser); only businput.cpp's copy is used.
 */
#ifndef BUSINPUT_H
#define BUSINPUT_H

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

// A digit keypad: the stroke counts. Entries 1 and 19 (key 0) are the prompt box and
// an unused key.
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
    { QRect( 1, 82, 59, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_0 },
    { QRect( 1, 54, 59, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 61, 54, 59, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_4 },
    { QRect( 121, 54, 59, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_5 },
    { QRect( 181, 54, 59, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_6 },
    { QRect( 241, 54, 31, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Space },
    { QRect( 61, 82, 59, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_7 },
    { QRect( 121, 82, 59, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_8 },
    { QRect( 181, 82, 59, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_9 },
    { QRect( 241, 82, 31, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Enter },
    { QRect( 0, 0, 0, 0 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0xffff }
};

// The vendor's other key map, empty in this plugin (the field that points at it is
// never read). An empty static array has no storage: the linker drops the symbol
// and resolves the reference to the start of .bss, as in the vendor's file.
static T_NMSoftKeymap s_tKeymap_erect[] = {};

class busInput : public QWidget, public QWSServer::KeyboardFilter
{
    Q_OBJECT
public:
    busInput( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~busInput();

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
    void slotSearchByStrokeCnt( int );
    void slotSearchByRestCnt( int );

signals:
    void signalSearchByPinyin( int );
    void signalSearchByChar( int );
    void signalUpdate( int );
    void signalSearchByStrokeCnt( int );
    void signalSearchByRestCnt( int );

protected:
    void paintEvent( QPaintEvent * );
    void mousePressEvent( QMouseEvent * );
    void mouseReleaseEvent( QMouseEvent * );
    void mouseMoveEvent( QMouseEvent * );
    void keyPressEvent( QKeyEvent * );
    void resizeEvent( QResizeEvent * );

private:
    ushort CheckClickArea( int x, int y );
    int acceptByImeEngine( ushort key, bool isPress );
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
    int m_state;                // the input step (see slotUpdate())
    int m_unused2;
};

class busInputQWS : public QWSInputMethod
{
public:
    void reset();
    bool filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat );
};

#endif
