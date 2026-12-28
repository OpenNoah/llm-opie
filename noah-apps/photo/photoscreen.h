/* photoscreen.h - one picture as large as its window, or the slide show with
 * its transitions, for host-native builds (noah-qws).  In place of ImagePane,
 * ImageMoreViewer and effects.c, which are for a screen of 320 x 240 and
 * write into /dev/fb0. */
#ifndef PHOTOSCREEN_H
#define PHOTOSCREEN_H

#include <qarray.h>
#include <qdatetime.h>
#include <qimage.h>
#include <qpixmap.h>
#include <qwidget.h>

class QTimer;

class PhotoScreen : public QWidget
{
    Q_OBJECT
public:
    PhotoScreen();

    /* opener: the window whose size it gets; without a key only this file */
    void showPicture(const QWidget *opener, const QString &key, const QString &file);
    void play(const QWidget *opener, const QString &key, const QString &file,
              bool random, bool effects, int seconds);

signals:
    void nextShown();                   // the slide show goes on
    void finished(QString &key, QString &file);

protected:
    void paintEvent(QPaintEvent *);
    void resizeEvent(QResizeEvent *);
    void keyPressEvent(QKeyEvent *);
    void mouseDoubleClickEvent(QMouseEvent *);
    void closeEvent(QCloseEvent *);

private slots:
    void tick();

private:
    void open(const QWidget *opener, const QString &key, const QString &file);
    void load();
    void step(int by);
    void compose(QImage &to) const;
    void begin();
    void order(int mode);

    QString key;
    QString file;
    QImage picture;
    QImage shown;                       // of the window's size
    QImage next;
    QPixmap pm;
    QArray<ushort> when;                // a point's turn in the transition
    int done;
    int last;
    bool playing;
    bool moving;
    bool random;
    bool effects;
    int seconds;
    QTime since;
    QTimer *timer;
};

#endif
