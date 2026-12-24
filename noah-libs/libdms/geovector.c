/* Geometry of libdms, third part: measures of polygons and circles, vectors, and complex numbers as vectors from the origin. */

#include <math.h>
#include <stdlib.h>

#include "dmsgeometry.h"

#include "dmshostinit.h"

double DetArea(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    return p1.x * p2.y - p1.y * p2.x;
}

double CalcPolygonArea(tag_CDMSPOLYGON *polygon)
{
    double s = 0;
    int i, n = polygon->count;
    tag_CDMSPOINT *p;
    if (n < 3)
        return 0;
    p = polygon->point;
    for (i = 0; i < n - 1; i++)
        s += DetArea(p[i], p[i + 1]);
    s += DetArea(p[n - 1], p[0]);
    return fabs(s) / 2;
}

/* Mean of the corners, but the last corner is left out of the sum (vendor). Every system gives that result. The original also never
 * sets the pointer to the corners and reads from address 0; other systems read the corners. */
tag_CDMSPOINT CalcCentroid(tag_CDMSPOLYGON *polygon)
{
    tag_CDMSPOINT r HOST_ZERO;
    double x = 0, y = 0;
    int i, n = polygon->count;
#ifdef __mips__
    tag_CDMSPOINT *p = NULL;
#else
    tag_CDMSPOINT *p = polygon->point;
#endif
    for (i = 0; i < n - 1; i++) {
        x += p[i].x;
        y += p[i].y;
    }
    r.x = x / n;
    r.y = y / n;
    return r;
}

double CalcCircleCircum(tag_CDMSCIRCLE *circle)
{
    if (circle->r < 1e-9)
        return 0;
    return 2 * M_PI * circle->r;
}

double CalcCircleArea(tag_CDMSCIRCLE *circle)
{
    if (circle->r < 1e-9)
        return 0;
    return M_PI * circle->r * circle->r;
}

