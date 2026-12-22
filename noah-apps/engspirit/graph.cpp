/*
 * graph.cpp: GraphScrollBar, GraphListViewItem, GraphListView,
 * GraphPushButton, NfbinFile and qpixmap_get_effect (vendor TU
 * 0x61fd10..0x62f21c; see graph.h).
 */
#include <qpainter.h>
#include <qpe/noahrootfs.h>   /* NOAH_PATH_C: host builds */
#include <qtimer.h>
#include <qwmatrix.h>
#include <qbrush.h>
#include <qpen.h>
#include <qbitmap.h>
#include <qapplication.h>
#include <qtextcodec.h>
#include <stdlib.h>
#include <string.h>

#include "graph.h"

/*
 * Function order: GCC 4.1 at -O0 emits a TU's functions in call-graph order
 * (callees first), not in source order. This source order was found with a
 * model of that algorithm so that the emitted order equals the vendor's
 * (0x61fd10..0x62caf0); the vendor's own source order is not recoverable.
 */

/* ---- GraphScrollBar ---- */

GraphScrollBar::GraphScrollBar(QWidget *parent, const char *name)
    : QWidget(parent, name, 0)
{
    m_pressArea = 0;
    m_orientation = 1;
    m_needInit = 1;
    m_arrow1 = m_arrow1Down = m_arrow1Off = 0;
    m_arrow2 = m_arrow2Down = m_arrow2Off = 0;
    m_slider = m_track = 0;
    m_trackFile[0] = 0;
    m_autoRepeat = 0;
    m_timer = 0;
    setBackgroundMode(NoBackground);
}

void GraphScrollBar::setMinValue(int v)
{
    setRange(v, maxValue());
}

void GraphScrollBar::setSliderPixmap(const QPixmap &p, int x, int y, int w, int h)
{
    if (x == 0 && y == 0 && w < 0 && h < 0) {
        m_slider = new QPixmap(p);
    } else {
        int pw;
        int ph;
        if (w < 0)
            pw = p.width();
        else
            pw = w;
        if (h < 0)
            ph = p.height();
        else
            ph = h;
        m_slider = new QPixmap(pw, ph);
        bitBlt(m_slider, 0, 0, &p, x, y, pw, ph);
    }
}

int GraphScrollBar::judgeClickArea(int x, int y)
{
    int area = 0;
    if (m_orientation == 1) {
        if (y < m_arrow1->height())
            area = 1;
        else if (y >= height() - m_arrow2->height())
            area = 2;
        else
            if (y >= m_sliderY && y < m_sliderY + m_slider->height())
                area = 4;
            else
                area = 3;
    } else {
        if (x < m_arrow1->width())
            area = 1;
        else if (x >= width() - m_arrow2->width())
            area = 2;
        else
            if (x >= m_sliderX && x < m_sliderX + m_slider->width())
                area = 4;
            else
                area = 3;
    }
    if (area == 1) {
        if (value() == minValue())
            area = 0;
    } else if (area == 2) {
        if (value() == maxValue())
            area = 0;
    }
    return area;
}

void GraphScrollBar::startAutoTimer()
{
    if (m_autoRepeat) {
        if (m_timer == 0) {
            m_timer = new QTimer(this);
            connect(m_timer, SIGNAL(timeout()), this, SLOT(doAutoRepeat()));
        }
        m_timer->start(100);
    }
}

void GraphScrollBar::setOrientation(int o)
{
    m_orientation = o;
}

int GraphScrollBar::orientation() const
{
    return m_orientation;
}

int GraphScrollBar::minValue() const
{
    return QRangeControl::minValue();
}

GraphScrollBar::GraphScrollBar(int orientation, QWidget *parent, const char *name)
    : QWidget(parent, name, 0)
{
    m_pressArea = 0;
    m_orientation = orientation;
    m_needInit = 1;
    m_arrow1 = m_arrow1Down = m_arrow1Off = 0;
    m_arrow2 = m_arrow2Down = m_arrow2Off = 0;
    m_slider = m_track = 0;
    m_trackFile[0] = 0;
    m_autoRepeat = 0;
    m_timer = 0;
    setBackgroundMode(NoBackground);
}

void GraphScrollBar::mouseReleaseEvent(QMouseEvent *e)
{
    if (isEnabled() == 0 || m_pressArea == 0)
        return;
    int area = m_pressArea;
    m_pressArea = 0;
    if (m_timer)
        m_timer->stop();
    m_autoRepeat = 0;
    if (area == 1) {
        subtractLine();
    } else if (area == 2) {
        addLine();
    } else if (area == 4) {
        int pos;
        bool atEnd = false;
        if (m_orientation == 1) {
            m_sliderY = e->y() - m_pressOffset;
            if (m_sliderY < m_sliderMinY) {
                m_sliderY = m_sliderMinY;
            } else if (m_sliderY > m_sliderMaxY) {
                m_sliderY = m_sliderMaxY;
                atEnd = true;
            }
            pos = m_sliderY - m_sliderMinY;
        } else {
            m_sliderX = e->x() - m_pressOffset;
            if (m_sliderX < m_sliderMinX) {
                m_sliderX = m_sliderMinX;
            } else if (m_sliderX > m_sliderMaxX) {
                m_sliderX = m_sliderMaxX;
                atEnd = true;
            }
            pos = m_sliderX - m_sliderMinX;
        }
        if (atEnd)
            setValue(maxValue());
        else
            setValue(valueFromPosition(pos, m_slideSpace));
    }
    update();
}

