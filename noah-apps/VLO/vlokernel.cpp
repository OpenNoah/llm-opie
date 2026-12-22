/* vlokernel.cpp -- the ray tracer (vendor TU 0x51F940..0x52CBB8, static
 * initialiser 0x522138). Functions are in the vendor's address order;
 * GCC emits the second half of the unit (from calOutputAngle3) after
 * the static initialiser.
 *
 * Uncalled vendor code kept (no caller, no dynamic symbol; names ours):
 * six empty functions, the two operator!= on the data records,
 * VLOKernel::delLine and VLOKernelLine(p1, p2, type).
 *
 * Verification: checked against the disassembly only. */

#include "vlokernel.h"
#include "vloutensil.h"
#include "vlmath.h"
#include <qpainter.h>
#include <qpen.h>
#include <stdlib.h>
#include <math.h>

/* This TU's nk2public picture directory (0x5d78a0, local, unused). */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

QList<VLOKernelImagimg> g_KernelImagingList;   /* 0x5d7880 */
static QList<VLOKernelLight> s_lights;         /* 0x5d78a4 the traced source rays */
static QList<VLOKernelLine>  s_lines;          /* 0x5d78c4 the committed surfaces */
static QList<VLOKernelLine>  s_newLines;       /* 0x5d78e4 added since the last commit */
static QList<VLOKernelLine>  s_oldLines;       /* 0x5d7904 removed since the last commit */
static double s_drawnLen;                      /* 0x5d7928 drawLight: length used up along the chain */
static KERNEL_DRAW_TYPE s_drawType;            /* 0x5d7930 the current redraw's type */

/* The direction of (dx, dy) in degrees, 0..360 (dy grows upwards). */
static inline double vloAngle(double dx, double dy)
{
    int sx = vloSign(dx);
    int sy = vloSign(dy);
    double a;
    if (sx == 0) {
        if (sy > 0)
            a = 90.0;
        else if (sy < 0)
            a = 270.0;
        else
            a = 0.0;
    } else if (sy == 0) {
        if (sx < 0)
            a = 180.0;
        else
            a = 0.0;
    } else {
        a = atan(dy / dx) * 180.0 / PI;
        if (sx < 0)
            a += 180.0;
        else if (sx > 0 && sy < 0)
            a += 360.0;
    }
    return a;
}

/* The ray's hit on its nearest surface. */
static inline VLOPoint vloHitPoint(VLOKernelLight* l)
{
    int i = s_lines.find(l->m_nearestLine);
    if (i >= 0)
        return l->m_results[i].pt;
    return VLOPoint();
}

static inline double vloHitDist(VLOKernelLight* l)
{
    int i = s_lines.find(l->m_nearestLine);
    if (i >= 0)
        return l->m_results[i].dist;
    return -1.0;
}

static inline bool vloIsBeeline(KERNEL_LINE_TYPE t)
{
    return t == KLT_REFRACT || t == KLT_REFLECT || t == KLT_IDEAL_CONVEX || t == KLT_IDEAL_CONCAVE;
}

/* Whether the direction a (degrees) lies inside the arc a1..a2. */
static inline long vloInArc(double a, double a1, double a2)
{
    int s1 = vloSign(a1 - a2);
    int s2 = vloSign(a - a1);
    int s3 = vloSign(a - a2);
    if (s1 < 0)
        return s2 > 0 && s3 < 0;
    if (s1 > 0)
        return s2 > 0 || s3 < 0;
    return 0;
}

static inline double vloNormAngle(double a)
{
    while (a < 0.0)
        a += 360.0;
    while (a >= 360.0)
        a -= 360.0;
    return a;
}

/* Where the lines of two rays cross (in screen coordinates); 0 when
 * they are parallel. */
long VLOKernel::calTwoLightCrossPointExt(const VLOKernelLight& a, const VLOKernelLight& b,
                                         VLOPoint& pt)
{
    double x, y;
    if (vloSign(a.m_slope - b.m_slope) == 0)
        return 0;
    if (vloSign(a.m_angle - 90.0) == 0 || vloSign(a.m_angle - 270.0) == 0) {
        x = a.m_start.x;
        y = -b.m_start.y + b.m_slope * (a.m_start.x - b.m_start.x);
    } else if (vloSign(b.m_angle - 90.0) == 0 || vloSign(b.m_angle - 270.0) == 0) {
        x = b.m_start.x;
        y = -a.m_start.y + a.m_slope * (b.m_start.x - a.m_start.x);
    } else {
        x = ((-b.m_start.y - -a.m_start.y)
             - (b.m_slope * b.m_start.x - a.m_slope * a.m_start.x))
            / (a.m_slope - b.m_slope);
        y = -a.m_start.y + a.m_slope * (x - a.m_start.x);
    }
    pt.x = x;
    pt.y = -y;
    return 1;
}

/* Uncalled empty functions (0x51fbd0..0x51fbe8, 0x520160, 0x520168). */
void vloKernelNop1() {}
void vloKernelNop2() {}
void vloKernelNop3() {}
void vloKernelNop4() {}

VLOKernelLightData::VLOKernelLightData(VLOUtensil* owner, int id, double ratioMul,
                                       const VLOPoint& start, double angle)
    : m_owner(owner), m_id(id), m_ratioMul(ratioMul)
{
    m_start = start;
    m_angle = vloNormAngle(angle);
    m_from = m_start;
}

/* For an ideal lens: where the line through pt parallel to the lens
 * meets the line through the lens centre parallel to this ray. */
