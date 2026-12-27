#ifndef CMDIMAGEVIEWER_H
#define CMDIMAGEVIEWER_H

#include <qimage.h>
#include <qpixmap.h>
#include <nmqwidget.h>

class ImagePane;
class MoveImage;
class QLabel;
class QTimer;

/* An older viewer for one file; nothing makes one. */
class CmdImageViewer : public NMQWidget
{
    Q_OBJECT
public:
    CmdImageViewer(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~CmdImageViewer();

    enum RotateDirection {
        Rotate90 = 1, Rotate180, Rotate270
    };

    void setOpenFilePath(const QString &path);

    void ButtonClicked(WindowDecorationInterface::Button);
    QString GetButtonImageSrc(WindowDecorationInterface::Button, int state) const;
    QImage GetButtonImage(WindowDecorationInterface::Button, int state) const;
    QString GetButtonTip(WindowDecorationInterface::Button);

protected:
    void keyPressEvent(QKeyEvent *);

public slots:
    void procTimeOut();

private:
    void Init();
    void fullScreen();
    void rot90();
    void rot270();
    void zoomIn();
    void zoomOut();
    void normalView();
    void scaleImage(double factor);
    void scale();
    bool reconvertImage();
    void setImage(const QImage &newimage);
    void updateImage();
    static QImage rotate(QImage &img, RotateDirection r);

    ImagePane *imagePanel;
    QString filename;
    QString imageKey;
    double zoom;
    MoveImage *picture;
    QLabel *searchPic;
    QLabel *searchText;
    int rotation;
    QPixmap pmNormal;
    QPixmap pm;             // the converted pixmap
    QPixmap pmScaled;
    QImage image;
    QImage original;
    QTimer *timer;
    bool unused;
};

#endif
