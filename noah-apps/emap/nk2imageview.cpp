#include "nk2imageview.h"
#include <iostream>
#include <qapplication.h>
#include <qlabel.h>
#include <qpainter.h>
#include <qwmatrix.h>
#include <qpe/qpeapplication.h>
#include "oimagezoomer.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif

NK2ImageView::NK2ImageView(QString &name, QWidget *parent, const char *wname, WFlags f)
    : NMQWidget(parent, wname, f | WRepaintNoErase), viewPos(0, 0)
{
    first = true;
    zoomer = 0;
    fileName = name;
    painted = 0;
    setCaption(tr("电子地图"));
    clearWFlags(WStyle_Minimize);
    setFont(QFont("times", 16, QFont::Normal));
    SetCustomButtons(3);
    waiting = new QLabel(this);
    waiting->setGeometry(80, 90, 200, 20);
    waiting->setText(tr("数据加载中，请稍候..."));
    qt_vendor_reserved = true;
    ready = false;
#ifdef NOAH_HOST_RESIZE
    noahOwnLayout(this);
#endif
#ifndef __mips__
    mouseX = mouseY = -1;               // np1501: not set by the vendor
    zoomerShown = true;                 // nor this; the title button shows it
#endif
}

void NK2ImageView::zoomIn()
{
    if (zoom >= 10)
        zoom += 5;
    else
        zoom += 1;
    if (zoom >= 50)
        zoom = 50;
    zoomOutIn();
}

/* The image is loaded after the text "loading" is on the screen. */
void NK2ImageView::showEvent(QShowEvent *e)
{
    NMQWidget::showEvent(e);
    if (first) {
        timer.start(0, true);
        connect(&timer, SIGNAL(timeout()), this, SLOT(processOneStepA()));
    }
}

void NK2ImageView::mousePressEvent(QMouseEvent *)
{
    mouseX = mouseY = -1;
}

void NK2ImageView::zoomOut()
{
    if (zoom > 10)
        zoom -= 5;
    else
        zoom -= 1;
    if (zoom <= 0)
        zoom = 1;
    zoomOutIn();
}

void NK2ImageView::mouseReleaseEvent(QMouseEvent *)
{
    mouseX = mouseY = -1;
}

/* Zooming in makes the part shown smaller, so 4 (larger) is zoomOut(). */
void NK2ImageView::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch ((int)b) {
    case 4:
        if (ready) {
            ready = false;
            QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), false));
            zoomOut();
            ready = true;
            QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), false));
        }
        break;
    case 5:
        if (ready) {
            ready = false;
            QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), false));
            zoomIn();
            ready = true;
            QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), false));
        }
        break;
    case 6:
        if (ready) {
            ready = false;
            QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), false));
            hideOrDispalyZoomer();
            ready = true;
            QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), false));
        }
        break;
    }
}

void NK2ImageView::changeViewPoint(int dx, int dy)
{
#ifndef __mips__
    if (!zoomer)                        // np1501: no map yet
        return;
#endif
    int x = viewPos.x() + dx;
    if (x < 0)
        x = 0;
    else if (x + viewSize.width() > image.width())
        x = image.width() - viewSize.width();
    int y = viewPos.y() + dy;
    if (y < 0)
        y = 0;
    else if (y + viewSize.height() > image.height())
        y = image.height() - viewSize.height();
    viewPos.setX(x);
    viewPos.setY(y);
}

void NK2ImageView::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        close();
        break;
    case Key_Down:
        scrollBy(0, viewSize.height() / 10);
        break;
    case Key_Right:
        scrollBy(viewSize.width() / 10, 0);
        break;
    case Key_Up:
        scrollBy(0, -(viewSize.height() / 10));
        break;
    case Key_Left:
        scrollBy(-(viewSize.width() / 10), 0);
        break;
    default:
        NMQWidget::keyPressEvent(e);
        break;
    }
}

