#include "dmsgeometry.h"
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/vfs.h>
#include <unistd.h>
#endif

#include "dmshostinit.h"

/* coordinate system: origin and scale in pixels, size of the drawing area */
double DmsSysX = 144;
double DmsSysY = 105;
double DmsZoomX = 30;
double DmsZoomY = 30;
double DmsZoom = 30;
double DmsWidth = 320;
double DmsHeigth = 240;
int pointNubmer = 2;
int gScreenWidth = 320;
int gScreenHeight = 240;
/* files */
const char *TextName = "*.dms";
const char *PathName[2] = { "C:\\MyDMS", "D:\\MyDMS" };
const char *PathDirectory[2] = { "/mnt/UsrDisk/MyDMS", "/mnt/mmc/MyDMS" };

int StatValueCount = 0;
int isIntegerPoint = 0;
int ComputeAll = 0;

tag_CDMSPOINT b;                // translation vector of the conic being classified
tag_CDMSPOINT eigenvec[2];
double eigenvecX, eigenvecY;

/* Geometry part 2: lines, segments, rays and vectors, intersections, conic classification,
 * points mirrored and scaled, triangles and quadrilaterals, screen coordinates. */

/* Coefficients a, b, c of a line from its two points. */
Tag_CDMSLine _Coefficient(Tag_CDMSLine line)
{
    Tag_CDMSLine r HOST_ZERO;
    r.a = line.y1 - line.y2;
    r.b = line.x2 - line.x1;
    r.c = line.y2 * line.x1 - line.y1 * line.x2;
    r.x1 = line.x1;
    r.y1 = line.y1;
    r.x2 = line.x2;
    r.y2 = line.y2;
    r.type = line.type;
    return r;
}

/* Two points of a line given by its coefficients. */
Tag_CDMSLine LineToPoints(Tag_CDMSLine line)
{
    Tag_CDMSLine r = line;
    if (fabs(line.b) > 1e-12) {
        if (fabs(line.a) > 1e-12) {
            r.x1 = 0;
            r.y1 = -line.c / line.b;
            r.x2 = 1;
            r.y2 = -(line.a + line.c) / line.b;
        } else {
            r.x1 = 0;
            r.y1 = -line.c / line.b;
            r.x2 = 1;
            r.y2 = -line.c / line.b;
        }
    } else {
        r.x1 = -line.c / line.a;
        r.y1 = 0;
        r.x2 = -line.c / line.a;
        r.y2 = 1;
    }
    return r;
}

Tag_CDMSLine _Coefficient_two(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    Tag_CDMSLine r HOST_ZERO;
    double t3 = p1.y - p2.y;
    r.x1 = p1.x;
    r.y1 = p1.y;
    r.x2 = p2.x;
    r.y2 = p2.y;
    r.a = t3;
    r.b = p2.x - p1.x;
    r.c = p2.y * p1.x - p1.y * p2.x;
    return r;
}

/* Slope of a line; 0 also for lines parallel to the y axis. */
double _Slope(Tag_CDMSLine line)
{
    Tag_CDMSLine l = _Coefficient(line);
    if (fabs(l.b) > 1e-9)
        return -(l.a / l.b);
    return 0;
}

Tag_CDMSLine _Vector(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    Tag_CDMSLine r HOST_ZERO;
    r.x1 = 0;
    r.y1 = 0;
    r.x2 = p2.x - p1.x;
    r.y2 = p2.y - p1.y;
    r.type = 3;
    return r;
}

Tag_CDMSLine _VectorPoint(tag_CDMSPOINT p)
{
    Tag_CDMSLine r HOST_ZERO;
    r.x1 = 0;
    r.y1 = 0;
    r.x2 = p.x;
    r.y2 = p.y;
    r.type = 3;
    return r;
}

/* Vector in the direction of a line. */
Tag_CDMSLine _Direction(Tag_CDMSLine line)
{
    Tag_CDMSLine l = _Coefficient(line);
    Tag_CDMSLine r HOST_ZERO;
    r.x1 = 0;
    r.y1 = 0;
    r.x2 = l.b;
    r.y2 = -l.a;
    r.type = 3;
    return r;
}

Tag_CDMSLine _PerpendicularVector(Tag_CDMSLine line)
{
    Tag_CDMSLine l = _Coefficient(line);
    Tag_CDMSLine r HOST_ZERO;
    r.x1 = 0;
    r.y1 = 0;
    r.x2 = l.a;
    r.y2 = l.b;
    r.type = 3;
    return r;
}

Tag_CDMSLine _PerpendicularVectorPoint(tag_CDMSPOINT p)
{
    Tag_CDMSLine r HOST_ZERO;
    r.x1 = 0;
    r.y1 = 0;
    r.x2 = -p.y;
    r.y2 = p.x;
    r.type = 3;
    return r;
}

tag_CDMSPOINT _SegmentLength(tag_CDMSPOINT p, double length)
{
    tag_CDMSPOINT r HOST_ZERO;
    r.x = length + p.x;
    r.y = p.y;
    return r;
}

/* Coefficients of a line with k and d; type 4 if it is parallel to the y axis. */
Tag_CDMSLine _CoefficientLine(Tag_CDMSLine line)
{
    Tag_CDMSLine r = _Coefficient(line);
    if (fabs(r.b) > 1e-9) {
        r.k = -(r.a / r.b);
        r.d = -(r.c / r.b);
    } else {
        r.type = 4;
    }
    return r;
}

Tag_CDMSLine _CoefficientPoint_two(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    Tag_CDMSLine r = _Coefficient_two(p1, p2);
    if (fabs(r.b) > 1e-9) {
        r.k = -(r.a / r.b);
        r.d = -(r.c / r.b);
    } else {
        r.type = 4;
    }
    return r;
}

/* Perpendicular to a line through a point. For a line parallel to the y axis the second
 * point is taken from p.y instead of p.x (as in the original); the result is still right. */
Tag_CDMSLine _Perpendicular(tag_CDMSPOINT p, Tag_CDMSLine line)
{
    Tag_CDMSLine r HOST_ZERO, l2 HOST_ZERO, l HOST_ZERO;
    double y2 = 0, x2 = 0, y1 = 0, x1 = 0;
    l = _Coefficient(line);
    if (fabs(l.a) < 1e-9 && fabs(l.b) < 1e-9) {
        r.type = 4;
    } else if (fabs(l.a) < 1e-9 && fabs(l.b) > 1e-9) {
        x1 = p.x;
        y1 = 0;
        x2 = p.x;
        y2 = 1;
    } else if (fabs(l.a) > 1e-9 && fabs(l.b) < 1e-9) {
        x1 = 0;
        y1 = p.y;
        x2 = p.y + 1;
        y2 = p.y;
    } else if (fabs(l.a) > 1e-9 && fabs(l.b) > 1e-9) {
        l2 = _CoefficientLine(line);
        x1 = 0;
        y1 = p.x / l2.k + p.y - x1 / l2.k;
        x2 = y1 + 1;
        y2 = p.x / l2.k + p.y - x2 / l2.k;
    }
    r.x1 = x1;
    r.y1 = y1;
    r.x2 = x2;
    r.y2 = y2;
    r = _Coefficient(r);
    return r;
}

int _PointOn(tag_CDMSPOINT p, Tag_CDMSLine line)
{
    Tag_CDMSLine l = _Coefficient(line);
    if (fabs(l.a * p.x + l.b * p.y + l.c) < 1e-9) {
        if (fabs(l.a) < 1e-9 && fabs(l.b) < 1e-9)
            return 0;
        else
            return 1;
    }
    return 0;
}

/* Parallel to a line through a point. */
Tag_CDMSLine _Line(tag_CDMSPOINT p, Tag_CDMSLine line)
{
    Tag_CDMSLine r HOST_ZERO, l HOST_ZERO, l2 HOST_ZERO;
    double x1 = 0, y1 = 0, x2 = 0, y2 = 0;
    int on = _PointOn(p, line);
    l = _Coefficient(line);
    if (on == 1) {
        if (fabs(l.b) < 1e-9) {
            x1 = p.x;
            y1 = 0;
            x2 = p.x;
            y2 = 1;
        } else {
            l2 = _CoefficientLine(line);
            x1 = 0;
            y1 = l2.k * x1 + l2.d;
            x2 = 1;
            y2 = l2.k * x2 + l2.d;
        }
    } else if (on == 0) {
        if (!(fabs(l.a) < 1e-9 && fabs(l.b) < 1e-9)) {
            if (fabs(l.b) < 1e-9) {
                x1 = p.x;
                y1 = 0;
                x2 = p.x;
                y2 = 1;
            } else {
                l2 = _CoefficientLine(line);
                x1 = 0;
                y1 = l2.k * (x1 - p.x) + p.y;
                x2 = 1;
                y2 = l2.k * (x2 - p.x) + p.y;
            }
        }
    }
    r.x1 = x1;
    r.y1 = y1;
    r.x2 = x2;
    r.y2 = y2;
    r = _Coefficient(r);
    return r;
}

Tag_CDMSLine Coefficient(Tag_CDMSLine line)
{
    return _Coefficient(line);
}

Tag_CDMSLine Coefficient_two(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    return _Coefficient_two(p1, p2);
}

double Slope(Tag_CDMSLine line)
{
    return _Slope(line);
}

Tag_CDMSLine CoefficientLine(Tag_CDMSLine line)
{
    return _CoefficientLine(line);
}

Tag_CDMSLine CoefficientPoint_two(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    return _CoefficientPoint_two(p1, p2);
}

int PointOn(tag_CDMSPOINT p, Tag_CDMSLine line)
{
    return _PointOn(p, line);
}

/* The two points where a line leaves the screen. */
void Line_two(Tag_CDMSLine line, tag_CDMSPOINT *p1, tag_CDMSPOINT *p2)
{
    tag_CDMSPOINT p[4] HOST_ZERO;
    Tag_CDMSLine l = _Coefficient(line);
    int i, found;
    if (fabs(l.a) > 1e-6 && fabs(l.b) > 1e-6) {
        p1->x = -l.c / l.a;
        p1->y = 0;
        p2->x = -(l.b * DmsHeigth + l.c) / l.a;
        p2->y = DmsHeigth;
        p[0].x = -l.c / l.a;
        p[0].y = 0;
        p[1].x = -(l.b * DmsHeigth + l.c) / l.a;
        p[1].y = DmsHeigth;
        p[2].x = 0;
        p[2].y = -l.c / l.b;
        p[3].x = DmsWidth;
        p[3].y = -(l.a * DmsWidth + l.c) / l.b;
        found = 0;
        for (i = 0; i < 4; i++) {
            if ((p[i].x < DmsWidth && p[i].x > 0) || (p[i].y < DmsHeigth && p[i].y > 0)) {
                if (!found) {
                    *p1 = p[i];
                    found = 1;
                } else {
                    p2->x = p[i].x;
                    p2->y = p[i].y;
                    break;
                }
            }
        }
    } else if (fabs(l.a) > 1e-6) {
        p1->x = line.x1;
        p1->y = 0;
        p2->x = line.x1;
        p2->y = DmsHeigth;
    } else {
        p1->x = 0;
        p1->y = line.y1;
        p2->x = DmsWidth;
        p2->y = line.y1;
    }
}

/* The point where a ray from (x1, y1) through (x2, y2) leaves the screen. */
void Ray(Tag_CDMSLine line, tag_CDMSPOINT *p)
{
    double a, b, c;
    tag_CDMSPOINT q[4] HOST_ZERO;
    Tag_CDMSLine l = _Coefficient(line);
    a = l.a;
    b = l.b;
    c = l.c;
    double x, y;
    int i, found;
    if (fabs(a) > 1e-6 && fabs(b) > 1e-6) {
        p->x = -c / a;
        p->y = 0;
        x = -(b * DmsHeigth + c) / a;
        y = DmsHeigth;
        q[0].x = -c / a;
        q[0].y = 0;
        q[1].x = -(b * DmsHeigth + c) / a;
        q[1].y = DmsHeigth;
        q[2].x = 0;
        q[2].y = -c / b;
        q[3].x = DmsWidth;
        q[3].y = -(a * DmsWidth + c) / b;
        found = 0;
        for (i = 0; i < 4; i++) {
            if ((q[i].x < DmsWidth && q[i].x > 0) || (q[i].y < DmsHeigth && q[i].y > 0)) {
                if (found) {
                    x = q[i].x;
                    y = q[i].y;
                    break;
                } else {
                    *p = q[i];
                    found = 1;
                }
            }
        }
        if (((x - line.x1) * (line.x2 - line.x1) > 0 || (y - line.y1) * (line.y2 - line.y1) > 0)
            && ((p->x - line.x1) * (line.x2 - line.x1) > 0
                || (p->y - line.y1) * (line.y2 - line.y1) > 0)) {
            if ((x - line.x1) * (x - p->x) > 0 || (y - line.y1) * (y - p->y) > 0) {
                p->y = y;
                p->x = x;
            }
        } else if ((x - line.x1) * (line.x2 - line.x1) > 0
                   || (y - line.y1) * (line.y2 - line.y1) > 0) {
            p->x = x;
            p->y = y;
        }
    } else if (fabs(a) > 1e-6) {
        p->x = line.x1;
        p->y = 0;
        x = line.x1;
        y = DmsHeigth;
        if ((x - line.x1) * (line.x2 - line.x1) > 0 || (y - line.y1) * (line.y2 - line.y1) > 0) {
            p->x = x;
            p->y = y;
        }
    } else {
        p->x = 0;
        p->y = line.y1;
        x = DmsWidth;
        y = line.y1;
        if ((x - line.x1) * (line.x2 - line.x1) > 0 || (y - line.y1) * (line.y2 - line.y1) > 0) {
            p->x = x;
            p->y = y;
        }
    }
}

/* Segment from a point to its foot on a line. */
Tag_CDMSLine PerpendicularSegment(tag_CDMSPOINT p, Tag_CDMSLine line)
{
    Tag_CDMSLine r HOST_ZERO, l2 HOST_ZERO, l HOST_ZERO;
    l = Coefficient(line);
    if (fabs(l.a) < 1e-9 && fabs(l.b) < 1e-9) {
        r.x2 = p.x;
        r.y2 = p.y;
    } else if (fabs(l.a) < 1e-9 && fabs(l.b) > 1e-9) {
        r.x2 = p.x;
        r.y2 = line.y2;
    } else if (fabs(l.a) > 1e-9 && fabs(l.b) < 1e-9) {
        r.x2 = line.x2;
        r.y2 = p.y;
    } else if (fabs(l.a) > 1e-9 && fabs(l.b) > 1e-9) {
        l2 = CoefficientLine(line);
        if (l.b != l.a * l2.k) {
            r.x2 = (l.b * (l2.k * -p.y - p.x) - l2.k * l.c) / (l.a * l2.k - l.b);
            r.y2 = (-l.c - l.a * r.x2) / l.b;
        }
    }
    r.a = p.y - r.y2;
    r.b = r.x2 - p.x;
    r.x1 = p.x;
    r.y1 = p.y;
    r.c = p.x * r.y2 - p.y * r.x2;
    r.type = 1;
    return r;
}

