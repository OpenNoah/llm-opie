/*
 * popkeyboard.h: popKeyboard, the row of buttons below a movie, with letters and digits
 * or with the buttons of a video.
 */
#ifndef POPKEYBOARD_H
#define POPKEYBOARD_H

#include <qevent.h>
#include <qlabel.h>
#include <qpixmap.h>

enum KEY_TYPE {
    KEY_NORMAL = 0,             /* the first row of keyboard.png */
    KEY_VIDEO = 1,
    KEY_DIGIT = 2,              /* two rows */
    KEY_LETTER = 3,             /* all of it */
    KEY_NONE = 4                /* NFlashPlay: no keyboard may be shown */
};

class popKeyboard : public QLabel
{
    Q_OBJECT
public:
    popKeyboard(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~popKeyboard();

    void setKeyboard(KEY_TYPE);

    static bool forbidMe;       /* the menu key does not show the keyboard */

protected:
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);
    void paintEvent(QPaintEvent *);
    void timerEvent(QTimerEvent *);

private:
    /* those of KEY_VIDEO */
    void mousePressEvent2(QMouseEvent *);
    void mouseReleaseEvent2(QMouseEvent *);
    void paintEvent2(QPaintEvent *);
    /* The button at x, y, -1: none; its place in r. A button with a key sends it. */
    int postKey(QEvent::Type, int x, int y, QRect &r);
    int postKey2(QEvent::Type, int x, int y, QRect &r);
    void switchMute();

    bool m_playing;
    bool m_mute;
    int m_key;                  /* the button pressed, -1: none */
    KEY_TYPE m_type;
    QPixmap m_pixmap;
    QPixmap m_clicked;
    QPixmap m_progress;
    QPixmap m_volume;
    int m_timer;
    int m_length;               /* of the video, in units of 10 ms */
    int m_pos;
    int m_paints;
};

#endif