void NK2ImageView::initUI()
{
    image.load(fileName);
#ifndef __mips__
    if (image.isNull())                 // np1501: goes on with an empty map
        return;
#endif
    viewPos = QPoint(0, 0);
    if (image.width() >= width() && image.height() >= height())
        viewSize = size();
    else if (image.width() < width() && height() > image.height()) {
        viewSize.setWidth(image.width());
        viewSize.setHeight(image.height());
    } else if (image.width() < width()) {
        viewSize.setWidth(image.width());
        viewSize.setHeight(height());
    } else {
        viewSize.setWidth(width());
        viewSize.setHeight(image.height());
    }
#ifdef NOAH_HOST_RESIZE         // a small map keeps its proportions
    firstSize = size();
#else
    firstSize = viewSize;
#endif
    zoom = 10;
    lastZoom = 0;

    zoomer = new OImageZoomer(this, "The Map Zoomer");
    zoomer->setVisiblePoint(viewPos);
    zoomer->setViewPortSize(size());
    zoomer->setImageSize(image.size());
#ifdef NOAH_HOST_RESIZE
    zoomer->setGeometry(width() - 80, 0, 80, 80);
#else
    zoomer->setGeometry(240, 0, 80, 80);
#endif
    zoomer->setImage(image);
    zoomer->setZoomRate(zoom / 10.0);
    zoomer->show();
    connect(zoomer, SIGNAL(zoomAreaRel(int,int)), this, SLOT(scrollBy(int,int)));
    connect(zoomer, SIGNAL(zoomArea(int,int)), this, SLOT(center(int,int)));
    connect(this, SIGNAL(contentsMoving(int,int)), zoomer, SLOT(setVisiblePoint(int,int)));
    connect(this, SIGNAL(zoomerOutIn( double )), zoomer, SLOT(setZoomRate( double )));
    zoomerShown = true;
}

void NK2ImageView::processOneStepA()
{
    timer.stop();
    initUI();
#ifndef __mips__
    if (image.isNull()) {
        waiting->setText(tr("无法打开该地图。"));
        first = false;
        return;
    }
#endif
    waiting->hide();
    first = false;
    ready = true;
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), false));
}

bool NK2ImageView::event(QEvent *e)
{
    if (e->type() == QEvent::WindowDeactivate)
#ifndef __mips__
        if (zoomer)                     // np1501: 0 until the map is loaded
#endif
        zoomer->hide();
    if (e->type() == QEvent::WindowActivate) {
#ifdef NOAH_HOST_PORT
        if (zoomer && zoomerShown && !zoomer->isVisible())
#else
        if (zoomer && !zoomer->isVisible())
#endif
            zoomer->show();
    }
    return NMQWidget::event(e);
}

void NK2ImageView::scrollBy(int dx, int dy)
{
#ifndef __mips__
    if (!zoomer)                        // np1501: no map yet
        return;
#endif
    int x = viewPos.x() + dx;
    if (x < 0)
        x = 0;
    else if (x + viewSize.width() > image.width())
        x = image.width() - viewSize.width();
    int y = viewPos.y() + dy;
    if (y < 0)
        y = 0;
    else if (y + viewSize.height() > image.height())
        y = image.height() - viewSize.height();
    viewPos.setX(x);
    viewPos.setY(y);
    update();
    emit contentsMoving(viewPos.x(), viewPos.y());
}

void NK2ImageView::center(int cx, int cy)
{
    int x = cx - viewSize.width() / 2;
    int y = cy - viewSize.height() / 2;
    int right = cx + viewSize.width() / 2;
    int bottom = cy + viewSize.height() / 2;
    if (x < 0) {
        x = 0;
        right = viewSize.width();
    }
    if (y < 0) {
        y = 0;
        bottom = viewSize.height();
    }
    if (right > image.width())
        x = image.width() - viewSize.width();
    if (bottom > image.height())
        y = image.height() - viewSize.height();
    viewPos.setX(x);
    viewPos.setY(y);
    update();
    emit contentsMoving(viewPos.x(), viewPos.y());
}

QString NK2ImageView::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch ((int)b) {
    case 4:
        return tr("放大");
    case 5:
        return tr("缩小");
    case 6:
        return tr("显示/隐藏");
    default:
        return NMTitleButtonsInterface::GetButtonTip(b);
    }
}