void GraphScrollBar::setLineStep(int v)
{
    setSteps(v, pageStep());
}

void GraphScrollBar::setMaxValue(int v)
{
    setRange(minValue(), v);
}

void GraphScrollBar::setPageStep(int v)
{
    setSteps(lineStep(), v);
}

void GraphScrollBar::mousePressEvent(QMouseEvent *e)
{
    if (isEnabled() == 0)
        return;
    {
        m_pressArea = judgeClickArea(e->x(), e->y());
        if (m_pressArea != 0) {
            if (m_pressArea == 4) {
                if (m_orientation == 1)
                    m_pressOffset = e->y() - m_sliderY;
                else
                    m_pressOffset = e->x() - m_sliderX;
            } else if (m_pressArea == 3) {
                int pos;
                if (m_orientation == 1) {
                    m_pressOffset = m_slider->height() / 2;
                    m_sliderY = e->y() - m_pressOffset;
                    if (m_sliderY < m_sliderMinY) {
                        m_pressOffset -= m_sliderY - m_sliderMinY;
                        m_sliderY = m_sliderMinY;
                    }
                    pos = m_sliderY - m_sliderMinY;
                } else {
                    m_pressOffset = m_slider->width() / 2;
                    m_sliderX = e->x() - m_pressOffset;
                    if (m_sliderX < m_sliderMinX) {
                        m_pressOffset -= m_sliderX - m_sliderMinX;
                        m_sliderX = m_sliderMinX;
                    }
                    pos = m_sliderX - m_sliderMinX;
                }
                setValue(valueFromPosition(pos, m_slideSpace));
                m_pressArea = 4;
            } else {
                m_autoRepeat = 1;
                QTimer::singleShot(500, this, SLOT(startAutoTimer()));
            }
            update();
        }
    }
}

void GraphScrollBar::paintEvent(QPaintEvent *)
{
    bool enabled = isEnabled();
    QPainter p(this);
    if (m_needInit)
        init();
    p.drawPixmap(0, 0, *m_track);
    QPixmap *pm;
    if (enabled) {
        if (value() == minValue())
            pm = m_arrow1Off;
        else if (m_pressArea == 1)
            pm = m_arrow1Down;
        else
            pm = m_arrow1;
    } else {
        pm = m_arrow1Off;
    }
    p.drawPixmap(0, 0, *pm);
    if (enabled) {
        if (value() == maxValue())
            pm = m_arrow2Off;
        else if (m_pressArea == 2)
            pm = m_arrow2Down;
        else
            pm = m_arrow2;
    } else {
        pm = m_arrow2Off;
    }
    p.drawPixmap(m_arrow2X, m_arrow2Y, *pm);
    if (enabled)
        p.drawPixmap(m_sliderX, m_sliderY, *m_slider);
}

void GraphScrollBar::mouseMoveEvent(QMouseEvent *e)
{
    if (isEnabled() == 0 || m_pressArea != 4)
        return;
    int pos;
    int x;
    int y;
    if (m_orientation == 1) {
        y = e->y();
        if (y < m_arrow1->height() || y >= height() - m_arrow2->height())
            return;
        m_sliderY = y - m_pressOffset;
        if (m_sliderY < m_sliderMinY)
            m_sliderY = m_sliderMinY;
        else if (m_sliderY > m_sliderMaxY)
            m_sliderY = m_sliderMaxY;
        pos = m_sliderY - m_sliderMinY;
    } else {
        x = e->x();
        if (x < m_arrow1->width() || x >= width() - m_arrow2->width())
            return;
        m_sliderX = x - m_pressOffset;
        if (m_sliderX < m_sliderMinX)
            m_sliderX = m_sliderMinX;
        else if (m_sliderX > m_sliderMaxX)
            /* Vendor quirk: past the right end the slider jumps to the left
             * end (the vertical case clamps to the maximum). */
            m_sliderX = m_sliderMinX;
        pos = m_sliderX - m_sliderMinX;
    }
    setValue(valueFromPosition(pos, m_slideSpace));
}

GraphScrollBar::~GraphScrollBar()
{
    if (m_arrow1) {
        delete m_arrow1;
        delete m_arrow1Down;
        delete m_arrow1Off;
    }
    if (m_arrow2) {
        delete m_arrow2;
        delete m_arrow2Down;
        delete m_arrow2Off;
    }
    if (m_slider)
        delete m_slider;
    if (m_track)
        delete m_track;
    if (m_timer)
        delete m_timer;
}

int GraphScrollBar::maxValue() const
{
    return QRangeControl::maxValue();
}

void GraphScrollBar::setValue(int v)
{
    QRangeControl::setValue(v);
}

void GraphScrollBar::valueChange()
{
    emit valueChanged(value());
    int pos = positionFromValue(value() - minValue(), m_slideSpace);
    if (m_orientation == 1)
        m_sliderY = m_sliderMinY + pos;
    else
        m_sliderX = m_sliderMinX + pos;
    update();
}

void GraphScrollBar::doAutoRepeat()
{
    int v = value();
    if (m_pressArea == 1) {
        if (v > minValue())
            setValue(v - lineStep());
        else
            m_timer->stop();
    } else if (m_pressArea == 2) {
        if (v < maxValue())
            setValue(v + lineStep());
        else
            m_timer->stop();
    }
}

