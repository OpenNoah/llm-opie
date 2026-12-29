/*
 * libtouch-symbol.so (NP1501 plugins/nminputmethod): the symbol keyboard.
 *
 * symbInput is the 295x110 keyboard beside the mode bar: 43 symbols, Space, Backspace,
 * Enter, hide and a Caps Lock key that switches between two pages: punctuation, and Greek
 * letters and mathematical signs. A symbol goes to the focus widget as an IM event, the
 * other keys as key events.
 *
 * With the keyboard up, a digit on the hardware keyboard replaces it by libkeymode's
 * keyWidget (the candidate bar), which lists 83 symbols nine at a time; the digits then
 * pick one of the nine.
 *
 * symbInputQWS is installed as the server's input method while the keyboard is shown, and
 * passes the hardware keys to symbInput::filter(): F2 switches input methods.
 *
 * The keys are T_NMSoftKeymap tables. Like the vendor's, the tables are in this header, so
 * every file including it has its own copy (and its own static initialiser); only
 * symbinput.cpp's copy is used.
 */
#ifndef SYMBINPUT_H
#define SYMBINPUT_H

#include <qwidget.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qwindowsystem_qws.h>

class keyWidget;

#define KEY_HIDE        0xf018  // hides the keyboard

typedef struct {
    QRect rect;
    QPixmap *pm[2];     // down, up (shared: the pictures of entry 0)
    bool pressed;       // drawn down while the pen is on it
    bool toggled;       // drawn down (toggleKey())
    bool enabled;       // otherwise not drawn and not clickable
    ushort key;
} T_NMSoftKeymap;

