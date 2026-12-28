#ifndef QBTNBAR_H
#define QBTNBAR_H

#include <qlabel.h>
#include <sys/time.h>
#include "playerprogress.h"

enum PIXMAP_INDEX { Play, Pause, Stop, Previous, Next, Open, PartA, PartB, Volume, Hint, Progress, VolumeBar, PIXMAPS };
/* The states of a picture; of Volume: 2 mute, 3 mute and pressed */
enum BTNSTATE { Normal, Pressed, Gray, Pressed2, NoPicture };
enum mp4_status { MP4_STOP, MP4_PLAY, MP4_PAUSE, MP4_REPEAT, MP4_AB, MP4_PERSONATE };

/* The buttons and sliders over the film */
class QBtnBar : public QLabel
{
    Q_OBJECT
public:
    QBtnBar(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~QBtnBar();

    void setProBarSkin(QString path, int skin);
    void setPlayState(mp4_status state);
    void setpn_btnState(int max, int current);
    void setMutestate(bool mute);
    void setABstate(bool reset);
    void setScalestate(bool full);
    void setProBarMax(int max);
    void setProBarVal(int value);
    void setVolBarVal(int value);
    void setProBarStop(bool stop);
    void redrawbtn(PIXMAP_INDEX index, BTNSTATE state);
    void repaintbtn();
    void show();
    void hide();
    bool isHide() { return hidden; }
#ifdef NOAH_HOST_RESIZE
    void setPlace(const QRect &r)       // now, or when it is shown
    {
        place = r;
        if (!hidden)
            QWidget::setGeometry(r);
    }
#endif
    using QLabel::setGeometry;

private slots:
    void ProSliderPressed();
    void ProSliderReleased();
    void VolSliderChangeVol(int);

public slots:
    void setGeometry(const QRect &);

signals:
    void pressed();
    void released();

protected:
    void paintEvent(QPaintEvent *);
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);

private:
    PIXMAP_INDEX calcPixmapIndex(int x, int y);
    void empty1();
    void empty2();

    playerProgress progress;
    playerProgress volume;
    QString path;
    int skin;
    int aPos;                   // begin and end of the repeated part, 0.1 s
    int bPos;
    int maximum;
    int fileMax;
    int fileCurrent;
    bool stopped;               // the progress bar is not updated
    bool unused3;
    mp4_status state;
    QRect place;
    bool hidden;

public:
    struct timeval lastTime;    // of the last action
};

#endif
