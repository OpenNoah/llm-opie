/*
 * libtouch-mode.so (NP1501 plugins/nminputmethod): the input-method mode bar.
 *
 * libimemodule loads this plugin first. touchModeFrame is the 320x110 window at the bottom
 * of the screen: a column of five tabs at the left (handwriting, letters and digits,
 * Chinese, symbols, special languages); the rest is the keyboard of the current input
 * method, a plugin the frame loads (one at a time) as its child. The Chinese and special
 * tabs open a second column of tabs: touchModeFrameChn (pinyin or the ancient-pinyin
 * variant, radicals, wubi, strokes) and touchModeFrameSpec (Japanese, Korean, Russian),
 * which load their own plugins the same way.
 *
 * The applications drive it over QCop, channel QPE/IME (slotReceiveMsg()): show and hide,
 * the mask of the input methods the focus widget accepts (setInputMethods(unsigned
 * short)), the next input method (swicthIME()). It tells them its height
 * (QPE/IMEStatus) and the current input method (QPE/QLineEdit, QPE/QMultiLineEdit).
 *
 * The input-method ids are bits, the values of the plugins' id():
 *   0x0001 0x0002 letters and digits (libengnum)    0x0004 symbols    0x0008 pinyin
 *   0x0010 handwriting    0x0020 Japanese    0x0040 Korean    0x0080 Russian
 *   0x0100 ancient pinyin (libtouch-gupinyin)    0x0800 wubi    0x1000 strokes
 *   0x2000 radicals
 *
 * Like the vendor's, the tables are in this header, so every file including it has its own
 * copy (and its own static initialiser); only touchmode.cpp's copy is used.
 */
#ifndef TOUCHMODE_H
#define TOUCHMODE_H

#include <qwidget.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qtimer.h>
#include <qvaluelist.h>
#include <qpe/qlibrary.h>
#include <qpe/inputmethodinterface.h>

typedef struct {
    QRect rect;
    QPixmap *pm[3];     // down, up, gray
    bool pressed;       // drawn down while the pen is on it
    bool toggled;       // drawn down (toggleKey())
    bool enabled;       // otherwise drawn grayed out; not clickable
    ushort key;         // the tab's number, from 1
} T_NMSoftKeymap;

