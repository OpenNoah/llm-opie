#include <qapplication.h>
#include <qpainter.h>
#include <qtimer.h>
#include <stdio.h>
#include "imagepane.h"
#include "nm_map.h"

ImagePane::~ImagePane()
{
}

void ImagePane::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
    case Key_Menu:
        if (!cmdMode)
            emit finished(imageKey, filename);
        close();
        break;
    case Key_Left:
    case Key_Up:
    case Key_Prior:
        if (!cmdMode)
            preImage();
        break;
    case Key_Right:
    case Key_Down:
    case Key_Next:
        if (!cmdMode)
            nextImage();
        break;
    case Key_F1:
    case Key_F2:
    case Key_F3:
    case Key_F4:
    case Key_F5:
    case Key_F6:
    case Key_F7:
    case Key_F8:
    case Key_F9:
    case Key_F10:
    case Key_F11:
    case Key_F13:
    case Key_F14:
    case Key_F15:
    case Key_F16:
    case Key_F17:
    case Key_F18:
    case Key_F19:
        e->ignore();
        break;
    }
}

void ImagePane::nextImage()
{
    filename = NM_Map::nextImage(&imageKey);
    QPixmap pm;
    QImage image(analyzeImage(filename));
    image = image.convertDepth(32);
    convert(image, pm);
    setPixmap(pm);
}

void ImagePane::preImage()
{
    filename = NM_Map::preImage(&imageKey);
    QPixmap pm;
    QImage image(analyzeImage(filename));
    convert(image, pm);
    setPixmap(pm);
}

ImagePane::ImagePane(QWidget *parent, const char *name, WFlags)
    : QWidget(parent, name, WType_TopLevel | WStyle_Customize | WStyle_Tool)
{
    pic = new ImageWidget(this);
    imageKey = QString();
    filename = QString();
    connect(pic, SIGNAL(clicked()), this, SLOT(imageClicked()));
    cmdMode = false;
}

// The reduced copy in /tmp, if there is one
QString ImagePane::analyzeImage(QString &path)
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

void ImageWidget::play_Top_Bottom()
{
    qApp->processEvents();
    ypos++;
    if (ypos >= yend) {
        timer->stop();
        emit finished();
        return;
    }
    QPixmap buffer(QSize(320, 240));
    QPainter p(&buffer);
    p.fillRect(0, 0, 320, 240, QBrush(white));
    p.drawPixmap(0, ypos, pixmap);
    bitBlt(this, 0, 0, &buffer);
}

void ImageWidget::play_Bottom_Top()
{
    qApp->processEvents();
    ypos--;
    if (ypos <= yend) {
        timer->stop();
        emit finished();
        return;
    }
    QPixmap buffer(QSize(320, 240));
    QPainter p(&buffer);
    p.fillRect(0, 0, 320, 240, QBrush(white));
    p.drawPixmap(0, ypos, pixmap);
    bitBlt(this, 0, 0, &buffer);
}

// A picture higher than wide is turned.
void ImagePane::convert(QImage &image, QPixmap &pm)
{
#ifndef __mips__                        // Vendor bug: read as 32 bits a pixel in any case
    image = image.convertDepth(32);
#endif
    if (image.width() >= image.height())
        pm.convertFromImage(image);
    else {
        QImage dest;
        dest.create(image.height(), image.width(), image.depth());
        for (int y = 0; y < image.height(); y++) {
            unsigned int *src = (unsigned int *)image.scanLine(y);
            for (int x = 0; x < image.width(); x++) {
                unsigned int *d = (unsigned int *)dest.scanLine(image.width() - x - 1);
                d[y] = src[x];
            }
        }
        pm.convertFromImage(dest);
    }
}

void ImagePane::mouseDoubleClickEvent(QMouseEvent *)
{
    printf("\n==void ImagePane::mouseDoubleClickEvent(QMouseEvent *e)==\n");
    if (!cmdMode)
        emit finished(imageKey, filename);
    close();
}

void ImageWidget::ShowImage()
{
    QPainter p(this);
    if (pixmap.size() != QSize(0, 0))
        p.drawPixmap(0, 0, pixmap);
}

void ImageWidget::play_Right_Left()
{
    qApp->processEvents();
    xpos--;
    if (xpos <= xend) {
        timer->stop();
        emit finished();
        return;
    }
    QPixmap buffer(QSize(320, 240));
    QPainter p(&buffer);
    p.fillRect(0, 0, 320, 240, QBrush(white));
    p.drawPixmap(xpos, 0, pixmap);
    bitBlt(this, 0, 0, &buffer);
}

void ImageWidget::play_Left_Right()
{
    qApp->processEvents();
    xpos++;
    if (xpos >= xend) {
        timer->stop();
        emit finished();
        return;
    }
    QPixmap buffer(QSize(320, 240));
    QPainter p(&buffer);
    p.fillRect(0, 0, 320, 240, QBrush(white));
    p.drawPixmap(xpos, 0, pixmap);
    QPainter q(this);
    q.drawPixmap(0, 0, buffer);
}

void ImagePane::imageClicked()
{
    emit clicked();
}

void ImagePane::setImageKey(QString &key, QString &file)
{
    imageKey = key;
    filename = file;
}

ImageWidget::ImageWidget(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    timer = new QTimer(this);
    setBackgroundMode(NoBackground);
    setWFlags(getWFlags() | WResizeNoErase | WRepaintNoErase);
    playMode = 1;
    swidth = 320;
    sheight = 240;
}

void ImagePane::setPixmap(const QPixmap &pm)
{
    pic->setPixmap(pm);
    pic->setGeometry((320 - pm.width()) / 2, (240 - pm.height()) / 2, pm.width(), pm.height());
    pic->repaint(false);
}

void ImageWidget::setPixmap(const QPixmap &pm)
{
    pixmap = pm;
    repaint();
}

void ImageWidget::setTimerStart()
{
    timer->start(timeSec * 1000, true);
}

// not called, the name is ours
void ImageWidget::setStartPos()
{
    switch (playMode) {
    case 1:
        xpos = -320;
        ypos = 0;
        xend = 321;
        yend = 0;
        step = 0;
        break;
    case 2:
        xpos = 320;
        ypos = 0;
        xend = -321;
        yend = 0;
        break;
    case 3:
        xpos = 0;
        ypos = -240;
        xend = 0;
        yend = 241;
        break;
    case 4:
        xpos = 0;
        ypos = 240;
        xend = 0;
        yend = -241;
        break;
    default:
        xpos = 0;
        ypos = 0;
        xend = 320;
        yend = 240;
        break;
    }
}

void ImageWidget::setPlayMode(const int &mode)
{
    playMode = mode;
    disconnect(timer, SIGNAL(timeout()), 0, 0);
    if (playMode == 1)
        connect(timer, SIGNAL(timeout()), this, SLOT(SlotFinished()));
}

void ImageWidget::mouseReleaseEvent(QMouseEvent *)
{
    emit clicked();
}

void ImageWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    if (pixmap.size() != QSize(0, 0))
        p.drawPixmap(0, 0, pixmap);
}

void ImageWidget::SlotFinished()
{
    qApp->processEvents();
    emit finished();
}

void ImageWidget::StopPlay()
{
    timer->stop();
}

void ImageWidget::setTimeSec(const int &sec)
{
    timeSec = sec;
}

void ImagePane::setCmdMode(bool on)
{
    cmdMode = on;
}