Tag_CDMSLine Perpendicular(tag_CDMSPOINT p, Tag_CDMSLine line)
{
    Tag_CDMSLine r HOST_ZERO, l2 HOST_ZERO, l HOST_ZERO;
    l = _Coefficient(line);
    r.x1 = p.x;
    r.y1 = p.y;
    if (fabs(l.a) < 1e-9 && fabs(l.b) > 1e-9) {
        r.x2 = p.x;
        r.y2 = p.y + 1;
    } else if (fabs(l.a) > 1e-9 && fabs(l.b) < 1e-9) {
        r.x2 = p.x + 1;
        r.y2 = p.y;
    } else {
        l2 = _CoefficientLine(line);
        r.x2 = p.x + 1;
        r.y2 = p.y + -1 / l2.k;
    }
    r = _Coefficient(r);
    return r;
}

/* The two ends of the arrow head of a vector. */
void Linevector(Tag_CDMSLine line, tag_CDMSPOINT *p1, tag_CDMSPOINT *p2)
{
    double a, b;
    tag_CDMSPOINT q1 HOST_ZERO, q2 HOST_ZERO, p HOST_ZERO, c HOST_ZERO;
    Tag_CDMSLine l HOST_ZERO, l2 HOST_ZERO;
    l = Coefficient(line);
    a = l.a;
    b = l.b;
    c.x = line.x2;
    c.y = line.y2;
    p.x = line.x2;
    p.y = line.y2;
    if (fabs(b) < 1e-9) {
        if (a < 1e-9) {
            p.x = line.x2;
            p.y = line.y2 - 10;
        } else if (a > -1e-9) {
            p.x = line.x2;
            p.y = line.y2 + 10;
        }
    } else if (fabs(b) > 1e-9) {
        l2 = CoefficientLine(line);
        if (line.x1 - line.x2 > -1e-9) {
            p.x = line.x2 + 10 / sqrt(l2.k * l2.k + 1);
            p.y = line.y2 + l2.k * 10 / sqrt(l2.k * l2.k + 1);
        } else if (line.x1 - line.x2 < 1e-9) {
            p.x = line.x2 + -10 / sqrt(l2.k * l2.k + 1);
            p.y = line.y2 + l2.k * -10 / sqrt(l2.k * l2.k + 1);
        }
    }
    q1 = AngleSpinFormPoint(p, c, M_PI / 12);
    p1->x = q1.x;
    p1->y = q1.y;
    q2 = AngleSpinFormPoint(p, c, -M_PI / 12);
    p2->x = q2.x;
    p2->y = q2.y;
}

Tag_CDMSLine _UnitPerpendicularVector(Tag_CDMSLine line)
{
    Tag_CDMSLine l HOST_ZERO, l2 HOST_ZERO, r HOST_ZERO;
    l = _Coefficient(line);
    if (fabs(l.b) > 1e-9) {
        l2 = _CoefficientLine(line);
        if (l.a < 1e-9) {
            r.x2 = line.x1 + -1 / sqrt(l2.k * l2.k + 1);
            r.y2 = line.y1 + l2.k / sqrt(l2.k * l2.k + 1);
        } else if (l.a > -1e-9) {
            r.x2 = 1 / sqrt(l2.k * l2.k + 1) + line.x1;
            r.y2 = line.y1 - l2.k / sqrt(l2.k * l2.k + 1);
        } else if (l.b < 1e-9) {
            r.x2 = line.x1;
            r.y2 = line.y1 - 1;
        } else if (l.b > -1e-9) {
            r.x2 = line.x1;
            r.y2 = line.y1 + 1;
        }
        r.x1 = line.x1;
        r.y1 = line.y1;
    } else {
        if (!(l.a < 1e-9)) {
            if (l.a > -1e-9) {
                r.x2 = line.x1 + 1;
                r.y2 = line.y1;
            }
        } else {
            r.x2 = line.x1 - 1;
            r.y2 = line.y1;
        }
        r.x1 = line.x1;
        r.y1 = line.y1;
    }
    r.type = 4;
    return r;
}

Tag_CDMSLine _UnitVector(Tag_CDMSLine line)
{
    Tag_CDMSLine l HOST_ZERO, l2 HOST_ZERO, r HOST_ZERO;
    l = _Coefficient(line);
    if (fabs(l.b) < 1e-9) {
        if (l.a < 1e-9) {
            r.x2 = line.x1;
            r.y2 = line.y1 + 1;
        } else if (l.a > -1e-9) {
            r.x2 = line.x1;
            r.y2 = line.y1 - 1;
        }
    } else if (fabs(l.b) > 1e-9) {
        l2 = _CoefficientLine(line);
        if (l.b > -1e-9) {
            r.x2 = 1 / sqrt(l2.k * l2.k + 1) + line.x1;
            r.y2 = line.y1 + l2.k / sqrt(l2.k * l2.k + 1);
        } else if (l.b < 1e-9) {
            r.x2 = -1 / sqrt(l2.k * l2.k + 1) + line.x1;
            r.y2 = line.y1 - l2.k / sqrt(l2.k * l2.k + 1);
        }
    }
    r.x1 = line.x1;
    r.y1 = line.y1;
    r.type = 4;
    return r;
}

Tag_CDMSLine PerpendicularBisector(Tag_CDMSLine line)
{
    Tag_CDMSLine r HOST_ZERO, l2 HOST_ZERO, l HOST_ZERO;
    tag_CDMSPOINT *p, *q;
    l = Coefficient(line);
    if (fabs(l.a) < 1e-9 && fabs(l.b) < 1e-9) {
        r.x1 = line.x1;
        r.y1 = line.y1;
        r.x2 = line.x1;
        r.y2 = line.y1;
    } else if (fabs(l.a) < 1e-9 && fabs(l.b) > 1e-9) {
        r.x1 = (line.x1 + line.x2) / 2;
        r.y1 = 0;
        r.x2 = (line.x1 + line.x2) / 2;
        r.y2 = DmsHeigth;
    } else if (fabs(l.a) > 1e-9 && fabs(l.b) < 1e-9) {
        r.x1 = 0;
        r.y1 = (line.y1 + line.y2) / 2;
        r.x2 = DmsWidth;
        r.y2 = (line.y1 + line.y2) / 2;
    } else if (fabs(l.a) > 1e-9 && fabs(l.b) > 1e-9) {
        l2 = CoefficientLine(line);
        r.x1 = 0;
        r.y1 = (line.y1 + line.y2) / 2 + (line.x1 + line.x2) / (2 * l2.k);
        r.x2 = DmsWidth;
        r.y2 = (line.y1 + line.y2) / 2 + (line.x1 + line.x2) / (2 * l2.k) - DmsWidth / l2.k;
    }
    p = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
    q = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
    Line_two(r, p, q);
    r.x1 = p->x;
    r.y1 = p->y;
    r.x2 = q->x;
    r.y2 = q->y;
    free(p);
    free(q);
    r.a = r.y1 - r.y2;
    r.b = r.x2 - r.x1;
    r.c = r.x1 * r.y2 - r.y1 * r.x2;
    r.type = 0;
    return r;
}

Tag_CDMSLine PerpendicularBisector_two(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    Tag_CDMSLine r HOST_ZERO, l2 HOST_ZERO, l HOST_ZERO;
    tag_CDMSPOINT *p, *q;
    l = Coefficient_two(p1, p2);
    if (fabs(l.a) < 1e-9 && fabs(l.b) < 1e-9) {
        r.x1 = p1.x;
        r.y1 = p1.y;
        r.x2 = p1.x;
        r.y2 = p1.y;
    } else if (fabs(l.a) < 1e-9 && fabs(l.b) > 1e-9) {
        r.x1 = (p2.x + p1.x) / 2;
        r.y1 = 0;
        r.x2 = (p2.x + p1.x) / 2;
        r.y2 = DmsHeigth;
    } else if (fabs(l.a) > 1e-9 && fabs(l.b) < 1e-9) {
        r.x1 = 0;
        r.y1 = (p2.y + p1.y) / 2;
        r.x2 = DmsWidth;
        r.y2 = (p2.y + p1.y) / 2;
    } else if (fabs(l.a) > 1e-9 && fabs(l.b) > 1e-9) {
        l2 = CoefficientPoint_two(p1, p2);
        r.x1 = 0;
        r.y1 = (p2.y + p1.y) / 2 + (p2.x + p1.x) / (2 * l2.k);
        r.x2 = DmsWidth;
        r.y2 = (p2.y + p1.y) / 2 + (p2.x + p1.x) / (2 * l2.k) - DmsWidth / l2.k;
    }
    p = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
    q = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
    Line_two(r, p, q);
    r.x1 = p->x;
    r.y1 = p->y;
    r.x2 = q->x;
    r.y2 = q->y;
    free(p);
    free(q);
    r.a = r.y1 - r.y2;
    r.b = r.x2 - r.x1;
    r.c = r.x1 * r.y2 - r.y1 * r.x2;
    r.type = 0;
    return r;
}

Tag_CDMSLine Line(tag_CDMSPOINT p, Tag_CDMSLine line)
{
    Tag_CDMSLine r HOST_ZERO, l HOST_ZERO, l2 HOST_ZERO, l3 HOST_ZERO;
    tag_CDMSPOINT *q1, *q2;
    double x1, y1, x2, y2;
    int on = PointOn(p, line);
    l = Coefficient(line);
    if (on == 1) {
        if (fabs(l.b) < 1e-9) {
            r.x2 = p.x;
            r.y2 = DmsHeigth;
        } else {
            l2 = CoefficientLine(line);
            r.x2 = DmsWidth;
            r.y2 = DmsWidth * l2.k + l2.d;
        }
    } else if (on == 0) {
        if (fabs(l.a) < 1e-9 && fabs(l.b) < 1e-9) {
            r.x2 = p.x;
            r.y2 = p.y;
        } else if (fabs(l.b) < 1e-9) {
            r.x2 = p.x;
            r.y2 = DmsHeigth;
        } else {
            l3 = CoefficientLine(line);
            l2 = l3;
            r.x2 = DmsWidth;
            r.y2 = (DmsWidth - p.x) * l2.k + p.y;
        }
    }
    r.y1 = p.y;
    r.x1 = p.x;
    q1 = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
    q2 = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
    Line_two(r, q1, q2);
    r.x1 = q1->x;
    r.y1 = q1->y;
    r.x2 = q2->x;
    r.y2 = q2->y;
    y1 = l.y1;
    x1 = l.x1;
    x2 = l.x2;
    y2 = l.y2;
    free(q1);
    free(q2);
    r.a = y1 - y2;
    r.b = x2 - x1;
    r.c = y2 * x1 - y1 * x2;
    r.type = 0;
    return r;
}

void _Line_two(Tag_CDMSLine line, tag_CDMSPOINT *p1, tag_CDMSPOINT *p2)
{
    Tag_CDMSLine l HOST_ZERO, l2 HOST_ZERO;
    double w, h;
    l = _Coefficient(line);
    w = _ScreenXtoX(DmsWidth);
    h = _ScreenYtoY(DmsHeigth);
    if (fabs(l.b) < 1e-9) {
        if (fabs(l.a) > 1e-9) {
            p1->x = line.x2;
            p1->y = -h;
            p2->x = line.x2;
            p2->y = h;
        }
    } else if (fabs(l.a) < 1e-9) {
        p1->x = -w;
        p1->y = line.y2;
        p2->x = w;
        p2->y = line.y2;
    } else {
        l2 = _CoefficientLine(line);
        if (l2.k * -w + l2.d >= h && l2.k * -w + l2.d <= -h && l2.k * w + l2.d >= h && l2.k * w + l2.d <= -h) {
            p1->x = -w;
            p1->y = l2.k * -w + l2.d;
            p2->x = w;
            p2->y = l2.k * w + l2.d;
        } else if (l2.k * -w + l2.d >= h && l2.k * -w + l2.d <= -h && -1 / l2.k * h - l2.d / l2.k >= -w && -1 / l2.k * h - l2.d / l2.k <= w) {
            p1->x = -w;
            p1->y = l2.k * -w + l2.d;
            p2->x = -1 / l2.k * h - l2.d / l2.k;
            p2->y = -h;
        } else if (l2.k * -w + l2.d >= h && l2.k * -w + l2.d <= -h && 1 / l2.k * h - l2.d / l2.k >= -w && 1 / l2.k * h - l2.d / l2.k <= w) {
            p1->x = -w;
            p1->y = l2.k * -w + l2.d;
            p2->x = 1 / l2.k * h - l2.d / l2.k;
            p2->y = h;
        } else if (-1 / l2.k * h - l2.d / l2.k >= -w && -1 / l2.k * h - l2.d / l2.k <= w && l2.k * w + l2.d >= h && l2.k * w + l2.d <= -h) {
            p1->x = -1 / l2.k * h - l2.d / l2.k;
            p1->y = -h;
            p2->x = w;
            p2->y = l2.k * w + l2.d;
        } else if (-1 / l2.k * h - l2.d / l2.k >= -w && -1 / l2.k * h - l2.d / l2.k <= w && 1 / l2.k * h - l2.d / l2.k >= -w && 1 / l2.k * h - l2.d / l2.k <= w) {
            p1->x = -1 / l2.k * h - l2.d / l2.k;
            p1->y = -h;
            p2->x = 1 / l2.k * h - l2.d / l2.k;
            p2->y = h;
        } else if (l2.k * w + l2.d >= h && l2.k * w + l2.d <= -h && 1 / l2.k * h - l2.d / l2.k >= -w && 1 / l2.k * h - l2.d / l2.k <= w) {
            p1->x = w;
            p1->y = l2.k * w + l2.d;
            p2->x = 1 / l2.k * h - l2.d / l2.k;
            p2->y = h;
        }
    }
}

double _Linedistance(Tag_CDMSLine line1, Tag_CDMSLine line2)
{
    double a2, b2;
    double a1, b1;
    double y3 = line2.y1;
    double x3 = line2.x1;
    double x4 = line2.x2;
    double y4 = line2.y2;
    double x1 = line1.x1;
    double y1 = line1.y1;
    double x2 = line1.x2;
    double y2 = line1.y2;
    Tag_CDMSLine l1 HOST_ZERO, l2 HOST_ZERO;
    l1 = _Coefficient(line1);
    a1 = l1.a;
    l2 = _Coefficient(line2);
    b1 = l1.b;
    a2 = l2.a;
    b2 = l2.b;
    double d;
    if (fabs(b1) < 1e-9 && fabs(b2) < 1e-9) {
        if (fabs(a1) < 1e-9 && fabs(a2) < 1e-9)
            d = sqrt(pow(y2 - y3, 2) + pow(x2 - x3, 2));
        else
            d = sqrt(pow(x4 - x2, 2));
    } else if (fabs(a1 * b2 - b1 * a2) < 1e-9) {
        d = sqrt(pow((y2 - y1) * x4 - (x2 - x1) * y4
                        + x2 * y1 - x1 * y2, 2))
               / sqrt(pow(y2 - y1, 2) + pow(x2 - x1, 2));
    } else {
        d = 0;
    }
    return d;
}

