/* flashwindow.h - the player of host-native builds (noah-qws), in place of
 * player.h: the film in a window of any size, drawn at that size, and the
 * computer's keyboard instead of one on the screen.  libplayer.so is noah-qws's
 * (flash/), loaded when a film is opened. */
#ifndef FLASHWINDOW_H
#define FLASHWINDOW_H

#include <qcstring.h>
#include <qpixmap.h>
#include <qwidget.h>
#include "swfplayer.h"

class QTimer;

class Player : public QWidget
{
    Q_OBJECT
public:
    /* The names are the device's paths in GBK.  The window deletes itself when
     * it is closed. */
    Player(const char *file, unsigned int offset, unsigned int length, const char *keypath,
           const QWidget *opener = 0);
    ~Player();

signals:
    void finished();

private slots:
    void open();
    void animate();
    void quit();

protected:
    void paintEvent(QPaintEvent *);
    void resizeEvent(QResizeEvent *);
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);
    void mouseMoveEvent(QMouseEvent *);
    void keyPressEvent(QKeyEvent *);
    void keyReleaseEvent(QKeyEvent *);
    void focusOutEvent(QFocusEvent *);

private:
    static void draw(swf_ui *, char *picture);
    static int isKeyDown(swf_ui *, int key);
    static void nothing(swf_ui *);
    static void command(swf_ui *, const char *url, const char *);
    static int read(swf_ui *, int fd, unsigned char *buf, int size);
    void readKey(const char *path);
    void release(int code);

    struct Ui : public swf_ui {
        Player *window;
    } ui;
    QCString file;
    QByteArray key;                     // laid over the film with XOR
    unsigned int done;
    QPixmap picture;
    QTimer *timer;
    bool pressed;
    bool ended;
    bool down[256];                     // by the numbers of Flash
};

#endif