VLOPoint VLOKernelLight::calMeetingPoint(VLOKernelLine& line, const VLOPoint& pt)
{
    const VLOKernelLineData& d = line.m_data;
    double x, y;
    double mx = (d.m_p1.x + d.m_p2.x) * 0.5;
    if (vloSign(m_angle - 90.0) == 0 || vloSign(m_angle - 270.0) == 0) {
        y = -pt.y + d.m_slope * (mx - pt.x);
        x = mx;
    } else {
        double my = -((d.m_p1.y + d.m_p2.y) * 0.5);
        if (vloSign(d.m_angle - 90.0) == 0 || vloSign(d.m_angle - 270.0) == 0) {
            y = my + m_slope * (pt.x - mx);
            x = pt.x;
        } else {
            x = ((-pt.y - d.m_slope * pt.x) - (my - mx * m_slope)) / (m_slope - d.m_slope);
            y = my + m_slope * (x - mx);
        }
    }
    return VLOPoint(x, -y);
}

/* A plane mirror: reflect unless the ray comes from behind. */
double VLOKernelLight::calOutputAngle1(VLOKernelLine& line, double a)
{
    double d = vloNormAngle(m_angle - line.m_data.m_angle);
    if (d - 180.0 <= -1e-5)
        return 180.0 - a;
    return 3600.0;
}

VLOKernelLineData::VLOKernelLineData()
    : m_type(KLT_REFRACT), m_owner(0), m_id(0), m_ratio(1.0),
      m_angle(0), m_angleMin(0), m_angleMax(0), m_slope(0), m_width(0),
      m_radius(0), m_angle1(0), m_angle2(0)
{
}

void vloKernelNop5() {}
void vloKernelNop6() {}

void VLOKernel::clearImage()
{
    g_KernelImagingList.clear();
}

bool operator==(const VLOKernelLineData& a, const VLOKernelLineData& b)
{
    if (a.m_type != b.m_type)
        return false;
    if (a.m_type == KLT_IDEAL_CONVEX || a.m_type == KLT_IDEAL_CONCAVE)
        if (vloSign(a.m_width - b.m_width) != 0)
            return false;
    if (a.m_type == KLT_REFRACT || a.m_type == KLT_REFLECT
        || a.m_type == KLT_IDEAL_CONVEX || a.m_type == KLT_IDEAL_CONCAVE) {
        if (a.m_p1 != b.m_p1)
            return false;
        if (a.m_p2 != b.m_p2)
            return false;
    } else {
        if (a.m_center != b.m_center)
            return false;
        if (vloSign(a.m_radius - b.m_radius) != 0 || vloSign(a.m_angle1 - b.m_angle1) != 0)
            return false;
        if (vloSign(a.m_angle2 - b.m_angle2) != 0)
            return false;
    }
    return a.m_owner == b.m_owner && a.m_id == b.m_id && vloSign(a.m_ratio - b.m_ratio) == 0;
}

/* Uncalled. */
bool operator!=(const VLOKernelLineData& a, const VLOKernelLineData& b)
{
    return !(a == b);
}

bool operator==(const VLOKernelLightData& a, const VLOKernelLightData& b)
{
    if (a.m_owner != b.m_owner)
        return false;
    if (a.m_id != b.m_id)
        return false;
    if (vloSign(a.m_ratioMul - b.m_ratioMul) != 0)
        return false;
    return !(a.m_start != b.m_start) && vloSign(a.m_angle - b.m_angle) == 0;
}

/* Uncalled. */
bool operator!=(const VLOKernelLightData& a, const VLOKernelLightData& b)
{
    return !(a == b);
}

/* Refraction at a medium's surface (Snell's law); total reflection
 * gives 180 - a. The ray is inside when its start is in the owner. */
double VLOKernelLight::calOutputAngle4(VLOKernelLine& line, double a)
{
    double n1, n2;
    double n = line.m_data.m_ratio * m_ratioMul;
    if (line.m_data.m_owner->containsPoint((int)m_start.x, (int)m_start.y)) {
        n1 = n;
        n2 = 1.0;
    } else {
        n1 = 1.0;
        n2 = n;
    }
    double s = sin(a * PI / 180.0);
    double r = asin(n2 == 0.0 ? 0.0 : s * n1 / n2) * 180.0 / PI;
    double d = n1 - n2;
    if (vloSign(d) < 0)
        return r;
    if (vloSign(d) > 0 && (vloSign(r - 90.0) >= 0 || vloSign(r + 90.0) <= 0))
        return 180.0 - a;
    return r;
}

VLOKernelLightData::VLOKernelLightData()
    : m_angle(0), m_owner(0), m_id(0), m_ratioMul(1.0)
{
}

VLOKernelLightData::VLOKernelLightData(VLOUtensil* owner, int id, double ratioMul,
                                       const VLOPoint& start, double angle,
                                       const VLOPoint& from)
    : m_owner(owner), m_id(id), m_ratioMul(ratioMul)
{
    m_start = start;
    m_angle = vloNormAngle(angle);
    m_from = from;
}

VLOKernelLineData::VLOKernelLineData(VLOUtensil* owner, int id, double ratio,
                                     const VLOPoint& p1, const VLOPoint& p2,
                                     KERNEL_LINE_TYPE type, double width)
    : m_type(type), m_owner(owner), m_id(id), m_ratio(ratio), m_p1(p1), m_p2(p2),
      m_angle(0), m_angleMin(0), m_angleMax(0), m_slope(0), m_width(width),
      m_radius(0), m_angle1(0), m_angle2(0)
{
}

VLOKernelLineData::VLOKernelLineData(VLOUtensil* owner, int id, double ratio,
                                     const VLOPoint& center, double radius,
                                     double angle1, double angle2, KERNEL_LINE_TYPE type)
    : m_ratio(ratio), m_angle(0), m_angleMin(0), m_angleMax(0), m_slope(0), m_width(0)
{
    m_type = type;
    m_center = center;
    m_owner = owner;
    m_radius = radius;
    m_id = id;
    m_angle1 = vloNormAngle(angle1);
    m_angle2 = vloNormAngle(angle2);
}

