#include <qapplication.h>
#include <qfile.h>
#include <qwidget.h>
#include <qpe/qpeapplication.h>
#include "buttonimages.h"
#include "imagepane.h"
#include "imageviewer.h"
#include "moveimage.h"
#include "nmmessagedialog.h"
#include "nm_map.h"

QString ImageViewer::GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const
{
    QString src;
    bool down = (state & 1) && (state & 2);
    if (single) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            src += BUTTON_IMAGE(BtnRotateLeft);
            return src;
        case WindowDecorationInterface::ExtraB:
            src += BUTTON_IMAGE(BtnRotateRight);
            return src;
        case WindowDecorationInterface::ExtraC:
            src += BUTTON_IMAGE(BtnZoomin);
            return src;
        case WindowDecorationInterface::ExtraD:
            src += BUTTON_IMAGE(BtnZoomout);
            return src;
        case WindowDecorationInterface::ExtraE:
            src += BUTTON_IMAGE(BtnOriginal);
            return src;
        }
#ifndef __mips__
        return QString::null;           // Vendor bug: nothing returned
#endif
    } else {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (locked)
                src += BUTTON_IMAGE(BtnLock);
            else
                src += BUTTON_IMAGE(BtnUnlock);
            return src;
        case WindowDecorationInterface::ExtraB:
            src += BUTTON_IMAGE(BtnRotateLeft);
            return src;
        case WindowDecorationInterface::ExtraC:
            src += BUTTON_IMAGE(BtnRotateRight);
            return src;
        case WindowDecorationInterface::ExtraD:
            src += BUTTON_IMAGE(BtnZoomin);
            return src;
        case WindowDecorationInterface::ExtraE:
            src += BUTTON_IMAGE(BtnZoomout);
            return src;
        case WindowDecorationInterface::ExtraF:
            src += BUTTON_IMAGE(BtnOriginal);
            return src;
        case WindowDecorationInterface::ExtraG:
            src += BUTTON_IMAGE(BtnNext);
            return src;
        case WindowDecorationInterface::ExtraH:
            src += BUTTON_IMAGE(BtnPrevious);
            return src;
        default:
            return QString::null;
        }
    }
}

QImage ImageViewer::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    return QImage(PHOTO_PICS + GetButtonImageSrc(b, state).ascii());
}

QString ImageViewer::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    if (single) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            tip = QObject::tr("rotate left");
            break;
        case WindowDecorationInterface::ExtraB:
            tip = QObject::tr("rotate right");
            break;
        case WindowDecorationInterface::ExtraC:
            tip = QObject::tr("zoom out");
            break;
        case WindowDecorationInterface::ExtraD:
            tip = QObject::tr("zoom in");
            break;
        case WindowDecorationInterface::ExtraE:
            tip = QObject::tr("normal view");
            break;
        }
    } else {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            tip = QObject::tr("image lock");
            break;
        case WindowDecorationInterface::ExtraB:
            tip = QObject::tr("rotate left");
            break;
        case WindowDecorationInterface::ExtraC:
            tip = QObject::tr("rotate right");
            break;
        case WindowDecorationInterface::ExtraD:
            tip = QObject::tr("zoom out");
            break;
        case WindowDecorationInterface::ExtraE:
            tip = QObject::tr("zoom in");
            break;
        case WindowDecorationInterface::ExtraF:
            tip = QObject::tr("normal view");
            break;
        case WindowDecorationInterface::ExtraG:
            tip = QObject::tr("next image");
            break;
        case WindowDecorationInterface::ExtraH:
            tip = QObject::tr("prive image");
            break;
        }
    }
    return tip;
}