double distance(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

double CalcPolygonCircum(tag_CDMSPOLYGON *polygon)
{
    double s = 0;
    int i, n = polygon->count;
    tag_CDMSPOINT *p;
    if (n < 3)
        return 0;
    p = polygon->point;
    for (i = 0; i < n - 1; i++)
        s += distance(p[i], p[i + 1]);
    s += distance(p[n - 1], p[0]);
    return fabs(s);
}

tag_CDMSPOINT VectorCordinate(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    tag_CDMSPOINT r HOST_ZERO;
    r.x = p2.x - p1.x;
    r.y = p2.y - p1.y;
    return r;
}

Tag_CDMSLine VectorSumFromSamePoint(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    Tag_CDMSLine r HOST_ZERO;
    r.x1 = p1.x;
    r.y1 = p1.y;
    r.x2 = p2.x + p3.x - p1.x;
    r.y2 = p2.y + p3.y - p1.y;
    r.type = 3;
    return r;
}

Tag_CDMSLine VectorDifFromSamePoint(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    Tag_CDMSLine r HOST_ZERO;
    r.x1 = p3.x;
    r.y1 = p3.y;
    r.x2 = p2.x;
    r.y2 = p2.y;
    r.type = 3;
    return r;
}

/* The vectors p1 p2 and p3 p4; the second one is moved to p1. */
Tag_CDMSLine VectorSum(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3, tag_CDMSPOINT p4)
{
    Tag_CDMSLine r HOST_ZERO;
    tag_CDMSPOINT p HOST_ZERO;
    p.x = p1.x + p4.x - p3.x;
    p.y = p1.y + p4.y - p3.y;
    r = VectorSumFromSamePoint(p1, p2, p);
    r.type = 3;
    return r;
}

Tag_CDMSLine VectorDif(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3, tag_CDMSPOINT p4)
{
    Tag_CDMSLine r HOST_ZERO;
    tag_CDMSPOINT p HOST_ZERO;
    p.x = p1.x + p4.x - p3.x;
    p.y = p1.y + p4.y - p3.y;
    r = VectorDifFromSamePoint(p1, p2, p);
    r.type = 3;
    return r;
}

Tag_CDMSLine VectorAdd(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    Tag_CDMSLine r HOST_ZERO;
    r.x1 = 0;
    r.y1 = 0;
    r.x2 = p1.x + p2.x;
    r.y2 = p1.y + p2.y;
    r.type = 3;
    return r;
}

/* p2 - p1 */
Tag_CDMSLine VectorMinus(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    Tag_CDMSLine r HOST_ZERO;
    r.x1 = 0;
    r.y1 = 0;
    r.x2 = p2.x - p1.x;
    r.y2 = p2.y - p1.y;
    r.type = 3;
    return r;
}

/* Brings an angle into 0..360. The callers below pass radians (vendor), so
 * that results are wrong only for angles of 360 radians and more. */
double _ConvertDegreeToArg(double degree)
{
    int n;
    if (degree < 0) {
        n = dmsInt(-degree / 360);
        return degree + (n * 360 + 360);
    } else {
        n = dmsInt(degree / 360);
        return degree - n * 360;
    }
}

double ConvertDegreeToArg(double degree)
{
    return _ConvertDegreeToArg(degree);
}

void _VectorLengthArg(tag_CDMSPOINT p1, tag_CDMSPOINT p2, double *length, double *arg)
{
    Tag_CDMSLine axis HOST_ZERO, v HOST_ZERO;
    tag_CDMSANGLEVALUE angle HOST_ZERO;
    axis.x1 = 0;
    axis.y1 = 0;
    axis.x2 = 1;
    axis.y2 = 0;
    v.x1 = p1.x;
    v.y1 = p1.y;
    v.x2 = p2.x;
    v.y2 = p2.y;
    *length = sqrt((p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y));
    _TwoVectorAngle(axis, v, &angle);
    *arg = angle.angle;
}

/* The n-th roots (allocated). */
tag_CDMSPOINT *Evolution(tag_CDMSPOINT p, int n)
{
    tag_CDMSPOINT *r, o HOST_ZERO;
    double length, arg, l, a;
    int i;
    o.x = 0;
    o.y = 0;
    _VectorLengthArg(o, p, &length, &arg);
    if (n == 1) {
        r = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
        r->x = p.x;
        r->y = p.y;
        return r;
    }
    l = pow_value(length, 1.0 / n);
    r = (tag_CDMSPOINT *)malloc(n * sizeof(tag_CDMSPOINT));
    for (i = 0; i < n; i++) {
        a = _ConvertDegreeToArg((2 * i * M_PI + arg) / n);
        r[i].x = l * cos(a);
        r[i].y = l * sin(a);
    }
    return r;
}

Tag_CDMSLine VectorPower(tag_CDMSPOINT p, int n)
{
    Tag_CDMSLine r HOST_ZERO;
    tag_CDMSPOINT o HOST_ZERO;
    double length, arg, a, l;
    o.x = 0;
    o.y = 0;
    _VectorLengthArg(o, p, &length, &arg);
    l = pow_value(length, n);
    a = _ConvertDegreeToArg(n * arg);
    r.x1 = 0;
    r.y1 = 0;
    r.x2 = l * cos(a);
    r.y2 = l * sin(a);
    r.type = 3;
    return r;
}

void VectorCosangle(tag_CDMSPOINT p, tag_CDMSPOINT *r)
{
    Tag_CDMSLine v HOST_ZERO, line HOST_ZERO;
    tag_CDMSPOINT o HOST_ZERO;
    double length, arg, a;
    o.x = 0;
    o.y = 0;
    _VectorLengthArg(o, p, &length, &arg);
    a = _ConvertDegreeToArg(arg);
    v.x1 = 0;
    v.y1 = 0;
    v.x2 = length * cos(a);
    v.y2 = length * sin(a);
    v.type = 3;
    line = _Coefficient(v);
    r->x = line.a / sqrt(line.a * line.a + line.b * line.b);
    r->y = line.b / sqrt(line.a * line.a + line.b * line.b);
}

Tag_CDMSLine VectorSquare(tag_CDMSPOINT p)
{
    Tag_CDMSLine r HOST_ZERO;
    tag_CDMSPOINT o HOST_ZERO;
    double length, arg, l, a;
    o.x = 0;
    o.y = 0;
    _VectorLengthArg(o, p, &length, &arg);
    l = length * length;
    a = _ConvertDegreeToArg(2 * arg);
    r.x1 = 0;
    r.y1 = 0;
    r.x2 = l * cos(a);
    r.y2 = l * sin(a);
    r.type = 3;
    return r;
}

/* *ok 0: divisor too small, the result is not set (vendor). */
Tag_CDMSLine VectorDivision(tag_CDMSPOINT p1, tag_CDMSPOINT p2, int *ok)
{
    Tag_CDMSLine r HOST_ZERO;
    tag_CDMSPOINT o HOST_ZERO;
    double length1, length2, arg1, arg2;
    o.x = 0;
    o.y = 0;
    _VectorLengthArg(o, p1, &length1, &arg1);
    _VectorLengthArg(o, p2, &length2, &arg2);
    if (length2 < 1e-9) {
        *ok = 0;
        return r;
    }
    *ok = 1;
    r.x1 = 0;
    r.y1 = 0;
    r.x2 = length1 / length2 * cos(arg1 - arg2);
    r.y2 = length1 / length2 * sin(arg1 - arg2);
    r.type = 3;
    return r;
}

Tag_CDMSLine VectorMultiply(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    Tag_CDMSLine r HOST_ZERO;
    tag_CDMSPOINT o HOST_ZERO;
    double length1, length2, arg1, arg2, l, arg;
    o.x = 0;
    o.y = 0;
    _VectorLengthArg(o, p1, &length1, &arg1);
    _VectorLengthArg(o, p2, &length2, &arg2);
    l = length1 * length2;
    arg = _ConvertDegreeToArg(arg1 + arg2);
    r.x1 = 0;
    r.y1 = 0;
    r.x2 = l * cos(arg);
    r.y2 = l * sin(arg);
    r.type = 3;
    return r;
}

double _VectorArg(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    double length, arg;
    _VectorLengthArg(p1, p2, &length, &arg);
    return arg;
}

double VectorArg(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    return _VectorArg(p1, p2);
}

double _VectorLength(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    double length, arg;
    _VectorLengthArg(p1, p2, &length, &arg);
    return length;
}

double VectorLength(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    return _VectorLength(p1, p2);
}

tag_CDMSPOINT VectorPolar(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    tag_CDMSPOINT r HOST_ZERO;
    r.x = _VectorLength(p1, p2);
    r.y = _VectorArg(p1, p2);
    return r;
}

void VectorLengthArg(tag_CDMSPOINT p1, tag_CDMSPOINT p2, double *length, double *arg)
{
    _VectorLengthArg(p1, p2, length, arg);
}
