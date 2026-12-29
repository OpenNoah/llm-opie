/*
 * libengnum.so (NP1501 plugins/nminputmethod): the English and digits keyboard.
 *
 * engInput is the 295x110 keyboard beside the mode bar: digits, QWERTY letters, Space,
 * Backspace, Enter, Caps Lock and hide. With Caps Lock the letters are upper case and the
 * digit row types ten punctuation marks. Characters go to the focus widget as IM events,
 * Space, Backspace and Enter as key events.
 *
 * engInputQWS is installed as the server's input method while the keyboard is shown, and
 * passes the hardware keys to engInput::filter(): F2 switches input methods; other keys
 * hide the keyboard.
 *
 * The keys are T_NMSoftKeymap tables. Like the vendor's, the tables are in this header, so
 * every file including it has its own copy (and its own static initialiser); only
 * enginput.cpp's copy is used.
 */
#ifndef ENGINPUT_H
#define ENGINPUT_H

#include <qwidget.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qwindowsystem_qws.h>

#define KEY_HIDE        0xf018  // hides the keyboard

typedef struct {
    QRect rect;
    QPixmap *pm[2];     // down, up (shared: the pictures of entry 0)
    bool pressed;       // drawn down while the pen is on it
    bool toggled;       // drawn down (toggleKey())
    bool enabled;       // otherwise not drawn and not clickable
    ushort key;
} T_NMSoftKeymap;