void ImageViewer::setOpenFilePath(QString &path, QString &key)
{
    if (path.isNull())
        return;
    if (QString::null == key) {
        single = true;
        SetCustomButtons(5);
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), false));
    }
    image = QImage(path);
    imageKey = key;
    filename = path;
    if (image.isNull()) {
        QString text = QString("%1\n%2").arg(QString("不能加载")).arg(filename);
        NMMessageDialog::information(this, tr(text.latin1()), 3000, 220, 124);
        return;
    }
    if (image.width() > 320 || image.height() > 320) {
        double factor;
        if (image.width() >= image.height()) {
            double ws = 320.0 / image.width();
            double hs = 240.0 / image.height();
            factor = ws < hs ? ws : hs;
        } else {
            double ws = 240.0 / image.width();
            double hs = 320.0 / image.height();
            factor = ws < hs ? ws : hs;
        }
        image = image.smoothScale((int)(factor * image.width()), (int)(factor * image.height()));
        int slash = filename.findRev("/");
        QString name = filename.right(filename.length() - slash - 1);
        QString tmp = "/tmp/" + name;
        if (!image.save(tmp, QImage::imageFormat(filename)))
            return;                     // Vendor bug: the picture is not shown then
        filename = tmp;
    }
    lockedZoom = 1.0;
    original = image;
    normalView();
}

ImageViewer::~ImageViewer()
{
    if (filename.find(QString("/tmp/")) == 0)
        QFile::remove(filename);
    if (picture)
        delete picture;
    if (imagePanel)
        delete imagePanel;
}

ImageViewer::ImageViewer(QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f), rotation(0)
{
    inactive = false;
    single = false;
    Init();
}

void ImageViewer::Init()
{
    setCaption(QObject::tr("photo"));
    clearWFlags(WStyle_Minimize | WStyle_ContextHelp);
    setName("ImageViewer");
    imagePanel = new ImagePane(0, 0, 0);
    connect(imagePanel, SIGNAL(finished(QString &,QString &)), this, SLOT(SetBackImage(QString &,QString &)));
    picture = new MoveImage(this);
    picture->setFixedSize(320, 214);
    picture->setBackgroundMode(PaletteBase);
    connect(imagePanel, SIGNAL(DoubleClicked()), this, SLOT(fullScreen()));     // Vendor bug: a signal of MoveImage
    lockedZoom = 1.0;
    zoom = 1.0;
    rotation = 0;
    locked = false;
    pmNormal = QPixmap();
    filename = QString();
    imageKey = QString();
    SetCustomButtons(8);
}

void ImageViewer::SetBackImage(QString &key, QString &file)
{
    imageKey = key;
    filename = analyzeImage(file);
    image = QImage(filename);
    original = image;
    if (!locked)
        normalView();
    else {
        QImage img;
        img = image.convertDepth(32);
        setImage(rotate(img, (RotateDirection)rotation));
    }
}

void ImageViewer::ButtonClicked(WindowDecorationInterface::Button b)
{
    if (single) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            rot270();
            break;
        case WindowDecorationInterface::ExtraB:
            rot90();
            break;
        case WindowDecorationInterface::ExtraC:
            zoomIn();
            break;
        case WindowDecorationInterface::ExtraD:
            zoomOut();
            break;
        case WindowDecorationInterface::ExtraE:
            normalView();
            break;
        }
    } else {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            locked = !locked;
            if (!locked)
                lockedZoom = 1.0;
            QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), false));
            break;
        case WindowDecorationInterface::ExtraB:
            rot270();
            break;
        case WindowDecorationInterface::ExtraC:
            rot90();
            break;
        case WindowDecorationInterface::ExtraD:
            zoomIn();
            break;
        case WindowDecorationInterface::ExtraE:
            zoomOut();
            break;
        case WindowDecorationInterface::ExtraF:
            normalView();
            lockedZoom = 1.0;
            break;
        case WindowDecorationInterface::ExtraG:
            nextImage();
            break;
        case WindowDecorationInterface::ExtraH:
            preImage();
            break;
        }
    }
}

void ImageViewer::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Left:
    case Key_Up:
    case Key_Prior:
        preImage();                     // Vendor bug: no break
    case Key_F11:
        e->ignore();
        break;
    case Key_Right:
    case Key_Down:
    case Key_Next:
        nextImage();
        break;
    case Key_Enter:
        fullScreen();
        break;
    case Key_Escape:
        close();
        break;
    }
}

