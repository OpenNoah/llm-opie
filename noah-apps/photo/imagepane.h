#ifndef IMAGEPANE_H
#define IMAGEPANE_H

#include <qimage.h>
#include <qpixmap.h>
#include <qwidget.h>

class QTimer;

/* From Opie's showimg; the vendor's moves the picture in and shows it for a time. */
class ImageWidget : public QWidget
{
    Q_OBJECT
public:
    ImageWidget(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~ImageWidget() {}

    void setPixmap(const QPixmap &pm);
    void setPlayMode(const int &mode);
    void setTimeSec(const int &sec);
    void setStartPos();
    void setTimerStart();
    void StopPlay();

public slots:
    void play_Left_Right();
    void play_Right_Left();
    void play_Top_Bottom();
    void play_Bottom_Top();
    void ShowImage();
    void SlotFinished();

signals:
    void clicked();
    void finished();

protected:
    void paintEvent(QPaintEvent *);
    void mouseReleaseEvent(QMouseEvent *);

private:
    int playMode;
    int timeSec;
    int xpos;
    int ypos;
    int xend;
    int yend;
    int swidth;
    int sheight;
    int step;
    int unused;
    QPixmap pixmap;
    QTimer *timer;
};

class ImagePane : public QWidget
{
    Q_OBJECT
public:
    ImagePane(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~ImagePane();

    void setPixmap(const QPixmap &pm);
    void setCmdMode(bool on);
    void setImageKey(QString &key, QString &file);

signals:
    void clicked();
    void finished(QString &, QString &);

protected:
    void mouseDoubleClickEvent(QMouseEvent *);
    void keyPressEvent(QKeyEvent *);

private slots:
    void imageClicked();

private:
    void nextImage();
    void preImage();
    void convert(QImage &image, QPixmap &pm);
    QString analyzeImage(QString &path);

    bool cmdMode;
    ImageWidget *pic;
    QString imageKey;
    QString filename;
};

#endif
