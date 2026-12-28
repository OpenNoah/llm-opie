#ifndef IMAGEVIEWER_H
#define IMAGEVIEWER_H

#include <qimage.h>
#include <qpixmap.h>
#include <nmqwidget.h>

class ImagePane;
class MoveImage;
class PhotoScreen;

/* One picture, with buttons to zoom and turn it; from Opie's showimg */
class ImageViewer : public NMQWidget
{
    Q_OBJECT
public:
    ImageViewer(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~ImageViewer();

    enum RotateDirection {
        Rotate90 = 1, Rotate180, Rotate270
    };

    void setOpenFilePath(QString &path, QString &key);
#ifdef NOAH_HOST_PORT
    bool hasPicture() const { return !original.isNull(); }
#endif

    void ButtonClicked(WindowDecorationInterface::Button);
    QString GetButtonImageSrc(WindowDecorationInterface::Button, int state) const;
    QImage GetButtonImage(WindowDecorationInterface::Button, int state) const;
    QString GetButtonTip(WindowDecorationInterface::Button);

public slots:
    void SetBackImage(QString &key, QString &file);
    void fullScreen();

protected:
#ifdef NOAH_HOST_PORT
    void resizeEvent(QResizeEvent *);
#else
    bool event(QEvent *);
#endif
    void keyPressEvent(QKeyEvent *);

private:
    void Init();
    bool nextImage();
    bool preImage();
    void rot90();
    void rot270();
    void zoomIn();
    void zoomOut();
    void normalView();
    bool scaleImage(double factor);
    void scale();
    bool reconvertImage();
    void setImage(const QImage &newimage);
    void updateImage();
    QString analyzeImage(QString &path);
    static QImage rotate(QImage &img, RotateDirection r);

#ifdef NOAH_HOST_PORT
    void load(const QString &path);
    void display();
    PhotoScreen *screen;
#endif
    ImagePane *imagePanel;
    QString filename;
    QString imageKey;
    double zoom;
    double lockedZoom;
    MoveImage *picture;
    int rotation;
    QPixmap pmNormal;
    QPixmap pm;             // the converted pixmap
    QPixmap pmScaled;
    QImage image;
    QImage original;
    bool locked;            // zoom and rotation are kept for the next picture
    bool inactive;
    bool single;            // started with a file name
};

#endif