double Linedistance(Tag_CDMSLine line1, Tag_CDMSLine line2)
{
    return _Linedistance(line1, line2);
}

double _Linelength(Tag_CDMSLine line)
{
    double y = line.y2 - line.y1;
    double x = line.x2 - line.x1;
    return sqrt(y * y + x * x);
}

double Linelength(Tag_CDMSLine line)
{
    return _Linelength(line);
}

Tag_CDMSLine ParallelSegment(tag_CDMSPOINT p, Tag_CDMSLine line)
{
    double a, b;
    Tag_CDMSLine r HOST_ZERO, l HOST_ZERO, l2 HOST_ZERO;
    double length = Linelength(line);
    l = Coefficient(line);
    a = l.a;
    b = l.b;
    if (fabs(b) < 1e-9) {
        if (a > -1e-9) {
            r.x2 = p.x;
            r.y2 = p.y - length;
        } else if (a < 1e-9) {
            r.x2 = p.x;
            r.y2 = length + p.y;
        } else {
            r.x2 = p.x;
            r.y2 = p.y;
        }
    } else if (fabs(b) > 1e-9) {
        l2 = CoefficientLine(line);
        if (b > -1e-9) {
            r.x2 = p.x + length / sqrt(l2.k * l2.k + 1);
            r.y2 = p.y + length * l2.k / sqrt(l2.k * l2.k + 1);
        } else if (b < 1e-9) {
            r.x2 = p.x - length / sqrt(l2.k * l2.k + 1);
            r.y2 = p.y - length * l2.k / sqrt(l2.k * l2.k + 1);
        }
    }
    r.a = p.y - r.y2;
    r.b = r.x2 - p.x;
    r.c = p.x * r.y2 - p.y * r.x2;
    r.x1 = p.x;
    r.y1 = p.y;
    return r;
}

double _LinePointdistance(Tag_CDMSLine line, tag_CDMSPOINT p)
{
    return sqrt(pow((line.y2 - line.y1) * p.x - (line.x2 - line.x1) * p.y + line.y1 * line.x2
                    - line.y2 * line.x1, 2))
           / sqrt(pow(line.y2 - line.y1, 2) + pow(line.x2 - line.x1, 2));
}

double LinePointdistance(Tag_CDMSLine line, tag_CDMSPOINT p)
{
    return _LinePointdistance(line, p);
}

double _PointPointdistance(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    double y = p2.y - p1.y;
    return sqrt(y * y + (p2.x - p1.x) * (p2.x - p1.x));
}

double PointPointdistance(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    return _PointPointdistance(p1, p2);
}

void PerpendicularVector(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT *r, tag_CDMSPOINT *r1,
                         tag_CDMSPOINT *r2)
{
    double y1 = p1.y;
    double x1 = p1.x;
    Tag_CDMSLine l HOST_ZERO, v HOST_ZERO;
    tag_CDMSPOINT q HOST_ZERO;
    double a, d, b;
    l = Coefficient_two(p1, p2);
    a = l.a;
    d = PointPointdistance(p1, p2);
    b = l.b;
    if (fabs(b) < 1e-9) {
        if (a > -1e-9) {
            r->x = d + x1;
            r->y = y1;
        } else if (a < 1e-9) {
            r->x = x1 - d;
            r->y = y1;
        }
    } else if (fabs(b) > 1e-9) {
        if (b > -1e-9) {
            q = AngleSpinFormPoint(p1, p2, M_PI / 2);
            r->x = q.x;
            r->y = q.y;
        } else if (b < 1e-9) {
            q = AngleSpinFormPoint(p1, p2, -M_PI / 2);
            r->x = q.x;
            r->y = q.y;
        }
    }
    v.x1 = x1;
    v.y1 = y1;
    v.x2 = r->x;
    v.y2 = r->y;
    Linevector(v, r1, r2);
}

void Parallelvector(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3, tag_CDMSPOINT *r,
                    tag_CDMSPOINT *r1, tag_CDMSPOINT *r2)
{
    Tag_CDMSLine l HOST_ZERO, v HOST_ZERO, l2 HOST_ZERO;
    double a, d, b;
    l = Coefficient_two(p1, p2);
    a = l.a;
    d = PointPointdistance(p1, p2);
    b = l.b;
    if (fabs(b) < 1e-9) {
        if (a > -1e-9) {
            r->x = p3.x;
            r->y = p3.y - d;
        } else if (a < 1e-9) {
            r->x = p3.x;
            r->y = d + p3.y;
        }
    } else if (fabs(b) > 1e-9) {
        l2 = CoefficientPoint_two(p1, p2);
        if (b > -1e-9) {
            r->x = p3.x + d / sqrt(l2.k * l2.k + 1);
            r->y = p3.y + d * l2.k / sqrt(l2.k * l2.k + 1);
        } else if (b < 1e-9) {
            r->x = p3.x - d / sqrt(l2.k * l2.k + 1);
            r->y = p3.y - d * l2.k / sqrt(l2.k * l2.k + 1);
        }
    }
    v.x1 = p3.x;
    v.y1 = p3.y;
    v.x2 = r->x;
    v.y2 = r->y;
    Linevector(v, r1, r2);
}

void RayParallelvector(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3, tag_CDMSPOINT *r,
                       tag_CDMSPOINT *r1, tag_CDMSPOINT *r2, tag_CDMSPOINT *end)
{
    Tag_CDMSLine v HOST_ZERO;
    Parallelvector(p1, p2, p3, r, r1, r2);
    v.x1 = p3.x;
    v.y1 = p3.y;
    v.x2 = r->x;
    v.y2 = r->y;
    Ray(v, end);
}

double _Segment(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    return _PointPointdistance(p1, p2);
}

double Segment(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    return _Segment(p1, p2);
}

tag_CDMSPOINT _CTwoPointMidPoint(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    tag_CDMSPOINT r HOST_ZERO;
    r.x = (p1.x + p2.x) / 2;
    r.y = (p1.y + p2.y) / 2;
    return r;
}

tag_CDMSPOINT CTwoPointMidPoint(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    return _CTwoPointMidPoint(p1, p2);
}

tag_CDMSPOINT CSegmentMidPoint(Tag_CDMSLine line)
{
    double x1 = line.x1;
    double y1 = line.y1;
    double x2 = line.x2;
    double y2 = line.y2;
    tag_CDMSPOINT r HOST_ZERO;
    r.x = (x2 + x1) / 2;
    r.y = (y2 + y1) / 2;
    return r;
}

int _CompareTwoPoint(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    return fabs(p1.x - p2.x) < 1e-7 && fabs(p1.y - p2.y) < 1e-7;
}

int CompareTwoPoint(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    return _CompareTwoPoint(p1, p2);
}

int _CompareTwoDoubleData(double a, double b)
{
    if (a - b >= 1e-7)
        return 1;
    else if (b - a >= 1e-7)
        return -1;
    else
        return 0;
}

int CompareTwoDoubleData(double a, double b)
{
    return _CompareTwoDoubleData(a, b);
}

int _PointOnLine(tag_CDMSPOINT p, Tag_CDMSLine line)
{
    double x1 = line.x1;
    double x2 = line.x2;
    double y1 = line.y1;
    double y2 = line.y2;
    if (fabs(line.a * x1 + y1 * line.b + line.c) < 1e-9
        && fabs(x2 * line.a + y2 * line.b + line.c) < 1e-9
        && fabs(line.a * p.x + line.b * p.y + line.c) < 1e-9) {
        if (fabs(y2 * x1 - x1 * p.y + x2 * p.y - y1 * x2
                 + y1 * p.x - y2 * p.x) < 1e-9) {
            if (line.type == 1 || line.type == 3) {
                if (abs(dmsInt(x1 - x2)) < 1e-9) {
                    if (y1 < p.y && p.y < y2)
                        return 1;
                } else {
                    if (x1 < p.x && p.x < x2)
                        return 1;
                }
            } else if (line.type == 0) {
                return 1;
            }
        }
        return 0;
    }
    return 1;
}

int PointOnLine(tag_CDMSPOINT p, Tag_CDMSLine line)
{
    return _PointOnLine(p, line);
}

int isContinuous(void)
{
    return 0;
}

int _isZero(double x)
{
    return fabs(x) < 1e-9;
}

void intersectingLines(double *mu, Tag_CDMSLine *lines)
{
    double temp1, temp2, nx, ny;
    int i;
    temp1 = eigenvec[0].x * mu[0];
    temp2 = eigenvec[0].y * mu[0];
    nx = eigenvec[1].x - temp1;
    ny = eigenvec[1].y - temp2;
    // take line with smallest change of direction. The callers have not set the lines the first time:
    // the vendor's order of the points depends on the stack, on a host the old directions are 0
    if (fabs(nx * lines[0].a + ny * lines[0].b) < fabs(nx * lines[1].a + ny * lines[1].b))
        i = 1;
    else
        i = 0;
    lines[i].a = nx;
    lines[i].b = ny;
    lines[i].c = -(nx * b.x + ny * b.y);
    nx = eigenvec[1].x + temp1;
    ny = eigenvec[1].y + temp2;
    i = 1 - i;
    lines[i].a = nx;
    lines[i].b = ny;
    lines[i].c = -(nx * b.x + ny * b.y);
}

void doubleLine(Tag_CDMSLine *lines)
{
    double nx = -eigenvec[0].y;
    double ny = eigenvec[0].x;
    lines[0].a = nx;
    lines[0].b = ny;
    lines[0].c = -(nx * b.x + ny * b.y);
    lines[1].a = lines[0].a;
    lines[1].b = lines[0].b;
    lines[1].c = lines[0].c;
}

void parallelLines(double *mu, Tag_CDMSLine *lines)
{
    double nx, ny, temp1, temp2;
    nx = -eigenvec[0].y;
    ny = eigenvec[0].x;
    temp1 = nx * b.x + ny * b.y;
    lines[0].a = nx;
    lines[0].b = ny;
    lines[1].a = nx;
    lines[1].b = ny;
    temp2 = mu[0] - temp1;
    if (fabs(lines[0].c - temp2) < fabs(lines[1].c - temp2)) {
        lines[0].c = temp2;
        lines[1].c = -temp1 - mu[0];
    } else {
        lines[0].c = -temp1 - mu[0];
        lines[1].c = temp2;
    }
}

int ccccheckDefined(double *a)
{
    double max = 0, k;
    int i, zero = 1;
    for (i = 0; i < 6; i++) {
        k = fabs(a[i]);
        zero = zero > 0 && k < 1e-5;
        max = max > k ? max : k;        // a NaN becomes the maximum
    }
    if (zero)
        return 0;
    if (max > 10000) {
        k = 0.1;
        while (max * k > 10000)
            k /= 10;
        for (i = 0; i < 6; i++)
            a[i] *= k;
    } else if (max < 0.01) {
        k = 10;
        while (max * k < 0.01)
            k *= 10;
        for (i = 0; i < 6; i++)
            a[i] *= k;
    }
    return 1;
}

Tag_CDMSLine _GetLineTwoPoints(Tag_CDMSLine line)
{
    Tag_CDMSLine r = line;
    if (fabs(line.a) < 1e-10) {
        r.x1 = 0;
        r.y1 = -line.c / line.b;
        r.x2 = 1;
        r.y2 = -line.c / line.b;
    } else {
        r.y1 = 0;
        r.x1 = (-line.c - line.b * r.y1) / line.a;
        r.y2 = 1;
        r.x2 = (-line.c - line.b * r.y2) / line.a;
    }
    return r;
}

tag_CDMSPOINT *_IntersectLines(Tag_CDMSLine line1, Tag_CDMSLine line2, int *n)
{
    tag_CDMSPOINT *r;
    double x1 = line1.x1, y1 = line1.y1, x2 = line1.x2, y2 = line1.y2;
    double x3 = line2.x1, y3 = line2.y1, x4 = line2.x2, y4 = line2.y2;
    double s1, s2, d;
    *n = 2;
    s1 = y2 * x1 - y3 * x1 + y3 * x2 - y1 * x2 + x3 * y1 - y2 * x3;
    s2 = y2 * x1 - y4 * x1 + y4 * x2 - y1 * x2 + x4 * y1 - y2 * x4;
    if (fabs(s1) < 1e-9 && fabs(s2) < 1e-9) {
        *n = 1;
        return 0;
    } else {
        if (fabs(s1 - s2) < 1e-9) {
            *n = 0;
            return 0;
        }
        if (fabs(s1) < 1e-9) {
            r = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
            r->x = x3;
            r->y = y3;
            return r;
        }
        if (fabs(s2) < 1e-9) {
            r = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
            r->y = y4;
            r->x = x4;
            return r;
        }
        r = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
        d = x4 * y1 - y1 * x3 + y2 * x3 - y2 * x4 + y3 * x1 - y3 * x2 - y4 * x1 + y4 * x2;
        r->x = -(y1 * x2 * x3 - y1 * x2 * x4 + y2 * x1 * x4 - x4 * x1 * y3 + x3 * x1 * y4 + x4 * x2 * y3
                 - x3 * x2 * y4 - y2 * x1 * x3) / d;
        r->y = (x4 * y1 * y3 + y2 * x3 * y4 - y2 * x4 * y3 + y3 * x1 * y2 - y3 * x2 * y1 - y4 * x1 * y2
                - x3 * y1 * y4 + y4 * x2 * y1) / d;
        return r;
    }
}

tag_CDMSPOINT *IntersectLines(Tag_CDMSLine line1, Tag_CDMSLine line2, int *n)
{
    return _IntersectLines(line1, line2, n);
}

tag_CDMSPOINT *CSegmentRatioPoint(Tag_CDMSLine line, double ratio)
{
    tag_CDMSPOINT *r;
    double x1 = line.x1;
    double x2 = line.x2;
    double y1 = line.y1;
    if (_CompareTwoDoubleData(ratio, -1) == 0)
        return 0;
    r = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
    if (r == 0)
        return 0;
    r->x = (ratio * x2 + x1) / (ratio + 1);
    r->y = (ratio * line.y2 + y1) / (1 + ratio);
    return r;
}