bool ImageViewer::preImage()
{
    if (QString::null == imageKey)
        return false;
    filename = NM_Map::preImage(&imageKey);
    image = QImage(analyzeImage(filename));
    original = image;
    if (!locked)
        normalView();
    else {
        QImage img;
        img = image.convertDepth(32);
        setImage(rotate(img, (RotateDirection)rotation));
    }
    return true;
}

bool ImageViewer::nextImage()
{
    if (QString::null == imageKey)
        return false;
    filename = NM_Map::nextImage(&imageKey);
    image = QImage(analyzeImage(filename));
    original = image;
    if (!locked)
        normalView();
    else {
        QImage img;
        img = image.convertDepth(32);
        setImage(rotate(img, (RotateDirection)rotation));
    }
    return true;
}

// The reduced copy in /tmp, if there is one
QString ImageViewer::analyzeImage(QString &path)
{
    int slash = path.findRev("/");
    QString name = path.right(path.length() - slash - 1);
    QString tmp("/tmp/");
    tmp += name;
    QImage image(tmp);
    if (image.isNull())
        return path;
    return tmp;
}

void ImageViewer::fullScreen()
{
    QPixmap pix;
    if (original.width() >= original.height())
        pix.convertFromImage(original);
    else
        pix.convertFromImage(rotate(original, Rotate90));
    imagePanel->setPixmap(pix);
    imagePanel->reparent(0, QPoint(0, 0));
    imagePanel->resize(320, 240);
    imagePanel->setCmdMode(false);
    imagePanel->setImageKey(imageKey, filename);
    imagePanel->showFullScreen();
}

void ImageViewer::rot90()
{
    rotation++;
    if (rotation == 4)
        rotation = 0;
    QImage img;
    img = image.convertDepth(32);
    bool lock = locked;
    locked = true;
    setImage(rotate(img, Rotate90));
    locked = lock;
}

void ImageViewer::rot270()
{
    if (rotation == 0)
        rotation = 4;
    rotation--;
    QImage img;
    img = image.convertDepth(32);
    bool lock = locked;
    locked = true;
    setImage(rotate(img, Rotate270));
    locked = lock;
}

// rotate code courtesy of KDE project.
QImage ImageViewer::rotate(QImage &img, RotateDirection r)
{
    QImage dest;
    int x, y;
    if ( img.depth() > 8 )
    {
        unsigned int *srcData, *destData;
        switch ( r )
        {
            case Rotate90:
                dest.create(img.height(), img.width(), img.depth());
                for ( y=0; y < img.height(); ++y )
                {
                    srcData = (unsigned int *)img.scanLine(y);
                    for ( x=0; x < img.width(); ++x )
                    {
                        destData = (unsigned int *)dest.scanLine(x);
                        destData[img.height()-y-1] = srcData[x];
                    }
                }
                break;
            case Rotate180:
                dest.create(img.width(), img.height(), img.depth());
                for ( y=0; y < img.height(); ++y )
                {
                    srcData = (unsigned int *)img.scanLine(y);
                    destData = (unsigned int *)dest.scanLine(img.height()-y-1);
                    for ( x=0; x < img.width(); ++x )
                        destData[img.width()-x-1] = srcData[x];
                }
                break;
            case Rotate270:
                dest.create(img.height(), img.width(), img.depth());
                for ( y=0; y < img.height(); ++y )
                {
                    srcData = (unsigned int *)img.scanLine(y);
                    for ( x=0; x < img.width(); ++x )
                    {
                        destData = (unsigned int *)dest.scanLine(img.width()-x-1);
                        destData[y] = srcData[x];
                    }
                }
                break;
            default:
                dest = img;
                break;
        }
    }
    else
    {
        unsigned char *srcData, *destData;
        unsigned int *srcTable, *destTable;
        switch ( r )
        {
            case Rotate90:
                dest.create(img.height(), img.width(), img.depth());
                dest.setNumColors(img.numColors());
                srcTable = (unsigned int *)img.colorTable();
                destTable = (unsigned int *)dest.colorTable();
                for ( x=0; x < img.numColors(); ++x )
                    destTable[x] = srcTable[x];
                for ( y=0; y < img.height(); ++y )
                {
                    srcData = (unsigned char *)img.scanLine(y);
                    for ( x=0; x < img.width(); ++x )
                    {
                        destData = (unsigned char *)dest.scanLine(x);
                        destData[img.height()-y-1] = srcData[x];
                    }
                }
                break;
            case Rotate180:
                dest.create(img.width(), img.height(), img.depth());
                dest.setNumColors(img.numColors());
                srcTable = (unsigned int *)img.colorTable();
                destTable = (unsigned int *)dest.colorTable();
                for ( x=0; x < img.numColors(); ++x )
                    destTable[x] = srcTable[x];
                for ( y=0; y < img.height(); ++y )
                {
                    srcData = (unsigned char *)img.scanLine(y);
                    destData = (unsigned char *)dest.scanLine(img.height()-y-1);
                    for ( x=0; x < img.width(); ++x )
                        destData[img.width()-x-1] = srcData[x];
                }
                break;
            case Rotate270:
                dest.create(img.height(), img.width(), img.depth());
                dest.setNumColors(img.numColors());
                srcTable = (unsigned int *)img.colorTable();
                destTable = (unsigned int *)dest.colorTable();
                for ( x=0; x < img.numColors(); ++x )
                    destTable[x] = srcTable[x];
                for ( y=0; y < img.height(); ++y )
                {
                    srcData = (unsigned char *)img.scanLine(y);
                    for ( x=0; x < img.width(); ++x )
                    {
                        destData = (unsigned char *)dest.scanLine(img.width()-x-1);
                        destData[y] = srcData[x];
                    }
                }
                break;
            default:
                dest = img;
                break;
        }

    }
    return (dest);
}