void GraphScrollBar::init()
{
    int x, y;
    int w = width();
    int h = height();
    int a1w = m_arrow1->width();
    int a1h = m_arrow1->height();
    int a2w = m_arrow2->width();
    int a2h = m_arrow2->height();

    if (m_orientation == 1) {
        m_slideSpace = h - a1h - a2h - m_slider->height() + 1;
        m_arrow2X = 0;
        m_arrow2Y = h - a2h;
        m_sliderMinX = m_sliderX = m_sliderMaxX = 0;
        m_sliderMinY = m_sliderY = a1h;
        m_sliderMaxY = h - a2h - m_slider->height();
    } else {
        m_slideSpace = w - a1w - a2w - m_slider->width() + 1;
        m_arrow2X = w - a2w;
        m_arrow2Y = 0;
        m_sliderMinX = m_sliderX = a1w;
        m_sliderMaxX = w - a2w - m_slider->width();
        m_sliderMinY = m_sliderY = m_sliderMaxY = 0;
    }
    if (m_track == 0)
        m_track = new QPixmap(w, h);
    if (m_trackFile[0]) {
        QPixmap tile(m_trackFile);
        QPainter p(m_track);
        if (tile.mask()) {
            if (parentWidget()->backgroundPixmap())
                m_track->fill(parentWidget(), pos());
        }
        if (m_orientation == 1) {
            x = (w - a1w) / 2;
            y = a1h;
            w = a1w;
            h = h - (a1h + a2h);
        } else {
            x = a1w;
            y = (h - a1h) / 2;
            w = w - (a1w + a2w);
            h = a1h;
        }
        p.drawTiledPixmap(x, y, w, h, tile);
        p.end();
    }
    m_needInit = 0;
}

int GraphScrollBar::lineStep() const
{
    return QRangeControl::lineStep();
}

void GraphScrollBar::generateArrow2PixmapFromArrow1()
{
    QWMatrix m;
    m.rotate(180);
    m_arrow2 = new QPixmap();
    *m_arrow2 = m_arrow1->xForm(m);
    m_arrow2Down = new QPixmap();
    *m_arrow2Down = m_arrow1Down->xForm(m);
    m_arrow2Off = new QPixmap();
    *m_arrow2Off = m_arrow1Off->xForm(m);
}

void GraphScrollBar::setSliderPixmap(const char *file)
{
    m_slider = new QPixmap(QString(file));
}

void GraphScrollBar::setTrackPixmap(const char *file, QPixmap *p, int x, int y, int w, int h)
{
    if (p != 0 && w > 0 && h > 0) {
        m_track = new QPixmap(w, h);
        bitBlt(m_track, 0, 0, p, x, y, w, h);
    }
    if (file != 0)
        strcpy(m_trackFile, file);
}

int GraphScrollBar::pageStep() const
{
    return QRangeControl::pageStep();
}

void GraphScrollBar::setArrowPixmap(const char *arrow1, const char *arrow2)
{
    QImage img(arrow1);
    generateArrow1PixmapFromImage(img);
    if (arrow2) {
        img.load(arrow2);
        generateArrow2PixmapFromImage(img);
    } else {
        generateArrow2PixmapFromArrow1();
    }
}

void GraphScrollBar::generateArrow1PixmapFromImage(QImage &img)
{
    m_arrow1 = new QPixmap();
    m_arrow1->convertFromImage(img);
    img.invertPixels();
    m_arrow1Down = new QPixmap();
    m_arrow1Down->convertFromImage(img);
    m_arrow1Off = qpixmap_get_effect(*m_arrow1, 1, 0, 0, -1, -1);
}

void GraphScrollBar::generateArrow2PixmapFromImage(QImage &img)
{
    m_arrow2 = new QPixmap();
    m_arrow2->convertFromImage(img);
    img.invertPixels();
    m_arrow2Down = new QPixmap();
    m_arrow2Down->convertFromImage(img);
    m_arrow2Off = qpixmap_get_effect(*m_arrow2, 1, 0, 0, -1, -1);
}

int GraphScrollBar::value() const
{
    return QRangeControl::value();
}

void GraphScrollBar::setArrowPixmap(const QPixmap *p1, int x1, int y1, int w1, int h1,
                                    const QPixmap *p2, int x2, int y2, int w2, int h2)
{
    QPixmap *p = 0;
    p = qpixmap_get_effect(*p1, 2, x1, y1, w1, h1);
    QImage img = p->convertToImage();
    delete p;
    generateArrow1PixmapFromImage(img);
    if (p2 == 0) {
        generateArrow2PixmapFromArrow1();
    } else {
        p = qpixmap_get_effect(*p2, 2, x2, y2, w2, h2);
        img = p->convertToImage();
        delete p;
        generateArrow2PixmapFromImage(img);
    }
}

int GraphScrollBar::getArrowWidth()
{
    int w;
    if (m_arrow1 == 0)
        w = 0;
    else if (m_orientation == 1)
        w = m_arrow1->width();
    else
        w = m_arrow1->height();
    return w;
}

/* ---- GraphPushButton ---- */

GraphPushButton::GraphPushButton(QWidget *parent, const char *name)
    : QPushButton(parent, name)
{
    m_normal = m_down = m_off = 0;
    m_textFlags = 0x264;
    m_aniFrame = -1;
    m_aniTimer = 0;
    setBackgroundMode(NoBackground);
}