tag_CDMSPOINT *_CTwoPointRatioPoint(tag_CDMSPOINT p1, tag_CDMSPOINT p2, double ratio)
{
    tag_CDMSPOINT *r;
    if (fabs(ratio + 1) < 1e-12)
        return 0;
    r = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
    if (r == 0)
        return 0;
    r->x = (ratio * p2.x + p1.x) / (ratio + 1);
    r->y = (ratio * p2.y + p1.y) / (ratio + 1);
    return r;
}

tag_CDMSPOINT *CTwoPointRatioPoint(tag_CDMSPOINT p1, tag_CDMSPOINT p2, double ratio)
{
    return _CTwoPointRatioPoint(p1, p2, ratio);
}

int compositor(tag_CDMSPOINT *p, int n)
{
    double *angle = (double *)malloc(n * sizeof(double));
    tag_CDMSPOINT q[2] HOST_ZERO, c HOST_ZERO, t HOST_ZERO;
    Tag_CDMSLine line HOST_ZERO;
    double x, y, a;
    int i, j, k;
    if (n < 3)
        return 1;       /* angle is not freed here and below (vendor) */
    j = 0;
    for (i = 0; i < n; i++) {
        if (j < 2) {
            if (p[i].x != 0 || p[i].y != 0) {
                q[j] = p[i];
                j++;
            }
        }
    }
    line = _Coefficient_two(q[0], q[1]);
    for (i = 0; i < n; i++)
        if (fabs(line.a * p[i].x + line.b * p[i].y + line.c) > 1e-9)
            break;
    if (i == n)
        return 1;
    x = 0;
    y = 0;
    for (i = 0; i < n; i++) {
        x += p[i].x;
        y += p[i].y;
    }
    c.x = x / n;
    c.y = y / n;
    for (i = 0; i < n; i++)
        angle[i] = _VectorArg(c, p[i]);
    for (i = 0; i < n - 1; i++) {
        k = i;
        for (j = i + 1; j < n; j++)
            if (angle[j] < angle[k])
                k = j;
        a = angle[i];
        angle[i] = angle[k];
        angle[k] = a;
        t = p[i];
        p[i] = p[k];
        p[k] = t;
    }
    free(angle);
    return 0;
}

int rooty(tag_CDMSCONIC conic, double x, double *y)
{
    double a0 = conic.a[0], a1 = conic.a[1], a2 = conic.a[2];
    double a3 = conic.a[3], a4 = conic.a[4], a5 = conic.a[5];
    double b = 2 * x * a3 + 2 * a5;
    double d;
    if (fabs(a1) > 1e-9) {
        d = 4 * x * x * a3 * a3 + 8 * x * a3 * a5 + 4 * a5 * a5 - 4 * a0 * a1 * x * x - 4 * a1 * a2
            - 8 * a1 * a4 * x;
        if (d > -1e-9) {
            y[0] = -0.5 * (b - sqrt(fabs(d))) / a1;
            y[1] = -0.5 * (b + sqrt(fabs(d))) / a1;
            return 2;
        }
        return 0;
    }
    if (fabs(b) > 1e-9) {
        y[0] = -(a0 * x * x + a2 + 2 * x * a4) / b;
        return 1;
    }
    return 0;
}

int _PointOnConic(tag_CDMSPOINT p, tag_CDMSCONIC conic)
{
    // a conic that is a line: its end points stay unset, _PointOnLine() reads them. The vendor's
    // answer depends on the stack there, on a host they are 0
    Tag_CDMSLine line HOST_ZERO;
    double *r = (double *)malloc(2 * sizeof(double));
    double temp;
    int i, n, on;
    if (conic.a[0] == 0 && conic.a[1] == 0 && conic.a[3] == 0) {
        line.type = 0;
        line.a = conic.a[4];
        line.b = conic.a[5];
        line.c = conic.a[2];
        on = _PointOnLine(p, line);
    } else {
        n = rooty(conic, p.x, r);
        if (n != 0) {
            for (i = 0; i < n; i++) {
                if (fabs(p.y - r[i]) < 0.2) {
                    on = 1;
                    break;
                } else {
                    on = 0;
                }
            }
        } else {
            on = 0;
        }
    }
    if (on == 1) {
        free(r);
        return 1;
    }
    // the same with x and y exchanged
    temp = conic.a[0];
    conic.a[0] = conic.a[1];
    conic.a[1] = temp;
    temp = conic.a[4];
    conic.a[4] = conic.a[5];
    conic.a[5] = temp;
    temp = p.x;
    p.x = p.y;
    p.y = temp;
    if (conic.a[0] != 0 || conic.a[1] != 0 || conic.a[3] != 0) {
        n = rooty(conic, p.x, r);
        if (n != 0) {
            for (i = 0; i < n; i++) {
                if (fabs(p.y - r[i]) < 0.2) {
                    on = 1;
                    break;
                } else {
                    on = 0;
                }
            }
        } else {
            on = 0;
        }
    } else {
        line.type = 0;
        line.a = conic.a[4];
        line.b = conic.a[5];
        line.c = conic.a[2];
        on = _PointOnLine(p, line);
    }
    free(r);
    return on;
}

int PointOnConic(tag_CDMSPOINT p, tag_CDMSCONIC conic)
{
    return _PointOnConic(p, conic);
}

double length(double x, double y)
{
    return sqrt(x * x + y * y);
}

void setEigenvectors(void)
{
    double len = length(eigenvecX, eigenvecY);
    if (len != 1) {
        eigenvecX = eigenvecX / len;
        eigenvecY = eigenvecY / len;
    }
    if (isContinuous()) {
        if (eigenvec[0].x * eigenvecX < -eigenvec[0].y * eigenvecY) {
            eigenvec[0].x = -eigenvecX;
            eigenvec[0].y = -eigenvecY;
        } else {
            eigenvec[0].x = eigenvecX;
            eigenvec[0].y = eigenvecY;
        }
        if (eigenvec[1].y * eigenvecX < eigenvec[1].x * eigenvecY) {
            eigenvec[1].x = eigenvecY;
            eigenvec[1].y = -eigenvecX;
        } else {
            eigenvec[1].x = -eigenvecY;
            eigenvec[1].y = eigenvecX;
        }
    } else {
        eigenvec[0].x = eigenvecX;
        eigenvec[0].y = eigenvecY;
        eigenvec[1].x = -eigenvecY;
        eigenvec[1].y = eigenvecX;
    }
}

int handleSzero(double *matrix, Tag_CDMSLine *lines)
{
    if (_isZero(matrix[4])) {
        if (_isZero(matrix[5]))
            return 0;
        b.x = 0;
        b.y = -matrix[2] / (2 * matrix[5]);
    } else {
        b.x = -matrix[2] / (2 * matrix[4]);
        b.y = 0;
    }
    eigenvecX = matrix[5];
    eigenvecY = -matrix[4];
    setEigenvectors();
    doubleLine(lines);
    return 1;
}

int classifyParabolicConic(double *matrix, Tag_CDMSLine *lines)
{
    double len, lambda, x, y, temp, mu[2];
    if (_isZero(matrix[3])) {
        if (_isZero(matrix[0])) {
            if (_isZero(matrix[1]))
                return handleSzero(matrix, lines);
            lambda = matrix[1];
            eigenvecX = 1;
            eigenvecY = 0;
            x = matrix[4];
            y = matrix[5];
        } else {
            lambda = matrix[0];
            eigenvecX = 0;
            eigenvecY = 1;
            x = matrix[5];
            y = -matrix[4];
        }
    } else {
        lambda = matrix[1] + matrix[0];
        len = length(matrix[3], matrix[0]);
        eigenvecX = matrix[3] / len;
        eigenvecY = -matrix[0] / len;
        x = eigenvecX * matrix[4] + eigenvecY * matrix[5];
        y = eigenvecX * matrix[5] - eigenvecY * matrix[4];
    }
    if (_isZero(x)) {
        setEigenvectors();
        temp = y / lambda;
        b.x = eigenvecY * temp;
        b.y = -temp * eigenvecX;
        mu[0] = -temp * temp + matrix[2] / lambda;
        if (_isZero(mu[0])) {
            doubleLine(lines);
            return 1;
        } else if (mu[0] < 1e-9) {
            mu[0] = sqrt(-mu[0]);
            parallelLines(mu, lines);
            return 1;
        }
    }
    return 0;
}

void setParabolicEigenvectors(void)
{
    double len = length(eigenvecX, eigenvecY);
    if (len != 1) {
        eigenvecX = eigenvecX / len;
        eigenvecY = eigenvecY / len;
    }
    eigenvec[0].x = eigenvecX;
    eigenvec[0].y = eigenvecY;
    if (isContinuous()) {
        if (eigenvec[1].y * eigenvecX < eigenvec[1].x * eigenvecY) {
            eigenvec[1].x = eigenvecY;
            eigenvec[1].y = -eigenvecX;
        } else {
            eigenvec[1].x = -eigenvecY;
            eigenvec[1].y = eigenvecX;
        }
    } else {
        eigenvec[1].x = -eigenvecY;
        eigenvec[1].y = eigenvecX;
    }
}

int _solveQuadratic(double a, double b, double c, double *r)
{
    double d, q;
    int n = 0;
    if (fabs(a) < 1e-12) {
        if (fabs(b) < 1e-12)
            return -1;
        if (r == 0)
            r[n++] = -c / b;    // as in the original
        r[n++] = -c / b;
        return n;
    }
    d = b * b - 4 * a * c;
    if (fabs(d) < 1e-12) {
        r[1] = r[0] = -b / (2 * a);
        return 2;
    }
    if (d < 0)
        return 0;
    d = sqrt(d);
    if (b < 0)
        d = -d;
    q = (b + d) / -2;
    r[0] = q / a;
    r[1] = c / q;
    return 2;
}

int classifyMidpointConic(double *matrix, Tag_CDMSLine *lines)
{
    double mu[2], eigenval[3], detS, beta;
    detS = matrix[0] * matrix[1] - matrix[3] * matrix[3];
    if (_isZero(matrix[3])) {
        eigenval[0] = matrix[0];
        eigenval[1] = matrix[1];
        eigenvecX = 1;
        eigenvecY = 0;
    } else {
        eigenval[0] = detS;
        eigenval[1] = -(matrix[0] + matrix[1]);
        eigenval[2] = 1;
        _solveQuadratic(eigenval[2], eigenval[1], eigenval[0], eigenval);
        eigenvecX = matrix[3];
        eigenvecY = eigenval[0] - matrix[0];
    }
    b.x = (matrix[3] * matrix[5] - matrix[1] * matrix[4]) / detS;
    b.y = (matrix[3] * matrix[4] - matrix[0] * matrix[5]) / detS;
    beta = b.x * matrix[4] + b.y * matrix[5] + matrix[2];
    if (fabs(beta) < 1e8) {
        setEigenvectors();
        mu[0] = eigenval[0] / eigenval[1];
        if (!_isZero(mu[0])) {
            if (mu[0] < 0) {
                mu[0] = sqrt(-mu[0]);
                intersectingLines(mu, lines);
                return 1;
            }
            return 0;
        }
        mu[0] = 0;
        intersectingLines(mu, lines);
        return 1;
    }
    return 0;
}

int _classifyConic(double *matrix, Tag_CDMSLine *lines)
{
    double a0 = matrix[0];
    double a1 = matrix[1];
    double a3 = matrix[3];
    double detS;
    if (ccccheckDefined(matrix) == 0)
        return 0;
    detS = a0 * a1 - a3 * a3;
    if (fabs(detS) < 1e-9)
        return classifyParabolicConic(matrix, lines);
    else
        return classifyMidpointConic(matrix, lines);
}

tag_CDMSPOINT *_IntersectCircles(tag_CDMSCIRCLE c1, tag_CDMSCIRCLE c2)
{
    tag_CDMSPOINT *p;
    double x1 = c1.center.x, y1 = c1.center.y, r1 = c1.r;
    double y2 = c2.center.y, x2 = c2.center.x, r2 = c2.r;
    double a, b, c, d, e, u, v;
    int n = -1;
    if (r1 > 1e-12 && r2 > 1e-12) {
        a = -8 * x1 * x2 - 8 * y2 * y1 + 4 * y2 * y2 + 4 * y1 * y1 + 4 * x2 * x2 + 4 * x1 * x1;
        b = -4 * y2 * r1 * r1 - 4 * x2 * x2 * y1 + 4 * r1 * r1 * y1 - 4 * x2 * x2 * y2 - 4 * x1 * x1 * y1
            + 4 * y2 * y2 * y1 + 8 * x1 * x2 * y2 + 8 * x1 * x2 * y1 - 4 * r2 * r2 * y1 - 4 * y2 * x1 * x1
            + 4 * y2 * y1 * y1 + 4 * r2 * r2 * y2 - 4 * y2 * y2 * y2 - 4 * y1 * y1 * y1;
        c = 4 * x1 * x2 * r2 * r2 - 4 * x1 * x2 * y2 * y2 + 4 * x1 * x2 * r1 * r1 - 2 * r1 * r1 * x1 * x1
            - 2 * r1 * r1 * y1 * y1 - 4 * x1 * x2 * y1 * y1 + 2 * x2 * x2 * y2 * y2 + 2 * x2 * x2 * y1 * y1
            + 6 * x2 * x2 * x1 * x1 - 2 * y2 * y2 * y1 * y1 + 2 * y2 * y2 * x1 * x1 + 2 * y1 * y1 * x1 * x1
            + x2 * x2 * x2 * x2 + y2 * y2 * y2 * y2 + y1 * y1 * y1 * y1 + x1 * x1 * x1 * x1 + r1 * r1 * r1 * r1
            + r2 * r2 * r2 * r2 - 4 * x1 * x2 * x2 * x2 - 4 * x1 * x1 * x1 * x2 - 2 * r2 * r2 * y2 * y2
            + 2 * r2 * r2 * y1 * y1 - 2 * r2 * r2 * r1 * r1 - 2 * r2 * r2 * x1 * x1 - 2 * x2 * x2 * r1 * r1
            + 2 * y2 * y2 * r1 * r1 - 2 * r2 * r2 * x2 * x2;
        d = b * b - 4 * a * c;
        if (d / (a * a) >= -1e-10) {
            if (fabs(d / (a * a)) < 1e-10)
                d = 0;
            d = sqrt(d);
            if (fabs(a) > 1e-12) {
                p = (tag_CDMSPOINT *)malloc(2 * sizeof(tag_CDMSPOINT));
                e = 2 * a;
                p[0].y = -b / e + d / e;
                p[1].y = -b / e - d / e;
            } else if (fabs(b) > 1e-12) {
                p = (tag_CDMSPOINT *)malloc(2 * sizeof(tag_CDMSPOINT));
                p[0].y = -c / b;
                p[1].y = -c / b;
            } else {
                return 0;
            }
            d = r1 * r1 - (p[0].y - y1) * (p[0].y - y1);
            if (d < 0 && d > -1e-12)
                d = 0;
            if (d >= 0) {
                u = x1 + sqrt(d);
                v = x1 - sqrt(d);
                n++;
                if (fabs((u - x2) * (u - x2) + (p[0].y - y2) * (p[0].y - y2) - r2 * r2) < 1e-9)
                    p[n].x = u;
                else
                    p[n].x = v;
            }
            d = r1 * r1 - (p[1].y - y1) * (p[1].y - y1);
            if (d < 0 && d > -1e-12)
                d = 0;
            if (d >= 0) {
                u = x1 - sqrt(d);
                v = x1 + sqrt(d);
                n++;
                if (fabs((u - x2) * (u - x2) + (p[1].y - y2) * (p[1].y - y2) - r2 * r2) < 1e-9)
                    p[n].x = u;
                else
                    p[n].x = v;
            }
            if (n == -1) {
                free(p);
                return 0;
            }
            return p;
        }
    }
    return 0;
}