void VLOKernel::uninit()
{
    s_lights.clear();
    s_lines.clear();
    g_KernelImagingList.clear();
}

void VLOKernel::init()
{
    s_lights.setAutoDelete(true);
    s_lights.clear();
    s_lines.setAutoDelete(true);
    s_lines.clear();
    s_newLines.setAutoDelete(false);
    s_newLines.clear();
    s_oldLines.setAutoDelete(false);
    s_oldLines.clear();
    g_KernelImagingList.setAutoDelete(true);
    g_KernelImagingList.clear();
}

void VLOKernel::delImaging(VLOUtensil* u)
{
    for (uint i = 0; i < g_KernelImagingList.count(); i++) {
        if (g_KernelImagingList.at(i)->owner == u) {
            i--;
            g_KernelImagingList.remove();
        }
    }
}

/* Marks the owner's surfaces for removal at the next commit. */
void VLOKernel::delLines(const VLOUtensil* owner)
{
    int n = s_lines.count();
    for (int i = 0; i < n; i++) {
        VLOKernelLine* l = s_lines.at(i);
        if (l->m_data.m_owner == owner)
            s_oldLines.append(l);
    }
}

void VLOKernel::delLights(const VLOUtensil* owner)
{
    int n = s_lights.count();
    for (int i = 0; i < n; i++) {
        if (s_lights.at(i)->m_owner == owner) {
            i--;
            s_lights.remove();
            n--;
        }
    }
}

VLOKernelLine* VLOKernel::findLine(QList<VLOKernelLine>& list, const VLOKernelLineData& d)
{
    int n = list.count();
    for (int i = 0; i < n; i++) {
        VLOKernelLine* l = list.at(i);
        if (d == l->m_data)
            return l;
    }
    return 0;
}

/* Uncalled. */
void VLOKernel::delLine(const VLOKernelLineData& d)
{
    VLOKernelLine* l = findLine(s_lines, d);
    if (l)
        s_oldLines.append(l);
}

VLOKernelLight* VLOKernel::findLight(const VLOKernelLightData& d)
{
    int n = s_lights.count();
    for (int i = 0; i < n; i++) {
        VLOKernelLight* l = s_lights.at(i);
        if (d == *l)
            return l;
    }
    return 0;
}

void VLOKernel::delLight(const VLOKernelLightData& d)
{
    if (findLight(d))
        s_lights.remove();
}

VLOKernelLight::~VLOKernelLight()
{
    if (m_next)
        delete m_next;
    m_next = 0;
}

/* Drops surface i's result along the chain, up to the ray that ends on
 * line (its continuation is deleted). */
void VLOKernelLight::removeResult(int i, VLOKernelLine* line)
{
    m_results.remove(m_results.at(i));
    if (m_nearestLine == line) {
        m_nearestLine = 0;
        if (m_next)
            delete m_next;
        m_next = 0;
        return;
    }
    if (m_next)
        m_next->removeResult(i, line);
}

/* ---- emitted after the static initialiser ---- */

/* The arc mirrors: whether the ray's start lies within the arc's angular
 * range decides between reflection (180 - a) and no output (3600). */
double VLOKernelLight::calOutputAngle3(VLOKernelLine& line, double a)
{
    const VLOKernelLineData& d = line.m_data;
    double dx = m_start.x - d.m_center.x;
    double dy = m_start.y - d.m_center.y;
    if (vloSign(sqrt(dx * dx + dy * dy) - d.m_radius) > 0) {
        double ang = vloAngle(m_start.x - d.m_center.x, -(m_start.y - d.m_center.y));
        int s1 = vloSign(d.m_angle1 - d.m_angle2);
        int s2 = vloSign(ang - d.m_angle1);
        int s3 = vloSign(ang - d.m_angle2);
        if (s1 < 0) {
            if (s2 > 0 && s3 < 0)
                return 3600.0;
        } else if (s1 > 0) {
            if (s2 > 0 || s3 < 0)
                return 3600.0;
        }
    }
    return 180.0 - a;
}

double VLOKernelLight::calOutputAngle2(VLOKernelLine& line, double a)
{
    const VLOKernelLineData& d = line.m_data;
    double dx = m_start.x - d.m_center.x;
    double dy = m_start.y - d.m_center.y;
    if (vloSign(sqrt(dx * dx + dy * dy) - d.m_radius) > 0) {
        double ang = vloAngle(m_start.x - d.m_center.x, -(m_start.y - d.m_center.y));
        int s1 = vloSign(d.m_angle1 - d.m_angle2);
        int s2 = vloSign(ang - d.m_angle1);
        int s3 = vloSign(ang - d.m_angle2);
        if (s1 < 0) {
            if (s2 > 0 && s3 < 0)
                return 180.0 - a;
        } else if (s1 > 0) {
            if (s2 > 0 || s3 < 0)
                return 180.0 - a;
        }
    }
    return 3600.0;
}

/* The derived values: the direction, the two normals' directions, the
 * slope, and for the ideal lenses the drawn ends. */
void VLOKernelLineData::init()
{
    if (m_type == KLT_REFRACT || m_type == KLT_REFLECT
        || m_type == KLT_IDEAL_CONVEX || m_type == KLT_IDEAL_CONCAVE) {
        double a = vloAngle(m_p2.x - m_p1.x, -(m_p2.y - m_p1.y));
        m_angle = a;
        m_angleMin = a;
        m_angleMax = vloNormAngle(a - 180.0);
        double lo = QMIN(m_angleMin, m_angleMax);
        double hi = QMAX(m_angleMin, m_angleMax);
        m_angleMin = lo;
        m_angleMax = hi;
        if (vloSign(m_angle - 90.0) == 0 || vloSign(m_angle - 270.0) == 0)
            m_slope = 0;
        else
            m_slope = vltan(m_angle * PI / 180.0);
    }
    if (m_type == KLT_IDEAL_CONVEX || m_type == KLT_IDEAL_CONCAVE) {
        double r = (m_angle + 90.0) * (PI / 180);
        double my = (m_p1.y + m_p2.y) * 0.5;
        double mx = (m_p1.x + m_p2.x) * 0.5;
        m_e1.x = mx + m_width * cos(r);
        m_e1.y = my - m_width * sin(r);
        m_e2.x = (mx + mx) - m_e1.x;
        m_e2.y = (my + my) - m_e1.y;
    }
}

