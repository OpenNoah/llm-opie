/* vloutensil.cpp -- VLOUtensil, the base of the bench objects (vendor TU
 * 0x4C4220..0x4C9D80). Functions are in the vendor's address order; the
 * virtuals defined in vloutensil.h come after the static initialiser.
 *
 * Seven functions of this TU have no caller anywhere in the binary (no
 * GOT slot, so no dynamic symbol); their names are ours: findUtensilById,
 * setTop, setLeft, setPosition(QPoint), rotatedPos, blendImage, orImage,
 * rotateImage, loadResImage, appendUtensilId.
 *
 * Verification: checked against the disassembly only. */

#include "vloutensil.h"
#include <qpainter.h>
#include <qpen.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

extern QString PICS_PATH;   /* vlfree.cpp */

const int CONTROL_RECT_SIDE_LEN = 9;   /* .rodata 0x569d50 */

/* This TU's nk2public picture directory (0x5d76a0, local, unused). */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLOUtensil::setPoint1(const QPoint& p)
{
    m_point1 = p;
}

void VLOUtensil::setPoint2(const QPoint& p)
{
    m_point2 = p;
}

void VLOUtensil::setPoint3(const QPoint& p)
{
    m_point3 = p;
}

void VLOUtensil::setLineWidth(int w)
{
    if (w > 0)
        m_iLineWidth = w;
}

/* A refractive index below 1 is ignored. */
void VLOUtensil::setRefRatio(double r)
{
    if (vloSign(r - 1.0) >= 0)
        m_dRefRatio = r;
}

void VLOUtensil::setAngle1(double a)
{
    m_dAngle1 = a;
}

void VLOUtensil::setAngle2(double a)
{
    m_dAngle2 = a;
}

void VLOUtensil::setSelectPart(int part)
{
    m_iSelectPart = part;
}

void VLOUtensil::attrChanged()
{
    redraw();
}

void VLOUtensil::setLineColor(const QColor& c)
{
    m_lineColor = c;
}

/* A control point's square, red when it is the selected one. */
void VLOUtensil::drawControlSquare(QPainter& p, const QPoint& c, long red, int len)
{
    QPen old(p.pen());
    if (red)
        p.setPen(Qt::red);
    QRect r(0, 0, len, len);
    r.moveCenter(c);
    p.drawRect(r);
    if (red)
        p.setPen(old);
}

/* Uncalled. */
VLOUtensil* findUtensilById(int id)
{
    for (VLOUtensil* u = g_utensilList.first(); u; u = g_utensilList.next())
        if (u->m_iOnlyId == id)
            return u;
    return 0;
}

void VLOUtensil::setPosition(int x, int y)
{
    int dx = x - m_rect.left();
    int dy = y - m_rect.top();
    m_rect.moveTopLeft(QPoint(x, y));
    m_point1 += QPoint(dx, dy);
    m_point2 += QPoint(dx, dy);
    m_point3 += QPoint(dx, dy);
    positionChanged(dx, dy);
}

/* Uncalled. */
void VLOUtensil::setTop(int y)
{
    setPosition(m_rect.left(), y);
}

/* Uncalled. */
void VLOUtensil::setLeft(int x)
{
    setPosition(x, m_rect.top());
}

QPointArray VLOUtensil::selectedPartRegion()
{
    QRect r = selectedPartRect();
    if (r.isNull())
        return QPointArray();
    return QPointArray(r);
}

/* The direction from point 1 to point 2 in degrees, 0..360,
 * counter-clockwise (screen y grows downwards). */
double VLOUtensil::getAngle() const
{
    double x1 = m_point1.x();
    double y1 = m_point1.y();
    double x2 = m_point2.x();
    double y2 = m_point2.y();
    double dx = x2 - x1;
    double dy = -(y2 - y1);
    int sx = vloSign(dx);
    int sy = vloSign(dy);
    if (sx == 0) {
        if (sy > 0)
            return 90.0;
        if (sy < 0)
            return 270.0;
        return 0.0;
    }
    if (sy == 0) {
        if (sx < 0)
            return 180.0;
        return 0.0;
    }
    double a = atan(dy / dx) * 180.0 / PI;
    if (sx < 0)
        return a + 180.0;
    if (sx > 0 && sy < 0)
        return a + 360.0;
    return a;
}

/* Moves point 2 along the current direction to the given distance. */
void VLOUtensil::setLineLen(double len)
{
    double a = getAngle() * (PI / 180);
    m_point2 = QPoint((int)(cos(a) * len + m_point1.x()),
                      (int)(m_point1.y() - len * sin(a)));
}

/* Uncalled. */
void VLOUtensil::setPosition(const QPoint& p)
{
    setPosition(p.x(), p.y());
}

double VLOUtensil::getLineLen() const
{
    return sqrt(((double)m_point2.x() - (double)m_point1.x())
                * ((double)m_point2.x() - (double)m_point1.x())
                + ((double)m_point2.y() - (double)m_point1.y())
                * ((double)m_point2.y() - (double)m_point1.y()));
}