// The keyboard: entry 0 is its place, 1.. the keys, ended by key 0xffff.
static T_NMSoftKeymap s_tKeymap_trans[] = {
    { QRect( 25, 0, 295, 110 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 2, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '!' },
    { QRect( 26, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '@' },
    { QRect( 50, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '#' },
    { QRect( 74, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '$' },
    { QRect( 98, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '%' },
    { QRect( 122, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '^' },
    { QRect( 146, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '&' },
    { QRect( 170, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '*' },
    { QRect( 194, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '(' },
    { QRect( 218, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, ')' },
    { QRect( 242, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '-' },
    { QRect( 266, 2, 27, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_HIDE },
    { QRect( 2, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '+' },
    { QRect( 26, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '~' },
    { QRect( 50, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '[' },
    { QRect( 74, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, ']' },
    { QRect( 98, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '{' },
    { QRect( 122, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '}' },
    { QRect( 146, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, ':' },
    { QRect( 170, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, ';' },
    { QRect( 194, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '\'' },
    { QRect( 218, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '"' },
    { QRect( 242, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x3001 },    // 、
    { QRect( 266, 29, 27, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Backspace },
    { QRect( 2, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '<' },
    { QRect( 26, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '>' },
    { QRect( 50, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, ',' },
    { QRect( 74, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '.' },
    { QRect( 98, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x3002 },    // 。
    { QRect( 122, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '?' },
    { QRect( 146, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '/' },
    { QRect( 170, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '\\' },
    { QRect( 194, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x00a5 },    // ¥
    { QRect( 218, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '_' },
    { QRect( 242, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x221a },    // √
    { QRect( 266, 56, 27, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Space },
    { QRect( 2, 83, 47, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_CapsLock },
    { QRect( 50, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x00d7 },    // ×
    { QRect( 74, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x00f7 },    // ÷
    { QRect( 98, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2248 },    // ≈
    { QRect( 122, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '=' },
    { QRect( 146, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2299 },    // ⊙
    { QRect( 170, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x00b1 },    // ±
    { QRect( 196, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2264 },    // ≤
    { QRect( 218, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2265 },    // ≥
    { QRect( 242, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2026 },    // …
    { QRect( 266, 83, 27, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Enter },
    { QRect( 0, 0, 0, 0 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0xffff }
};

// The codes of the two pages, for entries 1.. of s_tKeymap_trans (slotSwitchQuanjiao()).
// "quanjiao" is full width: the name comes from other plugins' punctuation switch.
#define KEYS_SYMBOL     47
static T_NMSoftKeymap s_quanjiao[KEYS_SYMBOL] = {
    { QRect( 2, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03b1 },    // α
    { QRect( 26, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03b2 },    // β
    { QRect( 50, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03b3 },    // γ
    { QRect( 74, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03b4 },    // δ
    { QRect( 98, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03b5 },    // ε
    { QRect( 122, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03b6 },    // ζ
    { QRect( 146, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03b7 },    // η
    { QRect( 170, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03b8 },    // θ
    { QRect( 194, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03b9 },    // ι
    { QRect( 218, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03ba },    // κ
    { QRect( 242, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03bc },    // μ
    { QRect( 266, 2, 27, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_HIDE },
    { QRect( 2, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03bd },    // ν
    { QRect( 26, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03be },    // ξ
    { QRect( 50, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03c0 },    // π
    { QRect( 74, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03c1 },    // ρ
    { QRect( 98, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03c3 },    // σ
    { QRect( 122, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03c4 },    // τ
    { QRect( 146, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03c5 },    // υ
    { QRect( 170, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03c6 },    // φ
    { QRect( 194, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03c7 },    // χ
    { QRect( 218, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03c8 },    // ψ
    { QRect( 242, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03c9 },    // ω
    { QRect( 266, 29, 27, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Backspace },
    { QRect( 2, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0394 },    // Δ
    { QRect( 26, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x03a9 },    // Ω
    { QRect( 50, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0395 },    // Ε
    { QRect( 74, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x221e },    // ∞
    { QRect( 98, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x222a },    // ∪
    { QRect( 122, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2229 },    // ∩
    { QRect( 146, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2208 },    // ∈
    { QRect( 170, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2235 },    // ∵
    { QRect( 194, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2234 },    // ∴
    { QRect( 218, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x22a5 },    // ⊥
    { QRect( 242, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2225 },    // ∥
    { QRect( 266, 56, 27, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Space },
    { QRect( 2, 83, 47, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_CapsLock },
    { QRect( 50, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2220 },    // ∠
    { QRect( 74, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x224c },    // ≌
    { QRect( 98, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x223d },    // ∽
    { QRect( 122, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2227 },    // ∧
    { QRect( 146, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2228 },    // ∨
    { QRect( 170, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x222b },    // ∫
    { QRect( 196, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2103 },    // ℃
    { QRect( 218, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x00b0 },    // °
    { QRect( 242, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2030 },    // ‰
    { QRect( 266, 83, 27, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Enter }
};

static T_NMSoftKeymap s_banjiao[KEYS_SYMBOL] = {
    { QRect( 2, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '!' },
    { QRect( 26, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '@' },
    { QRect( 50, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '#' },
    { QRect( 74, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '$' },
    { QRect( 98, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '%' },
    { QRect( 122, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '^' },
    { QRect( 146, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '&' },
    { QRect( 170, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '*' },
    { QRect( 194, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '(' },
    { QRect( 218, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, ')' },
    { QRect( 242, 2, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '-' },
    { QRect( 266, 2, 27, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_HIDE },
    { QRect( 2, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '+' },
    { QRect( 26, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '~' },
    { QRect( 50, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '[' },
    { QRect( 74, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, ']' },
    { QRect( 98, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '{' },
    { QRect( 122, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '}' },
    { QRect( 146, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, ':' },
    { QRect( 170, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, ';' },
    { QRect( 194, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '\'' },
    { QRect( 218, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '"' },
    { QRect( 242, 29, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x3001 },    // 、
    { QRect( 266, 29, 27, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Backspace },
    { QRect( 2, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '<' },
    { QRect( 26, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '>' },
    { QRect( 50, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, ',' },
    { QRect( 74, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '.' },
    { QRect( 98, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x3002 },    // 。
    { QRect( 122, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '?' },
    { QRect( 146, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '/' },
    { QRect( 170, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '\\' },
    { QRect( 194, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x00a5 },    // ¥
    { QRect( 218, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '_' },
    { QRect( 242, 56, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x221a },    // √
    { QRect( 266, 56, 27, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Space },
    { QRect( 2, 83, 47, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_CapsLock },
    { QRect( 50, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x00d7 },    // ×
    { QRect( 74, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x00f7 },    // ÷
    { QRect( 98, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2248 },    // ≈
    { QRect( 122, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '=' },
    { QRect( 146, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2299 },    // ⊙
    { QRect( 170, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x00b1 },    // ±
    { QRect( 196, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2264 },    // ≤
    { QRect( 218, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2265 },    // ≥
    { QRect( 242, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2026 },    // …
    { QRect( 266, 83, 27, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Enter }
};

// The layout of the upright screen: empty (and not used).
static T_NMSoftKeymap s_tKeymap_erect[] = {
};

class symbInput : public QWidget, public QWSServer::KeyboardFilter
{
    Q_OBJECT
public:
    symbInput( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~symbInput();

    void resetState();
    bool filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat );
    void screenFormatUpdate( int );             // empty

public slots:
    void show();
    void hide();

protected slots:
    void DrawFunction();
    void InvertSelectArea();
    void UnInvertSelectArea();
    void sendKeyEvent( ushort unicode, ushort keycode, ushort modifiers, bool isPress, bool autoRepeat );
    void releasePics( bool );
    void slotSwitchQuanjiao( bool on );

signals:
    void chooseNextIM();                        // not emitted
    void chooseIM( const QString & );           // not emitted
    void signalSwitchQuanjiao( bool );

protected:
    void paintEvent( QPaintEvent * );
    void mousePressEvent( QMouseEvent * );
    void mouseReleaseEvent( QMouseEvent * );
    void mouseMoveEvent( QMouseEvent * );
    void keyPressEvent( QKeyEvent * );
    void resizeEvent( QResizeEvent * );

private:
    ushort CheckClickArea( int x, int y );
    void drawKeyPixmap( QPainter *p, T_NMSoftKeymap *key );
    void toggleKey( ushort key, bool on );
    void DrawKeyboard( QPainter &p );
    void initPics();
    void candidateClicked( int index );
    bool callKeyInputWidget( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat );

    ushort m_modifiers;         // 8: Shift, 0x1024: caps lock (the second page; Shift has no key)
    ushort m_pressedKey;
    QPixmap m_buffer;           // m_painter paints on it
    QPixmap m_pix1, m_pix2;     // not used
    QPainter m_keyPainter;
    QPainter m_painter;
    int m_screenFlag;           // 0 (1: the upright screen)
    T_NMSoftKeymap *m_pKeymap;
    T_NMSoftKeymap *m_pKeymapList[2];   // per screen flag: [0] s_tKeymap_trans, [1] s_tKeymap_erect
    int m_unused;
    keyWidget *m_keyWidget;     // created by the first digit typed
    QString m_candidates;       // all symbols of the bar
    int m_unused2;
};

class symbInputQWS : public QWSInputMethod
{
public:
    void reset();
    bool filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat );
};

#endif