tag_CDMSPOINT *IntersectCircles(tag_CDMSCIRCLE c1, tag_CDMSCIRCLE c2)
{
    return _IntersectCircles(c1, c2);
}

tag_CDMSPOINT *_IntersectLineCircle(Tag_CDMSLine line, tag_CDMSCIRCLE circle)
{
    tag_CDMSPOINT *p;
    double a1 = line.a, b1 = line.b, c1 = line.c;
    double x = circle.center.x, y = circle.center.y, r = circle.r;
    double a, b, c, d, e;
    if (r > 1e-12) {
        if (fabs(a1) > 1e-12) {
            b = 2 * x * a1 * b1 - 2 * y * a1 * a1 + 2 * b1 * c1;
            a = b1 * b1 + a1 * a1;
            c = 2 * x * a1 * c1 + x * x * a1 * a1 + c1 * c1 + y * y * a1 * a1 - a1 * a1 * fabs(r) * fabs(r);
            d = b * b - 4 * a * c;
            if (d / (a * a) >= -1e-10) {
                if (fabs(d / (a * a)) < 1e-10)
                    d = 0;
                d = sqrt(d);
                if (fabs(a) > 1e-12) {
                    e = 2 * a;
                    b = -b / e;
                    d = d / e;
                    p = (tag_CDMSPOINT *)malloc(2 * sizeof(tag_CDMSPOINT));
                    p[0].y = b + d;
                    p[1].y = b - d;
                    p[0].x = -(b1 * p[0].y + c1) / a1;
                    p[1].x = -(b1 * p[1].y + c1) / a1;
                    return p;
                } else if (fabs(b) > 1e-12) {
                    p = (tag_CDMSPOINT *)malloc(2 * sizeof(tag_CDMSPOINT));
                    p[0].y = -c / b;
                    p[1].y = -c / b;
                    p[0].x = -(b1 * p[0].y + c1) / a1;
                    p[1].x = -(b1 * p[1].y + c1) / a1;
                    return p;
                }
            }
        } else {
            p = (tag_CDMSPOINT *)malloc(2 * sizeof(tag_CDMSPOINT));
            p[0].y = -c1 / b1;
            p[1].y = -c1 / b1;
            d = 2 * p[0].y * y - p[0].y * p[0].y - y * y + r * r;
            if (d >= -1e-10) {
                if (fabs(d) < 1e-10)
                    d = 0;
                d = sqrt(d);
                p[0].x = x - d;
                p[1].x = x + d;
                return p;
            }
            free(p);
        }
    }
    return 0;
}

tag_CDMSPOINT *TangentPointCircle(Tag_CDMSLine line, tag_CDMSCIRCLE circle)
{
    tag_CDMSPOINT *p, *r = 0;
    if (circle.r > -1e-12) {
        p = _IntersectLineCircle(line, circle);
        if (p != 0) {
            if (fabs(p[0].x - p[1].x) < 1e-9 && fabs(p[0].y - p[1].y) < 1e-9) {
                r = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
                r->x = p[0].x;
                r->y = p[0].y;
            }
            free(p);
            return r;
        }
    }
    return 0;
}

tag_CDMSPOINT *IntersectLineCircle(Tag_CDMSLine line, tag_CDMSCIRCLE circle)
{
    return _IntersectLineCircle(line, circle);
}

double pow_value(double x, double y)
{
    if (x >= 1e-12)
        return pow(x, y);
    else
        return -pow(-x, y);
}

int solvecubic(double a, double b, double c, double d, double *r)
{
    double p, q, u, v, w, phi;
    if (fabs(a) > 1e-12) {
        b = b / a;
        c = c / a;
        d = d / a;
        if (fabs(b) >= 1e-12) {
            p = c - 1.0 / 3 * b * b;
            q = d + (2.0 / 27 * b * b * b - 1.0 / 3 * c * b);
        } else {
            q = d;
            p = c;
        }
        u = -q / 2 - sqrt(q / 2 * (q / 2) + 1.0 / 3 * p * (1.0 / 3 * p) * (1.0 / 3 * p));
        v = -q / 2 + sqrt(q / 2 * (q / 2) + 1.0 / 3 * p * (1.0 / 3 * p) * (1.0 / 3 * p));
        u = fabs(u) >= 1e-12 ? u : 0;
        v = fabs(v) >= 1e-12 ? v : 0;
        if (sqrt(q / 2 * (q / 2) + 1.0 / 3 * p * (1.0 / 3 * p) * (1.0 / 3 * p)) > 1e-12) {
            r[0] = pow_value(u, 1.0 / 3) + pow_value(v, 1.0 / 3) - b / 3;
            return 1;
        } else if (sqrt(q / 2 * (q / 2) + 1.0 / 3 * p * (1.0 / 3 * p) * (1.0 / 3 * p)) <= 1e-12) {
            if (fabs(q) <= 1e-12) {
                r[0] = -b / 3;
                return 1;
            } else {
                r[0] = 2 * pow_value(u, 1.0 / 3) - b / 3;
                r[1] = -pow_value(u, 1.0 / 3) - b / 3;
                r[2] = -pow_value(u, 1.0 / 3) - b / 3;
                return 3;
            }
        } else {
            w = sqrt(fabs(p * p * p) / 27);
            phi = acos(-q / 2 / w);
            r[0] = 2 * sqrt(fabs(p) / 3) * cos(phi / 3) - b / 3;
            r[1] = -2 * sqrt(fabs(p) / 3) * cos((phi + M_PI) / 3) - b / 3;
            r[2] = -2 * sqrt(fabs(p) / 3) * cos((phi - M_PI) / 3) - b / 3;
            return 3;
        }
    }
    return _solveQuadratic(b, c, d, r);
}

tag_CDMSPOINT *_IntersectLineConic(Tag_CDMSLine line, tag_CDMSCONIC conic)
{
    tag_CDMSPOINT *p, *q;
    Tag_CDMSLine line2 HOST_ZERO;
    double c1 = line.c, b1 = line.b, a1 = line.a;
    double a0 = conic.a[0], a11 = conic.a[1], a2 = conic.a[2], a3 = conic.a[3], a4 = conic.a[4], a5 = conic.a[5];
    double a, b, c, d, e;
    int n;
    if (a0 == 0 && a11 == 0 && a3 == 0) {
        line2.a = 2 * a4;
        line2.b = 2 * a5;
        line2.c = a2;
        line2.type = 0;
        line2 = LineToPoints(line2);
        q = _IntersectLines(line, line2, &n);
        if (q == 0)
            return 0;
        p = (tag_CDMSPOINT *)malloc(2 * sizeof(tag_CDMSPOINT));
        p[0].x = q->x;
        p[0].y = q->y;
        p[1].x = q->x;
        p[1].y = q->y;
        free(q);
        if (_PointOnLine(p[0], line2) && _PointOnLine(p[1], line2)) {
        } else if (_PointOnLine(p[0], line2) && !_PointOnLine(p[1], line2)) {
            p[1].x = p[0].x;
            p[1].y = p[0].y;
        } else if (!_PointOnLine(p[0], line2) && _PointOnLine(p[1], line2)) {
            p[0].x = p[1].x;
            p[0].y = p[1].y;
        } else {
            free(p);
            return 0;
        }
    } else if (fabs(a1) > 1e-12) {
        c = a2 * a1 * a1 + a0 * c1 * c1 - 2 * a4 * a1 * c1;
        b = -2 * a3 * a1 * c1 + 2 * a5 * a1 * a1 + 2 * a0 * b1 * c1 - 2 * a4 * a1 * b1;
        a = a0 * b1 * b1 - 2 * a1 * b1 * a3 + a11 * a1 * a1;
        d = b * b - 4 * a * c;
        if (!(d / (a * a) >= -1e-10))
            return 0;
        if (fabs(d / (a * a)) < 1e-10)
            d = 0;
        d = sqrt(fabs(d));
        if (fabs(a) > 1e-9) {
            p = (tag_CDMSPOINT *)malloc(2 * sizeof(tag_CDMSPOINT));
            e = 2 * a;
            p[0].y = -b / e + d / e;
            p[1].y = -b / e - d / e;
            p[0].x = -(b1 * p[0].y + c1) / a1;
            p[1].x = -(b1 * p[1].y + c1) / a1;
        } else {
            p = (tag_CDMSPOINT *)malloc(2 * sizeof(tag_CDMSPOINT));
            if (fabs(b) > 1e-9) {
                p[0].y = -c / b;
                p[1].y = -c / b;
                p[0].x = -(b1 * p[0].y + c1) / a1;
                p[1].x = -(b1 * p[1].y + c1) / a1;
            } else {
                free(p);
                return 0;
            }
        }
    } else {
        p = (tag_CDMSPOINT *)malloc(2 * sizeof(tag_CDMSPOINT));
        p[0].y = -c1 / b1;
        p[1].y = -c1 / b1;
        b = 2 * a3 * p[0].y + 2 * a4;
        c = a11 * p[0].y * p[0].y + 2 * a5 * p[0].y + a2;
        d = b * b - 4 * a0 * c;
        if (d >= -1e-10) {
            if (fabs(d) < 1e-10)
                d = 0;
            d = sqrt(fabs(d));
            if (fabs(a0) > 1e-9) {
                e = 2 * a0;
                p[1].x = -b / e + d / e;
                p[0].x = -b / e - d / e;
            } else if (fabs(b) > 1e-9) {
                p[0].x = -c / b;
                p[1].x = -c / b;
            }
        } else {
            free(p);
            return 0;
        }
    }
    if (_PointOnLine(p[0], line) && _PointOnLine(p[1], line)) {
    } else if (_PointOnLine(p[0], line) && !_PointOnLine(p[1], line)) {
        p[1].x = p[0].x;
        p[1].y = p[0].y;
    } else if (!_PointOnLine(p[0], line) && _PointOnLine(p[1], line)) {
        p[0] = p[1];
    } else {
        free(p);
        return 0;
    }
    return p;
}

int IntersectConicsWithEqualSubmatrixS(tag_CDMSCONIC conic1, tag_CDMSCONIC conic2, tag_CDMSPOINT *r)
{
    Tag_CDMSLine line HOST_ZERO;
    tag_CDMSPOINT *p;
    line.a = 2 * (conic1.a[4] - conic2.a[4]);
    line.b = 2 * (conic1.a[5] - conic2.a[5]);
    line.c = conic1.a[2] - conic2.a[2];
    line.type = 0;
    p = _IntersectLineConic(line, conic1);
    if (p == 0)
        return 0;
    r[0].x = p[0].x;
    r[0].y = p[0].y;
    r[1].x = p[1].x;
    r[1].y = p[1].y;
    free(p);
    return 2;
}