/* Draw the part of the image as large as the widget. */
void NK2ImageView::zoomerView(QPoint &pos, QSize &size)
{
#ifndef __mips__
    if (!zoomer) {
        erase();
        return;
    }
#endif
    static QPixmap part;
    part.resize(size);
    bitBlt(&part, 0, 0, &image, pos.x(), pos.y(), size.width(), size.height());
#ifdef NOAH_HOST_RESIZE
    // vendor: a part smaller than the window (at the map's own size) fills it in both directions
    const int w = QMIN(width(), QMAX((int)(size.width() * 10.0 / zoom + 0.5), 1));
    const int h = QMIN(height(), QMAX((int)(size.height() * 10.0 / zoom + 0.5), 1));
    double rx = (double)w / part.width();
    double ry = (double)h / part.height();
#else
    double rx = (double)width() / part.width();
    double ry = (double)height() / part.height();
#endif
    static QWMatrix matrix;
    matrix.reset();
    matrix.scale(rx, ry);
    static QPixmap whole;
    whole = part.xForm(matrix);
#ifdef NOAH_HOST_RESIZE
    const int x = (width() - whole.width()) / 2, y = (height() - whole.height()) / 2;
    if (x > 0 || y > 0) {
        QPixmap back(width(), height());
        back.fill(backgroundColor());
        bitBlt(&back, x, y, &whole);
        bitBlt(this, 0, 0, &back);
    } else
        bitBlt(this, x, y, &whole);
#else
    bitBlt(this, 0, 0, &whole);
#endif
}

QImage NK2ImageView::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString name;
    switch ((int)b) {
    case 4:
        if (ready) {
            name += QString((state & 1) && (state & 2) ? "emap-zoomin_CLK.png" : "emap-zoomin.png");
        } else {
            name += QString("emap-zoomin_gry.png");
        }
        break;
    case 5:
        if (ready) {
            name += QString((state & 1) && (state & 2) ? "emap-zoomout_CLK.png" : "emap-zoomout.png");
        } else {
            name += QString("emap-zoomout_gry.png");
        }
        break;
    case 6:
        if (zoomerShown) {
            if (ready) {
                name += QString((state & 1) && (state & 2) ? "showmap_CLK.png" : "showmap.png");
            } else {
                name += QString("showmap_GRY.png");
            }
        } else {
            if (ready) {
                name += QString((state & 1) && (state & 2) ? "hidemap_CLK.png" : "hidemap.png");
            } else {
                name += QString("hidemap_GRY.png");
            }
        }
        break;
    }
    return QImage(QPEApplication::qpeDir() + "/pics/np1000/elemap/" + name);
}

void NK2ImageView::hideOrDispalyZoomer()
{
    if (zoomer->isVisible()) {
        zoomer->hide();
        zoomerShown = false;
    } else {
        zoomer->show();
        zoomerShown = true;
    }
}

void NK2ImageView::zoomOutIn()
{
    if (zoom == lastZoom)
        return;
    double rate = zoom / 10.0;
    lastZoom = zoom;
    int w = (int)(rate * firstSize.width());
    int h = (int)(rate * firstSize.height());
    if (w > image.width())
        w = image.width();
    if (h > image.height())
        h = image.height();
    int x = viewPos.x() + viewSize.width() / 2 - w / 2;
    int y = viewPos.y() + viewSize.height() / 2 - h / 2;
    if (x < 0)
        x = 0;
    if (y < 0)
        y = 0;
    if (x + w > image.width())
        x = image.width() - w;
    if (y + h > image.height())
        y = image.height() - h;
    viewSize.setWidth(w);
    viewSize.setHeight(h);
    viewPos.setX(x);
    viewPos.setY(y);
    update();
    emit zoomerOutIn(rate);
    emit contentsMoving(viewPos.x(), viewPos.y());
}

NK2ImageView::~NK2ImageView()
{
    if (zoomer)
        delete zoomer;
    zoomer = 0;
}

int NK2ImageView::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

void NK2ImageView::mouseMoveEvent(QMouseEvent *e)
{
    int x, y;
    x = e->x();
    y = e->y();
    if (mouseX != -1 && mouseY != -1) {
        changeViewPoint(mouseX - x, mouseY - y);
        update();
        emit contentsMoving(viewPos.x(), viewPos.y());
    }
    mouseX = x;
    mouseY = y;
}

void NK2ImageView::paintEvent(QPaintEvent *)
{
    painted++;
    zoomerView(viewPos, viewSize);
}

#ifdef NOAH_HOST_RESIZE
// A larger window shows more of the map.
void NK2ImageView::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    waiting->move((width() - 160) / 2, (height() - 34) / 2);
    if (!zoomer)
        return;
    firstSize = size();
    zoomer->move(width() - zoomer->width(), 0);
    zoomer->setViewPortSize(size());
    lastZoom = 0;
    zoomOutIn();
}
#endif