void VLOKernelLine::init()
{
    m_iHits = 0;
    m_data.init();
}

VLOKernelLine::VLOKernelLine(const VLOKernelLineData& data)
    : m_data(data)
{
    init();
}

/* Queued; becomes active at the next commit. */
void VLOKernel::addLine(const VLOKernelLineData& d)
{
    if (findLine(s_lines, d))
        return;
    if (findLine(s_newLines, d))
        return;
    s_newLines.append(new VLOKernelLine(d));
}

void VLOKernel::modifyLine(const VLOKernelLineData& from, const VLOKernelLineData& to)
{
    if (from == to)
        return;
    VLOKernelLine* l = findLine(s_lines, from);
    if (l)
        s_oldLines.append(l);
    addLine(to);
}

/* Uncalled. */
VLOKernelLine::VLOKernelLine(const VLOPoint& p1, const VLOPoint& p2, KERNEL_LINE_TYPE type)
{
    m_data.m_p1 = p1;
    m_data.m_type = type;
    m_data.m_p2 = p2;
    init();
}

/* The ideal lenses: the ray leaves towards the point where the line
 * through the hit, parallel to the lens, meets the parallel ray through
 * the centre (6: from the nearer end, 5: the farther). */
double VLOKernelLight::calOutputAngle6(VLOKernelLine& line, double a)
{
    const VLOKernelLineData& d = line.m_data;
    double d1 = sqrt((d.m_e1.x - m_start.x) * (d.m_e1.x - m_start.x)
                     + (d.m_e1.y - m_start.y) * (d.m_e1.y - m_start.y));
    double d2 = sqrt((d.m_e2.x - m_start.x) * (d.m_e2.x - m_start.x)
                     + (d.m_e2.y - m_start.y) * (d.m_e2.y - m_start.y));
    VLOPoint mp;
    if (d1 - d2 > -1e-5)
        mp = calMeetingPoint(line, d.m_e2);
    else
        mp = calMeetingPoint(line, d.m_e1);
    VLOPoint hit = vloHitPoint(this);
    return vloAngle(hit.x - mp.x, -(hit.y - mp.y)) + (a - m_angle);
}

double VLOKernelLight::calOutputAngle5(VLOKernelLine& line, double a)
{
    const VLOKernelLineData& d = line.m_data;
    double d1 = sqrt((d.m_e1.x - m_start.x) * (d.m_e1.x - m_start.x)
                     + (d.m_e1.y - m_start.y) * (d.m_e1.y - m_start.y));
    double d2 = sqrt((d.m_e2.x - m_start.x) * (d.m_e2.x - m_start.x)
                     + (d.m_e2.y - m_start.y) * (d.m_e2.y - m_start.y));
    VLOPoint mp;
    if (d1 - d2 > -1e-5)
        mp = calMeetingPoint(line, d.m_e1);
    else
        mp = calMeetingPoint(line, d.m_e2);
    VLOPoint hit = vloHitPoint(this);
    return vloAngle(mp.x - hit.x, -(mp.y - hit.y)) + (a - m_angle);
}

double VLOKernelLight::calOutputAngle(VLOKernelLine& line, double a)
{
    switch (line.m_data.m_type) {
    case KLT_REFLECT:
        return calOutputAngle1(line, a);
    case KLT_IDEAL_CONCAVE:
        return calOutputAngle6(line, a);
    case KLT_IDEAL_CONVEX:
        return calOutputAngle5(line, a);
    case KLT_ARC_MIRROR3:
        return calOutputAngle3(line, a);
    case KLT_ARC_MIRROR2:
        return calOutputAngle2(line, a);
    default:
        return calOutputAngle4(line, a);
    }
}

/* Where the ray meets a straight surface; 0 if it misses (the segment's
 * ends seen from the start must bracket the ray's direction). */
long VLOKernelLight::calBeelineCrossPoint(const VLOKernelLine& line, VLOPoint& pt)
{
    const VLOKernelLineData& d = line.m_data;
    double a1 = vloAngle(d.m_p1.x - m_start.x, -(d.m_p1.y - m_start.y));
    double a2 = vloAngle(d.m_p2.x - m_start.x, -(d.m_p2.y - m_start.y));
    double diff, lo, hi;
    if (vloSign(a1 - a2) > 0) {
        diff = a1 - a2;
        lo = a2;
        hi = a1;
    } else {
        diff = a2 - a1;
        lo = a1;
        hi = a2;
    }
    int s1 = vloSign(diff - 180.0);
    int s2 = vloSign(m_angle - lo);
    int s3 = vloSign(m_angle - hi);
    if (s1 == 0)
        return 0;
    if (s1 < 0) {
        if (s2 <= 0 || s3 >= 0)
            return 0;
    } else {
        if (s2 >= 0 && s3 <= 0)
            return 0;
    }
    double x, y;
    double dy = d.m_p1.y - d.m_p2.y;
    double dx = d.m_p2.x - d.m_p1.x;
    double y1 = -d.m_p1.y;
    if (vloSign(m_angle - 90.0) != 0 && vloSign(m_angle - 270.0) != 0) {
        if (vloSign(dx) != 0) {
            double den = dy - m_slope * dx;
            if (vloSign(den) == 0)
                return 0;
            double c1 = d.m_p1.x * dy - y1 * dx;
            double c2 = m_slope * m_start.x - -m_start.y;
            y = (m_slope * c1 - dy * c2) / den;
            x = (c1 - dx * c2) / den;
        } else {
            y = -m_start.y + m_slope * (d.m_p1.x - m_start.x);
            x = d.m_p1.x;
        }
    } else {
        y = y1 + (dy * (m_start.x - d.m_p1.x)) / dx;
        x = m_start.x;
    }
    pt.x = x;
    pt.y = -y;
    return 1;
}