void GraphPushButton::setStatusPixmap(const char *normal, const char *down, const char *off)
{
    setStatusPixmap(0, normal, down, off);
}

GraphPushButton::GraphPushButton(const QString &text, QWidget *parent, const char *name)
    : QPushButton(text, parent, name)
{
    m_normal = m_down = m_off = 0;
    m_textFlags = 0x264;
    m_aniFrame = -1;
    m_aniTimer = 0;
    setBackgroundMode(NoBackground);
}

void GraphPushButton::changeButtonAniFrame()
{
    int n = m_aniPixmaps.count();
    if (n) {
        m_aniFrame++;
        m_aniFrame %= n;
        update();
    }
}

void GraphPushButton::appendAniPixmap(const QPixmap &p)
{
    m_aniPixmaps.append(p);
}

GraphPushButton::~GraphPushButton()
{
    if (m_normal)
        delete m_normal;
    if (m_down)
        delete m_down;
    if (m_off)
        delete m_off;
    if (m_aniTimer)
        delete m_aniTimer;
    m_aniPixmaps.clear();
}

void GraphPushButton::setStatusPixmap(NfbinFile &f, int flags, int normal, int down, int off)
{
    if (normal >= 0) {
        if (m_normal)
            delete m_normal;
        /* Vendor quirk: a missing entry (NULL) is dereferenced by mask(). */
        m_normal = f.getIdContentPointer(normal);
#ifndef __mips__
        if (!m_normal)
            m_normal = new QPixmap;
#endif
        const QBitmap *m = m_normal->mask();
        if (m)
            setMask(*m);

        if (down >= 0) {
            if (m_down)
                delete m_down;
            m_down = f.getIdContentPointer(down);
        } else {
            if (m_down) {
                delete m_down;
                m_down = 0;
            }
            if (!(flags & 1))
                m_down = qpixmap_get_effect(*m_normal, 0, 0, 0, -1, -1);
        }

        if (off >= 0) {
            if (m_off)
                delete m_off;
            m_off = f.getIdContentPointer(off);
        } else {
            if (m_off) {
                delete m_off;
                m_off = 0;
            }
            if (!(flags & 2))
                m_off = qpixmap_get_effect(*m_normal, 1, 0, 0, -1, -1);
        }
    }
}

void GraphPushButton::setTextFlags(int flags)
{
    m_textFlags = flags;
}

void GraphPushButton::setPixmap(const QPixmap &p)
{
    setStatusPixmap(&p, 0, 0, -1, -1, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
}

void GraphPushButton::setStatusPixmap(const QPixmap *p0, int x0, int y0, int w0, int h0,
                                      const QPixmap *p1, int x1, int y1, int w1, int h1,
                                      const QPixmap *p2, int x2, int y2, int w2, int h2)
{
    setStatusPixmap(0, p0, x0, y0, w0, h0, p1, x1, y1, w1, h1, p2, x2, y2, w2, h2);
}

void GraphPushButton::startAni()
{
    int n = m_aniPixmaps.count();
    if (n && m_aniTimer == 0) {
        m_aniTimer = new QTimer(this);
        connect(m_aniTimer, SIGNAL(timeout()), this, SLOT(changeButtonAniFrame()));
        m_aniFrame = 0;
        m_aniTimer->start(200);
    }
}

void GraphPushButton::invertOnOffPixmap()
{
    if (m_normal && m_down) {
        QPixmap *t = m_normal;
        m_normal = m_down;
        m_down = t;
        update();
    }
}

void GraphPushButton::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    QPixmap *pm = m_normal;
    if (isEnabled()) {
        if (isDown()) {
            if (m_down)
                pm = m_down;
        } else if (m_aniFrame >= 0) {
            pm = &m_aniPixmaps[m_aniFrame];
        }
    } else if (m_off) {
        pm = m_off;
    }
    if (pm)
        p.drawPixmap(0, 0, *pm);
    if (isEnabled() == FALSE) {
        p.setPen(QPen(QColor(0x40, 0x40, 0x40)));
        p.setFont(font());
    }
    p.drawText(rect(), m_textFlags, text());
}

/* ---- qpixmap_get_effect ---- */

/*
 * effect 0: inverted copy, 1: grey copy, 2: plain copy of the rectangle.
 * w/h < 0 mean the source's size.
 */
QPixmap *qpixmap_get_effect(const QPixmap &src, int effect, int x, int y, int w, int h)
{
    int j, i, g;
    int ww, hh;
    uint *bits;
    QPixmap *pm;
    if (w < 0)
        ww = src.width();
    else
        ww = w;
    if (h < 0)
        hh = src.height();
    else
        hh = h;
    pm = new QPixmap(ww, hh);
    QImage img;
    /* Vendor quirk: effects 0 and 1 convert the whole source into a pixmap
       created with the requested size, ignoring x/y; effect 1 also replaces
       ww/hh by the image size before the mask is copied. */
    switch (effect) {
    case 0:
        img = src.convertToImage();
        img.invertPixels();
        pm->convertFromImage(img);
        break;
    case 1:
        img = src.convertToImage();
        bits = (uint *)img.bits();
        ww = img.width();
        hh = img.height();
        for (j = 0; j < hh; j++) {
            for (i = 0; i < ww; i++) {
                g = qRed(*(bits + j * ww + i)) + qGreen(*(bits + j * ww + i))
                        + qBlue(*(bits + j * ww + i));
                g /= 3;
                *(bits + j * ww + i) = qRgb(g, g, g);
            }
        }
        pm->convertFromImage(img);
        break;
    case 2:
        bitBlt(pm, 0, 0, &src, x, y, ww, hh);
        break;
    }
    const QBitmap *m = src.mask();
    if (m) {
        if (w < 0 && h < 0) {
            pm->setMask(*m);
        } else {
            QBitmap *b = new QBitmap(ww, hh);
            bitBlt(b, 0, 0, m, x, y, ww, hh);
            pm->setMask(*b);
            delete b;
        }
    }
    return pm;
}

