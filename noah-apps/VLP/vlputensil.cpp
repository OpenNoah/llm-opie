/* vlputensil.cpp -- VLPUtensil, the base of the apparatus (vendor
 * 0x4CA1F0..0x4CFE24). The picture functions are those of VLO's VLOUtensil. */

#include "vlputensil.h"
#include <math.h>
#include <string.h>
#include <stdlib.h>
#include "nk2pub.h"


/* One of the pieces this one is linked to has changed. */
void VLPUtensil::attrChanged()
{
    if (m_pFirst)
        m_pFirst->linkUtensilChanged();
    if (m_pSecond)
        m_pSecond->linkUtensilChanged();
}

VLPUtensil* VLPUtensil::findUtensil(int id)
{
    for (VLPUtensil* u = g_utensilList.first(); u; u = g_utensilList.next())
        if (u->m_iOnlyId == id)
            return u;
    return 0;
}

/* Turns the ids read from a file into pointers, or drops the links. */
void VLPUtensil::resetLinkPointer(long clear)
{
    if (clear) {
        m_pFirst = 0;
        m_pSecond = 0;
        return;
    }
    m_pFirst = findUtensil((long)m_pFirst);
    m_pSecond = findUtensil((long)m_pSecond);
}

/* Makes the pixels of colour c transparent to the given degree (alpha
 * 0..1, clamped). */
void VLPUtensil::transResImg(QImage& img, const QColor& c, double alpha)
{
    int w = img.width();
    int h = img.height();
    uchar r = c.red();
    uchar g = c.green();
    uchar b = c.blue();
    uchar a;
    if (alpha > 1.0)
        a = 255;
    else if (alpha < 0.0)
        a = 0;
    else
        a = (uchar)(alpha * 255.0);
    img.setAlphaBuffer(true);
    img = img.convertDepth(IMG_DEPTH);
    for (int y = 0; y < h; y++) {
        uchar* p = img.scanLine(y);
        for (int x = 0; x < w; x++, p += 4)
            if (b == p[0] && g == p[1] && r == p[2])
                p[3] = a;
    }
}

void VLPUtensil::setPosition(int x, int y)
{
    int dx = x - m_rect.left();
    int dy = y - m_rect.top();
    m_rect.moveTopLeft(QPoint(x, y));
    positionChanged(dx, dy);
}

void VLPUtensil::setPosition(const QPoint& p)
{
    setPosition(p.x(), p.y());
}

void VLPUtensil::setY(int y)
{
    setPosition(m_rect.left(), y);
}

void VLPUtensil::setX(int x)
{
    setPosition(x, m_rect.top());
}

QPointArray VLPUtensil::selectedPartRegion()
{
    QRect r = selectedPartRect();
    if (r.isNull())
        return QPointArray();
    return QPointArray(r);
}

void VLPUtensil::moveBy(int dx, int dy)
{
    setPosition(m_rect.left() + dx, m_rect.top() + dy);
}

/* The picture changed size: keep the middle where it was. A lever and a
 * burner keep their lower edge, a spring balance its upper left
 * corner. */
void VLPUtensil::mainImageChanged()
{
    int w = m_pImage->width();
    int h = m_pImage->height();
    int x, y;
    if (w % 2 == 0)
        x = m_rect.center().x() - w / 2 + 1;
    else
        x = m_rect.center().x() - w / 2;
    if (m_rect.height() != 0 && (m_type == UT_LEVER || m_type == UT_ALCOHOL_BURNER))
        y = m_rect.bottom() - h + 1;
    else if (m_rect.height() != 0 && m_type == UT_SPRING_BALANCE) {
        x = m_rect.left();
        y = m_rect.top();
    }
    else if (h % 2 == 0)
        y = m_rect.center().y() - h / 2 + 1;
    else
        y = m_rect.center().y() - h / 2;
    m_rect.setRect(x, y, w, h);
}

