/*
 * libtouch-russia.so (NP1501 plugins/nminputmethod): the Russian touch keyboard.
 *
 * russInput is the 274x110 keyboard at the bottom of the screen (the first 21 columns are
 * the mode bar's): the 33 letters, Caps Lock, Space, Backspace, Enter and hide. The
 * letters go to the focus widget as IM events, the other keys as key events; there is no
 * engine and no candidate bar.
 *
 * russInputQWS is installed as the server's input method while the keyboard is shown, and
 * passes the hardware keys to russInput::filter(): F2 switches input methods; other keys
 * hide the keyboard.
 *
 * The keys are T_NMSoftKeymap tables, ended by key 0xffff. Like the vendor's, the tables
 * are in this header, so every file including it has its own copy (and its own static
 * initialiser); only russinput.cpp's copy is used.
 */
#ifndef RUSSINPUT_H
#define RUSSINPUT_H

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

// The keyboard: entry 0 is its place, 1.. the keys (Unicode characters or key codes).
static T_NMSoftKeymap s_tKeymap_trans[] = {
    { QRect( 21, 0, 274, 110 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 1, 3, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0451 },    // ё
    { QRect( 25, 3, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0439 },    // й
    { QRect( 49, 3, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0446 },    // ц
    { QRect( 73, 3, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0443 },    // у
    { QRect( 97, 3, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x043a },    // к
    { QRect( 121, 3, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0435 },    // е
    { QRect( 145, 3, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x043d },    // н
    { QRect( 169, 3, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0433 },    // г
    { QRect( 193, 3, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0448 },    // ш
    { QRect( 217, 3, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0449 },    // щ
    { QRect( 241, 3, 31, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, KEY_HIDE },
    { QRect( 1, 29, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0437 },    // з
    { QRect( 25, 29, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0445 },    // х
    { QRect( 49, 29, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x044a },    // ъ
    { QRect( 73, 29, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0444 },    // ф
    { QRect( 97, 29, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x044b },    // ы
    { QRect( 121, 29, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0432 },    // в
    { QRect( 145, 29, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0430 },    // а
    { QRect( 169, 29, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x043f },    // п
    { QRect( 193, 29, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0440 },    // р
    { QRect( 217, 29, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x043e },    // о
    { QRect( 241, 29, 31, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Backspace },
    { QRect( 1, 56, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x043b },    // л
    { QRect( 25, 56, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0434 },    // д
    { QRect( 49, 56, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0436 },    // ж
    { QRect( 73, 56, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x044d },    // э
    { QRect( 97, 56, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x044f },    // я
    { QRect( 121, 56, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0447 },    // ч
    { QRect( 145, 56, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0441 },    // с
    { QRect( 169, 56, 23, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x043c },    // м
    { QRect( 193, 56, 79, 26 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Space },
    { QRect( 1, 83, 70, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_CapsLock },
    { QRect( 73, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0438 },    // и
    { QRect( 97, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0442 },    // т
    { QRect( 121, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x044c },    // ь
    { QRect( 145, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x0431 },    // б
    { QRect( 169, 83, 23, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, 0x044e },    // ю
    { QRect( 193, 83, 79, 25 ), { NULL, NULL }, FALSE, FALSE, TRUE, Qt::Key_Enter },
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

class russInput : public QWidget, public QWSServer::KeyboardFilter
{
    Q_OBJECT
public:
    russInput( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~russInput();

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

signals:                                        // none is emitted
    void chooseNextIM();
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

    ushort m_modifiers;         // 8: Shift (no key here), 0x1024: caps lock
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

class russInputQWS : public QWSInputMethod
{
public:
    void reset();
    bool filter( int unicode, int keycode, int modifiers, bool isPress, bool autoRepeat );
};

#endif
