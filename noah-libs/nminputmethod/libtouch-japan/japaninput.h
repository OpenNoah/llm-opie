/*
 * libtouch-japan.so (NP1501 plugins/nminputmethod): the Japanese input method.
 *
 * japanInput is the 274x110 touch keyboard at the bottom of the screen: a digit row
 * with a hide button, three QWERTY rows with Backspace, Space, Shift and Enter. It has
 * no candidates: the letters typed go to the libnmime_japan engine (JHImeKeyApp) as
 * romaji, and each completed syllable is sent to the focus widget at once as IM
 * events, one kana at a time. Shift adds the engine's small-kana mark. A doubled
 * consonant ("kk") ends in the letter that starts the next syllable: that letter is
 * left composing (m_bLetterLeft) and stays typed in the engine.
 *
 * Copy-paste of the other plugins' source (see ../libtouch-pinyin, ../libtouch-wubi):
 * the vendor kept the candidate slots, page keys and the keyWidget bar code, which
 * this keyboard has no keys for (s_tKeymap_trans has neither; filter() never creates
 * the bar), and the pinyin names (m_pinyinList, slotSearchByPinyin, acPinyin).
 *
 * japanInputQWS is installed as the server's input method while the keyboard is
 * shown, and passes the hardware keys to japanInput::filter(): F2 switches input
 * methods; other keys but digits, Backspace, Space and Enter hide the keyboard.
 *
 * The keys are a T_NMSoftKeymap table, ended by key 0xffff. Like the vendor's,
 * the tables are in this header, so every file including it has its own copy
 * (and its own static initialiser); only japaninput.cpp's copy is used.
 */
#ifndef JAPANINPUT_H
#define JAPANINPUT_H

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
#define KEY_CAND0       0xf032  // the candidate slots, KEY_CAND0 + 0..7
#define KEY_FUNC        0xf050  // looked up by initPics(); no key has it
#define KEY_PAGEUP      0xf05c
#define KEY_PAGEDOWN    0xf05d

typedef struct {
    QRect rect;
    QPixmap *pm[2];     // down, up (shared: the pictures of entry 0)
    bool pressed;       // drawn down while the pen is on it
    bool toggled;       // drawn down (toggleKey())
    bool enabled;       // otherwise drawn framed; not clickable
    ushort key;
} T_NMSoftKeymap;