int _IntersectConics(tag_CDMSCONIC conic1, tag_CDMSCONIC conic2, tag_CDMSPOINT *p)
{
    tag_CDMSPOINT *q;
    Tag_CDMSLine lines[2] HOST_ZERO;
    tag_CDMSCONIC k HOST_ZERO;
    double root[3];
    double a, b, c, d, e, f, A, B, C, D, E, F;
    double a1, b1, c1, d1, e1, f1, A1, B1, C1, D1, E1, F1;
    int i, count, ok, n = 0;
    lines[0].type = 0;
    lines[1].type = 0;
    if (conic1.type == CONIC_INTERSECTING_LINES || conic1.type == CONIC_DOUBLE_LINE || conic1.type == CONIC_PARALLEL_LINES) {
        if (_classifyConic(conic1.a, lines) == 1) {
            lines[0] = _GetLineTwoPoints(lines[0]);
            q = _IntersectLineConic(lines[0], conic2);
            if (q != 0) {
                p[n].x = q[0].x;
                p[n].y = q[0].y;
                p[n + 1].x = q[1].x;
                p[n + 1].y = q[1].y;
                n += 2;
                free(q);
            }
            lines[1] = _GetLineTwoPoints(lines[1]);
            q = _IntersectLineConic(lines[1], conic2);
            if (q != 0) {
                p[n].x = q[0].x;
                p[n].y = q[0].y;
                p[n + 1].x = q[1].x;
                p[n + 1].y = q[1].y;
                n += 2;
                free(q);
            }
            return n;
        }
        return 0;
    }
    if (conic2.type == CONIC_INTERSECTING_LINES || conic2.type == CONIC_DOUBLE_LINE || conic2.type == CONIC_PARALLEL_LINES) {
        if (_classifyConic(conic2.a, lines) == 1) {
            lines[0] = _GetLineTwoPoints(lines[0]);
            q = _IntersectLineConic(lines[0], conic1);
            if (q != 0) {
                p[n].x = q[0].x;
                p[n].y = q[0].y;
                p[n + 1].x = q[1].x;
                p[n + 1].y = q[1].y;
                n += 2;
                free(q);
            }
            lines[1] = _GetLineTwoPoints(lines[1]);
            q = _IntersectLineConic(lines[1], conic1);
            if (q != 0) {
                p[n].x = q[0].x;
                p[n].y = q[0].y;
                p[n + 1].x = q[1].x;
                p[n + 1].y = q[1].y;
                n += 2;
                free(q);
            }
            return n;
        }
        return 0;
    }
    a = conic1.a[0], b = conic1.a[1], c = conic1.a[2], d = conic1.a[3], e = conic1.a[4], f = conic1.a[5];
    A = conic2.a[0], B = conic2.a[1], C = conic2.a[2], D = conic2.a[3], E = conic2.a[4], F = conic2.a[5];
    if (fabs(a - A) <= 1e-9 && fabs(b - B) <= 1e-9 && fabs(d - D) <= 1e-9) {
        n = IntersectConicsWithEqualSubmatrixS(conic1, conic2, p);
    } else {
        count = solvecubic(-a * b * c - 2 * d * f * e + a * f * f + d * d * c + e * e * b,
                           a * B * c + a * b * C - 2 * a * F * f + b * A * c + 2 * d * F * e + 2 * d * f * E
                           + 2 * D * f * e - 2 * D * d * c - A * f * f - d * d * C - e * e * B - 2 * E * b * e,
                           -a * B * C - A * B * c - b * A * C + 2 * A * F * f - 2 * d * F * E - 2 * D * F * e
                           - 2 * D * f * E + 2 * D * d * C + a * F * F + D * D * c + b * E * E + 2 * E * B * e,
                           -A * F * F - D * D * C - B * E * E + A * B * C + 2 * D * F * E, root);
        for (i = 0; i < count; i++) {
            k.a[0] = conic2.a[0] - conic1.a[0] * root[i];
            k.a[1] = conic2.a[1] - conic1.a[1] * root[i];
            k.a[2] = conic2.a[2] - conic1.a[2] * root[i];
            k.a[3] = conic2.a[3] - conic1.a[3] * root[i];
            k.a[4] = conic2.a[4] - conic1.a[4] * root[i];
            k.a[5] = conic2.a[5] - conic1.a[5] * root[i];
            if (_classifyConic(k.a, lines) == 1) {
                lines[0] = _GetLineTwoPoints(lines[0]);
                q = _IntersectLineConic(lines[0], conic1);
                if (q != 0) {
                    if (n >= 3) {
                        free(q);
                        break;
                    }
                    p[n].x = q[0].x;
                    p[n].y = q[0].y;
                    p[n + 1].x = q[1].x;
                    p[n + 1].y = q[1].y;
                    n += 2;
                    free(q);
                }
                lines[1] = _GetLineTwoPoints(lines[1]);
                q = _IntersectLineConic(lines[1], conic1);
                if (q != 0) {
                    if (n >= 3) {
                        free(q);
                        break;
                    }
                    p[n].x = q[0].x;
                    p[n].y = q[0].y;
                    p[n + 1].x = q[1].x;
                    p[n + 1].y = q[1].y;
                    n += 2;
                    free(q);
                }
            }
        }
    }
    ok = n > 0;
    for (i = 0; i < n; i++) {
        if (!_PointOnConic(p[i], conic2)) {
            ok = 0;
            break;
        }
    }
    if (ok)
        return n;
    k = conic1;
    conic1 = conic2;
    conic2 = k;
    n = 0;
    a1 = conic1.a[0], b1 = conic1.a[1], c1 = conic1.a[2], d1 = conic1.a[3], e1 = conic1.a[4], f1 = conic1.a[5];
    A1 = conic2.a[0], B1 = conic2.a[1], C1 = conic2.a[2], D1 = conic2.a[3], E1 = conic2.a[4], F1 = conic2.a[5];
    if (fabs(a1 - A1) <= 1e-9 && fabs(b1 - B1) <= 1e-9 && fabs(d1 - D1) <= 1e-9) {
        n = IntersectConicsWithEqualSubmatrixS(conic1, conic2, p);
    } else {
        count = solvecubic(-a1 * b1 * c1 - 2 * d1 * f1 * e1 + a1 * f1 * f1 + d1 * d1 * c1 + e1 * e1 * b1,
                           a1 * B1 * c1 + a1 * b1 * C1 - 2 * a1 * F1 * f1 + b1 * A1 * c1 + 2 * d1 * F1 * e1 + 2 * d1 * f1 * E1
                           + 2 * D1 * f1 * e1 - 2 * D1 * d1 * c1 - A1 * f1 * f1 - d1 * d1 * C1 - e1 * e1 * B1 - 2 * E1 * b1 * e1,
                           -a1 * B1 * C1 - A1 * B1 * c1 - b1 * A1 * C1 + 2 * A1 * F1 * f1 - 2 * d1 * F1 * E1 - 2 * D1 * F1 * e1
                           - 2 * D1 * f1 * E1 + 2 * D1 * d1 * C1 + a1 * F1 * F1 + D1 * D1 * c1 + b1 * E1 * E1 + 2 * E1 * B1 * e1,
                           -A1 * F1 * F1 - D1 * D1 * C1 - B1 * E1 * E1 + A1 * B1 * C1 + 2 * D1 * F1 * E1, root);
        for (i = 0; i < count; i++) {
            k.a[0] = conic2.a[0] - conic1.a[0] * root[i];
            k.a[1] = conic2.a[1] - conic1.a[1] * root[i];
            k.a[2] = conic2.a[2] - conic1.a[2] * root[i];
            k.a[3] = conic2.a[3] - conic1.a[3] * root[i];
            k.a[4] = conic2.a[4] - conic1.a[4] * root[i];
            k.a[5] = conic2.a[5] - conic1.a[5] * root[i];
            if (_classifyConic(k.a, lines) == 1) {
                lines[0] = _GetLineTwoPoints(lines[0]);
                q = _IntersectLineConic(lines[0], conic1);
                if (q != 0) {
                    if (n >= 3) {
                        free(q);
                        break;
                    }
                    p[n].x = q[0].x;
                    p[n].y = q[0].y;
                    p[n + 1].x = q[1].x;
                    p[n + 1].y = q[1].y;
                    n += 2;
                    free(q);
                }
                lines[1] = _GetLineTwoPoints(lines[1]);
                q = _IntersectLineConic(lines[1], conic1);
                if (q != 0) {
                    if (n >= 3) {
                        free(q);
                        break;
                    }
                    p[n].x = q[0].x;
                    p[n].y = q[0].y;
                    p[n + 1].x = q[1].x;
                    p[n + 1].y = q[1].y;
                    n += 2;
                    free(q);
                }
            }
        }
    }
    for (i = 0; i < n; i++)
        if (!_PointOnConic(p[i], conic2))
            return 0;
    return n;
}

int IntersectCircleConic(tag_CDMSCIRCLE circle, tag_CDMSCONIC conic, tag_CDMSPOINT *p)
{
    tag_CDMSCONIC k HOST_ZERO;
    double a[6];
    a[0] = 1;
    a[1] = 1;
    double t44 = circle.center.x * circle.center.x + circle.center.y * circle.center.y - circle.r * circle.r;
    double t58 = t44;
    a[2] = t58;
    a[3] = 0;
    int i;
    a[4] = -circle.center.x;
    a[5] = -circle.center.y;
    for (i = 0; i < 6; i++)
        k.a[i] = a[i];
    k.type = CONIC_CIRCLE;
    return _IntersectConics(k, conic, p);
}

int IntersectConics(tag_CDMSCONIC conic1, tag_CDMSCONIC conic2, tag_CDMSPOINT *p)
{
    return _IntersectConics(conic1, conic2, p);
}

tag_CDMSPOINT *IntersectLineConic(Tag_CDMSLine line, tag_CDMSCONIC conic)
{
    return _IntersectLineConic(line, conic);
}

tag_CDMSPOINT *TangentPoint(Tag_CDMSLine line, tag_CDMSCONIC conic)
{
    tag_CDMSPOINT *p, *r = 0;
    if (conic.a[0] == 0 && conic.a[1] == 0 && conic.a[3] == 0)
        return 0;
    p = _IntersectLineConic(line, conic);
    if (p == 0)
        return 0;
    if (fabs(p[0].x - p[1].x) < 1e-9 && fabs(p[0].y - p[1].y) < 1e-9) {
        r = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
        r->x = p[0].x;
        r->y = p[0].y;
    }
    free(p);
    return r;
}

tag_CDMSPOINT PolarToDirector(tag_CDMSPOINT p)
{
    tag_CDMSPOINT r HOST_ZERO, o HOST_ZERO;
    double len, arg;
    o.x = 0;
    o.y = 0;
    _VectorLengthArg(o, p, &len, &arg);
    r.x = len * cos(arg);
    r.y = len * sin(arg);
    return r;
}

tag_CDMSPOINT DirectorToPolar(tag_CDMSPOINT p)
{
    tag_CDMSPOINT r HOST_ZERO, o HOST_ZERO;
    o.x = 0;
    o.y = 0;
    r.x = _VectorLength(o, p);
    r.y = _VectorArg(o, p);
    return r;
}

double _ThreePointRatio(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    Tag_CDMSLine line1 HOST_ZERO, line2 HOST_ZERO;
    tag_CDMSANGLEVALUE angle HOST_ZERO;
    double ratio;
    if (_CompareTwoPoint(p3, p2) == 1)
        return 1e8;
    if (_CompareTwoPoint(p1, p2) == 1)
        return 0;
    line1.x1 = p1.x;
    line1.y1 = p1.y;
    line1.x2 = p2.x;
    line1.y2 = p2.y;
    line2.x1 = p2.x;
    line2.y1 = p2.y;
    line2.x2 = p3.x;
    line2.y2 = p3.y;
    ratio = sqrt(((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * ((p1.y - p2.y)))
                 / ((p3.x - p2.x) * (p3.x - p2.x) + (p3.y - p2.y) * (p3.y - p2.y)));
    _TwoVectorAngle(line1, line2, &angle);
    if (_CompareTwoDoubleData(angle.angle, M_PI) == 0)
        ratio = -ratio;
    return ratio;
}

double ThreePointRatio(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    return _ThreePointRatio(p1, p2, p3);
}

tag_CDMSPOINT _TangentIntersectLineConic(Tag_CDMSLine line, tag_CDMSCONIC conic)
{
    tag_CDMSPOINT r HOST_ZERO;
    double a0 = conic.a[0], a1 = conic.a[1], a2 = conic.a[2], a3 = conic.a[3], a4 = conic.a[4], a5 = conic.a[5];
    double a, b, c, d;
    line = _Coefficient(line);
    a = line.a;
    b = line.b;
    c = line.c;
    d = -a0 * c * a1 + a0 * b * a5 + a4 * a * a1 + a3 * c * a3 - a4 * b * a3 - a3 * a * a5;
    r.x = -(a3 * c * a5 - a3 * b * a2 - a4 * c * a1 + a4 * b * a5 - a5 * a * a5 + a1 * a * a2) / d;
    r.y = -1 / d * (-a0 * c * a5 + a0 * b * a2 + a4 * a * a5 + a3 * c * a4 - a4 * b * a4 - a3 * a * a2);
    return r;
}

tag_CDMSPOINT TangentIntersectLineConic(Tag_CDMSLine line, tag_CDMSCONIC conic)
{
    return _TangentIntersectLineConic(line, conic);
}

tag_CDMSPOINT TangentIntersectLineCircle(Tag_CDMSLine line, tag_CDMSCIRCLE circle)
{
    tag_CDMSCONIC k HOST_ZERO;
    k.a[0] = 1;
    k.a[1] = 1;
    k.a[2] = circle.center.x * circle.center.x + circle.center.y * circle.center.y - circle.r * circle.r;
    k.a[3] = 0;
    k.a[4] = -circle.center.x;
    k.a[5] = -circle.center.y;
    return _TangentIntersectLineConic(line, k);
}

tag_CDMSPOINT FocusOfPolygon(tag_CDMSPOLYGON polygon)
{
    tag_CDMSPOINT r HOST_ZERO;
    double x = 0, y = 0;
    int i;
    for (i = 0; i < polygon.count; i++) {
        x += polygon.point[i].x;
        y += polygon.point[i].y;
    }
    r.x = x / polygon.count;
    r.y = y / polygon.count;
    return r;
}

tag_CDMSPOINT FocusOfTreePoint(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    tag_CDMSPOINT r HOST_ZERO;
    r.x = (p1.x + p2.x + p3.x) / 3;
    r.y = (p1.y + p2.y + p3.y) / 3;
    return r;
}

tag_CDMSPOINT DilatePoint(tag_CDMSPOINT p, double k, tag_CDMSPOINT center)
{
    tag_CDMSPOINT r HOST_ZERO;
    r.x = (p.x - center.x) * k + p.x;
    r.y = (p.y - center.y) * k + p.y;
    return r;
}

Tag_CDMSLine DilateLine(Tag_CDMSLine line, double k, tag_CDMSPOINT center)
{
    Tag_CDMSLine r = line;
    r.x2 += k * ((r.x2 - center.x));
    r.y2 += (k * (r.y2 - center.y));
    r.x1 += k * (r.x1 - center.x);
    r.y1 += (r.y1 - center.y) * k;
    return r;
}

void DilateConic(tag_CDMSPOINT *p, tag_CDMSPOINT *r, int n, double k, tag_CDMSPOINT center)
{
    int i;
    for (i = 0; i < n; i++) {
        r[i].x = p[i].x + (center.x - p[i].x) * k;
        r[i].y = p[i].y + (center.y - p[i].y) * k;
    }
}

tag_CDMSPOINT PointMirrorPoint(tag_CDMSPOINT p, tag_CDMSPOINT center)
{
    tag_CDMSPOINT r HOST_ZERO;
    double t57 = center.x + (center.x - p.x);
    double t67 = t57;
    r.x = t67;
    double t42 = center.y - p.y;
    double t70 = t42;
    r.y = t70 + center.y;
    return r;
}

Tag_CDMSLine LineMirrorPoint(Tag_CDMSLine line, tag_CDMSPOINT center)
{
    Tag_CDMSLine r = line;
    r.x1 = center.x + (center.x - r.x1);
    r.y1 = center.y + (center.y - r.y1);
    r.x2 = center.x + (center.x - r.x2);
    r.y2 = center.y + (center.y - r.y2);
    return r;
}

void ConicMirrorPoint(tag_CDMSPOINT *p, tag_CDMSPOINT *r, int n, tag_CDMSPOINT center)
{
    int i;
    for (i = 0; i < n; i++) {
        r[i].x = center.x + (center.x - p[i].x);
        r[i].y = center.y + (center.y - p[i].y);
    }
}

int SimilarTriangle(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3, tag_CDMSPOINT p4, tag_CDMSPOINT p5,
                    tag_CDMSPOINT *r)
{
    tag_CDMSPOINT *t, q HOST_ZERO;
    tag_CDMSPOINT s HOST_ZERO;
    tag_CDMSANGLEVALUE angle HOST_ZERO;
    double d12, d13, d45, d;
    if (CompareTwoPoint(p1, p3) == 1) {
        r->x = p4.x;
        r->y = p4.y;
    } else if (CompareTwoPoint(p2, p3) == 1) {
        r->x = p5.x;
        r->y = p5.y;
    } else if (CompareTwoPoint(p4, p5) == 1 && CompareTwoPoint(p1, p2) != 1) {
        r->x = p1.x;
        r->y = p1.y;
    } else if (CompareTwoPoint(p4, p5) == 1 && CompareTwoPoint(p1, p2) == 1) {
        r->x = p4.x + (p3.x - p1.x);
        r->y = p4.y + (p3.y - p1.y);
    } else {
        d12 = sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.x - p2.x) * (p1.x - p2.x));
        d13 = sqrt((p1.x - p3.x) * (p1.x - p3.x) + (p1.x - p3.x) * (p1.x - p3.x));
        d45 = sqrt((p4.x - p5.x) * (p4.x - p5.x) + (p4.x - p5.x) * (p4.x - p5.x));
        d = d13 * d45 / d12;
        if (CompareTwoDoubleData(d, d45) == 0) {
            q = p5;
        } else {
            t = CTwoPointRatioPoint(p4, p5, -d / (d - d45));
            q = *t;
            free(t);
        }
        angle = _TreePointAngle(p3, p2, p1);
        s = _AngleSpinFormPoint(q, p5, angle.angle);
        r->x = s.x;
        r->y = s.y;
    }
    return 0;
}