// The keyboard: entry 0 is its place, 1.. the keys, ended by key 0xffff. Entries 1..10 are
// the digit row.
static T_NMSoftKeymap s_tKeymap_trans[] = {
    { QRect( 25, 0, 295, 110 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 2, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_1 },
    { QRect( 28, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_2 },
    { QRect( 54, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_3 },
    { QRect( 80, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_4 },
    { QRect( 106, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_5 },
    { QRect( 132, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_6 },
    { QRect( 158, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_7 },
    { QRect( 184, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_8 },
    { QRect( 210, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_9 },
    { QRect( 236, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_0 },
    { QRect( 262, 3, 31, 24 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_HIDE },
    { QRect( 2, 29, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Q },
    { QRect( 28, 29, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_W },
    { QRect( 54, 29, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_E },
    { QRect( 80, 29, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_R },
    { QRect( 106, 29, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_T },
    { QRect( 132, 29, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Y },
    { QRect( 158, 29, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_U },
    { QRect( 184, 29, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_I },
    { QRect( 210, 29, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_O },
    { QRect( 236, 29, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_P },
    { QRect( 262, 29, 31, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Backspace },
    { QRect( 2, 56, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_A },
    { QRect( 28, 56, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_S },
    { QRect( 54, 56, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_D },
    { QRect( 80, 56, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_F },
    { QRect( 106, 56, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_G },
    { QRect( 132, 56, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_H },
    { QRect( 158, 56, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_J },
    { QRect( 184, 56, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_K },
    { QRect( 210, 56, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_L },
    { QRect( 236, 56, 57, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Space },
    { QRect( 2, 83, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_CapsLock },
    { QRect( 54, 83, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Z },
    { QRect( 80, 83, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_X },
    { QRect( 106, 83, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_C },
    { QRect( 132, 83, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_V },
    { QRect( 158, 83, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_B },
    { QRect( 184, 83, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_N },
    { QRect( 210, 83, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_M },
    { QRect( 236, 83, 57, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Enter },
    { QRect( 0, 0, 0, 0 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0xffff }
};

// The layout of the upright screen (not used on the NP1501).
static T_NMSoftKeymap s_tKeymap_erect[] = {
    { QRect( 0, 183, 240, 137 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 5, 6, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_1 },
    { QRect( 26, 6, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_2 },
    { QRect( 47, 6, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_3 },
    { QRect( 68, 6, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_4 },
    { QRect( 89, 6, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_5 },
    { QRect( 110, 6, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_6 },
    { QRect( 131, 6, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_7 },
    { QRect( 152, 6, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_8 },
    { QRect( 173, 6, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_9 },
    { QRect( 194, 6, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_0 },
    { QRect( 215, 6, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, '@' },
    { QRect( 215, 28, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, '&' },
    { QRect( 173, 72, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, '\'' },
    { QRect( 47, 94, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, '!' },
    { QRect( 68, 94, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, '?' },
    { QRect( 89, 94, 41, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Space },
    { QRect( 131, 94, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, ',' },
    { QRect( 152, 94, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, '.' },
    { QRect( 173, 94, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, '/' },
    { QRect( 5, 28, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Q },
    { QRect( 26, 28, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_W },
    { QRect( 47, 28, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_E },
    { QRect( 68, 28, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_R },
    { QRect( 89, 28, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_T },
    { QRect( 110, 28, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Y },
    { QRect( 131, 28, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_U },
    { QRect( 152, 28, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_I },
    { QRect( 173, 28, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_O },
    { QRect( 194, 28, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_P },
    { QRect( 5, 50, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_A },
    { QRect( 26, 50, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_S },
    { QRect( 47, 50, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_D },
    { QRect( 68, 50, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_F },
    { QRect( 89, 50, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_G },
    { QRect( 110, 50, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_H },
    { QRect( 131, 50, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_J },
    { QRect( 152, 50, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_K },
    { QRect( 173, 50, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_L },
    { QRect( 194, 50, 41, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Backspace },
    { QRect( 5, 72, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_CapsLock },
    { QRect( 26, 72, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Z },
    { QRect( 47, 72, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_X },
    { QRect( 68, 72, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_C },
    { QRect( 89, 72, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_V },
    { QRect( 110, 72, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_B },
    { QRect( 131, 72, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_N },
    { QRect( 152, 72, 20, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_M },
    { QRect( 194, 72, 41, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Enter },
    { QRect( 5, 94, 41, 21 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Shift },
    { QRect( 0, 0, 0, 0 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0xffff }
};

// The codes of the digit row with Caps Lock and without (setUpBarsChars()).
#define KEYS_BAR        10
static T_NMSoftKeymap s_tKeymap_upbar[KEYS_BAR] = {
    { QRect( 2, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '?' },
    { QRect( 28, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '*' },
    { QRect( 54, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, ';' },
    { QRect( 80, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x2019 },    // ’
    { QRect( 106, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '!' },
    { QRect( 132, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, ',' },
    { QRect( 158, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x3002 },    // 。
    { QRect( 184, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '@' },
    { QRect( 210, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, '(' },
    { QRect( 236, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, ')' }
};

static T_NMSoftKeymap s_tKeymap_lowbar[KEYS_BAR] = {
    { QRect( 2, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_1 },
    { QRect( 28, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_2 },
    { QRect( 54, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_3 },
    { QRect( 80, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_4 },
    { QRect( 106, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_5 },
    { QRect( 132, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_6 },
    { QRect( 158, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_7 },
    { QRect( 184, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_8 },
    { QRect( 210, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_9 },
    { QRect( 236, 0, 25, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_0 }
};

class engInput : public QWidget, public QWSServer::KeyboardFilter
{
    Q_OBJECT
public:
    engInput( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~engInput();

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
    void setUpBarsChars( bool caps );

signals:
    void chooseNextIM();                        // only signalSetUpbars() is emitted
    void chooseIM( const QString & );
    void signalSetUpbars( bool );
    void signalChooseIME();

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

    ushort m_modifiers;         // 8: Shift, 0x1024: caps lock (Shift has a key on the upright screen only)
    ushort m_pressedKey;
    QPixmap m_buffer;           // m_painter paints on it
    QPixmap m_pix1, m_pix2;     // not used
    QPainter m_keyPainter;
    QPainter m_painter;
    int m_screenFlag;           // 0 (1: the upright screen)
    T_NMSoftKeymap *m_pKeymap;
    T_NMSoftKeymap *m_pKeymapList[2];   // per screen flag: [0] s_tKeymap_trans, [1] s_tKeymap_erect
    int m_unused;
    QString m_unusedStr;
};

class engInputQWS : public QWSInputMethod
{
public:
    void reset();
    bool filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat );
};

#endif
