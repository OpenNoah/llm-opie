/*
 * libtouch-specific.so (NP1501 plugins/nminputmethod): the emoticon keyboard.
 *
 * specInput is the 295x110 keyboard beside the mode bar: 20 keys with an emoticon each
 * (^o^, >_<|||, ...), Space, Backspace, Enter and hide. An emoticon goes to the focus
 * widget as an IM event, the other keys as key events. The mode bar has no tab for this
 * plugin (its id() is libengnum's), so the NP1501 never loads it.
 *
 * specInputQWS is installed as the server's input method while the keyboard is shown, and
 * passes the hardware keys to specInput::filter(): F2 switches input methods; other keys
 * hide the keyboard.
 *
 * The keys are T_NMSoftKeymap tables, ended by key 0xffff. Like the vendor's, the tables
 * are in this header, so every file including it has its own copy (and its own static
 * initialiser); only specinput.cpp's copy is used.
 */
#ifndef SPECINPUT_H
#define SPECINPUT_H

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
    QString str;        // the text the key enters (GBK bytes)
} T_NMSoftKeymap;

// The keyboard: entry 0 is its place, 1.. the keys. The codes of the emoticon keys only
// tell them apart (Russian letters, from libtouch-russia's table).
static T_NMSoftKeymap s_tKeymap_trans[] = {
    { QRect( 25, 0, 295, 110 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 262, 2, 31, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_HIDE },
    { QRect( 2, 2, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0451, "^o^" },    // ^o^
    { QRect( 54, 2, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0439, "\xa1\xc9__\xa1\xc9" },    // ∩__∩
    { QRect( 106, 2, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0446, "^_^" },    // ^_^
    { QRect( 158, 2, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0443, "^\xa6\xd8^" },    // ^ω^
    { QRect( 210, 2, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x043a, "-.-" },    // -.-
    { QRect( 2, 29, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0444, "\xa9k\xa1\xf0\xa9j" },    // ﹌○﹋
    { QRect( 54, 29, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x044b, "X\xa9nX" },    // X﹏X
    { QRect( 106, 29, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0432, "\xa1\xd1o\xa1\xd1" },    // ⊙o⊙
    { QRect( 158, 29, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0430, "\xa8s-\xa8t" },    // ╯-╰
    { QRect( 210, 29, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x043f, "\xa8t_\xa8s" },    // ╰_╯
    { QRect( 262, 29, 31, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Backspace },
    { QRect( 2, 56, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x044f, "}_}" },    // }_}
    { QRect( 54, 56, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0447, "\xa8\xd2o\xa8\xd2" },    // ㄒoㄒ
    { QRect( 106, 56, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0441, "\xa8\x93_\xa8\x93" },    // 〒_〒
    { QRect( 158, 56, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x043c, ">_<|||" },    // >_<|||
    { QRect( 210, 56, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0438, ">\xa9n<" },    // >﹏<
    { QRect( 262, 56, 31, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Space },
    { QRect( 2, 83, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x044c, "\xa1\xd1\xa9n\xa1\xd1" },    // ⊙﹏⊙
    { QRect( 54, 83, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0431, "\xa1\xfa_\xa1\xfa" },    // →_→
    { QRect( 106, 83, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x044e, "\xa1\xab o \xa1\xab" },    // ～ o ～
    { QRect( 158, 83, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0030, "$ _ $" },    // $ _ $
    { QRect( 210, 83, 51, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0031, "3__3" },    // 3__3
    { QRect( 262, 83, 31, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Enter },
    { QRect( 0, 0, 0, 0 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0xffff }
};

// The layout of the upright screen (a Latin keyboard; not used on the NP1501).
static T_NMSoftKeymap s_tKeymap_erect[] = {
    { QRect( 0, 320, 450, 144 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 0, 176, 450, 144 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 2, 2, 70, 36 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0 },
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

class specInput : public QWidget, public QWSServer::KeyboardFilter
{
    Q_OBJECT
public:
    specInput( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~specInput();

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

signals:                                        // neither is emitted
    void chooseNextIM();
    void chooseIM( const QString & );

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

    ushort m_modifiers;         // 8: Shift, 0x1024: caps lock (no keys here)
    ushort m_pressedKey;
    QPixmap m_buffer;           // m_painter paints on it
    QPixmap m_pix1, m_pix2;     // not used
    QPainter m_keyPainter;
    QPainter m_painter;
    int m_screenFlag;           // 0 (1: the upright screen)
    T_NMSoftKeymap *m_pKeymap;
    T_NMSoftKeymap *m_pKeymapList[2];   // per screen flag: [0] s_tKeymap_trans, [1] s_tKeymap_erect
};

class specInputQWS : public QWSInputMethod
{
public:
    void reset();
    bool filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat );
};

#endif