/* The candidate hits on an arc, a and b: pick the one in the ray's
 * direction. Used when the ray starts inside the circle. */
static inline long vloToward(const VLOKernelLight* l, const VLOPoint& p)
{
    double a = vloAngle(p.x - l->m_start.x, -(p.y - l->m_start.y));
    return l->m_angle < a + 1.0 && l->m_angle > a - 1.0;
}

/* The ray starts outside the circle: take the nearer of the two. */
long VLOKernelLight::calBallCrossPoint3(VLOPoint& pt, const VLOPoint& a, const VLOPoint& b,
                                        long useA, long useB)
{
    if (!useA) {
        if (!useB)
            return 0;
        if (!vloToward(this, b))
            return 0;
        pt = b;
        return 1;
    }
    if (!useB) {
        if (!vloToward(this, a))
            return 0;
        pt = a;
        return 1;
    }
    if (!vloToward(this, a))
        return 0;
    double da = sqrt((a.x - m_start.x) * (a.x - m_start.x) + (a.y - m_start.y) * (a.y - m_start.y));
    double db = sqrt((b.x - m_start.x) * (b.x - m_start.x) + (b.y - m_start.y) * (b.y - m_start.y));
    if (vloSign(da - db) >= 0)
        pt = b;
    else
        pt = a;
    return 1;
}

/* The ray starts on the circle: the hit is the other point. */
long VLOKernelLight::calBallCrossPoint2(VLOPoint& pt, const VLOPoint& a, const VLOPoint& b,
                                        long useA, long useB)
{
    if (m_start == a) {
        if (!useB)
            return 0;
        if (!vloToward(this, b))
            return 0;
        pt = b;
        return 1;
    }
    if (!useA)
        return 0;
    if (!vloToward(this, a))
        return 0;
    pt = a;
    return 1;
}

/* The ray starts inside the circle. */
long VLOKernelLight::calBallCrossPoint1(VLOPoint& pt, const VLOPoint& a, const VLOPoint& b,
                                        long useA, long useB)
{
    if (useA && vloToward(this, a)) {
        pt = a;
        return 1;
    }
    if (!useB)
        return 0;
    if (!vloToward(this, b))
        return 0;
    pt = b;
    return 1;
}

/* Where the ray meets an arc: intersect its line with the circle, keep
 * the points inside the arc's range, then choose by where the ray
 * starts (inside, on, outside the circle). */
long VLOKernelLight::calBallCrossPoint(const VLOKernelLine& line, VLOPoint& pt)
{
    const VLOKernelLineData& d = line.m_data;
    double cx = d.m_center.x;
    double cy = -d.m_center.y;
    double r = d.m_radius;
    double k = m_slope;
    double dx = m_start.x - cx;
    double xa, ya, xb, yb;
    if (vloSign(m_angle - 90.0) == 0 || vloSign(m_angle - 270.0) == 0) {
        double disc = r * r - dx * dx;
        if (vloSign(disc) <= 0)
            return 0;
        double q = sqrt(disc);
        xa = dx;
        ya = q;
        xb = dx;
        yb = -q;
    } else {
        double y0 = -m_start.y - cy;
        double b = y0 - k * dx;
        double A = k * k + 1.0;
        double B = b * (k + k);
        double disc = B * B + -4.0 * A * (b * b - r * r);
        if (vloSign(disc) <= 0)
            return 0;
        double q = sqrt(disc);
        xb = (-B - q) / (A + A);
        xa = (q - B) / (A + A);
        yb = y0 + k * (xb - dx);
        ya = y0 + k * (xa - dx);
    }
    VLOPoint pa(xa + cx, -(ya + cy));
    VLOPoint pb(xb + cx, -(yb + cy));
    double angA = vloAngle(pa.x - d.m_center.x, -(pa.y - d.m_center.y));
    double angB = vloAngle(pb.x - d.m_center.x, -(pb.y - d.m_center.y));
    long inA = vloInArc(angA, d.m_angle1, d.m_angle2);
    long inB = vloInArc(angB, d.m_angle1, d.m_angle2);
    if (!inA && !inB)
        return 0;
    double dist = sqrt((m_start.x - d.m_center.x) * (m_start.x - d.m_center.x)
                       + (m_start.y - d.m_center.y) * (m_start.y - d.m_center.y));
    int s = vloSign(dist - d.m_radius);
    if (s < 0)
        return calBallCrossPoint1(pt, pa, pb, inA, inB);
    if (s > 0)
        return calBallCrossPoint3(pt, pa, pb, inA, inB);
    return calBallCrossPoint2(pt, pa, pb, inA, inB);
}

long VLOKernelLight::calCrossPoint(const VLOKernelLine& line, VLOPoint& pt)
{
    if (vloIsBeeline(line.m_data.m_type))
        return calBeelineCrossPoint(line, pt);
    return calBallCrossPoint(line, pt);
}

/* The hit on one surface. A straight surface the previous ray ended on
 * is hit at the start, at distance 0. */
