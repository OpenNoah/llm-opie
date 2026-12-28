/* gamescreen.h - the window of a game player (gbcplayer, nesplayer) in
 * host builds.  The device's players write to the framebuffer; here the
 * picture is drawn into a window of any size, enlarged to fit with its
 * proportions kept.  The game waits while another window is active.
 * Host builds only. */
#ifndef GAMESCREEN_H
#define GAMESCREEN_H

#include <qarray.h>
#include <qimage.h>
#include <qpixmap.h>
#include <qwidget.h>

struct noah_pcm;

class GameScreen : public QWidget
{
public:
    /* w, h: the picture; zoom: its enlargement in a new window;
     * f9IsA: the device's key F9 is A and F10 is B, or the other way */
    GameScreen(const QString &title, int w, int h, int zoom, bool f9IsA);

    /* the picture, w * h pixels 0xRRGGBB without gaps */
    uint *bits() { return m_bits.data(); }
    void showPicture();
    /* The game's picture has another size now, or another shape: shape is
     * its width / height on the screen, 0 for square pixels */
    void setPicture(int w, int h, double shape = 0);
    /* Lets the game run, once the application's event loop does */
    void start();

    /* The name of a file as the C library takes it, and its title */
    static QCString hostName(const char *name);
    static QString title(const char *name);
    static void failed(const char *name);

protected:
    /* Emulates a frame, shows and plays it; takes the time of a frame */
    virtual void frame() = 0;
    /* One of the keys below went down or up */
    enum Key { None, Up, Down, Left, Right, A, B, Select, Start };
    virtual void key(Key k, bool down) = 0;
    /* Any other key, for players with more buttons; 0: all are up */
    virtual void otherKey(int, bool) {}
    /* S and L (libqpe takes most function keys) */
    virtual void saveState() = 0;
    virtual void loadState() = 0;
    /* The mouse, in pixels of the picture */
    virtual void mouse(int, int, bool) {}

    void paintEvent(QPaintEvent *);
    void resizeEvent(QResizeEvent *);
    void keyPressEvent(QKeyEvent *e);
    void keyReleaseEvent(QKeyEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void mouseMoveEvent(QMouseEvent *e);
    void focusInEvent(QFocusEvent *);
    void focusOutEvent(QFocusEvent *);
    void timerEvent(QTimerEvent *);

private:
    void change(int qtKey, bool down);
    void point(QMouseEvent *e, bool down);

    void place();

    int m_w, m_h;
    double m_shape;
    const bool m_f9IsA;
    QArray<uint> m_bits;
    QImage m_image;             /* enlarged, of the size of m_area */
    QPixmap m_pixmap;
    QRect m_area;
    QArray<int> m_column;    /* the picture's column for each of m_image */
    int m_down[9];              /* the Qt key that holds each Key, or 0 */
    int m_timer;                /* 0: paused */
    bool m_started;
};

/* The time of a game: its sound, or without a sound server the clock */
class GameSound
{
public:
    GameSound(int rate, int channels);
    ~GameSound();
    void play(const short *samples, int frames);

private:
    noah_pcm *m_pcm;
    int m_rate, m_channels;
    double m_due;               /* seconds: when the next samples are */
};

#endif