// The second columns. Entry 0 is the frame.
static T_NMSoftKeymap s_tKeymap_touchModeSpec[] = {
    { QRect( 0, 130, 295, 110 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 3, 4, 17, 33 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 1 },
    { QRect( 3, 38, 17, 34 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 2 },
    { QRect( 3, 73, 17, 34 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 3 },
    { QRect( 0, 0, 0, 0 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0xffff }
};

static T_NMSoftKeymap s_tKeymap_touchModeChn[] = {
    { QRect( 0, 130, 295, 110 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 3, 4, 17, 26 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 1 },
    { QRect( 3, 31, 17, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 2 },
    { QRect( 3, 57, 17, 24 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 3 },
    { QRect( 3, 82, 17, 25 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 4 },
    { QRect( 0, 0, 0, 0 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0xffff }
};

// The first column. Entry 1 is the whole column (its picture with no tab down).
static T_NMSoftKeymap s_tKeymap_touchMode[] = {
    { QRect( 0, 130, 320, 110 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 0, 0, 25, 110 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0 },
    { QRect( 0, 1, 24, 20 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 1 },
    { QRect( 0, 26, 24, 20 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 2 },
    { QRect( 0, 47, 24, 20 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 3 },
    { QRect( 0, 68, 24, 20 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 4 },
    { QRect( 0, 89, 24, 20 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 5 },
    { QRect( 0, 0, 0, 0 ), { NULL, NULL, NULL }, FALSE, FALSE, TRUE, 0xffff }
};

// The pictures: down (and up) and gray per entry of s_tKeymap_touchMode...
static QString s_tm_menu_pic[][2] = {
    { "invalid", "invalid" },
    { "tm_menu_1.png", "tm_menu_1_gray.png" },
    { "tm_menu_1.png", "tm_menu_1_gray.png" },
    { "tm_menu_2.png", "tm_menu_2_gray.png" },
    { "tm_menu_3.png", "tm_menu_3_gray.png" },
    { "tm_menu_4.png", "tm_menu_4_gray.png" },
    { "tm_menu_5.png", "tm_menu_5_gray.png" }
};
// ...and down, up, gray of the second columns.
static QString s_tmchn_menu_pic[] = {
    "tmchn_menu_focusIn.png", "tmchn_menu_focusOut.png", "tmchn_menu_gray.png"
};
static QString s_tmspec_menu_pic[] = {
    "tmspec_menu_focusIn.png", "tmspec_menu_focusOut.png", "tmspec_menu_gray.png"
};

// The record per loaded plugin: the launcher's InputMethod (core/launcher/inputmethods.h).
struct InputMethod
{
    QLibrary *library;
    QWidget *widget;
    QString libName;
    bool newIM;                         // never set by the vendor's code
    QWidget *unused;                    // a pointer copied with the record; its use is not known
    union {
        InputMethodInterface *interface;
        ExtInputMethodInterface *extInterface;
    };

    inline void releaseInterface() {
        newIM ? (void)extInterface->release() : (void)interface->release();
        library->unload();
        delete library; library = 0l;
    }
    inline ushort id() const { return newIM ? extInterface->id() : interface->id(); }
};

// The special languages.
class touchModeFrameSpec : public QWidget
{
    Q_OBJECT
public:
    touchModeFrameSpec( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~touchModeFrameSpec();

    void showInputMethod();                     // these five and FrameSize(): empty
    void showInputMethod( ushort id );
    void hideInputMethod();
    void hideInputMethod( ushort id );
    void preLoadInputMethod();
    void FrameSize();
    void loadInputMethod();                     // empty
    void loadInputMethod( QString lib );
    void loadInputMethod( ushort id );
    void unloadInputMethod();                   // empty
    bool switchIME();

    static ushort curIME;                       // the id of the input method last selected

signals:
    void signalMenuClick( int );

private slots:
    void slotMenuClick( int );

protected:
    void mousePressEvent( QMouseEvent * );
    void mouseReleaseEvent( QMouseEvent * );
    void paintEvent( QPaintEvent * );
    void showEvent( QShowEvent * );
    void hideEvent( QHideEvent * );

private:
    ushort CheckClickArea( int x, int y );
    void initPics( bool );
    void releasePics( bool );
    void drawKeyPixmap( QPainter *p, T_NMSoftKeymap *k );
    void DrawKeyboard( QPainter &p );
    void DrawFunction();
    void toggleKey( ushort key, bool on );
    void grayKey( ushort key, bool gray );
    void setMenuEnable( bool );
    void InvertSelectArea();
    void UnInvertSelectArea();

    ushort m_unused0, m_unused1;
    QValueList<InputMethod> m_imList;           // the loaded plugin (one, but while changing)
    InputMethod *m_curIM;                       // its record, or 0
    T_NMSoftKeymap *m_pKeymap;
    QPixmap m_pixmap;                           // null: DrawFunction() copies nothing
    QPainter m_painter;                         // not used: drawKeyPixmap() has its own
    QPainter m_keyPainter;
    ushort m_unused;
    ushort m_pressedKey;
    ushort m_curKey;
    int m_curMenu;                              // the tab last clicked, -1 at first
    bool m_bSkipHide;                           // never set
    int m_index;                                // m_curKey - 1
    int m_lastIndex;                            // m_index of the last tab clicked
};

// The Chinese input methods.
class touchModeFrameChn : public QWidget
{
    Q_OBJECT
public:
    touchModeFrameChn( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~touchModeFrameChn();

    void showInputMethod();                     // these five and FrameSize(): empty
    void showInputMethod( ushort id );
    void hideInputMethod();
    void hideInputMethod( ushort id );
    void preLoadInputMethod();
    void FrameSize();
    void loadInputMethod();                     // empty
    void loadInputMethod( QString lib );
    void loadInputMethod( ushort id );
    void unloadInputMethod();                   // empty
    bool switchIME();

    static ushort curIME;                       // the id of the input method last selected

signals:
    void signalMenuClick( int );

private slots:
    void slotMenuClick( int );

protected:
    void mousePressEvent( QMouseEvent * );
    void mouseReleaseEvent( QMouseEvent * );
    void paintEvent( QPaintEvent * );
    void showEvent( QShowEvent * );
    void hideEvent( QHideEvent * );

private:
    ushort CheckClickArea( int x, int y );
    void initPics( bool );
    void releasePics( bool );
    void drawKeyPixmap( QPainter *p, T_NMSoftKeymap *k );
    void DrawKeyboard( QPainter &p );
    void DrawFunction();
    void toggleKey( ushort key, bool on );
    void grayKey( ushort key, bool gray );
    void setMenuEnable( bool );
    void InvertSelectArea();
    void UnInvertSelectArea();

    ushort m_unused0, m_unused1;
    QValueList<InputMethod> m_imList;           // the loaded plugin (one, but while changing)
    InputMethod *m_curIM;                       // its record, or 0
    T_NMSoftKeymap *m_pKeymap;
    QPixmap m_pixmap;                           // null: DrawFunction() copies nothing
    QPainter m_painter;                         // not used: drawKeyPixmap() has its own
    QPainter m_keyPainter;
    ushort m_unused;
    ushort m_pressedKey;
    ushort m_curKey;
    int m_curMenu;                              // the tab last clicked, -1 at first
    bool m_bSkipHide;                           // never set
    int m_index;                                // m_curKey - 1
    int m_lastIndex;                            // m_index of the last tab clicked
};

class touchModeFrame : public QWidget
{
    Q_OBJECT
public:
    touchModeFrame( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~touchModeFrame();

    void showInputMethod();
    void showInputMethod( ushort id );
    void hideInputMethod();
    void hideInputMethod( ushort id );          // empty
    void preLoadInputMethod();                  // empty
    void FrameSize();                           // empty
    void loadInputMethod();                     // empty
    void loadInputMethod( QString lib );
    void loadInputMethod( ushort id );
    void unloadInputMethod();                   // empty
    void switchIME();
    void setInputMethods( ushort ids );
    void randomSwitchTest( bool );

signals:
    void signalMenuClick( int );

private slots:
    void slotMenuClick( int );
    void slotReceiveMsg( const QCString &msg, const QByteArray &data );
    void slotLoadDefaultIME();
    void slotTimeOut();

protected:
    void mousePressEvent( QMouseEvent * );
    void mouseReleaseEvent( QMouseEvent * );
    void paintEvent( QPaintEvent * );
    void moveEvent( QMoveEvent * );
    void showEvent( QShowEvent * );
    void hideEvent( QHideEvent * );

private:
    ushort CheckClickArea( int x, int y );
    ushort getIdByDefRule();
    bool adjustPostion( int y, int height );
    void initPics( bool );
    void releasePics( bool );
    void drawKeyPixmap( QPainter *p, T_NMSoftKeymap *k );
    void DrawKeyboard( QPainter &p );
    void DrawFunction();
    void toggleKey( ushort key, bool on );
    void grayKey( ushort key, bool gray );
    void setMenuEnable( bool );
    void InvertSelectArea();
    void UnInvertSelectArea();

    ushort m_unused0;
    ushort m_curId;                     // the input method asked for
    QValueList<InputMethod> m_imList;
    InputMethod *m_curIM;               // the loaded plugin's record, or 0
    T_NMSoftKeymap *m_pKeymap;
    QPixmap m_pixmap;                   // null: DrawKeyboard() copies nothing
    QPainter m_painter;                 // not used: drawKeyPixmap() has its own
    QPainter m_keyPainter;
    ushort m_unused;
    ushort m_pressedKey;
    ushort m_curKey;
    touchModeFrameChn *m_chn;           // the second columns, while their tab is current
    touchModeFrameSpec *m_spec;
    bool m_bSkipHide;                   // the next hide event is not passed on
    int m_position;                     // 1 at the bottom of the screen, 0 at the top
    int m_index;                        // the tab's place in switch_order_in_turns1
    bool m_unused2;
    bool m_bFirst;                      // no plugin loaded yet: the first is not shown
    bool m_bEnableShow;                 // imeEnableShow() / imeUnableShow()
    QTimer m_timer;                     // switchTest(): random clicks on the tabs
};

#endif
