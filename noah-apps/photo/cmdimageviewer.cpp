#include <qapplication.h>
#include <qlabel.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include "buttonimages.h"
#include "cmdimageviewer.h"
#include "imagepane.h"
#include "moveimage.h"
#include "nmmessagedialog.h"

QString CmdImageViewer::GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const
{
    QString src;
    bool down = (state & 1) && (state & 2);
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
        src += BUTTON_IMAGE(BtnFull);
        return src;
    case WindowDecorationInterface::ExtraF:
        src += BUTTON_IMAGE(BtnOriginal);
        return src;
    default:
        return QString::null;
    }
}

QImage CmdImageViewer::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    return QImage(PHOTO_PICS + GetButtonImageSrc(b, state).ascii());
}

QString CmdImageViewer::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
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
        tip = QObject::tr("full screen");
        break;
    case WindowDecorationInterface::ExtraF:
        tip = QObject::tr("normal view");
        break;
    }
    return tip;
}

CmdImageViewer::CmdImageViewer(QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f)
{
    Init();
}

void CmdImageViewer::Init()
{
    setCaption(QObject::tr("photo"));
    clearWFlags(WStyle_Minimize);
    imagePanel = new ImagePane(0, 0, 0);
    picture = new MoveImage(this);
    picture->setFixedSize(320, 214);
    QImage img(PHOTO_PICS + "search1.png");
    QPixmap pix;
    pix.convertFromImage(img);
    searchPic = new QLabel(QString("pic"), this);
    searchPic->setGeometry(64, 79, 192, 56);
    searchPic->setPixmap(pix);
    searchPic->setAlignment(AlignVCenter);
    searchPic->show();
    searchText = new QLabel(QObject::tr("Loading Picture..."), this);
    searchText->setGeometry(70, 98, 165, 20);
    searchText->setAlignment(AlignVCenter);
    searchText->show();
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(procTimeOut()));
    rotation = 0;
    unused = false;
    pmNormal = QPixmap();
    filename = QString();
    imageKey = QString();
    showMaximized();
}

void CmdImageViewer::procTimeOut()
{
    if (!filename.isNull()) {
        image = QImage(filename);
        if (image.isNull()) {
            NMMessageDialog::information(this, QObject::tr("Loading Picture  Error..."), 3000, 220, 124);
            close(true);
            return;
        }
        if (image.width() > 1024 || image.height() > 768)
            image = image.smoothScale(320, 240);
        original = image;
        normalView();
    }
    searchPic->hide();
    searchText->hide();
    SetCustomButtons(6);
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), false));
}

CmdImageViewer::~CmdImageViewer()
{
    if (picture)
        delete picture;
    if (imagePanel)
        delete imagePanel;
}

void CmdImageViewer::ButtonClicked(WindowDecorationInterface::Button b)
{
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
        fullScreen();
        break;
    case WindowDecorationInterface::ExtraF:
        normalView();
        break;
    }
}

void CmdImageViewer::rot90()
{
    rotation++;
    if (rotation == 4)
        rotation = 0;
    QImage img;
    img = image.convertDepth(32);
    setImage(rotate(img, Rotate90));
}

void CmdImageViewer::rot270()
{
    if (rotation == 0)
        rotation = 4;
    rotation--;
    QImage img;
    img = image.convertDepth(32);
    setImage(rotate(img, Rotate270));
}

// rotate code courtesy of KDE project.
QImage CmdImageViewer::rotate(QImage &img, RotateDirection r)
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

// not called, the name is ours
void CmdImageViewer::setOpenFilePath(const QString &path)
{
    filename = path;
    timer->start(200, true);
}

void CmdImageViewer::zoomIn()
{
    if (zoom <= 1.0)
        scaleImage(1.25);
}

void CmdImageViewer::zoomOut()
{
    if (zoom >= 0.16)
        scaleImage(0.8);
}

void CmdImageViewer::scaleImage(double factor)
{
    zoom *= factor;
    pmNormal.convertFromImage(image.smoothScale((int)(zoom * image.width()), (int)(zoom * image.height())));
    picture->setPixmap(pmNormal);
    picture->update();
}

void CmdImageViewer::fullScreen()
{
    QPixmap pix;
    double hs = 240.0 / original.height();
    double ws = 320.0 / original.width();
    double factor = ws < hs ? ws : hs;
    pix.convertFromImage(original.smoothScale((int)(factor * original.width()), (int)(factor * original.height())));
    imagePanel->setPixmap(pix);
    imagePanel->reparent(0, QPoint(0, 0));
    imagePanel->resize(320, 240);
    imagePanel->setCmdMode(true);
    imagePanel->setImageKey(imageKey, filename);
    imagePanel->showFullScreen();
}

void CmdImageViewer::normalView()
{
    double hs = (double)picture->height() / original.height();
    double ws = (double)picture->width() / original.width();
    zoom = ws < hs ? ws : hs;
    pmNormal.convertFromImage(original.smoothScale((int)(zoom * original.width()), (int)(zoom * original.height())));
    picture->setPixmap(pmNormal);
}

void CmdImageViewer::setImage(const QImage &newimage)
{
    image = newimage;
    reconvertImage();
    scale();
    updateImage();
}

void CmdImageViewer::scale()
{
    double hs = (double)picture->height() / image.height();
    double ws = (double)picture->width() / image.width();
    zoom = ws < hs ? ws : hs;
    pm.convertFromImage(image.smoothScale((int)(zoom * image.width()), (int)(zoom * image.height())));
}

bool CmdImageViewer::reconvertImage()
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

void CmdImageViewer::updateImage()
{
    picture->setPixmap(pm);
}

void CmdImageViewer::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape)
        close();
}
