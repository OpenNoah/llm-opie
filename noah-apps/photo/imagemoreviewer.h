#ifndef IMAGEMOREVIEWER_H
#define IMAGEMOREVIEWER_H

#include <qimage.h>
#include <qpixmap.h>
#include <qwidget.h>

class ImageWidget;

/* The slide show without effects */
class ImageMoreViewer : public QWidget
{
    Q_OBJECT
public:
    ImageMoreViewer(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~ImageMoreViewer();

    void readConfigFile();
    void setFilePath(QString &key);
    void setPixmap(const QPixmap &pm);
    void StopPlay();

signals:
    void finished();
    void MusicStoped();

public slots:
    void nextImage();
    void preImage();
    void nextPicture();
    void prePicture();
    void randomCircleImage();
    void randomImage();
    void closeView();
    void setMode();

protected:
    void keyPressEvent(QKeyEvent *);
    void closeEvent(QCloseEvent *);

private:
    void convert(QImage &image, QPixmap &pm);
    void PlayMusicFile();

    int gradation;
    int playMode;
    int effect;
    int timeSec;
    int bgMusic;
    QString musicFile;
    bool playing;
    bool stopped;
    ImageWidget *view;
    QRect rect;
    QString imageKey;
    QString filename;
};

#endif