void VLOUtensil::setRadius(double r)
{
    if (vloSign(r) > 0)
        m_dRadius = r;
}

void VLOUtensil::setFoci(double f)
{
    if (vloSign(f) > 0)
        m_dFoci = f;
}

void VLOUtensil::setRefRatioMul(double r)
{
    if (vloSign(r - 1.0) >= 0)
        m_dRefRatioMul = r;
}

/* Uncalled: where pos (in a w x h picture) lands in the picture rotated
 * by angle degrees (the bounding box of the rotation, centred). */
QPoint rotatedPos(const QSize& sz, const QPoint& pos, double angle)
{
    if (angle == 0.0)
        return pos;
    double a = angle * -PI / 180.0;
    double s = sin(a);
    double c = cos(a);
    double hw = sz.width() * 0.5;
    double hh = sz.height() * 0.5;
    double d1 = fabs((c * -hw + s * -hh) - (s * hh + c * hw));
    double d2 = fabs((c * hw + s * -hh) - (c * -hw + s * hh));
    int nw = (int)((d1 < d2 ? d2 : d1) + 0.5);
    d1 = fabs((-hw * -s + c * -hh) - (c * hh + hw * -s));
    d2 = fabs((hw * -s + c * -hh) - (-hw * -s + c * hh));
    int nh = (int)((d1 < d2 ? d2 : d1) + 0.5);
    double hnw = nw * 0.5;
    double hnh = nh * 0.5;
    double x = (double)((nw - sz.width()) / 2 + pos.x()) - (hnw + (c * -hnw - s * hnh));
    double y = (double)((nh - sz.height()) / 2 + pos.y()) - (hnh + (s * hnw - c * hnh));
    int ry = (int)(s * x + c * y);
    int rx = (int)(c * x - s * y);
    return QPoint(rx, ry);
}

QRect VLOUtensil::controlRect(const QPoint& c, int len)
{
    QRect r(0, 0, len, len);
    r.moveCenter(c);
    return r;
}

void VLOUtensil::moveBy(int dx, int dy)
{
    setPosition(m_rect.left() + dx, m_rect.top() + dy);
}

/* Turns point 2 around point 1 to the given direction (degrees). */
void VLOUtensil::setAngle(double a)
{
    double len = sqrt(((double)m_point2.x() - (double)m_point1.x())
                      * ((double)m_point2.x() - (double)m_point1.x())
                      + ((double)m_point2.y() - (double)m_point1.y())
                      * ((double)m_point2.y() - (double)m_point1.y()));
    double r = a * (PI / 180);
    m_point2 = QPoint((int)(m_point1.x() + len * cos(r)),
                      (int)(m_point1.y() - len * sin(r)));
}

/* The picture changed size: keep the horizontal centre, top at 0. */
void VLOUtensil::mainImageChanged()
{
    int w = m_pImage->width();
    int h = m_pImage->height();
    if (w % 2 == 0)
        m_rect.setRect(m_rect.center().x() - w / 2 + 1, 0, w, h);
    else
        m_rect.setRect(m_rect.center().x() - w / 2, 0, w, h);
}

/* Uncalled: draws src over dst at (x, y), mixing alpha*(dst-src)+src
 * where both are opaque; w/h <= 0 mean "all". */