tag_CDMSPOLYGON *PolygonMirrorPoint(tag_CDMSPOLYGON polygon, tag_CDMSPOINT center)
{
    tag_CDMSPOLYGON *r;
    int i;
    r = (tag_CDMSPOLYGON *)malloc(sizeof(tag_CDMSPOLYGON));
    if (r == 0)
        return 0;
    r->point = (tag_CDMSPOINT *)malloc(polygon.count * sizeof(tag_CDMSPOINT));
    if (r->point == 0) {
        free(r);
        return 0;
    }
    r->count = polygon.count;
    for (i = 0; i < polygon.count; i++) {
        r->point[i].x = center.x + (center.x - polygon.point[i].x);
        r->point[i].y = center.y + (center.y - polygon.point[i].y);
    }
    return r;
}

tag_CDMSPOLYGON *DilatePolygon(tag_CDMSPOLYGON polygon, double k, tag_CDMSPOINT center)
{
    tag_CDMSPOLYGON *r;
    int i;
    r = (tag_CDMSPOLYGON *)malloc(sizeof(tag_CDMSPOLYGON));
    if (r == 0)
        return 0;
    r->point = (tag_CDMSPOINT *)malloc(polygon.count * sizeof(tag_CDMSPOINT));
    if (r->point == 0) {
        free(r);
        return 0;
    }
    r->count = polygon.count;
    for (i = 0; i < polygon.count; i++) {
        r->point[i].x = polygon.point[i].x + (center.x - polygon.point[i].x) * k;
        r->point[i].y = polygon.point[i].y + (center.y - polygon.point[i].y) * k;
    }
    return r;
}

tag_CDMSPOLYGON *_NPointFormPolygon(tag_CDMSPOINT *p, int n)
{
    tag_CDMSPOLYGON *r;
    int i;
    r = (tag_CDMSPOLYGON *)malloc(sizeof(tag_CDMSPOLYGON));
    if (r == 0)
        return 0;
    r->point = (tag_CDMSPOINT *)malloc(n * sizeof(tag_CDMSPOINT));
    if (r->point == 0) {
        free(r);
        return 0;
    }
    r->count = n;
    for (i = 0; i < n; i++) {
        r->point[i] = p[i];
    }
    return r;
}

tag_CDMSPOLYGON *_FourPointFormQuadrilateral(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3,
                                             tag_CDMSPOINT p4)
{
    tag_CDMSPOLYGON *r = (tag_CDMSPOLYGON *)malloc(sizeof(tag_CDMSPOLYGON));
    tag_CDMSPOINT *p = (tag_CDMSPOINT *)malloc(4 * sizeof(tag_CDMSPOINT));
    r->count = 4;
    r->point = p;
    p[0] = p1;
    p[1] = p2;
    p[2] = p3;
    p[3] = p4;
    return r;
}

tag_CDMSPOLYGON *FourPointFormQuadrilateral(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3,
                                            tag_CDMSPOINT p4)
{
    return _FourPointFormQuadrilateral(p1, p2, p3, p4);
}

tag_CDMSPOLYGON *ThreePointFormTriangle(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    tag_CDMSPOLYGON *r = (tag_CDMSPOLYGON *)malloc(sizeof(tag_CDMSPOLYGON));
    tag_CDMSPOINT *p = (tag_CDMSPOINT *)malloc(3 * sizeof(tag_CDMSPOINT));
    r->count = 3;
    r->point = p;
    p[0] = p1;
    p[1] = p2;
    p[2] = p3;
    return r;
}

tag_CDMSPOINT _PointMirrorLine(tag_CDMSPOINT p, Tag_CDMSLine line)
{
    tag_CDMSPOINT r HOST_ZERO, q HOST_ZERO, *t;
    Tag_CDMSLine l HOST_ZERO;
    int n;
    l = _Coefficient(line);
    line.a = l.a;
    line.b = l.b;
    line.c = l.c;
    l = _Perpendicular(p, line);
    l = _Coefficient(l);
    t = _IntersectLines(l, line, &n);
#ifndef __mips__
    if (t == 0)         /* line has no direction; the vendor reads address 0. Here the result is p itself. */
        return p;
#endif
    q.x = t->x;
    q.y = t->y;
    free(t);
    r.x = q.x + (q.x - p.x);
    r.y = q.y + (q.y - p.y);
    return r;
}

tag_CDMSPOLYGON *PolygonMirrorLine(tag_CDMSPOLYGON polygon, Tag_CDMSLine line)
{
    tag_CDMSPOLYGON *r;
    int i;
    r = (tag_CDMSPOLYGON *)malloc(sizeof(tag_CDMSPOLYGON));
    if (r == 0)
        return 0;
    r->point = (tag_CDMSPOINT *)malloc(polygon.count * sizeof(tag_CDMSPOINT));
    if (r->point == 0) {
        free(r);
        return 0;
    }
    r->count = polygon.count;
    for (i = 0; i < r->count; i++)
        r->point[i] = _PointMirrorLine(polygon.point[i], line);
    return r;
}

void ConicMirrorLine(tag_CDMSPOINT *p, tag_CDMSPOINT *r, int n, Tag_CDMSLine line)
{
    int i;
    for (i = 0; i < n; i++)
        r[i] = _PointMirrorLine(p[i], line);
}

Tag_CDMSLine LineMirrorLine(Tag_CDMSLine line, Tag_CDMSLine axis)
{
    Tag_CDMSLine r HOST_ZERO;
    tag_CDMSPOINT p HOST_ZERO, q1 HOST_ZERO, q2 HOST_ZERO;
    p.x = line.x1;
    p.y = line.y1;
    q1 = _PointMirrorLine(p, axis);
    p.x = line.x2;
    p.y = line.y2;
    q2 = _PointMirrorLine(p, axis);
    r.x1 = q1.x;
    r.y1 = q1.y;
    r.x2 = q2.x;
    r.y2 = q2.y;
    return r;
}

tag_CDMSPOINT PointMirrorLine(tag_CDMSPOINT p, Tag_CDMSLine line)
{
    return _PointMirrorLine(p, line);
}

tag_CDMSPOLYGON *CenterAndTopPointFormPolygon(tag_CDMSPOINT center, tag_CDMSPOINT top, int n)
{
    tag_CDMSPOLYGON *r;
    tag_CDMSPOINT *p, q HOST_ZERO;
    double angle;
    int i;
    p = (tag_CDMSPOINT *)malloc(n * sizeof(tag_CDMSPOINT));
    if (p == 0)
        return 0;
    if (_CompareTwoPoint(top, center) == 1) {
        for (i = 0; i < n; i++) {
            p[i] = top;
        }
    } else {
        angle = 2 * M_PI / n;
        p[0] = top;
        q = top;
        for (i = 1; i < n; i++) {
            p[i] = _AngleSpinFormPoint(q, center, angle);
            q = p[i];
        }
    }
    r = _NPointFormPolygon(p, n);
    free(p);
    return r;
}

tag_CDMSPOLYGON *ThreePointFormRhombu(tag_CDMSPOINT p1, tag_CDMSPOINT p2, double angle)
{
    tag_CDMSPOINT p3 HOST_ZERO, p4 HOST_ZERO, q1 HOST_ZERO, q2 HOST_ZERO;
    double d;
    if (_CompareTwoPoint(p1, p2) == 1) {
        p3 = p1;
        p4 = p1;
    } else {
        d = sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
        q1.x = d + p1.x;
        q1.y = p1.y;
        p4 = _AngleSpinFormPoint(q1, p1, angle);
        q2.x = p2.x + d;
        q2.y = p2.y;
        p3 = _AngleSpinFormPoint(q2, p2, angle);
    }
    return _FourPointFormQuadrilateral(p1, p2, p3, p4);
}

tag_CDMSPOLYGON *TwoAdjacentPointFormPolygon(tag_CDMSPOINT p1, tag_CDMSPOINT p2, int n)
{
    tag_CDMSPOLYGON *r;
    tag_CDMSPOINT *p, *t, q1 HOST_ZERO, q2 HOST_ZERO;
    double angle;
    int i;
    p = (tag_CDMSPOINT *)malloc(n * sizeof(tag_CDMSPOINT));
    if (p == 0)
        return 0;
    if (_CompareTwoPoint(p1, p2) == 1) {
        for (i = 0; i < n; i++) {
            p[i] = p1;
        }
    } else {
        q1 = p1;
        p[0] = q1;
        p[1] = p2;
        q2 = p2;
        for (i = 2; i < n; i++) {
            angle = (n - 2) * M_PI / n;
            t = _CTwoPointRatioPoint(q1, q2, -2);
            p[i] = _AngleSpinFormPoint(*t, q2, M_PI - angle);
            free(t);
            q1 = q2;
            q2 = p[i];
        }
    }
    r = _NPointFormPolygon(p, n);
    free(p);
    return r;
}

/* Rectangle on the side p1 p2; ratio is that of the sides. Vendor bug: both new corners go to p4, p3 is never set. */
tag_CDMSPOLYGON *_TwoPointFormRectangular(tag_CDMSPOINT p1, tag_CDMSPOINT p2, double ratio)
{
    tag_CDMSPOINT p3 HOST_ZERO, p4 HOST_ZERO, *t;
    double d;
    if (_CompareTwoPoint(p1, p2) == 1) {
        p3 = p1;
        p4 = p1;
    } else {
        d = sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
        t = _CTwoPointRatioPoint(p1, p2, -(ratio + 1));
#ifdef __mips__
        p4 = _AngleSpinFormPoint(*t, p2, M_PI / 2);
#else
        p3 = _AngleSpinFormPoint(*t, p2, M_PI / 2);
#endif
        free(t);
        t = _CTwoPointRatioPoint(p2, p1, -(ratio + 1));
        p4 = _AngleSpinFormPoint(*t, p1, 3 * M_PI / 2);
        free(t);
    }
    return _FourPointFormQuadrilateral(p1, p2, p3, p4);
}

tag_CDMSPOLYGON *TwoPointFormSquare(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    return _TwoPointFormRectangular(p1, p2, 1);
}

tag_CDMSPOLYGON *TwoPointFormRectangular(tag_CDMSPOINT p1, tag_CDMSPOINT p2, double ratio)
{
    return _TwoPointFormRectangular(p1, p2, ratio);
}

tag_CDMSPOLYGON *ThreePointFormIsoscelesTrapezoid(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    tag_CDMSPOINT p4 HOST_ZERO, *t;
    tag_CDMSANGLEVALUE angle HOST_ZERO;
    double d1, d2;
    if (_CompareTwoPoint(p1, p2) == 1) {
        p4 = p3;
    } else if (_CompareTwoPoint(p3, p2) == 1) {
        p4 = p1;
    } else {
        d1 = sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
        d2 = sqrt((p2.x - p3.x) * (p2.x - p3.x) + (p2.y - p3.y) * (p2.y - p3.y));
        angle = _TreePointAngle(p3, p2, p1);
        t = _CTwoPointRatioPoint(p2, p3, -(d1 + d2) / d1);
        p4 = _AngleSpinFormPoint(*t, p3, M_PI - angle.angle);
        free(t);
    }
    return _FourPointFormQuadrilateral(p1, p2, p3, p4);
}

tag_CDMSPOLYGON *TwoPointFormIsoscelesTrapezoid(tag_CDMSPOINT p1, tag_CDMSPOINT p2, double angle, double ratio)
{
    tag_CDMSPOINT p3 HOST_ZERO, p4 HOST_ZERO, *t;
    if (_CompareTwoPoint(p1, p2) == 1) {
        p3 = p1;
        p4 = p1;
    } else {
        t = _CTwoPointRatioPoint(p1, p2, -(ratio + 1));
        p3 = _AngleSpinFormPoint(*t, p2, M_PI - angle);
        free(t);
        t = _CTwoPointRatioPoint(p2, p1, -(ratio + 1));
        p4 = _AngleSpinFormPoint(*t, p1, angle + M_PI);
        free(t);
    }
    return _FourPointFormQuadrilateral(p1, p2, p3, p4);
}

tag_CDMSPOLYGON *ThreePointFormTrapezoidal(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3, double ratio)
{
    tag_CDMSANGLEVALUE angle HOST_ZERO;
    tag_CDMSPOINT p4 HOST_ZERO, *t;
    double d1, d2;
    if (_CompareTwoPoint(p1, p2) == 1) {
        p4 = p3;
    } else if (_CompareTwoPoint(p3, p2) == 1) {
        t = _CTwoPointRatioPoint(p1, p2, -(ratio - 1));
        p4 = *t;
        free(t);
    } else {
        d1 = sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
        d1 = d1 / ratio;
        d2 = sqrt((p2.x - p3.x) * (p2.x - p3.x) + (p2.y - p3.y) * (p2.y - p3.y));
        angle = _TreePointAngle(p3, p2, p1);
        t = _CTwoPointRatioPoint(p2, p3, -(d1 + d2) / d1);
        p4 = _AngleSpinFormPoint(*t, p3, angle.angle);
        free(t);
    }
    return _FourPointFormQuadrilateral(p1, p2, p3, p4);
}

tag_CDMSPOLYGON *ThreePointFormRectangularTrapezoid(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    tag_CDMSPOINT p4 HOST_ZERO, *t;
    Tag_CDMSLine line HOST_ZERO, l2 HOST_ZERO, l1 HOST_ZERO;
    int n;
    if (_CompareTwoPoint(p1, p2) == 1) {
        p4 = p3;
    } else if (_CompareTwoPoint(p3, p2) == 1 || _CompareTwoPoint(p1, p3) == 1) {
        p4 = p1;
    } else {
        line.x1 = p2.x;
        line.y1 = p2.y;
        line.x2 = p3.x;
        line.y2 = p3.y;
        l1 = _Line(p1, line);
        l2 = _Perpendicular(p3, line);
        l1 = _Coefficient(l1);
        l2 = _Coefficient(l2);
        t = _IntersectLines(l1, l2, &n);
        p4 = *t;
        free(t);
    }
    return _FourPointFormQuadrilateral(p1, p2, p3, p4);
}