/* ---- GraphListView ---- */

GraphListViewItem *GraphListView::getItem(int i)
{
    return &m_items[i];
}

/* ---- GraphListViewItem ---- */

void GraphListViewItem::freeItems()
{
    for (int i = 0; i < m_columnNum; i++) {
        switch (m_columns[i].type) {
        case 1:
            delete (QString *)m_columns[i].data;
            break;
        case 2:
            delete (QPixmap *)m_columns[i].data;
            break;
        }
    }
    free(m_columns);
    m_columnNum = 0;
    m_columns = 0;
}

GraphListViewItem::GraphListViewItem(int columns)
{
    if (columns > 10)
        columns = 10;
    m_columnNum = columns;
    int size = columns * sizeof(GraphListViewColumn);
    m_columns = (GraphListViewColumn *)malloc(size);
    memset(m_columns, 0, size);
}

GraphListViewItem::GraphListViewItem()
{
    m_columnNum = 0;
    m_columns = 0;
}

void GraphListViewItem::copyItem(const GraphListViewItem &other)
{
    m_columnNum = other.getColumnNum();
    if (m_columnNum > 0) {
        int size = m_columnNum * sizeof(GraphListViewColumn);
        m_columns = (GraphListViewColumn *)malloc(size);
        memset(m_columns, 0, size);
        GraphListViewColumn *c;
        for (int i = 0; i < m_columnNum; i++) {
            c = other.getColumn(i);
            m_columns[i].type = c->type;
            switch (c->type) {
            case 1:
                m_columns[i].data = new QString(*(QString *)c->data);
                break;
            case 2:
                m_columns[i].data = new QPixmap(*(QPixmap *)c->data);
                break;
            }
        }
    }
}

void GraphListViewItem::fill(int i, QString s)
{
    if (!m_columns || i >= m_columnNum)
        return;
    switch (m_columns[i].type) {
    case 1:
        delete (QString *)m_columns[i].data;
        break;
    case 2:
        delete (QPixmap *)m_columns[i].data;
        break;
    }
    m_columns[i].type = 1;
    m_columns[i].data = new QString(s);
}

void GraphListViewItem::fill(int i, QPixmap &p)
{
    if (!m_columns || i >= m_columnNum)
        return;
    switch (m_columns[i].type) {
    case 1:
        delete (QString *)m_columns[i].data;
        break;
    case 2:
        delete (QPixmap *)m_columns[i].data;
        break;
    }
    m_columns[i].type = 2;
    m_columns[i].data = new QPixmap(p);
}

int GraphListViewItem::getColumnNum() const
{
    return m_columnNum;
}

GraphListViewItem::GraphListViewItem(const GraphListViewItem &other)
{
    copyItem(other);
}

GraphListViewItem::~GraphListViewItem()
{
    freeItems();
}

GraphListViewColumn *GraphListViewItem::getColumn(int i) const
{
    /* Vendor quirk: i is not range checked. */
    if (m_columnNum == 0)
        return 0;
#ifndef __mips__
    if (i < 0 || i >= m_columnNum)
        return 0;
#endif
    return &m_columns[i];
}

/* ---- GraphPushButton ---- */

void GraphPushButton::setStatusPixmap(int flags, const char *normal, const char *down, const char *off)
{
    if (normal) {
        if (m_normal == 0)
            m_normal = new QPixmap(QString(normal));
        else
            m_normal->load(QString(normal));
        const QBitmap *m = m_normal->mask();
        if (m)
            setMask(*m);

        if (down) {
            if (m_down == 0)
                m_down = new QPixmap(width(), height());
            m_down->load(QString(down));
        } else {
            if (m_down) {
                delete m_down;
                m_down = 0;
            }
            if (!(flags & 1))
                m_down = qpixmap_get_effect(*m_normal, 0, 0, 0, -1, -1);
        }

        if (off) {
            if (m_off == 0)
                m_off = new QPixmap(width(), height());
            m_off->load(QString(off));
        } else {
            if (m_off) {
                delete m_off;
                m_off = 0;
            }
            if (!(flags & 2))
                m_off = qpixmap_get_effect(*m_normal, 1, 0, 0, -1, -1);
        }
    }
}

/*
 * flags bit 0: no generated "down" pixmap, bit 1: no generated "off"
 * pixmap when the respective source is missing.
 */