VLOKernelResult VLOKernelLight::calculate(VLOKernelLine& line)
{
    VLOKernelResult r;
    r.inAngle = 3600.0;
    r.outAngle = 3600.0;
    if (vloIsBeeline(line.m_data.m_type) && m_prev && &line == m_prev->m_nearestLine) {
        r.pt = m_start;
        r.dist = 0;
    } else if (calCrossPoint(line, r.pt)) {
        r.dist = sqrt((r.pt.x - m_start.x) * (r.pt.x - m_start.x)
                      + (r.pt.y - m_start.y) * (r.pt.y - m_start.y));
    }
    return r;
}

/* Whether the rays of list meet at pt as a real image (the rays go
 * towards pt and reach it before their next surface; only behind a
 * lens), else a virtual one (bFanYan: behind a mirror). */
long VLOKernel::judgeRealAndFanYan(QList<VLOKernelLight>& list, VLOKernelLight* l,
                                   const VLOPoint& pt, long& bReal, long& bFanYan)
{
    VLOKernelLine* line = l->m_prev->m_nearestLine;
    if (vloToward(l, pt)) {
        bReal = 1;
        int t = line->m_data.m_owner->m_type;
        if (t != UT_IDEAL_CONVEX && t != UT_IDEAL_CONCAVE && t != UT_REAL_CONVEX
            && t != UT_REAL_CONCAVE)
            return 0;
        for (uint i = 0; i < list.count(); i++) {
            VLOKernelLight* li = list.at(i);
            double dist = vloHitDist(li);
            double d = sqrt((pt.x - li->m_start.x) * (pt.x - li->m_start.x)
                            + (pt.y - li->m_start.y) * (pt.y - li->m_start.y));
            if (vloSign(dist) >= 0 && vloSign(dist - d) <= 0)
                return 0;
        }
        return 1;
    }
    bReal = 0;
    bFanYan = line->m_data.m_type == KLT_REFLECT || line->m_data.m_type == KLT_ARC_MIRROR2
              || line->m_data.m_type == KLT_ARC_MIRROR3;
    return 1;
}

/* Follows the rays of a lamp or object surface by surface; wherever
 * all of them (each half, for an object) meet in one point, that is an
 * image. Stops when a ray has no continuation. */
void VLOKernel::addImaging(VLOUtensil* u)
{
    if (!u)
        return;
    UTENSIL_TYPE type = u->m_type;
    if (type != UT_DOT_LAMP_HOUSE && type != UT_LIGHT_OBJECT)
        return;
    QList<VLOKernelLight> list;
    list.clear();
    int n = s_lights.count();
    for (int i = 0; i < n; i++) {
        VLOKernelLight* l = s_lights.at(i);
        if (l->m_owner == u) {
            if (!l->m_next)
                return;
            list.append(l->m_next);
        }
    }
    if (list.count() < 2)
        return;
    QList<VLOKernelLight> next;
    VLOPoint p1, p2, pa, pb;
    long bReal = 0, bFanYan = 0;
    for (;;) {
        int cnt = list.count();
        VLOKernelLine* line = list.at(0)->m_prev->m_nearestLine;
        for (int i = 1; i < cnt; i++)
            if (list.at(i)->m_prev->m_nearestLine != line)
                return;
        if (type == UT_DOT_LAMP_HOUSE) {
            VLOKernelLight* a = list.at(0);
            if (calTwoLightCrossPointExt(*a, *list.at(1), p1)) {
                int i;
                for (i = 2; i < cnt; i++) {
                    if (!calTwoLightCrossPointExt(*a, *list.at(i), p2))
                        break;
                    if (p1 != p2)
                        break;
                }
                if (i == cnt && judgeRealAndFanYan(list, a, p1, bReal, bFanYan))
                    g_KernelImagingList.append(
                        new VLOKernelImagimg(u, p1, VLOPoint(), bReal, bFanYan));
            }
        } else {
            /* an object's rays: ids below 51 leave its top, the rest its foot */
            VLOKernelLight* la = 0;
            VLOKernelLight* lb = 0;
            long bA = 0, bB = 0;
            int i;
            for (i = 0; i < cnt; i++) {
                VLOKernelLight* l = list.at(i);
                if (l->m_id < 51) {
                    if (!la) {
                        la = l;
                    } else if (!bA) {
                        if (!calTwoLightCrossPointExt(*la, *l, pa))
                            break;
                        bA = 1;
                    } else {
                        p1 = pa;
                        if (!calTwoLightCrossPointExt(*la, *l, p2) || p1 != p2)
                            break;
                    }
                } else {
                    if (!lb) {
                        lb = l;
                    } else if (!bB) {
                        if (!calTwoLightCrossPointExt(*lb, *l, pb))
                            break;
                        bB = 1;
                    } else {
                        p1 = pb;
                        if (!calTwoLightCrossPointExt(*lb, *l, p2) || p1 != p2)
                            break;
                    }
                }
            }
            if (i == cnt && judgeRealAndFanYan(list, la, pa, bReal, bFanYan))
                g_KernelImagingList.append(new VLOKernelImagimg(u, pa, pb, bReal, bFanYan));
        }
        next.clear();
        for (int i = 0; i < cnt; i++) {
            if (!list.at(i)->m_next)
                return;
            next.append(list.at(i)->m_next);
        }
        list = next;
    }
}

void VLOKernel::updateImaging()
{
    clearImage();
    for (uint i = 0; i < g_utensilList.count(); i++) {
        VLOUtensil* u = g_utensilList.at(i);
        if (u->m_type == UT_DOT_LAMP_HOUSE || u->m_type == UT_LIGHT_OBJECT)
            addImaging(u);
    }
}

/* Draws a ray and its continuations: the segment, the direction arrow,
 * and the optional normals, prolongations and weak reflections. When
 * animating, only the root's m_dDrawLen of the chain is drawn. */