/* dst = src rotated by angle degrees (white background). */
void VLPUtensil::rotateImage(QImage& src, QImage& dst, double angle)
{
    src = src.convertDepth(IMG_DEPTH);
    if (angle == 0.0) {
        dst = src.copy();
        return;
    }
    double a = angle * -PI / 180.0;
    double s = sin(a);
    double c = cos(a);
    int w = src.width();
    int h = src.height();
    double hw = w * 0.5;
    double hh = h * 0.5;
    double l = -hw;
    double r = hw;
    double t = -hh;
    double b = hh;
    double x4 = l * c + b * s;
    double y4 = l * -s + b * c;
    double x3 = r * c + b * s;
    double y3 = r * -s + b * c;
    double x2 = r * c + t * s;
    double y2 = r * -s + t * c;
    double x1 = l * c + t * s;
    double y1 = l * -s + t * c;
    int nw = (int)(QMAX(fabs(x2 - x4), fabs(x1 - x3)) + 0.5);
    int nh = (int)(QMAX(fabs(y2 - y4), fabs(y1 - y3)) + 0.5);
    double hnw = nw * 0.5;
    double hnh = nh * 0.5;
    double y0 = hnh + (s * hnw - c * hnh);
    double x0 = hnw + (c * -hnw - s * hnh);
    int ox = (nw - w) / 2;
    int oy = (nh - h) / 2;
    dst.create(nw, nh, IMG_DEPTH, 0, QImage::IgnoreEndian);
    dst.fill(0xffffff);
    for (int j = 0; j < nh; j++) {
        uint* line = (uint*)dst.scanLine(j);
        double cj = c * j;
        double sj = s * j;
        for (int i = 0; i < nw; i++) {
            int sx = (int)(x0 + (c * i + sj)) - ox;
            if (sx < 0 || sx >= w)
                continue;
            int sy = (int)(y0 + (cj + s * -i)) - oy;
            if (sy < 0 || sy >= h)
                continue;
            line[i] = ((uint*)src.scanLine(sy))[sx];
        }
    }
}

/* Draws src over dst at (x, y), mixing alpha*(dst-src)+src where both are
 * opaque; w/h <= 0 mean "all". */
void VLPUtensil::paintTransImage(QImage& src, QImage& dst, double alpha, int x, int y, int w, int h)
{
    src = src.convertDepth(IMG_DEPTH);
    dst = dst.convertDepth(IMG_DEPTH);
    dst.setAlphaBuffer(true);
    int sw = src.width();
    int sh = src.height();
    int sx = -x;
    if (x < 0) {
        w += x;
        sw += x;
        x = 0;
    } else
        sx = 0;
    int sy;
    if (y < 0) {
        h += y;
        sh += y;
        sy = -y;
        y = 0;
    } else
        sy = 0;
    if (x >= dst.width() || y >= dst.height())
        return;
    if (sw > dst.width() - x)
        sw = dst.width() - x;
    if (sh > dst.height() - y)
        sh = dst.height() - y;
    if (w > 0 && w < sw)
        sw = w;
    if (h > 0 && h < sh)
        sh = h;
    for (int j = 0; j < sh; j++) {
        uchar* s = src.scanLine(sy + j) + sx * 4;
        uchar* d = dst.scanLine(y + j) + x * 4;
        for (int i = 0; i < sw; i++, s += 4, d += 4) {
            if (d[3] == 0) {
                d[0] = s[0];
                d[1] = s[1];
                d[2] = s[2];
                d[3] = s[3];
            } else if (s[3] != 0) {
                d[0] = (uchar)((int)(d[0] - s[0]) * alpha + s[0]);
                d[1] = (uchar)(alpha * (int)(d[1] - s[1]) + s[1]);
                d[2] = (uchar)(alpha * (int)(d[2] - s[2]) + s[2]);
            }
        }
    }
}

/* ORs src into dst at (x, y). Nobody calls it (no symbol; the name is
 * ours). */
void orImage(QImage& src, QImage& dst, int x, int y, int w, int h)
{
    src = src.convertDepth(IMG_DEPTH);
    dst = dst.convertDepth(IMG_DEPTH);
    dst.setAlphaBuffer(true);
    int sw = src.width();
    int sh = src.height();
    int sx = -x;
    if (x < 0) {
        w += x;
        sw += x;
        x = 0;
    } else
        sx = 0;
    int sy;
    if (y < 0) {
        h += y;
        sh += y;
        sy = -y;
        y = 0;
    } else
        sy = 0;
    if (x >= dst.width() || y >= dst.height())
        return;
    int cw = QMIN(sw, dst.width() - x);
    int ch = QMIN(sh, dst.height() - y);
    if (w > 0 && w < cw)
        cw = w;
    if (h > 0 && h < ch)
        ch = h;
    for (int j = 0; j < ch; j++) {
        uchar* s = src.scanLine(sy + j) + sx * 4;
        uchar* d = dst.scanLine(y + j) + x * 4;
        for (int i = 0; i < cw; i++, s += 4, d += 4) {
            d[0] |= s[0];
            d[1] |= s[1];
            d[2] |= s[2];
            d[3] |= s[3];
        }
    }
}