void GraphPushButton::setStatusPixmap(int flags, const QPixmap *p0, int x0, int y0, int w0, int h0,
                                      const QPixmap *p1, int x1, int y1, int w1, int h1,
                                      const QPixmap *p2, int x2, int y2, int w2, int h2)
{
    int w, h;
    const QBitmap *m;
    QBitmap *b;
    if (p0) {
        if (m_normal)
            delete m_normal;
        if (w0 < 0)
            w = p0->width();
        else
            w = w0;
        if (h0 < 0)
            h = p0->height();
        else
            h = h0;
        m_normal = new QPixmap(w, h);
        bitBlt(m_normal, 0, 0, p0, x0, y0, w, h);
        m = p0->mask();
        if (m) {
            b = new QBitmap(w, h);
            bitBlt(b, 0, 0, m, x0, y0, w, h);
            m_normal->setMask(*b);
            setMask(*b);
            delete b;
        }

        if (m_down) {
            delete m_down;
            m_down = 0;
        }
        if (p1) {
            if (w1 < 0)
                w = p1->width();
            else
                w = w1;
            /* Vendor quirk: h1 < 0 assigns the height to w (h keeps the
               normal pixmap's height). */
            if (h1 < 0)
                w = p1->height();
            else
                h = h1;
            m_down = new QPixmap(w, h);
            bitBlt(m_down, 0, 0, p1, x1, y1, w, h);
            m = p1->mask();
            if (m) {
                b = new QBitmap(w, h);
                bitBlt(b, 0, 0, m, x1, y1, w, h);
                m_down->setMask(*b);
                delete b;
            }
        } else {
            if (!(flags & 1))
                m_down = qpixmap_get_effect(*m_normal, 0, 0, 0, -1, -1);
        }

        if (m_off) {
            delete m_off;
            m_off = 0;
        }
        if (p2) {
            if (w2 < 0)
                w = p2->width();
            else
                w = w2;
            if (h2 < 0)
                h = p2->height();
            else
                h = h2;
            m_off = new QPixmap(w, h);
            bitBlt(m_off, 0, 0, p2, x2, y2, w, h);
            m = p2->mask();
            if (m) {
                b = new QBitmap(w, h);
                bitBlt(b, 0, 0, m, x2, y2, w, h);
                m_off->setMask(*b);
                delete b;
            }
        } else {
            if (!(flags & 2))
                m_off = qpixmap_get_effect(*m_normal, 1, 0, 0, -1, -1);
        }
    }
}

/* ---- GraphListView ---- */

void GraphListView::setVBarArrowPixmap(const char *arrow1, const char *arrow2)
{
    m_vbar->setArrowPixmap(arrow1, arrow2);
}

void GraphListView::setForeColor(QColor c)
{
    m_hasForeColor = true;
    m_foreColor = c;
}

void GraphListView::setBackColor(QColor c)
{
    m_hasBackColor = true;
    m_backColor = c;
}

GraphListView::~GraphListView()
{
    if (m_tilePixmap)
        delete m_tilePixmap;
    if (m_bgPixmap)
        delete m_bgPixmap;
}

void GraphListView::setHiForeColor(QColor c)
{
    m_hasHiForeColor = true;
    m_hiForeColor = c;
}

bool GraphListView::setFocusIndex(int i)
{
    if (i >= m_items.count())
        return false;
    m_focusIndex = i;
    update();
    return true;
}

void GraphListView::addLine()
{
    if (m_startLine + m_pageLines >= m_items.count())
        return;
    m_vbar->addLine();
}

void GraphListView::setVBarTrackPixmap(const char *file)
{
    m_vbar->setTrackPixmap(file, 0, 0, 0, 0, 0);
}

int GraphListView::getStartLine()
{
    return m_startLine;
}

void GraphListView::setVBarSliderPixmap(const QPixmap &p, int x, int y, int w, int h)
{
    m_vbar->setSliderPixmap(p, x, y, w, h);
}

void GraphListView::setGeometry(int x, int y, int w, int h)
{
    m_x = x;
    m_y = y;
    m_w = w;
    m_h = h;
}

void GraphListView::setHiBackColor(QColor c)
{
    m_hasHiBackColor = true;
    m_hiBackColor = c;
}

void GraphListView::init()
{
    int w;
    int aw = m_vbar->getArrowWidth();
    if (m_vbarW > 0 && m_vbarH > 0) {
        m_vbar->setGeometry(m_x + m_vbarX, m_y + m_vbarY, m_vbarW, m_vbarH);
        w = m_vbarX;
        QWidget::setGeometry(m_x, m_y, w, m_h);
    } else {
        m_vbar->setGeometry(m_x + m_w - aw, m_y, aw, m_h);
        w = m_w - aw;
        QWidget::setGeometry(m_x, m_y, w, m_h);
    }
    m_pageLines = (m_h - m_listMarginY * 2) / m_lineHeight;
    m_showLines = (m_h - m_listMarginY * 2 - 1) / m_lineHeight + 1;
    if (m_items.count() <= m_pageLines) {
        m_vbar->setEnabled(false);
    } else {
        m_vbar->setMaxValue(m_items.count() - m_pageLines);
        m_vbar->setEnabled(true);
    }
    m_vbar->show();
    QPixmap *old = 0;
    if (m_bgPixmap)
        old = m_bgPixmap;
    m_bgPixmap = new QPixmap(w, m_h);
    QPainter p(m_bgPixmap);
    if (old) {
        p.drawTiledPixmap(0, 0, w, m_h, *old);
        delete old;
    }
    if (m_tilePixmap) {
        p.drawTiledPixmap(0, 0, w, m_h, *m_tilePixmap);
        delete m_tilePixmap;
        m_tilePixmap = 0;
    } else if (m_hasBackColor) {
        p.fillRect(0, 0, w, m_h, QBrush(m_backColor));
    }
    p.end();
    m_needInit = false;
}