void VLOKernel::drawLight(VLOKernelLight* l, QPainter& p)
{
    double len = 0;
    bool bAnim = false;
    if (s_drawType == KDT_ANIM_STEP || s_drawType == KDT_ANIM_3) {
        len = l->m_root->m_dDrawLen - s_drawnLen;
        if (vloSign(len) <= 0)
            return;
        bAnim = true;
    }
    VLOPoint start = l->m_start;
    VLOPoint end;
    double arrowLen;
    double lineLen = 0;
    if (l->m_nearestLine) {
        end = vloHitPoint(l);
        lineLen = arrowLen = vloHitDist(l);
    } else {
        end = l->m_end;
        if (bAnim)
            lineLen = sqrt((end.x - start.x) * (end.x - start.x)
                           + (end.y - start.y) * (end.y - start.y));
        arrowLen = 50.0;
    }
    if (s_drawType == KDT_ANIM_STEP || s_drawType == KDT_ANIM_3) {
        if (vloSign(len - lineLen) < 0) {
            double r = l->m_angle * (PI / 180);
            p.drawLine((int)start.x, (int)start.y,
                       (int)(start.x + len * cos(r)), (int)(start.y - len * sin(r)));
            s_drawnLen += len;
            return;
        }
        s_drawnLen += lineLen;
    }
    p.drawLine((int)start.x, (int)start.y, (int)end.x, (int)end.y);

    QPen oldPen = p.pen();
    QPen reflectPen(oldPen);
    QPen dashPen(oldPen);
    QPen normalPen(oldPen);
    reflectPen.setWidth(1);
    reflectPen.setColor(Qt::gray);
    dashPen.setWidth(1);
    dashPen.setStyle(Qt::DotLine);
    normalPen.setWidth(1);
    normalPen.setColor(QColor((QRgb)g_iNormalColor));

    if (!l->m_prev) {
        if (g_bDrawOrigRevProlong) {
            p.setPen(dashPen);
            p.translate(l->m_from.x, l->m_from.y);
            double a = 270.0 - l->m_angle;
            p.rotate(a);
            p.drawLine(0, 0, 0, -100);
            p.rotate(-a);
            p.translate(-l->m_from.x, -l->m_from.y);
        }
    } else {
        int h = (int)(arrowLen * 0.5);
        p.translate(start.x, start.y);
        double a = 270.0 - l->m_angle;
        p.rotate(a);
        p.drawLine(0, h, -3, h - 6);
        p.drawLine(0, h, 3, h - 6);
        p.rotate(-a);
        p.translate(-start.x, -start.y);
    }

    if (l->m_next) {
        int i = s_lines.find(l->m_nearestLine);
        double in = l->m_results[i].inAngle;
        p.translate(end.x, end.y);
        if (g_bDrawNormal) {
            p.setPen(normalPen);
            double a = 270.0 - (l->m_angle - in);
            p.rotate(a);
            p.drawLine(0, -10, 0, 10);
            p.rotate(-a);
        }
        if (g_bDrawOrigProlong) {
            p.setPen(dashPen);
            double a = 270.0 - l->m_angle;
            p.rotate(a);
            p.drawLine(0, 0, 0, 100);
            p.rotate(-a);
        }
        double refl = vloNormAngle((l->m_angle - in) + (180.0 - in));
        double out = l->m_next->m_angle;
        if (refl + 1.0 < out || out < refl - 1.0) {
            /* refracted: the reflection is drawn weak */
            if (g_bDrawReflection) {
                p.setPen(reflectPen);
                double a = 270.0 - refl;
                p.rotate(a);
                p.drawLine(0, 0, 0, 40);
                p.drawLine(0, 20, -3, 14);
                p.drawLine(0, 20, 3, 14);
                p.rotate(-a);
            }
            if (g_bDrawRefractRevProlong) {
                p.setPen(dashPen);
                double a = 270.0 - l->m_next->m_angle;
                p.rotate(a);
                p.drawLine(0, 0, 0, -100);
                p.rotate(-a);
            }
        } else if (g_bDrawReflectRevProlong) {
            p.setPen(dashPen);
            double a = 270.0 - l->m_next->m_angle;
            p.rotate(a);
            p.drawLine(0, 0, 0, -100);
            p.rotate(-a);
        }
        p.translate(-end.x, -end.y);
    }
    p.setPen(oldPen);
    if (l->m_next)
        drawLight(l->m_next, p);
    else
        l->m_root->m_bDrawDone = 1;
}

void VLOKernel::redraw(QPainter& p, KERNEL_DRAW_TYPE type)
{
    s_drawType = type;
    int n = s_lights.count();
    if (type == KDT_STATIC) {
        for (int i = 0; i < n; i++) {
            VLOKernelLight* l = s_lights.at(i);
            l->m_bDrawDone = 0;
            l->m_dDrawLen = 0;
        }
        return;
    }
    QPen oldPen = p.pen();
    for (int i = 0; i < n; i++) {
        VLOKernelLight* l = s_lights.at(i);
        s_drawnLen = 0;
        if (s_drawType == KDT_ANIM_START) {
            l->m_dDrawLen = 0;
            l->m_bDrawDone = 0;
        } else if (s_drawType == KDT_ANIM_STEP && !l->m_bDrawDone) {
            l->m_dDrawLen += 50.0;
        }
        if (l->m_owner) {
            QPen pen(QColor(l->m_owner->m_lineColor), g_iLineWidth, Qt::SolidLine);
            p.setPen(pen);
            drawLight(l, p);
        }
    }
    p.setPen(oldPen);
}

/* Records the nearest surface; on first use of the hit, works out the
 * incidence angle (to the surface's normal) and the outgoing one. */