tag_CDMSPOLYGON *_ThreePointFormParallelogram(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    tag_CDMSPOINT p4 HOST_ZERO, *t;
    Tag_CDMSLine line1 HOST_ZERO, line2 HOST_ZERO, l2 HOST_ZERO, l1 HOST_ZERO;
    int n;
    if (_CompareTwoPoint(p1, p2) == 1) {
        p4 = p3;
    } else if (_CompareTwoPoint(p3, p2) == 1) {
        p4 = p1;
    } else if (_CompareTwoPoint(p1, p3) == 1) {
        t = _CTwoPointRatioPoint(p2, p1, -2);
        p4 = *t;
        free(t);
    } else {
        line1.x1 = p1.x;
        line1.y1 = p1.y;
        line1.x2 = p2.x;
        line1.y2 = p2.y;
        line2.x1 = p2.x;
        line2.y1 = p2.y;
        line2.x2 = p3.x;
        line2.y2 = p3.y;
        l1 = _Line(p1, line2);
        l2 = _Line(p3, line1);
        l1 = _Coefficient(l1);
        l2 = _Coefficient(l2);
        t = _IntersectLines(l1, l2, &n);
        p4 = *t;
        free(t);
    }
    return _FourPointFormQuadrilateral(p1, p2, p3, p4);
}

tag_CDMSPOLYGON *TwoPointFormParallelogram(tag_CDMSPOINT p1, tag_CDMSPOINT p2, double angle, double ratio)
{
    tag_CDMSPOINT p3 HOST_ZERO, p4 HOST_ZERO, *t;
    if (_CompareTwoPoint(p1, p2) == 1) {
        p3 = p2;
        p4 = p1;
        return _FourPointFormQuadrilateral(p1, p2, p3, p4);
    } else {
        t = _CTwoPointRatioPoint(p1, p2, -(ratio + 1));
        p3 = _AngleSpinFormPoint(*t, p2, angle);
        free(t);
        return _ThreePointFormParallelogram(p1, p2, p3);
    }
}

tag_CDMSPOLYGON *ThreePointFormParallelogram(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    return _ThreePointFormParallelogram(p1, p2, p3);
}

tag_CDMSPOINT *PedalOfTreePoint(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    tag_CDMSPOINT *r;
    tag_CDMSANGLEVALUE angle HOST_ZERO;
    Tag_CDMSLine line HOST_ZERO, l HOST_ZERO;
    int n;
    if (_CompareTwoPoint(p1, p2) == 1 && _CompareTwoPoint(p3, p2) == 1) {
        r = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
        *r = p1;
    } else if (_CompareTwoPoint(p1, p2) == 1 || _CompareTwoPoint(p3, p2) == 1 || _CompareTwoPoint(p1, p3) == 1) {
        return 0;
    } else {
        angle = _TreePointAngle(p1, p2, p3);
        if (_CompareTwoDoubleData(angle.angle, 0) == 0 || _CompareTwoDoubleData(angle.angle, M_PI) == 0)
            return 0;
        line.x2 = p3.x;
        line.y2 = p3.y;
        line.x1 = p2.x;
        line.y1 = p2.y;
        l = _Perpendicular(p1, line);
        line = _Coefficient(line);
        l = _Coefficient(l);
        r = _IntersectLines(line, l, &n);
    }
    return r;
}

tag_CDMSPOINT *OrthocenterOfTreePoint(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    tag_CDMSPOINT *r;
    tag_CDMSANGLEVALUE angle HOST_ZERO;
    Tag_CDMSLine line1 HOST_ZERO, line2 HOST_ZERO, l1 HOST_ZERO, l2 HOST_ZERO;
    int n;
    if (_CompareTwoPoint(p1, p2) == 1 && _CompareTwoPoint(p3, p2) == 1) {
        r = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
        *r = p1;
    } else if (_CompareTwoPoint(p1, p2) == 1 || _CompareTwoPoint(p3, p2) == 1 || _CompareTwoPoint(p1, p3) == 1) {
        return 0;
    } else {
        angle = _TreePointAngle(p1, p2, p3);
        if (_CompareTwoDoubleData(angle.angle, 0) == 0 || _CompareTwoDoubleData(angle.angle, M_PI) == 0)
            return 0;
        line1.x2 = p2.x;
        line1.y2 = p2.y;
        line1.x1 = p1.x;
        line1.y1 = p1.y;
        line2.x2 = p3.x;
        line2.y2 = p3.y;
        line2.x1 = p2.x;
        line2.y1 = p2.y;
        l1 = _Perpendicular(p3, line1);
        l1 = _Coefficient(l1);
        l2 = _Perpendicular(p1, line2);
        l2 = _Coefficient(l2);
        r = _IntersectLines(l2, l1, &n);
    }
    return r;
}

tag_CDMSPOINT *_InOrthocenterOfTreePoint(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    tag_CDMSPOINT *r;
    tag_CDMSANGLEVALUE angle HOST_ZERO;
    Tag_CDMSLine l1 HOST_ZERO, l2 HOST_ZERO;
    int n;
    if (_CompareTwoPoint(p1, p2) == 1 && _CompareTwoPoint(p3, p2) == 1) {
        r = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
        *r = p1;
    } else if (_CompareTwoPoint(p1, p2) == 1 || _CompareTwoPoint(p3, p2) == 1 || _CompareTwoPoint(p1, p3) == 1) {
        return 0;
    } else {
        angle = _TreePointAngle(p1, p2, p3);
        if (_CompareTwoDoubleData(angle.angle, 0) == 0 || _CompareTwoDoubleData(angle.angle, M_PI) == 0)
            return 0;
        l1 = _AngularBisector(p1, p2, p3);
        l2 = _AngularBisector(p2, p3, p1);
        l1 = _Coefficient(l1);
        l2 = _Coefficient(l2);
        r = _IntersectLines(l1, l2, &n);
    }
    return r;
}

tag_CDMSPOINT *InOrthocenterOfTreePoint(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    return _InOrthocenterOfTreePoint(p1, p2, p3);
}

tag_CDMSCIRCLE *InnerCircleOfTreePoint(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    tag_CDMSCIRCLE *r = (tag_CDMSCIRCLE *)malloc(sizeof(tag_CDMSCIRCLE));
    tag_CDMSPOINT *t;
    tag_CDMSANGLEVALUE angle HOST_ZERO;
    Tag_CDMSLine line HOST_ZERO, l1 HOST_ZERO, l2 HOST_ZERO;
    int n;
    if (_CompareTwoPoint(p1, p2) == 1 && _CompareTwoPoint(p3, p2) == 1) {
        r->center = p1;
        r->r = 0;
        return r;
    }
    if (_CompareTwoPoint(p1, p2) == 1 || _CompareTwoPoint(p3, p2) == 1 || _CompareTwoPoint(p1, p3) == 1) {
        free(r);
        return 0;
    }
    angle = _TreePointAngle(p1, p2, p3);
    if (_CompareTwoDoubleData(angle.angle, 0) == 0 || _CompareTwoDoubleData(angle.angle, M_PI) == 0) {
        free(r);
        return 0;
    }
    l1 = _AngularBisector(p1, p2, p3);
    l2 = _AngularBisector(p2, p3, p1);
    l1 = _Coefficient(l1);
    l2 = _Coefficient(l2);
    t = _IntersectLines(l1, l2, &n);
    r->center = *t;
    free(t);
    line.x1 = p1.x;
    line.y1 = p1.y;
    line.x2 = p3.x;
    line.y2 = p3.y;
    r->r = _LinePointdistance(line, r->center);
    return r;
}

tag_CDMSPOINT *OutCircumcenterOfTreePoint(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    tag_CDMSPOINT *r = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
    tag_CDMSCIRCLE *c;
    tag_CDMSANGLEVALUE angle HOST_ZERO;
    if (_CompareTwoPoint(p1, p2) == 1 && _CompareTwoPoint(p3, p2) == 1) {
        *r = p1;
        return r;
    }
    if (_CompareTwoPoint(p1, p2) == 1 || _CompareTwoPoint(p3, p2) == 1 || _CompareTwoPoint(p1, p3) == 1) {
        free(r);
        return 0;
    }
    angle = _TreePointAngle(p1, p2, p3);
    if (_CompareTwoDoubleData(angle.angle, 0) == 0 || _CompareTwoDoubleData(angle.angle, M_PI) == 0) {
        free(r);
        return 0;
    }
    c = _TreePointCircle(p1, p2, p3);
    *r = c->center;
    free(c);
    return r;
}

tag_CDMSPOLYGON *_TwoPointTwoAngleFormTriangle(tag_CDMSPOINT p1, tag_CDMSPOINT p2, double angle1, double angle2)
{
    tag_CDMSPOLYGON *r;
    tag_CDMSPOINT q HOST_ZERO, *t;
    Tag_CDMSLine line HOST_ZERO;
    double d, len;
    int mirror = 0;
    if (_CompareTwoDoubleData(angle1 + angle2, M_PI) > 0) {
        mirror = 1;
        angle1 = 2 * M_PI - angle1;
        angle2 = 2 * M_PI - angle2;
    }
    if (_CompareTwoDoubleData(angle1 + angle2, M_PI) == 0)
        return 0;
    r = (tag_CDMSPOLYGON *)malloc(sizeof(tag_CDMSPOLYGON));
    r->point = (tag_CDMSPOINT *)malloc(3 * sizeof(tag_CDMSPOINT));
    if (_CompareTwoPoint(p1, p2) == 1) {
        r->count = 3;
        r->point[0] = p1;
        r->point[1] = p2;
        r->point[2] = p1;
        return r;
    }
    d = sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
    len = d * sin(angle1) / sin(M_PI - angle1 - angle2);
    if (_CompareTwoDoubleData(len, d) == 0) {
        q = p1;
    } else {
        t = _CTwoPointRatioPoint(p2, p1, len / (d - len));
        q = *t;
        free(t);
    }
    r->count = 3;
    r->point[0] = p1;
    r->point[1] = p2;
    r->point[2] = _AngleSpinFormPoint(q, p2, angle2);
    if (mirror == 1) {
        line.x1 = p1.x;
        line.y1 = p1.y;
        line.x2 = p2.x;
        line.y2 = p2.y;
        r->point[2] = _PointMirrorLine(r->point[2], line);
    }
    return r;
}

tag_CDMSPOLYGON *TwoPointTwoAngleFormTriangle(tag_CDMSPOINT p1, tag_CDMSPOINT p2, double angle1, double angle2)
{
    return _TwoPointTwoAngleFormTriangle(p1, p2, angle1, angle2);
}

tag_CDMSPOINT *TwoPointTwoAngleFormTrianglePoint(tag_CDMSPOINT p1, tag_CDMSPOINT p2, double angle1, double angle2)
{
    tag_CDMSPOINT *r, q HOST_ZERO, *t;
    Tag_CDMSLine line HOST_ZERO;
    double d, len;
    int mirror = 0;
    if (_CompareTwoDoubleData(angle1 + angle2, M_PI) > 0) {
        mirror = 1;
        angle1 = 2 * M_PI - angle1;
        angle2 = 2 * M_PI - angle2;
    }
    if (_CompareTwoDoubleData(angle1 + angle2, M_PI) == 0)
        return 0;
    r = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
    if (_CompareTwoPoint(p1, p2) == 1) {
        *r = p1;
        return r;
    }
    d = sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
    len = d * sin(angle1) / sin(M_PI - angle1 - angle2);
    if (_CompareTwoDoubleData(len, d) == 0) {
        q = p1;
    } else {
        t = _CTwoPointRatioPoint(p2, p1, len / (d - len));
        q = *t;
        free(t);
    }
    *r = _AngleSpinFormPoint(q, p2, angle2);
    if (mirror == 1) {
        line.x1 = p1.x;
        line.y1 = p1.y;
        line.x2 = p2.x;
        line.y2 = p2.y;
        *r = _PointMirrorLine(*r, line);
    }
    return r;
}

void _XYtoScreenXY(double *x, double *y)
{
    *x = *x * DmsZoomX + DmsSysX;
    *y = DmsSysY - *y * DmsZoomY;
}

void XYtoScreenXY(double *x, double *y)
{
    _XYtoScreenXY(x, y);
}

void _ScreenXYtoXY(double *x, double *y)
{
    *x = (*x - DmsSysX) / DmsZoomX;
    *y = (DmsSysY - *y) / DmsZoomY;
}

void ScreenXYtoXY(double *x, double *y)
{
    _ScreenXYtoXY(x, y);
}

double _XtoScreenX(double x)
{
    return x * DmsZoomX + DmsSysX;
}

double XtoScreenX(double x)
{
    return x * DmsZoomX + DmsSysX;
}

double _YtoScreenY(double y)
{
    return DmsSysY - y * DmsZoomY;
}

double YtoScreenY(double y)
{
    return DmsSysY - y * DmsZoomY;
}

double _ScreenXtoX(double x)
{
    return (x - DmsSysX) / DmsZoomX;
}

double ScreenXtoX(double x)
{
    return (x - DmsSysX) / DmsZoomX;
}

double _ScreenYtoY(double y)
{
    return (DmsSysY - y) / DmsZoomY;
}

double ScreenYtoY(double y)
{
    return (DmsSysY - y) / DmsZoomY;
}

char *AddBracketToString(char **out, char *s)
{
    *out = (char *)malloc(strlen(s) + 3);
    memset(*out, 0, strlen(s) + 3);
    if (*s == 0)
        return *out;
    if (!(*s == '-')) {
        strcat(*out, s);
    } else {
        strcpy(*out, "(");
        strcat(*out, s);
        strcat(*out, ")");
    }
    return *out;
}

char *ChangeMinusstring(char **out, char *s)
{
    *out = (char *)malloc(strlen(s) + 2);
    memset(*out, 0, strlen(s) + 2);
    if (*s == 0)
        return *out;
    if (*s == '-') {
        strcpy(*out, "+");
        strcat(*out, s + 1);
    } else {
        strcpy(*out, "-");
        strcat(*out, s);
    }
    return *out;
}

/* Free bytes. The vendor's product overflows at 2 GB; elsewhere INT_MAX is the most. The callers ask for 1 MB. */
#ifdef NOAH_HOST_ROOTFS
const char *noahCPath(const char *path, char *buf, unsigned size);
#endif
int GetDiskFreeSize(char *path)
{
#ifdef _WIN32
    ULARGE_INTEGER n;
    if (!GetDiskFreeSpaceExA(path, 0, 0, &n))
        return 0;
    return n.QuadPart > INT_MAX ? INT_MAX : (int)n.QuadPart;
#else
    struct statfs st;
#ifdef NOAH_HOST_ROOTFS
    char host[4096];
    if (statfs(noahCPath(path, host, sizeof(host)), &st) == 0)
#else
    sync();
    if (statfs(path, &st) == 0)
#endif
#ifdef __mips__
        return st.f_bsize * st.f_bfree;
#else
        return (double)st.f_bsize * st.f_bfree > INT_MAX ? INT_MAX : (int)(st.f_bsize * st.f_bfree);
#endif
    return 0;
#endif
}