void GraphListView::subLine()
{
    if (m_startLine != 0)
        m_vbar->subtractLine();
}

void GraphListView::setListBackgroundPixmap(const QPixmap &p, int x, int y, int w, int h)
{
    /* Vendor quirk: tests h == 0 where the other setters test h < 0. */
    if (x == 0 && y == 0 && w < 0 && h == 0) {
        m_bgPixmap = new QPixmap(p);
    } else {
        int pw;
        int ph;
        if (w < 0)
            pw = p.width();
        else
            pw = w;
        if (h < 0)
            ph = p.height();
        else
            ph = h;
        /* Vendor quirk: pw / ph are computed but w / h are passed. */
        m_bgPixmap = qpixmap_get_effect(p, 2, x, y, w, h);
    }
}

GraphListView::GraphListView(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    m_needInit = true;
    m_vbar = new GraphScrollBar(1, parent, 0);
    m_vbar->hide();
    connect(m_vbar, SIGNAL(valueChanged(int)), this, SLOT(setStartLine(int)));
    m_tilePixmap = 0;
    m_bgPixmap = 0;
    m_x = m_y = m_w = m_h = 0;
    m_startLine = 0;
    m_pressLine = -1;
    m_lineHeight = 16;
    m_lineMarginX = m_lineMarginY = 0;
    m_listMarginX = m_listMarginY = 0;
    m_vbarX = m_vbarY = m_vbarW = m_vbarH = -1;
    m_focusIndex = -1;
    m_hasForeColor = m_hasBackColor = m_hasHiForeColor = m_hasHiBackColor = false;
    m_foreColor = QColor(0, 0, 0);
    setBackgroundMode(NoBackground);
}

void GraphListView::setStartLine(int line)
{
    if (line >= m_items.count())
        return;
    if (m_focusIndex >= 0) {
        int d = m_focusIndex - m_startLine;
        m_focusIndex = line + d;
    }
    m_startLine = line;
    m_vbar->setValue(line);
    update();
}

void GraphListView::setVBarSliderPixmap(const char *file)
{
    m_vbar->setSliderPixmap(file);
}

void GraphListView::setVBarTrackPixmap(const QPixmap &p, int x, int y, int w, int h)
{
    m_vbar->setTrackPixmap(0, (QPixmap *)&p, x, y, w, h);
}

void GraphListView::setGeometry(const QRect &r)
{
    m_x = r.x();
    m_y = r.y();
    m_w = r.width();
    m_h = r.height();
}

void GraphListView::setVBarArrowPixmap(const QPixmap *p1, int x1, int y1, int w1, int h1,
                                       const QPixmap *p2, int x2, int y2, int w2, int h2)
{
    m_vbar->setArrowPixmap(p1, x1, y1, w1, h1, p2, x2, y2, w2, h2);
}

void GraphListView::append(const GraphListViewItem &item)
{
    m_items.append(item);
    if (m_needInit == false) {
        if (m_items.count() <= m_pageLines) {
            m_vbar->setEnabled(false);
        } else {
            m_vbar->setMaxValue(m_items.count() - m_pageLines);
            m_vbar->setEnabled(true);
        }
    }
}

void GraphListView::setListTilePixmap(const char *file)
{
    m_tilePixmap = new QPixmap(QString(file));
}

void GraphListView::setListMargin(int x, int y)
{
    m_listMarginX = x;
    m_listMarginY = y;
}

void GraphListView::setVbarGeometry(int x, int y, int w, int h)
{
    m_vbarX = x;
    m_vbarY = y;
    m_vbarW = w;
    m_vbarH = h;
}

int GraphListView::getFoucsIndex()
{
    return m_focusIndex;
}

void GraphListView::setColumnWidth(int column, int w)
{
    if (column < 10)
        m_columnWidth[column] = w;
}

void GraphListView::setListTilePixmap(const QPixmap &p, int x, int y, int w, int h)
{
    m_tilePixmap = new QPixmap(w, h);
    bitBlt(m_tilePixmap, 0, 0, &p, x, y, w, h);
}

void GraphListView::setLineHeight(int h)
{
    m_lineHeight = h;
}

void GraphListView::clear()
{
    m_items.clear();
    m_vbar->setEnabled(false);
    m_vbar->setValue(0);
    m_startLine = 0;
    m_focusIndex = -1;
}

void GraphListView::mousePressEvent(QMouseEvent *e)
{
    m_pressLine = e->y() / m_lineHeight;
    if (m_pressLine < m_showLines) {
        if (m_pressLine + m_startLine >= m_items.count())
            return;
        m_focusIndex = m_pressLine + m_startLine;
        update();
    }
}

void GraphListView::setLineMargin(int x, int y)
{
    m_lineMarginX = x;
    m_lineMarginY = y;
}

/* ---- GraphListViewItem ---- */

GraphListViewItem &GraphListViewItem::operator=(const GraphListViewItem &other)
{
    /* Vendor quirk: the old columns are not freed (leak). */
    copyItem(other);
    return *this;
}

/* ---- NfbinFile ---- */

bool NfbinFile::isOpen()
{
    if (m_fp)
        return true;
    else
        return false;
}