static T_NMSoftKeymap s_tKeymap_trans[] = {
    { QRect( 21, 0, 274, 110 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 1, 3, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_1 },
    { QRect( 25, 3, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_2 },
    { QRect( 49, 3, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_3 },
    { QRect( 73, 3, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_4 },
    { QRect( 97, 3, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_5 },
    { QRect( 121, 3, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_6 },
    { QRect( 145, 3, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_7 },
    { QRect( 169, 3, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_8 },
    { QRect( 193, 3, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_9 },
    { QRect( 217, 3, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_0 },
    { QRect( 241, 3, 31, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_HIDE },
    { QRect( 1, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Q },
    { QRect( 25, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_W },
    { QRect( 49, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_E },
    { QRect( 73, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_R },
    { QRect( 97, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_T },
    { QRect( 121, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Y },
    { QRect( 145, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_U },
    { QRect( 169, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_I },
    { QRect( 193, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_O },
    { QRect( 217, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_P },
    { QRect( 241, 29, 31, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Backspace },
    { QRect( 1, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_A },
    { QRect( 25, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_S },
    { QRect( 49, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_D },
    { QRect( 73, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_F },
    { QRect( 97, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_G },
    { QRect( 121, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_H },
    { QRect( 145, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_J },
    { QRect( 169, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_K },
    { QRect( 193, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_L },
    { QRect( 217, 56, 55, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Space },
    { QRect( 1, 83, 47, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Shift },
    { QRect( 49, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Z },
    { QRect( 73, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_X },
    { QRect( 97, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_C },
    { QRect( 121, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_V },
    { QRect( 145, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_B },
    { QRect( 169, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_N },
    { QRect( 193, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_M },
    { QRect( 217, 83, 55, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Enter },
    { QRect( 0, 0, 0, 0 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0xffff }
};

// The vendor's other key map, a 450x144 layout with candidate slots and page keys that
// no other NP1501 plugin has; the field that points at it is never read.
static T_NMSoftKeymap s_tKeymap_erect[] = {
    { QRect( 0, 320, 450, 144 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 0, 176, 450, 144 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 2, 2, 70, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 72, 2, 18, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_PAGEUP },
    { QRect( 91, 2, 30, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 },
    { QRect( 121, 2, 30, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 1 },
    { QRect( 151, 2, 30, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 2 },
    { QRect( 181, 2, 30, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 3 },
    { QRect( 211, 2, 30, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 4 },
    { QRect( 241, 2, 30, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 5 },
    { QRect( 271, 2, 30, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_CAND0 + 6 },
    { QRect( 335, 2, 30, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_PAGEDOWN },
    { QRect( 73, 2, 265, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 338, 2, 230, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 38, 36, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Q },
    { QRect( 75, 36, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_W },
    { QRect( 112, 36, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_E },
    { QRect( 149, 36, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_R },
    { QRect( 186, 36, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_T },
    { QRect( 223, 36, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Y },
    { QRect( 260, 36, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_U },
    { QRect( 297, 36, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_I },
    { QRect( 334, 36, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_O },
    { QRect( 371, 36, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_P },
    { QRect( 408, 36, 43, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Backspace },
    { QRect( 1, 72, 54, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_CapsLock },
    { QRect( 56, 72, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_A },
    { QRect( 93, 72, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_S },
    { QRect( 130, 72, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_D },
    { QRect( 167, 72, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_F },
    { QRect( 204, 72, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_G },
    { QRect( 241, 72, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_H },
    { QRect( 278, 72, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_J },
    { QRect( 315, 72, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_K },
    { QRect( 352, 72, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_L },
    { QRect( 389, 72, 62, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Enter },
    { QRect( 1, 108, 72, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Shift },
    { QRect( 74, 108, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Z },
    { QRect( 111, 108, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_X },
    { QRect( 148, 108, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_C },
    { QRect( 185, 108, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_V },
    { QRect( 222, 108, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_B },
    { QRect( 259, 108, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_N },
    { QRect( 296, 108, 37, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_M },
    { QRect( 333, 108, 118, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Space },
    { QRect( 0, 0, 0, 0 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0xffff }
};

class japanInput : public QWidget, public QWSServer::KeyboardFilter
{
    Q_OBJECT
public:
    japanInput( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~japanInput();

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
    void updateCandidatesBar();

    ushort m_modifiers;         // 8: toggled (initPics() and mouseReleaseEvent() test it)
    ushort m_pressedKey;
    QPixmap m_buffer;           // m_painter paints on it
    QPixmap m_pix1, m_pix2;     // not used
    QPainter m_keyPainter;      // begun on the widget: the font for the candidate layout
    QPainter m_painter;
    QStringList m_pinyinList;   // not used but cleared
    QStringList m_candList;     // never filled in this plugin
    int m_selected;             // the candidate slot last clicked
    int m_unused;
    int m_pageStart;            // the candidates of the page shown
    int m_pageEnd;
    int m_screenFlag;           // 0; 1 would select the "_e" pictures and layout
    T_NMSoftKeymap *m_pKeymap;
    T_NMSoftKeymap *m_pKeymapList[2];   // per screen flag: [0] s_tKeymap_trans, [1] s_tKeymap_erect
    T_NMSoftKeymap *m_pCandKey;     // the slot of the first candidate
    T_NMSoftKeymap *m_pFuncKey;
    bool m_bLianXiang;          // never set in this plugin (no associations)
    bool m_bLetterLeft;         // the last kana sent ends in a letter, left composing
    keyWidget *m_keyWidget;     // never created in this plugin
    int m_skip;                 // 1 would make slotSearchByPinyin() skip a result; never set
};

class japanInputQWS : public QWSInputMethod
{
public:
    void reset();
    bool filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat );
};

#endif