bool ImageViewer::event(QEvent *e)
{
    bool result = QWidget::event(e);
    if (e->type() == QEvent::WindowDeactivate) {
        inactive = true;
        if (!imagePanel->isVisible())
            locked = false;
        rotation = 0;
        lockedZoom = 1.0;
    } else if (e->type() == QEvent::WindowActivate) {
        if (inactive)
            inactive = false;
    }
    return result;
}

void ImageViewer::normalView()
{
    image = original;
    rotation = 0;
    lockedZoom = 1.0;
    zoom = 1.0;
    pmNormal.convertFromImage(original.smoothScale(original.width(), original.height()));
    picture->setPixmap(pmNormal);
}

void ImageViewer::setImage(const QImage &newimage)
{
    image = newimage;
    reconvertImage();
    scale();
    updateImage();
}

void ImageViewer::scale()
{
    if (lockedZoom == 1.0)
        return;
    int w = (int)(lockedZoom * image.width());
    int h = (int)(lockedZoom * image.height());
    if ((w > 320 || h > 240) && lockedZoom > 1.0) {
        w = image.width();
        h = image.height();
    }
    if ((w < 16 || h < 16) && lockedZoom < 1.0) {
        w = image.width();
        h = image.height();
    }
    pm.convertFromImage(image.smoothScale(w, h));
}

void ImageViewer::zoomIn()
{
    if (scaleImage(1.25))
        lockedZoom *= 1.25;
}

void ImageViewer::zoomOut()
{
    if (scaleImage(0.8))
        lockedZoom *= 0.8;
}

bool ImageViewer::scaleImage(double factor)
{
    int w = (int)(zoom * image.width());
    int h = (int)(zoom * image.height());
    if ((w > 1024 || h > 1024) && factor > 1.0)
        return false;
    if ((w <= 16 || h <= 16) && factor < 1.0)
        return false;
    zoom *= factor;
    pmNormal.convertFromImage(image.smoothScale((int)(factor * w), (int)(factor * h)));
    picture->setPixmap(pmNormal);
    return true;
}

bool ImageViewer::reconvertImage()
{
    bool success = false;
    if (image.isNull())
        return false;
    QApplication::setOverrideCursor(waitCursor);        // this might take time
    if (pm.convertFromImage(image)) {
        pmScaled = QPixmap();
        success = true;
    } else
        pm.resize(0, 0);        // couldn't load image
    QApplication::restoreOverrideCursor();
    return success;
}

void ImageViewer::updateImage()
{
    picture->setPixmap(pm);
}