/* Where pos (in a picture of size sz) lands in the picture rotated by angle
 * degrees (the bounding box of the rotation, centred). */
QPoint VLPUtensil::rotatePoint(const QSize& sz, const QPoint& pos, double angle)
{
    if (angle == 0.0)
        return pos;
    double a = angle * -PI / 180.0;
    double s = sin(a);
    double c = cos(a);
    double hw = sz.width() * 0.5;
    double hh = sz.height() * 0.5;
    double l = -hw;
    double r = hw;
    double t = -hh;
    double b = hh;
    double x4 = l * c + b * s;
    double y4 = l * -s + b * c;
    double x3 = r * c + b * s;
    double y3 = r * -s + b * c;
    double x2 = r * c + t * s;
    double y2 = r * -s + t * c;
    double x1 = l * c + t * s;
    double y1 = l * -s + t * c;
    int nw = (int)(QMAX(fabs(x2 - x4), fabs(x1 - x3)) + 0.5);
    int nh = (int)(QMAX(fabs(y2 - y4), fabs(y1 - y3)) + 0.5);
    double hnw = nw * 0.5;
    double hnh = nh * 0.5;
    double x = (double)((nw - sz.width()) / 2 + pos.x()) - (hnw + (c * -hnw - s * hnh));
    double y = (double)((nh - sz.height()) / 2 + pos.y()) - (hnh + (s * hnw - c * hnh));
    int ry = (int)(s * x + c * y);
    int rx = (int)(c * x - s * y);
    return QPoint(rx, ry);
}

/* A link in the saved form: the piece's id, "0" for none. */
void VLPUtensil::addUtensilToStringList(QStringList& list, const VLPUtensil* u)
{
    if (!u)
        list.append("0");
    else
        list.append(QString::number(u->m_iOnlyId));
}

void VLPUtensil::setOnlyId(int id)
{
    m_iOnlyId = id;
    m_strName = QString(UTENSIL_TYPE_NAME[m_type]) + QString::number(m_iOnlyId);
}

/* The links are ids until resetLinkPointer(); files of version 1.0 have no
 * second one. */
void VLPUtensil::readDataFromStringList(QStringList& list, int& n)
{
    setOnlyId(list[n++].toInt());
    m_bVisible = list[n++].toInt();
    int x = list[n++].toInt();
    int y = list[n++].toInt();
    m_rect.moveCenter(QPoint(x, y));
    m_pFirst = (VLPUtensil*)list[n++].toULong();
    if (g_strFileVersion.compare("1.0") > 0)
        m_pSecond = (VLPUtensil*)list[n++].toULong();
}

/* At first an empty rectangle at (x, y); the picture gives it its size. */
VLPUtensil::VLPUtensil(UTENSIL_TYPE type, int x, int y)
    : m_type(type)
{
    m_pImage = new QImage;
    m_bVisible = 1;
    m_rect.setRect(x + 1, y + 1, 0, 0);
    m_iOnlyId = 0;
    m_pFirst = 0;
    m_pSecond = 0;
}

VLPUtensil::~VLPUtensil()
{
    if (m_pImage) {
        delete m_pImage;
        m_pImage = 0;
    }
}

void VLPUtensil::saveDataToStringList(QStringList& list)
{
    list.append(QString::number(m_iOnlyId));
    list.append(QString::number(m_bVisible));
    QPoint c = m_rect.center();
    list.append(QString::number(c.x()));
    list.append(QString::number(c.y()));
    addUtensilToStringList(list, m_pFirst);
    if (QString(FILE_VERSION).compare("1.0") > 0)
        addUtensilToStringList(list, m_pSecond);
}

/* Loads PICS_PATH/res/<name>.bmp, else .png; white made transparent if
 * trans. */
long VLPUtensil::loadResImg(QImage& img, const QString& name, long trans)
{
    if (!img.load(PICS_PATH + "res/" + name + ".bmp")) {
        if (!img.load(PICS_PATH + "res/" + name + ".png"))
            return 0;
    }
    if (trans)
        transResImg(img, Qt::white, 0.0);
    return 1;
}