void VLOKernelLight::setNearestLine(VLOKernelLine* line, int i)
{
    m_nearestLine = line;
    if (!line)
        return;
    if (i < 0 && (i = s_lines.find(line)) < 0)
        return;
    if (vloSign(3600.0 - m_results[i].inAngle) != 0)
        return;
    double t;
    if (vloIsBeeline(line->m_data.m_type)) {
        t = line->m_data.m_angleMin;
    } else {
        int j = s_lines.find(line);
        VLOPoint& hit = m_results[j].pt;
        t = vloNormAngle(vloAngle(hit.x - line->m_data.m_center.x,
                                  -(hit.y - line->m_data.m_center.y)) + 90.0);
        double t2 = vloNormAngle(t - 180.0);
        t = QMIN(t, t2);
    }
    double d = vloNormAngle(m_angle - t);
    double in = d - (vloSign(d - 180.0) >= 0 ? 270.0 : 90.0);
    m_results[i].inAngle = in;
    m_results[i].outAngle = calOutputAngle(*line, in);
}

/* Picks the nearest hit among the results. */
void VLOKernelLight::refreshNearestNo()
{
    m_nearestLine = 0;
    int no = -1;
    double minDist = -1.0;
    int i = 0;
    for (QValueList<VLOKernelResult>::Iterator it = m_results.begin(); it != m_results.end();
         ++it, i++) {
        if ((*it).bIgnore)
            continue;
        double d = (*it).dist;
        if (vloSign(d) > 0 && (vloSign(minDist) < 0 || vloSign(d - minDist) < 0)) {
            minDist = d;
            no = i;
        }
    }
    if (no >= 0)
        setNearestLine(s_lines.at(no), no);
}

/* A new surface: add its result along the chain; a nearer hit cuts the
 * chain there. */
void VLOKernelLight::addResult(VLOKernelLine* line)
{
    if (!line)
        return;
    VLOKernelResult r = calculate(*line);
    m_results.append(r);
    if (m_nearestLine && vloSign(r.dist) > 0) {
        int i = s_lines.find(m_nearestLine);
        if (i < 0) {
            m_nearestLine = 0;
        } else if (r.dist < m_results[i].dist) {
            setNearestLine(line, -1);
        } else {
            if (m_next)
                m_next->addResult(line);
            return;
        }
        if (m_next)
            delete m_next;
        m_bChanged = 1;
        m_next = 0;
        return;
    }
    if (m_next)
        m_next->addResult(line);
}

void VLOKernelLight::init()
{
    if (vloSign(m_angle - 90.0) == 0 || vloSign(m_angle - 270.0) == 0)
        m_slope = 0;
    else
        m_slope = vltan(m_angle * PI / 180.0);
    m_nearestLine = 0;
    m_results.clear();
    m_next = 0;
    m_bChanged = 0;
    if (!m_prev) {
        m_root = this;
        m_iLevel = 0;
    } else {
        m_root = m_prev->m_root;
        m_iLevel = m_prev->m_iLevel + 1;
    }
    double r = m_angle * (PI / 180);
    m_end.x = m_start.x + cos(r) * 400.0;
    m_end.y = m_start.y - sin(r) * 400.0;
    int n = s_lines.count();
    for (int i = 0; i < n; i++)
        addResult(s_lines.at(i));
    commit();
}

VLOKernelLight::VLOKernelLight(const VLOKernelLightData& data, VLOKernelLight* prev)
    : VLOKernelLightData(data), m_prev(prev), m_dDrawLen(0), m_bDrawDone(0)
{
    init();
}

/* The continuation from the nearest hit (at most 99 deep). */
void VLOKernelLight::addNextOne()
{
    if (m_next)
        delete m_next;
    m_next = 0;
    if (m_iLevel >= 99)
        return;
    int i = s_lines.find(m_nearestLine);
    if (i < 0)
        return;
    if (vloSign(3600.0 - m_results[i].outAngle) == 0)
        return;
    VLOKernelLightData d(m_owner, m_id, m_ratioMul, m_results[i].pt,
                         m_angle - m_results[i].inAngle + m_results[i].outAngle);
    m_next = new VLOKernelLight(d, this);
}

void VLOKernelLight::commit()
{
    if (!m_nearestLine) {
        refreshNearestNo();
        if (m_nearestLine)
            m_bChanged = 1;
    }
    if (m_bChanged) {
        addNextOne();
        m_bChanged = 0;
    } else if (m_next) {
        m_next->commit();
    }
}

void VLOKernel::addLight(const VLOKernelLightData& d)
{
    if (findLight(d))
        return;
    s_lights.append(new VLOKernelLight(d, 0));
}

void VLOKernel::modifyLight(const VLOKernelLightData& from, const VLOKernelLightData& to)
{
    if (from == to)
        return;
    if (findLight(from))
        s_lights.remove();
    addLight(to);
}

/* Applies the queued surface changes to every ray, then retraces and
 * finds the images again. */
void VLOKernel::commit()
{
    int nOld = s_oldLines.count();
    int nLights = s_lights.count();
    for (int i = 0; i < nOld; i++) {
        VLOKernelLine* l = s_oldLines.at(i);
        int j = s_lines.find(l);
        if (j >= 0) {
            for (int k = 0; k < nLights; k++)
                s_lights.at(k)->removeResult(j, l);
            s_lines.remove(l);
        }
    }
    s_oldLines.clear();
    int nNew = s_newLines.count();
    for (int i = 0; i < nNew; i++) {
        VLOKernelLine* l = s_newLines.at(i);
        s_lines.append(l);
        for (int k = 0; k < nLights; k++)
            s_lights.at(k)->addResult(l);
    }
    s_newLines.clear();
    for (int k = 0; k < nLights; k++)
        s_lights.at(k)->commit();
    updateImaging();
}

bool operator==(const VLOPoint& a, const VLOPoint& b)
{
    return vloSign(a.x - b.x) == 0 && vloSign(a.y - b.y) == 0;
}

bool operator!=(const VLOPoint& a, const VLOPoint& b)
{
    return !(a == b);
}