void blendImage(QImage& src, QImage& dst, double alpha, int x, int y, int w, int h)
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
    int cw = dst.width() - x;
    if (sw <= cw)
        cw = sw;
    int ch = dst.height() - y;
    if (sh <= ch)
        ch = sh;
    if (w < 1 || w >= cw)
        w = cw;
    if (h > 0 && h < ch)
        ch = h;
    for (int j = 0; j < ch; j++) {
        uchar* s = src.scanLine(sy + j) + sx * 4;
        uchar* d = dst.scanLine(y + j) + x * 4;
        for (int i = 0; i < w; i++, s += 4, d += 4) {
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

/* Uncalled: ORs src into dst at (x, y). */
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
    int cw = dst.width() - x;
    if (sw <= cw)
        cw = sw;
    int ch = dst.height() - y;
    if (ch < sh)
        sh = ch;
    if (w < 1 || w >= cw)
        w = cw;
    if (h > 0 && h < sh)
        sh = h;
    for (int j = 0; j < sh; j++) {
        uchar* s = src.scanLine(sy + j) + sx * 4;
        uchar* d = dst.scanLine(y + j) + x * 4;
        for (int i = 0; i < w; i++, s += 4, d += 4) {
            d[0] |= s[0];
            d[1] |= s[1];
            d[2] |= s[2];
            d[3] |= s[3];
        }
    }
}

/* Makes the pixels of colour c transparent to the given degree (alpha
 * 0..1, clamped). */
void VLOUtensil::transResImg(QImage& img, const QColor& c, double alpha)
{
    uchar b = c.blue();
    int h = img.height();
    int w = img.width();
    uchar r = c.red();
    uchar g = c.green();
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

/* Uncalled: dst = src rotated by angle degrees (white background). */
void rotateImage(QImage& src, QImage& dst, double angle)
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
    double d1 = fabs((c * -hw + s * -hh) - (s * hh + c * hw));
    double d2 = fabs((c * hw + s * -hh) - (c * -hw + s * hh));
    int nw = (int)((d1 < d2 ? d2 : d1) + 0.5);
    d1 = fabs((-hw * -s + c * -hh) - (c * hh + hw * -s));
    d2 = fabs((hw * -s + c * -hh) - (-hw * -s + c * hh));
    int nh = (int)((d1 < d2 ? d2 : d1) + 0.5);
    double hnw = nw * 0.5;
    double hnh = nh * 0.5;
    double y0 = hnh + (s * hnw - c * hnh);
    double x0 = hnw + (c * -hnw - s * hnh);
    dst.create(nw, nh, IMG_DEPTH, 0, QImage::IgnoreEndian);
    dst.fill(0xffffff);
    for (int j = 0; j < nh; j++) {
        uint* p = (uint*)dst.scanLine(j);
        for (int i = 0; i < nw; i++, p++) {
            int sx = (int)(x0 + c * i + s * j) - (nw - w) / 2;
            if (sx < 0 || sx >= w)
                continue;
            int sy = (int)(y0 + c * j + s * -i) - (nh - h) / 2;
            if (sy < 0 || sy >= h)
                continue;
            *p = ((uint*)src.scanLine(sy))[sx];
        }
    }
}

VLOUtensil::VLOUtensil(UTENSIL_TYPE type)
    : m_type(type)
{
    m_pImage = new QImage;
    m_bVisible = 1;
    m_rect.setRect(0, 0, 320, 240);
    m_iOnlyId = 0;
    m_point1 = QPoint(0, 0);
    m_point2 = QPoint(0, 0);
    m_point3 = QPoint(0, 0);
    m_lineColor = QColor();
    m_iLineWidth = 1;
    m_iSelectPart = 0;
    m_dRefRatio = 1.3;
    m_dAngle1 = 0;
    m_dRefRatioMul = 1.0;
    m_dAngle2 = 0;
    m_dFoci = 0;
    m_dRadius = 0;
}

/* The common part of every saved object, one string per value. */
void VLOUtensil::saveDataToStringList(QStringList& list)
{
    list.append(QString::number(m_iOnlyId));
    list.append(QString::number(m_bVisible));
    list.append(QString::number(m_point1.x()));
    list.append(QString::number(m_point1.y()));
    list.append(QString::number(m_point2.x()));
    list.append(QString::number(m_point2.y()));
    list.append(QString::number(m_point3.x()));
    list.append(QString::number(m_point3.y()));
    list.append(QString::number(m_lineColor.rgb() & 0xffffff));
    list.append(QString::number(m_iLineWidth));
    list.append(QString::number(m_dRefRatio));
    list.append(QString::number(m_dRefRatioMul));
    list.append(QString::number(m_dAngle1));
    list.append(QString::number(m_dAngle2));
    list.append(QString::number(m_dFoci));
    list.append(QString::number(m_dRadius));
}

VLOUtensil::~VLOUtensil()
{
    if (m_pImage) {
        delete m_pImage;
        m_pImage = 0;
    }
}

void VLOUtensil::setOnlyId(int id)
{
    m_iOnlyId = id;
    m_strName = QString(UTENSIL_TYPE_NAME[m_type]) + QString::number(m_iOnlyId);
}

void VLOUtensil::readDataFromStringList(QStringList& list, int& n)
{
    setOnlyId(list[n++].toInt());
    m_bVisible = list[n++].toInt();
    m_point1.setX(list[n++].toInt());
    m_point1.setY(list[n++].toInt());
    m_point2.setX(list[n++].toInt());
    m_point2.setY(list[n++].toInt());
    m_point3.setX(list[n++].toInt());
    m_point3.setY(list[n++].toInt());
    m_lineColor = QColor(list[n++].toInt());
    m_iLineWidth = list[n++].toInt();
    m_dRefRatio = list[n++].toDouble();
    m_dRefRatioMul = list[n++].toDouble();
    m_dAngle1 = list[n++].toDouble();
    m_dAngle2 = list[n++].toDouble();
    m_dFoci = list[n++].toDouble();
    m_dRadius = list[n++].toDouble();
}

/* Uncalled: loads PICS_PATH/res/<name>.bmp, else .png; white made
 * transparent if trans. */
long loadResImage(QImage& img, const QString& name, long trans)
{
    if (!img.load(PICS_PATH + "res/" + name + ".bmp")) {
        if (!img.load(PICS_PATH + "res/" + name + ".png"))
            return 0;
    }
    if (trans)
        VLOUtensil::transResImg(img, Qt::white, 0.0);
    return 1;
}

/* Uncalled: a reference to another object in the saved form ("0" for
 * none). */
void VLOUtensil::appendUtensilId(QStringList& list, VLOUtensil* u)
{
    if (!u)
        list.append("0");
    else
        list.append(QString::number(u->m_iOnlyId));
}