void GraphListView::paintEvent(QPaintEvent *)
{
    if (m_needInit)
        init();
    QPixmap buf(width(), height());
    QPainter p(&buf);
    QPen pen;
    p.drawPixmap(0, 0, *m_bgPixmap);
    int i = 0;
    int c = 0;
    int n = m_items.count();
    int x;
    int y;
    int cols;
    int cw;
    int dy;
    GraphListViewColumn *col;
    y = m_listMarginY;
    x = m_lineMarginX + m_listMarginX;
    for (; i < m_showLines && m_startLine + i < n; i++) {
        cols = m_items[m_startLine + i].getColumnNum();
        if (m_focusIndex >= 0 && m_startLine + i == m_focusIndex) {
            if (m_hasHiBackColor)
                p.fillRect(m_listMarginX, m_lineMarginY + m_lineHeight * i,
                           width() - m_listMarginX * 2, m_lineHeight - m_lineMarginY * 2,
                           QBrush(m_hiBackColor));
            if (m_hasHiForeColor)
                pen.setColor(m_hiForeColor);
            else
                pen.setColor(m_foreColor);
        } else {
            pen.setColor(m_foreColor);
        }
        for (c = 0; c < cols; c++) {
            col = m_items[m_startLine + i].getColumn(c);
            cw = m_columnWidth[c];
            if (c == 0)
                cw -= m_lineMarginX;
            switch (col->type) {
            case 1:
                p.setPen(pen);
                p.drawText(x, m_lineMarginY + y, cw, m_lineHeight - m_lineMarginY * 2,
                           AlignLeft | AlignVCenter, *col->str);
                break;
            case 2:
                dy = (m_lineHeight - col->pix->height()) / 2;
                if (dy < 0)
                    dy = 0;
                p.drawPixmap(x, m_lineMarginY + y + dy, *col->pix);
                break;
            }
            x += cw;
        }
        x = m_lineMarginX + m_listMarginX;
        y += m_lineHeight;
    }
    p.end();
    QPainter wp(this);
    wp.drawPixmap(0, 0, buf);
}

void GraphListView::mouseReleaseEvent(QMouseEvent *e)
{
    int line = m_pressLine;
    m_pressLine = -1;
    if (e->y() / m_lineHeight != line)
        return;
    if (line < m_showLines) {
        int index = m_startLine + line;
        int col = 0;
        int x = e->x();
        int sum = 0;
        int n = m_items.count();
        if (index < n) {
            /* Vendor quirk: the column scan is bounded by the number of
             * items, not by the number of columns (10). */
            while (col < n) {
                sum += m_columnWidth[col];
                if (x < sum)
                    break;
                col++;
            }
            m_focusIndex = index;
            emit clicked(&m_items[index], index, col);
        }
    }
}

QPixmap NfbinFile::getIdContent(int id)
{
    QPixmap p;
    if (id < 0 || id >= m_count)
        return p;
    int len = getIdLen(id);
    if (len != 0) {
        uchar *buf = (uchar *)malloc(len);
        fseek(m_fp, m_offsets[id], SEEK_SET);
        fread(buf, len, 1, m_fp);
        p.loadFromData(buf, len);
        free(buf);
    }
    return p;
}

int NfbinFile::getCount()
{
    return m_count;
}

NfbinFile::NfbinFile(const char *file)
{
    m_count = 0;
    m_offsets = 0;
    m_fp = fopen(NOAH_PATH_C( file ), "r");
    if (m_fp) {
        struct {
            char magic[4];
            int version;
            int count;
        } hdr;
        fread(&hdr, 12, 1, m_fp);
        if (strncmp(hdr.magic, "NFBI", 4) != 0 || hdr.version != 1) {
            fclose(m_fp);
            m_fp = 0;
        } else {
            m_count = hdr.count;
            int size = m_count * 4 + 4;
            m_offsets = (int *)malloc(size);
            fread(m_offsets, size, 1, m_fp);
        }
    }
}

NfbinFile::~NfbinFile()
{
    if (m_fp)
        fclose(m_fp);
    if (m_offsets)
        free(m_offsets);
}

QPixmap *NfbinFile::getIdContentPointer(int id)
{
    QPixmap *p = 0;
    if (id < 0 || id >= m_count)
        return p;
    int len = getIdLen(id);
    if (len == 0)
        return p;
    p = new QPixmap;
    uchar *buf = (uchar *)malloc(len);
    fseek(m_fp, m_offsets[id], SEEK_SET);
    fread(buf, len, 1, m_fp);
    p->loadFromData(buf, len);
    free(buf);
    return p;
}

int NfbinFile::getIdLen(int id)
{
    if (id < 0 || id >= m_count)
        return -1;
    return m_offsets[id + 1] - m_offsets[id];
}

QString NfbinFile::getIdContentString(int id)
{
    QString s;
    if (id < 0 || id >= m_count)
        return s;
    int len = getIdLen(id);
    if (len != 0) {
        char *buf = (char *)malloc(len + 1);
        fseek(m_fp, m_offsets[id], SEEK_SET);
        fread(buf, len, 1, m_fp);
        buf[len] = 0;
        QTextCodec *codec = qApp->defaultCodec();
        s = codec->toUnicode(buf);
        free(buf);
    }
    return s;
}

int NfbinFile::getIdContent(int id, char *buf, int size)
{
    if (!m_fp || id < 0 || id >= m_count)
        return 0;
    int len = getIdLen(id);
    if (len == 0)
        return 0;
    if (size < len)
        len = size;
    fseek(m_fp, m_offsets[id], SEEK_SET);
    fread(buf, len, 1, m_fp);
    return 1;
}
