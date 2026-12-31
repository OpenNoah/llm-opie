/* Geometry of libdms, first part: vectors, angles, rotations, circles and conics. C functions;
 * X() only calls _X(). See dmsgeometry.h. */

#include "dmsgeometry.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "dmshostinit.h"

/* The classification below is GeoGebra's GeoConic translated to C (classifyConic() and what it
 * calls); the names of the static functions and variables are GeoGebra's. */
typedef struct GeoVec3D
{
    double x;
    double y;
    double z;
} GeoVec3D;

static int type;
static double matrix[6];
static double maxCoeffAbs;
static tag_CDMSPOINT b;             // translation vector: centre or vertex
static double p;                    // parabola
static int lineIndex;
static double halfAxes[2];
static double linearEccentricity;
static double eigenvecX, eigenvecY;
static GeoVec3D lines[2];
static GeoVec3D singlePoint;
static double detS;
static double vecLength;
static double temp, temp1, temp2;
static double nx, ny;
static double lambda;
static double eigenval[3];
static double mu[2];
static tag_CDMSPOINT c;
static tag_CDMSPOINT eigenvec[2] = { { 1, 0 }, { 0, 1 } };

double _ArcToAngle(double arc);
double _AngleToArc(double angle);
tag_CDMSCONIC _ConicMoveByVector(tag_CDMSCONIC conic, Tag_CDMSLine v);
char *_ConvertDoubleToStr(double value);
int _IsVariable(char *s, int i);
tag_CDMSANGLEVALUE _AngleSpinFormAngle(tag_CDMSPOINT p, tag_CDMSPOINT center, double angle);
Tag_CDMSLine _AngleSpinFormLine(tag_CDMSPOINT p, tag_CDMSPOINT center, double angle);
tag_CDMSPOINT _AngleSpinFormPoint(tag_CDMSPOINT p, tag_CDMSPOINT center, double angle);
tag_CDMSANGLEVALUE _TreePointAngle(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3);
Tag_CDMSLine _AngularBisector(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3);
int _TwoVectorAngle(Tag_CDMSLine line1, Tag_CDMSLine line2, tag_CDMSANGLEVALUE *angle);
int _TwoLineAngle(Tag_CDMSLine line1, Tag_CDMSLine line2, tag_CDMSANGLEVALUE *angle);
tag_CDMSPOINT _GetPointMirrorPoint(tag_CDMSPOINT p, tag_CDMSPOINT center);
tag_CDMSPOINT _GetLineMirrorPoint(tag_CDMSPOINT p, Tag_CDMSLine line);
Tag_CDMSLine _GetLineMirrorLine(Tag_CDMSLine l, Tag_CDMSLine line);
tag_CDMSPOINT _GetRotatePoint(tag_CDMSPOINT p, tag_CDMSPOINT center, double angle);
Tag_CDMSLine _GetRotateLine(Tag_CDMSLine line, tag_CDMSPOINT center, double angle);
int _PointCircleMakeTangent(tag_CDMSPOINT p, tag_CDMSCIRCLE circle, Tag_CDMSLine *line);
tag_CDMSCIRCLE *_TreePointCircle(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3);
tag_CDMSPOINTLIST GetTowLine(void);
static void lineProduct(GeoVec3D a, GeoVec3D b, double *m);
static double evaluate(double *m, GeoVec3D v);
static GeoVec3D crossProduct(GeoVec3D a, GeoVec3D b);
static void intersectingLinesOfConic(double *mu);
static void empty(void);
static void doubleLineOfConic(void);
int KernelIsEqual(double x, double y);
int KernelIsZero(double x);
tag_CDMSCONIC _Matrix_of_parabolic(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3);
double GeoVec2DLength(double x, double y);
static void setEigenvectorsOfConic(void);
tag_CDMSPOINTLIST GetPointOnStandardEllipseConic(tag_CDMSCONIC conic);
void ConvertToOrignalPointCoordinate(tag_CDMSPOINTLIST *list, double angle, tag_CDMSPOINT center);
tag_CDMSPOINTLIST GetPointOnStandardParabolaConic(tag_CDMSCONIC conic, double angle, tag_CDMSPOINT center,
                                                  tag_CDMSPOINT *p, int count);
void GetIntersectOfConicWithScreen(tag_CDMSCONIC conic, double left, double bottom, double right, double top,
                                   tag_CDMSPOINT *p, int *count);
tag_CDMSCONIC _Matrix_of_hyperbolic(tag_CDMSPOINT p1, tag_CDMSPOINT p2, double d);
tag_CDMSCONIC _Matrix_of_ellipse(tag_CDMSPOINT p1, tag_CDMSPOINT p2, double d);
static void classifyConicOfConic(void);
void ConvertNoCenterConicToStandardConic(double *a, double *r, double *angle, tag_CDMSPOINT *center);
void ConvertCenterConicToStandardConic(double *a, double *r, double *angle, tag_CDMSPOINT *center);
int _ConvertConicToStandardConic(tag_CDMSCONIC *conic, double *r, double *angle, tag_CDMSPOINT *center);
tag_CDMSPOINT _GetCenterPointOfConic(tag_CDMSCONIC conic);
tag_CDMSPOINTLIST GetPointOnStandardHyperbolicConic(tag_CDMSCONIC conic, double angle, tag_CDMSPOINT center, tag_CDMSPOINT *p,
                                                    int count);

// points of the Bezier curves or lines that draw the conic; may change conic->type
tag_CDMSPOINTLIST GetPointOnConic(tag_CDMSCONIC *conic)
{
    tag_CDMSPOINTLIST r HOST_ZERO;
    double a[6] HOST_ZERO;
    tag_CDMSCONIC k HOST_ZERO;
    tag_CDMSPOINT p[8] HOST_ZERO;
    tag_CDMSPOINT center HOST_ZERO;
    double angle HOST_ZERO, left, bottom, right, top;
    int n, i;
    type = conic->type;
    if (conic->type == CONIC_PARABOLA || conic->type == CONIC_HYPERBOLA || conic->type == CONIC_ELLIPSE
        || conic->type == CONIC_CIRCLE) {
        if (_ConvertConicToStandardConic(conic, a, &angle, &center) == 0) {
            conic->type = CONIC_EMPTY;
        } else {
            conic->center = center;
            for (i = 0; i < 6; i++)
                k.a[i] = a[i];
            k.center = center;
        }
    }
    switch (conic->type) {
    case CONIC_PARABOLA:
        left = _ScreenXtoX(0);
        bottom = _ScreenYtoY(240);
        right = _ScreenXtoX(320);
        top = _ScreenYtoY(0);
        GetIntersectOfConicWithScreen(*conic, left, bottom, right, top, p, &n);
        if (n >= 2) {
            r = GetPointOnStandardParabolaConic(k, angle, center, p, n);
            break;
        } else if (n == 1) {
            conic->type = CONIC_SINGLE_POINT;
            r.point[0] = p[0];
            r.count = 1;
            return r;
        } else {
            conic->type = CONIC_EMPTY;
            r.count = 1;
            r.point[0].x = 0;
            r.point[0].y = 0;
            return r;
        }
    case CONIC_HYPERBOLA:
        left = _ScreenXtoX(0);
        bottom = _ScreenYtoY(240);
        right = _ScreenXtoX(320);
        top = _ScreenYtoY(0);
        GetIntersectOfConicWithScreen(*conic, left, bottom, right, top, p, &n);
        if (2 <= n) {
            r = GetPointOnStandardHyperbolicConic(k, angle, center, p, n);
            break;
        } else if (n == 1) {
            conic->type = CONIC_SINGLE_POINT;
            r.point[0] = p[0];
            r.count = 1;
            return r;
        } else {
            conic->type = CONIC_EMPTY;
            r.count = 1;
            r.point[0].x = 0;
            r.point[0].y = 0;
            return r;
        }
    case CONIC_ELLIPSE:
    case CONIC_CIRCLE:
        r = GetPointOnStandardEllipseConic(k);
        break;
    case CONIC_INTERSECTING_LINES:
    case CONIC_DOUBLE_LINE:
    case CONIC_PARALLEL_LINES:
        r = GetTowLine();
        return r;
    case CONIC_SINGLE_POINT:
        r.count = 1;
        r.point[0].x = singlePoint.x;
        r.point[0].y = singlePoint.y;
        return r;
    default:
        r.count = 1;
        r.point[0].x = 0;
        r.point[0].y = 0;
        return r;
    }
    ConvertToOrignalPointCoordinate(&r, angle, center);
    return r;
}

// end points and control points of the Bezier curves of both branches
tag_CDMSPOINTLIST GetPointOnStandardHyperbolicConic(tag_CDMSCONIC conic, double angle, tag_CDMSPOINT center, tag_CDMSPOINT *p,
                                                    int count)
{
    tag_CDMSPOINTLIST r HOST_ZERO;
    int i;
    double x, y, xm = 0, ym = 0, a, c, t, k1, k2, x0;
    double px, py, qx, qy;
    for (i = 0; i < count; i++) {
        x = p[i].x;
        p[i].x = sin(angle) * p[i].y - center.x * cos(angle) - center.y * sin(angle) + x * cos(angle);
        p[i].y = cos(angle) * p[i].y - x * sin(angle) - center.y * cos(angle) + center.x * sin(angle);
        if (fabs(p[i].x) > xm) {
            xm = fabs(p[i].x);
            ym = fabs(p[i].y);
        }
    }
    r.count = 16;
    if (conic.a[2] * conic.a[0] < 0) {
        a = sqrt(-conic.a[2] / conic.a[0]);
        c = sqrt(conic.a[2] / conic.a[1]);
        t = atan(ym / c);
        k2 = 4.0 / 3 * (2 * c * tan(t / 2) * (a * a) + 2 * c * tan(-t / 2) * (xm * xm) - a * a * ym - ym * a * xm
                        + 2 * ym * xm * a / cos(t / 2)) / ym / a / (a - xm);
        k1 = 4.0 / 3 * (2 * a / cos(t / 2) - a - xm) / (a - xm);
        x0 = ym * a / (xm + a);
        px = a * k2 + a * (1 - k2);
        py = k2 * x0 + 0 * (1 - k2);
        qx = a * k1 + xm * (1 - k1);
        qy = k1 * x0 + ym * (1 - k1);
        r.point[0].x = a;
        r.point[0].y = 0;
        r.point[1].x = px;
        r.point[1].y = py;
        r.point[2].x = qx;
        r.point[2].y = qy;
        r.point[3].x = xm;
        r.point[3].y = ym;
        r.point[4].y = 0;
        r.point[4].x = a;
        r.point[5].x = px;
        r.point[5].y = -py;
        r.point[6].x = qx;
        r.point[6].y = -qy;
        r.point[7].x = xm;
        r.point[7].y = -ym;
        r.point[8].x = -a;
        r.point[8].y = 0;
        r.point[9].x = -px;
        r.point[9].y = py;
        r.point[10].x = -qx;
        r.point[10].y = qy;
        r.point[11].x = -xm;
        r.point[11].y = ym;
        r.point[12].x = -a;
        r.point[12].y = 0;
        r.point[13].x = -px;
        r.point[13].y = -py;
        r.point[14].x = -qx;
        r.point[14].y = -qy;
        r.point[15].x = -xm;
        r.point[15].y = -ym;
    } else {
        a = sqrt(conic.a[2] / conic.a[0]);
        c = sqrt(-conic.a[2] / conic.a[1]);
        t = atan(xm / a);
        k2 = 4.0 / 3 * (2 * a * tan(t / 2) * (c * c) + 2 * a * tan(-t / 2) * (ym * ym) - c * c * xm - xm * c * ym
                        + xm * 2 * ym * c / cos(t / 2)) / xm / c / (c - ym);
        k1 = 4.0 / 3 * (2 * c / cos(t / 2) - c - ym) / (c - ym);
        x0 = xm * c / (ym + c);
        px = k2 * x0 + 0 * (1 - k2);
        py = c * k2 + c * (1 - k2);
        qy = c * k1 + ym * (1 - k1);
        qx = k1 * x0 + xm * (1 - k1);
        r.point[0].x = 0;
        r.point[0].y = c;
        r.point[1].x = px;
        r.point[1].y = py;
        r.point[2].x = qx;
        r.point[2].y = qy;
        r.point[3].x = xm;
        r.point[4].x = 0;
        r.point[3].y = ym;
        r.point[4].y = c;
        r.point[5].x = -px;
        r.point[5].y = py;
        r.point[6].x = -qx;
        r.point[6].y = qy;
        r.point[7].x = -xm;
        r.point[7].y = ym;
        r.point[8].x = 0;
        r.point[8].y = -c;
        r.point[9].x = px;
        r.point[9].y = -py;
        r.point[10].y = -qy;
        r.point[10].x = qx;
        r.point[11].x = xm;
        r.point[11].y = -ym;
        r.point[12].x = 0;
        r.point[12].y = -c;
        r.point[13].x = -px;
        r.point[13].y = -py;
        r.point[14].x = -qx;
        r.point[14].y = -qy;
        r.point[15].x = -xm;
        r.point[15].y = -ym;
    }
    return r;
}

int ConvertConicToStandardConic(tag_CDMSCONIC *conic, double *r, double *angle, tag_CDMSPOINT *center)
{
    type = conic->type;
    return _ConvertConicToStandardConic(conic, r, angle, center);
}

void GetEllipseParametersEquation(tag_CDMSCONIC conic, double *ra, double *rb, tag_CDMSPOINT *center, tag_CDMSPOINT *focus,
                                  int *form)
{
    double a[6] HOST_ZERO;
    double angle HOST_ZERO;
    double f, x, y;
    int i;
    type = conic.type;
    _ConvertConicToStandardConic(&conic, a, &angle, center);
    f = sqrt(fabs(-a[2] / a[0] + a[2] / a[1]));
    if (a[2] / a[0] < a[2] / a[1]) {
        *ra = sqrt(-a[2] / a[0]);
        *rb = sqrt(-a[2] / a[1]);
        focus[0].x = -f;
        focus[0].y = 0;
        focus[1].x = f;
        focus[1].y = 0;
        if (_CompareTwoDoubleData(angle, 0) == 0)
            *form = 1;
        else if (_CompareTwoDoubleData(angle, M_PI) == 0)
            *form = 2;
        else
            *form = 0;
    } else {
        *ra = sqrt(-a[2] / a[1]);
        *rb = sqrt(-a[2] / a[0]);
        focus[0].x = 0;
        focus[0].y = -f;
        focus[1].x = 0;
        focus[1].y = f;
        if (_CompareTwoDoubleData(angle, 0) == 0)
            *form = 2;
        else if (_CompareTwoDoubleData(angle, M_PI) == 0)
            *form = 1;
        else
            *form = 0;
    }
    for (i = 0; i < 2; i++) {
        x = focus[i].x;
        focus[i].x = x * cos(angle) - sin(angle) * focus[i].y + center->x;
        focus[i].y = cos(angle) * focus[i].y + x * sin(angle) + center->y;
    }
}

void GetHyperbolaParametersEquation(tag_CDMSCONIC conic, double *ra, double *rb, tag_CDMSPOINT *focus, Tag_CDMSLine *line,
                                    tag_CDMSPOINT *center, int *form)
{
    double a[6] HOST_ZERO;
    double angle HOST_ZERO;
    double x, y;
    int i;
    type = conic.type;
    _ConvertConicToStandardConic(&conic, a, &angle, center);
    if (a[0] * a[2] < 0) {
        *ra = sqrt(-a[2] / a[0]);
        *rb = sqrt(a[2] / a[1]);
        focus[0].x = sqrt(-a[2] / a[0] + a[2] / a[1]);
        focus[0].y = 0;
        focus[1].x = -focus[0].x;
        focus[1].y = 0;
        line[0].x1 = 1;
        line[0].y1 = sqrt(-a[0] / a[1]);
        line[0].x2 = 0;
        line[0].y2 = 0;
        line[1].x1 = -1;
        line[1].y1 = line[0].y1;
        line[1].x2 = 0;
        line[1].y2 = 0;
        if (_CompareTwoDoubleData(angle, 0) == 0)
            *form = 1;
        else if (_CompareTwoDoubleData(angle, M_PI) == 0)
            *form = 2;
        else
            *form = 0;
    } else {
        *ra = sqrt(-a[2] / a[1]);
        *rb = sqrt(a[2] / a[0]);
        focus[0].y = sqrt(-a[2] / a[1] + a[2] / a[0]);
        focus[0].x = 0;
        focus[1].x = 0;
        focus[1].y = -focus[0].y;
        line[0].x1 = sqrt(-a[1] / a[0]);
        line[0].y1 = 1;
        line[0].x2 = 0;
        line[0].y2 = 0;
        line[1].x1 = line[0].x1;
        line[1].y1 = -1;
        line[1].x2 = 0;
        line[1].y2 = 0;
        if (_CompareTwoDoubleData(angle, 0) == 0)
            *form = 2;
        else if (_CompareTwoDoubleData(angle, M_PI) == 0)
            *form = 1;
        else
            *form = 0;
    }
    for (i = 0; i < 2; i++) {
        x = focus[i].x;
        focus[i].x = x * cos(angle) - sin(angle) * focus[i].y + center->x;
        focus[i].y = cos(angle) * focus[i].y + x * sin(angle) + center->y;
        x = line[i].x1;
        line[i].x1 = x * cos(angle) - sin(angle) * line[i].y1 + center->x;
        line[i].y1 = cos(angle) * line[i].y1 + x * sin(angle) + center->y;
        x = line[i].x2;
        line[i].x2 = x * cos(angle) - sin(angle) * line[i].y2 + center->x;
        line[i].y2 = cos(angle) * line[i].y2 + x * sin(angle) + center->y;
    }
}

// *form: 0 rotated, 1 and 2 axis parallel to one of the coordinate axes
void GetParabolaParametersEquation(tag_CDMSCONIC conic, tag_CDMSPOINT *focus, Tag_CDMSLine *line, tag_CDMSPOINT *center,
                                   int *form)
{
    double a[6] HOST_ZERO;
    double angle HOST_ZERO, c, s;
    double x, y, x1, y1, x2, y2;
    tag_CDMSPOINT p[2] HOST_ZERO;
    type = conic.type;
    _ConvertConicToStandardConic(&conic, a, &angle, center);
    if (CompareTwoDoubleData(a[0], 0) != 0) {
        focus->x = 0;
        focus->y = -a[5] / a[0] / 2;
        p[0].x = 0;
        p[0].y = -focus->y;
        p[1].x = 1;
        p[1].y = -focus->y;
        if (_CompareTwoDoubleData(angle, 0) == 0)
            *form = 2;
        else if (_CompareTwoDoubleData(angle, M_PI) == 0)
            *form = 1;
        else
            *form = 0;
    } else {
        focus->x = -a[4] / a[1] / 2;
        focus->y = 0;
        p[0].x = -focus->x;
        p[0].y = 0;
        p[1].x = -focus->x;
        p[1].y = 1;
        if (_CompareTwoDoubleData(angle, 0) == 0)
            *form = 1;
        else if (_CompareTwoDoubleData(angle, M_PI) == 0)
            *form = 2;
        else
            *form = 0;
    }
    x = focus->x;
    focus->x = x * cos(angle) - sin(angle) * focus->y + center->x;
    focus->y = cos(angle) * focus->y + x * sin(angle) + center->y;
    c = cos(angle);
    s = sin(angle);
    x1 = p[0].x * c - s * p[0].y + center->x;
    y1 = c * p[0].y + p[0].x * s + center->y;
    x2 = p[1].x * c - s * p[1].y + center->x;
    y2 = c * p[1].y + p[1].x * s + center->y;
    line->x1 = x1;
    line->y1 = y1;
    line->x2 = x2;
    line->y2 = y2;
}

tag_CDMSPOINT GetFocusOfparabolic(tag_CDMSCONIC conic)
{
    tag_CDMSPOINT r HOST_ZERO;
    double a[6] HOST_ZERO;
    tag_CDMSPOINT center HOST_ZERO;
    double angle HOST_ZERO, c, s;
    double x, y;
    type = conic.type;
    _ConvertConicToStandardConic(&conic, a, &angle, &center);
    if (CompareTwoDoubleData(a[0], 0) != 0) {
        x = 0;
        y = -a[5] / a[0] / 2;
    } else {
        x = -a[4] / a[1] / 2;
        y = 0;
    }
    c = cos(angle);
    s = sin(angle);
    r.y = c * y + s * x + center.y;
    r.x = c * x - s * y + center.x;
    return r;
}

/* Vendor: for a degenerate conic a, angle and center stay unset, the device computes with what was on the stack. Off the
 * device they are 0, and the line has NaN coordinates (0 / 0). */
Tag_CDMSLine GetAlignmentLineOfparabolic(tag_CDMSCONIC conic)
{
    Tag_CDMSLine r HOST_ZERO;
    tag_CDMSPOINT p[2] HOST_ZERO;
    double a[6] HOST_ZERO;
    tag_CDMSPOINT center HOST_ZERO;
    double angle HOST_ZERO, c, s;
    type = conic.type;
    _ConvertConicToStandardConic(&conic, a, &angle, &center);
    if (CompareTwoDoubleData(a[0], 0) != 0) {
        p[0].x = a[5] / a[0] / 2;
        p[0].y = 0;
        p[1].x = a[5] / a[0] / 2;
        p[1].y = 1;
    } else {
        p[0].x = 0;
        p[0].y = a[4] / a[1] / 2;
        p[1].x = 1;
        p[1].y = a[4] / a[1] / 2;
    }
    c = cos(angle);
    s = sin(angle);
    r.x1 = p[0].x * c - s * p[0].y + center.x;
    r.y1 = c * p[0].y + p[0].x * s + center.y;
    r.x2 = p[1].x * c - s * p[1].y + center.x;
    r.y2 = c * p[1].y + p[1].x * s + center.y;
    return r;
}

void GetFocusOfHyperbolic(tag_CDMSCONIC conic, tag_CDMSPOINT *p)
{
    double a[6] HOST_ZERO;
    tag_CDMSPOINT center HOST_ZERO;
    double angle HOST_ZERO;
    double x, y;
    int i;
    type = conic.type;
    _ConvertConicToStandardConic(&conic, a, &angle, &center);
    if (a[0] * a[2] < 0) {
        p[0].x = sqrt(-a[2] / a[0] + a[2] / a[1]);
        p[0].y = 0;
        p[1].x = -p[0].x;
        p[1].y = 0;
    } else {
        p[0].y = sqrt(-a[2] / a[1] + a[2] / a[0]);
        p[0].x = 0;
        p[1].x = 0;
        p[1].y = -p[0].y;
    }
    for (i = 0; i < 2; i++) {
        x = p[i].x;
        p[i].x = x * cos(angle) - sin(angle) * p[i].y + center.x;
        p[i].y = cos(angle) * p[i].y + x * sin(angle) + center.y;
    }
}

void GetAsymptoteLineOfHyperbolic(tag_CDMSCONIC conic, Tag_CDMSLine *line)
{
    double a[6] HOST_ZERO;
    tag_CDMSPOINT center HOST_ZERO;
    double angle HOST_ZERO;
    double x, y;
    int i;
    type = conic.type;
    _ConvertConicToStandardConic(&conic, a, &angle, &center);
    if (a[0] * a[2] < 0) {
        line[0].x1 = 1;
        line[0].y1 = sqrt(-a[1] * a[0]);
        line[0].x2 = 0;
        line[0].y2 = 0;
        line[1].x1 = -1;
        line[1].y1 = line[0].y1;
        line[1].x2 = 0;
        line[1].y2 = 0;
    } else {
        line[0].x1 = sqrt(-a[1] * a[0]);
        line[0].y1 = 1;
        line[0].x2 = 0;
        line[0].y2 = 0;
        line[1].x1 = line[0].x1;
        line[1].y1 = -1;
        line[1].x2 = 0;
        line[1].y2 = 0;
    }
    for (i = 0; i < 2; i++) {
        x = line[i].x1;
        line[i].x1 = x * cos(angle) - sin(angle) * line[i].y1 + center.x;
        line[i].y1 = cos(angle) * line[i].y1 + x * sin(angle) + center.y;
        x = line[i].x2;
        line[i].x2 = x * cos(angle) - sin(angle) * line[i].y2 + center.x;
        line[i].y2 = cos(angle) * line[i].y2 + x * sin(angle) + center.y;
    }
}

double GetLongAxisOfEllipse(tag_CDMSCONIC conic)
{
    double a[6] HOST_ZERO;
    tag_CDMSPOINT center HOST_ZERO;
    double angle HOST_ZERO;
    type = conic.type;
    _ConvertConicToStandardConic(&conic, a, &angle, &center);
    if (a[2] / a[0] < a[2] / a[1])
        return sqrt(-a[2] / a[0]);
    else
        return sqrt(-a[2] / a[1]);
}

// half axes
double GetShortAxisOfEllipse(tag_CDMSCONIC conic)
{
    double a[6] HOST_ZERO;
    tag_CDMSPOINT center HOST_ZERO;
    double angle HOST_ZERO;
    type = conic.type;
    _ConvertConicToStandardConic(&conic, a, &angle, &center);
    if (a[2] / a[0] < a[2] / a[1])
        return sqrt(-a[2] / a[1]);
    else
        return sqrt(-a[2] / a[0]);
}

void GetAlignmentLineOfEllipse(tag_CDMSCONIC conic, Tag_CDMSLine *line)
{
    double a[6] HOST_ZERO;
    tag_CDMSPOINT center HOST_ZERO;
    double angle HOST_ZERO;
    double f, k, x, y;
    int i;
    type = conic.type;
    _ConvertConicToStandardConic(&conic, a, &angle, &center);
    if (a[2] / a[0] < a[2] / a[1]) {
        k = -a[2] / a[0];
        x = -a[2] / a[1];
        f = sqrt(fabs(k - x));
        line[0].x1 = -k / f;
        line[0].y1 = 0;
        line[0].x2 = -k / f;
        line[0].y2 = 1;
        line[1].x1 = k / f;
        line[1].y1 = 0;
        line[1].x2 = k / f;
        line[1].y2 = 1;
    } else {
        k = -a[2] / a[1];
        x = -a[2] / a[0];
        f = sqrt(fabs(k - x));
        line[0].x1 = 0;
        line[0].y1 = -k / f;
        line[0].x2 = 1;
        line[0].y2 = -k / f;
        line[1].x1 = 0;
        line[1].y1 = k / f;
        line[1].x2 = 1;
        line[1].y2 = k / f;
    }
    for (i = 0; i < 2; i++) {
        x = line[i].x1;
        line[i].x1 = x * cos(angle) - sin(angle) * line[i].y1 + center.x;
        line[i].y1 = cos(angle) * line[i].y1 + x * sin(angle) + center.y;
        x = line[i].x2;
        line[i].x2 = x * cos(angle) - sin(angle) * line[i].y2 + center.x;
        line[i].y2 = cos(angle) * line[i].y2 + x * sin(angle) + center.y;
    }
}

// sic: half axis / focal distance, the reciprocal
double GetEccentricityEOfEllipse(tag_CDMSCONIC conic)
{
    double a[6] HOST_ZERO;
    tag_CDMSPOINT center HOST_ZERO;
    double angle HOST_ZERO;
    double f;
    type = conic.type;
    _ConvertConicToStandardConic(&conic, a, &angle, &center);
    f = sqrt(fabs(-a[2] / a[0] + a[2] / a[1]));
    if (a[2] / a[0] < a[2] / a[1])
        return sqrt(-a[2] / a[0]) / f;
    else
        return sqrt(-a[2] / a[1]) / f;
}

void GetFocusOfEllipse(tag_CDMSCONIC conic, tag_CDMSPOINT *p)
{
    double a[6] HOST_ZERO;
    tag_CDMSPOINT center HOST_ZERO;
    double angle HOST_ZERO;
    double f, x, y;
    int i;
    type = conic.type;
    _ConvertConicToStandardConic(&conic, a, &angle, &center);
    f = sqrt(fabs(-a[2] / a[0] + a[2] / a[1]));
    if (a[2] / a[0] < a[2] / a[1]) {
        p[0].x = -f;
        p[0].y = 0;
        p[1].x = f;
        p[1].y = 0;
    } else {
        p[0].x = 0;
        p[0].y = -f;
        p[1].x = 0;
        p[1].y = f;
    }
    for (i = 0; i < 2; i++) {
        x = p[i].x;
        p[i].x = x * cos(angle) - sin(angle) * p[i].y + center.x;
        p[i].y = cos(angle) * p[i].y + x * sin(angle) + center.y;
    }
}

tag_CDMSPOINT *GetPointOnEllipse(tag_CDMSCONIC conic, int count)
{
    double a[6] HOST_ZERO;
    tag_CDMSPOINT center HOST_ZERO;
    double angle HOST_ZERO;
    double rx, ry, t, step, x, y, c, s;
    int i;
    tag_CDMSPOINT *p;
    type = conic.type;
    p = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT) * count);
    if (p == 0)
        return 0;
    _ConvertConicToStandardConic(&conic, a, &angle, &center);
    rx = sqrt(-a[2] / a[0]);
    ry = sqrt(-a[2] / a[1]);
    step = 2 * M_PI / count;
    t = 0;
    for (i = 0; i < count; i++) {
        p[i].x = rx * cos(t);
        p[i].y = ry * sin(t);
        t += step;
    }
    for (i = 0; i < count; i++) {
        x = p[i].x;
        c = cos(angle);
        s = sin(angle);
        y = p[i].y;
        p[i].x = x * c - s * y + center.x;
        p[i].y = c * y + x * s + center.y;
    }
    return p;
}

tag_CDMSPOINT GetCenterPointOfConic(tag_CDMSCONIC conic)
{
    return _GetCenterPointOfConic(conic);
}

Tag_CDMSLine ParallDiameterOfConic(tag_CDMSCONIC conic, Tag_CDMSLine line)
{
    tag_CDMSPOINT p = _GetCenterPointOfConic(conic);
    return _Line(p, line);
}

Tag_CDMSLine PerpendicularDiameterOfConic(tag_CDMSCONIC conic, Tag_CDMSLine line)
{
    tag_CDMSPOINT p = _GetCenterPointOfConic(conic);
    return _Perpendicular(p, line);
}

tag_CDMSPOINT _GetCenterPointOfConic(tag_CDMSCONIC conic)
{
    double a[6] HOST_ZERO;
    tag_CDMSPOINT center HOST_ZERO;
    double angle HOST_ZERO;
    type = conic.type;
    _ConvertConicToStandardConic(&conic, a, &angle, &center);
    return center;
}

// coefficients in the system of the axes, angle and centre of that system; 0 if there is none
int _ConvertConicToStandardConic(tag_CDMSCONIC *conic, double *r, double *angle, tag_CDMSPOINT *center)
{
    double C = conic->a[3], A = conic->a[0], B = conic->a[1], E = conic->a[5], D = conic->a[4], F = conic->a[2];
    if (_CompareTwoDoubleData(A * B - C * C, 0) != 0) {
        ConvertCenterConicToStandardConic(conic->a, r, angle, center);
        return 1;
    } else if (_CompareTwoDoubleData(A * B * F - A * E * E + 2 * C * D * E - F * C * C - B * D * D, 0) != 0) {
        ConvertNoCenterConicToStandardConic(conic->a, r, angle, center);
        return 1;
    }
    return 0;
}

void ConvertCenterConicToStandardConic(double *a, double *r, double *angle, tag_CDMSPOINT *center)
{
    double d = a[0] * a[1] - a[3] * a[3];
    if (type == CONIC_CIRCLE || _CompareTwoDoubleData(a[3], 0) == 0) {
        *angle = 0;
    } else {
        double s[2];
        double k1, k2;
        _solveQuadratic(1, -(a[0] + a[1]), d, s);
        k2 = (s[1] - a[0]) / a[3];
        k1 = (s[0] - a[0]) / a[3];
        if (k1 < 0 && k2 > 0)
            *angle = atan(k2);
        else if (k2 < k1 && k2 > 0)
            *angle = atan(k2);
        else if (k2 < k1 && k1 < 0)
            *angle = atan(k2);
        else
            *angle = atan(k1);
    }
    center->x = (a[3] * a[5] - a[1] * a[4]) / d;
    center->y = (a[3] * a[4] - a[0] * a[5]) / d;
    r[0] = a[0] * cos(*angle) * cos(*angle) + 2 * a[3] * cos(*angle) * sin(*angle)
           + a[1] * sin(*angle) * sin(*angle);
    r[1] = a[0] * sin(*angle) * sin(*angle) - 2 * a[3] * cos(*angle) * sin(*angle)
           + a[1] * cos(*angle) * cos(*angle);
    r[2] = a[0] * center->x * center->x + 2 * a[3] * center->x * center->y
           + a[1] * center->y * center->y + 2 * a[4] * center->x + 2 * a[5] * center->y + a[2];
    r[3] = 0;
    r[4] = 0;
    r[5] = 0;
}

// parabola: rotates by *angle, r[] are the coefficients in the rotated system
void ConvertNoCenterConicToStandardConic(double *a, double *r, double *angle, tag_CDMSPOINT *center)
{
    double y, d, x, e, f;
    double A = a[0], C = a[3], D = a[4], B = a[1], E = a[5], F = a[2];
    if (_CompareTwoDoubleData(C, 0) != 0) {
        d = B * pow(A, 4) - pow(A, 3) * pow(C, 2) - 2 * pow(C, 4) * A + pow(C, 2) * A * pow(B, 2) - B * pow(C, 4)
            + 2 * pow(A, 2) * pow(C, 2) * B;
        e = -4 * pow(C, 3) * E * A - 2 * C * E * pow(A, 3) + 2 * pow(C, 2) * D * pow(B, 2) - 2 * pow(C, 3) * E * B
            + 4 * A * pow(C, 2) * D * B + 2 * B * pow(A, 3) * D;
        f = -2 * C * E * D * pow(A, 2) + F * pow(C, 2) * pow(A, 2) - 2 * pow(C, 2) * pow(E, 2) * A + pow(D, 2) * B * pow(A, 2)
            - pow(C, 2) * B * pow(E, 2) + F * pow(C, 2) * pow(B, 2) + F * 2 * pow(C, 2) * B * A;
        if (fabs(d) > 1e-7) {
            x = (-(e - sqrt(pow(e, 2) - 4 * d * f)) / 2 / d);
            y = -(x * pow(A, 2) + A * D + x * pow(C, 2) + C * E) / C / (A + B);
            double x2 = -(e + sqrt(pow(e, 2) - 4 * d * f)) / 2 / d;
        } else {
            double t94 = -f / e;
            x = t94;
            y = -(x * pow(A, 2) + A * D + x * pow(C, 2) + C * E) / C / (A + B);
        }
    } else {
        if (!(_CompareTwoDoubleData(B, 0) != 0)) {
            x = -D / A;
            y = (pow(D, 2) / A - F) / 2 / E;
        } else {
            y = -E / B;
            x = (pow(E, 2) / B - F) / 2 / D;
        }
    }
    if (_CompareTwoDoubleData(a[3], 0) != 0) {
        double k = a[1] / a[3];
        double m = -a[0] / a[3];
        *angle = M_PI / 4;
        if (k > 0)
            *angle = atan(k);
        else
            *angle = atan(m);
    } else {
        *angle = 0;
    }
    r[0] = a[0] * cos(*angle) * cos(*angle) + 2 * a[3] * cos(*angle) * sin(*angle)
           + a[1] * sin(*angle) * sin(*angle);
    r[1] = a[0] * sin(*angle) * sin(*angle) + -2 * a[3] * cos(*angle) * sin(*angle)
           + a[1] * cos(*angle) * cos(*angle);
    r[2] = 0;
    r[3] = 0;
    D += x * A + y * C;
    E += x * C + y * B;
    r[4] = D * cos(*angle) + E * sin(*angle);
    r[5] = -D * sin(*angle) + E * cos(*angle);
    center->x = x;
    center->y = y;
}

// conic through five points, as in GeoGebra's AlgoConicFivePoints
tag_CDMSCONIC FivePointcomputeConic(tag_CDMSPOINT *point)
{
    double A[9], B[9], C[9];
    double (*pa)[3] = (double (*)[3])A, (*pb)[3] = (double (*)[3])B, (*pc)[3] = (double (*)[3])C;
    tag_CDMSCONIC r HOST_ZERO;
    GeoVec3D line[4];
    GeoVec3D p[5];
    double l, m;
    int i, j;
    p[0].x = point[0].x;
    p[0].y = point[0].y;
    p[0].z = 1;
    p[1].x = point[1].x;
    p[1].y = point[1].y;
    p[1].z = 1;
    p[2].x = point[2].x;
    p[2].y = point[2].y;
    p[2].z = 1;
    p[3].x = point[3].x;
    p[3].y = point[3].y;
    p[3].z = 1;
    p[4].x = point[4].x;
    p[4].y = point[4].y;
    p[4].z = 1;
    line[0] = crossProduct(p[0], p[1]);
    line[1] = crossProduct(p[2], p[3]);
    line[2] = crossProduct(p[0], p[2]);
    line[3] = crossProduct(p[1], p[3]);
    lineProduct(line[0], line[1], A);
    lineProduct(line[2], line[3], B);
    l = evaluate(B, p[4]);
    m = -evaluate(A, p[4]);
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            pc[i][j] = l * pa[i][j] + m * pb[i][j];
    matrix[0] = C[0];
    matrix[1] = C[4];
    matrix[2] = C[8];
    matrix[3] = (C[1] + C[3]) / 2;
    matrix[4] = (C[2] + C[6]) / 2;
    matrix[5] = (C[5] + C[7]) / 2;
    classifyConicOfConic();
    r.type = type;
    for (i = 0; i < 5; i++)
        r.a[i] = matrix[i];
    for (i = 0; i < 6; i++)
        r.a[i] = matrix[i];
    return r;
}

static void singlePointOfConic(void)
{
    type = CONIC_SINGLE_POINT;
    singlePoint.x = b.x;
    singlePoint.y = b.y;
    singlePoint.z = 1;
}

static void ellipse(double *mu)
{
    if (mu[0] > mu[1]) {
        // swap eigenvectors and mu
        temp = mu[0];
        mu[0] = mu[1];
        mu[1] = temp;
        temp = eigenvecX;
        eigenvecX = -eigenvecY;
        eigenvecY = temp;
    }
    setEigenvectorsOfConic();
    if (KernelIsEqual(mu[0], mu[1])) {
        type = CONIC_CIRCLE;
        halfAxes[0] = sqrt(1 / mu[0]);
        halfAxes[1] = halfAxes[0];
        linearEccentricity = 0;
    } else {
        type = CONIC_ELLIPSE;
        mu[0] = 1 / mu[0];
        mu[1] = 1 / mu[1];
        halfAxes[0] = sqrt(mu[0]);
        halfAxes[1] = sqrt(mu[1]);
        linearEccentricity = sqrt(mu[0] - mu[1]);
    }
}

static void hyperbola(double *mu)
{
    type = CONIC_HYPERBOLA;
    if (mu[0] < 0) {
        // swap eigenvectors and mu
        temp = mu[0];
        mu[0] = mu[1];
        mu[1] = temp;
        temp = eigenvecX;
        eigenvecX = -eigenvecY;
        eigenvecY = temp;
    }
    setEigenvectorsOfConic();
    mu[0] = 1 / mu[0];
    mu[1] = -1 / mu[1];
    halfAxes[0] = sqrt(mu[0]);
    halfAxes[1] = sqrt(mu[1]);
    linearEccentricity = sqrt(mu[0] + mu[1]);
}

static void classifyMidpointConicOfConic(void)
{
    double beta;
    if (KernelIsZero(matrix[3])) {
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
    beta = matrix[4] * b.x + matrix[5] * b.y + matrix[2];
    if (KernelIsZero(beta)) {
        setEigenvectorsOfConic();
        mu[0] = eigenval[0] / eigenval[1];
        if (KernelIsZero(mu[0])) {
            mu[0] = 0;
        } else if (mu[0] < 0) {
            mu[0] = sqrt(-mu[0]);
        } else {
            singlePointOfConic();
            return;
        }
        intersectingLinesOfConic(mu);
    } else {
        mu[0] = -eigenval[0] / beta;
        mu[1] = -eigenval[1] / beta;
        if (detS < 0) {
            hyperbola(mu);
        } else {
            if (mu[0] > 0 && mu[1] > 0)
                ellipse(mu);
            else
                empty();
        }
    }
}

static void parallelLinesOfConic(double *mu)
{
    type = CONIC_PARALLEL_LINES;
    nx = -eigenvec[0].y;
    ny = eigenvec[0].x;
    temp1 = nx * b.x + ny * b.y;
    lines[0].x = nx;
    lines[0].y = ny;
    lines[1].x = nx;
    lines[1].y = ny;
    temp2 = mu[0] - temp1;
    if (fabs(lines[0].z - temp2) < fabs(lines[1].z - temp2)) {
        lines[0].z = temp2;
        lines[1].z = -temp1 - mu[0];
    } else {
        lines[0].z = -temp1 - mu[0];
        lines[1].z = temp2;
    }
}

static void setParabolicEigenvectorsOfConic(void)
{
    vecLength = GeoVec2DLength(eigenvecX, eigenvecY);
    if (vecLength != 1) {
        eigenvecX = eigenvecX / vecLength;
        eigenvecY = eigenvecY / vecLength;
    }
    eigenvec[0].x = eigenvecX;
    eigenvec[0].y = eigenvecY;
    eigenvec[1].x = -eigenvecY;
    eigenvec[1].y = eigenvecX;
}

static void parabola(void)
{
    type = CONIC_PARABOLA;
    temp2 = c.y / lambda;
    temp1 = (c.y * temp2 - matrix[2]) / (2 * c.x);
    b.y = temp1 * eigenvecY - temp2 * eigenvecX;
    b.x = temp2 * eigenvecY + temp1 * eigenvecX;
    setParabolicEigenvectorsOfConic();
    p = -c.x / lambda;
    if (p < 0) {
        eigenvec[0].x = -eigenvec[0].x;
        eigenvec[0].y = -eigenvec[0].y;
        p = -p;
    }
}

static void handleSzeroOfConic(void)
{
    if (KernelIsZero(matrix[4])) {
        if (KernelIsZero(matrix[5])) {
            empty();
            return;
        }
        b.x = 0;
        b.y = matrix[2] / (-2 * matrix[5]);
    } else {
        b.x = matrix[2] / (-2 * matrix[4]);
        b.y = 0;
    }
    eigenvecX = matrix[5];
    eigenvecY = -matrix[4];
    setEigenvectorsOfConic();
    doubleLineOfConic();
}

static void classifyParabolicConicOfConic(void)
{
    if (KernelIsZero(matrix[3])) {
        if (KernelIsZero(matrix[0])) {
            if (KernelIsZero(matrix[1])) {
                handleSzeroOfConic();
                return;
            }
            lambda = matrix[1];
            eigenvecX = 1;
            eigenvecY = 0;
            c.x = matrix[4];
            c.y = matrix[5];
        } else {
            lambda = matrix[0];
            eigenvecX = 0;
            eigenvecY = 1;
            c.x = matrix[5];
            c.y = -matrix[4];
        }
    } else {
        lambda = matrix[0] + matrix[1];
        vecLength = GeoVec2DLength(matrix[3], matrix[0]);
        eigenvecX = matrix[3] / vecLength;
        eigenvecY = -matrix[0] / vecLength;
        c.x = eigenvecX * matrix[4] + eigenvecY * matrix[5];
        c.y = eigenvecX * matrix[5] - eigenvecY * matrix[4];
    }
    if (KernelIsZero(c.x)) {
        setEigenvectorsOfConic();
        temp = c.y / lambda;
        b.x = temp * eigenvecY;
        b.y = -temp * eigenvecX;
        mu[0] = -temp * temp + matrix[2] / lambda;
        if (KernelIsZero(mu[0])) {
            doubleLineOfConic();
        } else if (mu[0] < 0) {
            mu[0] = sqrt(-mu[0]);
            parallelLinesOfConic(mu);
        } else {
            empty();
        }
    } else {
        parabola();
    }
}

static void classifyConicOfConic(void)
{
    int i;
    double absCoeff, factor;
    int aboutZero = 1;
    maxCoeffAbs = 0;
    for (i = 0; i < 6; i++) {
        absCoeff = fabs(matrix[i]);
        aboutZero = aboutZero && absCoeff < 1e-5;
        maxCoeffAbs = absCoeff < maxCoeffAbs ? maxCoeffAbs : absCoeff;
    }
    if (aboutZero) {
        empty();
        return;
    }
    // huge or tiny coefficients?
    if (maxCoeffAbs > 10000) {
        factor = 0.1;
        while (maxCoeffAbs * factor > 10000)
            factor = factor / 10;
        maxCoeffAbs = maxCoeffAbs * factor;
        for (i = 0; i < 6; i++)
            matrix[i] = matrix[i] * factor;
    } else if (maxCoeffAbs < 0.01) {
        factor = 10;
        while (maxCoeffAbs * factor < 0.01)
            factor = factor * 10;
        maxCoeffAbs = maxCoeffAbs * factor;
        for (i = 0; i < 6; i++)
            matrix[i] = matrix[i] * factor;
    }
    // det(S) distinguishes between parabolic and midpoint conics
    if (KernelIsEqual(matrix[0] * matrix[1], matrix[3] * matrix[3])) {
        classifyParabolicConicOfConic();
    } else {
        detS = matrix[0] * matrix[1] - matrix[3] * matrix[3];
        classifyMidpointConicOfConic();
    }
}

void DMSClassifyConic(tag_CDMSCONIC *conic)
{
    matrix[0] = conic->a[0];
    matrix[1] = conic->a[1];
    matrix[2] = conic->a[2];
    matrix[3] = conic->a[3];
    matrix[4] = conic->a[4];
    matrix[5] = conic->a[5];
    classifyConicOfConic();
    conic->type = type;
}

tag_CDMSCONIC Matrix_of_ellipse(tag_CDMSPOINT p1, tag_CDMSPOINT p2, double d1, int *ok)
{
    tag_CDMSCONIC r HOST_ZERO;
    double d;
    *ok = 1;
    d = sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
    if (d1 < 0.001) {
        *ok = 0;
        return r;
    }
    if (d < 0.001) {
        *ok = 0;
        return r;
    }
    if (d1 - d <= 1e-6) {
        *ok = 0;
        return r;
    }
    return _Matrix_of_ellipse(p1, p2, d1);
}

tag_CDMSCONIC Ellipse_3_points(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3, int *ok)
{
    tag_CDMSCONIC r HOST_ZERO;
    double d1, d2, d;
    *ok = 1;
    d1 = sqrt((p3.x - p1.x) * (p3.x - p1.x) + (p3.y - p1.y) * (p3.y - p1.y));
    d2 = sqrt((p3.x - p2.x) * (p3.x - p2.x) + (p3.y - p2.y) * (p3.y - p2.y));
    d1 = d1 + d2;
    d = sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
    if (d1 < 0.001) {
        *ok = 0;
        return r;
    }
    if (d < 0.001) {
        *ok = 0;
        return r;
    }
    if (d1 - d <= 1e-6) {
        *ok = 0;
        return r;
    }
    return _Matrix_of_ellipse(p1, p2, d1);
}

// foci p1, p2, distance sum d
tag_CDMSCONIC _Matrix_of_ellipse(tag_CDMSPOINT p1, tag_CDMSPOINT p2, double d)
{
    tag_CDMSCONIC r HOST_ZERO;
    double x1 = p1.x, y1 = p1.y, x2 = p2.x, y2 = p2.y, a = d / 2;
    r.a[0] = 8 * x1 * x2 - 4 * x2 * x2 - 4 * x1 * x1 + 16 * a * a;
    r.a[1] = 16 * a * a + (-4 * y2 * y2 - 4 * y1 * y1) + 8 * y1 * y2;
    r.type = CONIC_ELLIPSE;
    r.a[2] = 2 * x1 * x1 * x2 * x2 + 2 * x1 * x1 * y2 * y2 + 2 * y1 * y1 * x2 * x2 + 2 * y1 * y1 * y2 * y2
             + 8 * a * a * x1 * x1 + 8 * a * a * y1 * y1 + 8 * a * a * x2 * x2 + 8 * a * a * y2 * y2 - 2 * x1 * x1 * y1 * y1
             - 2 * x2 * x2 * y2 * y2 - 16 * pow(a, 4) - pow(x1, 4) - pow(y1, 4) - pow(x2, 4) - pow(y2, 4);
    r.a[3] = 4 * x1 * y2 + 4 * y1 * x2 - 4 * x1 * y1 - 4 * x2 * y2;
    r.a[4] = 2 * pow(x1, 3) + 2 * pow(x2, 3) - 2 * x1 * pow(x2, 2) - 2 * x1 * pow(y2, 2) - 2 * pow(x1, 2) * x2 - 2 * pow(y1, 2) * x2
             - 8 * pow(a, 2) * x1 - 8 * pow(a, 2) * x2 + 2 * x1 * pow(y1, 2) + 2 * x2 * pow(y2, 2);
    r.a[5] = 2 * pow(y1, 3) + 2 * pow(y2, 3) - 2 * pow(x1, 2) * y2 - 2 * y1 * pow(x2, 2) - 2 * y1 * pow(y2, 2) - 2 * pow(y1, 2) * y2
             - 8 * pow(a, 2) * y1 - 8 * pow(a, 2) * y2 + 2 * pow(x1, 2) * y1 + 2 * pow(x2, 2) * y2;
    return r;
}

tag_CDMSCONIC Matrix_of_hyperbolic(tag_CDMSPOINT p1, tag_CDMSPOINT p2, double d1, int *ok)
{
    tag_CDMSCONIC r HOST_ZERO;
    double d;
    *ok = 1;
    d = sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
    if (d1 < 0.001) {
        *ok = 0;
        return r;
    }
    if (d < 0.001) {
        *ok = 0;
        return r;
    }
    if (d - d1 <= 1e-6) {
        *ok = 0;
        return r;
    }
    return _Matrix_of_hyperbolic(p1, p2, d1);
}

// foci p1, p2, a point p3; *ok is 0 if there is no hyperbola
tag_CDMSCONIC Hyperbolic_3_points(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3, int *ok)
{
    tag_CDMSCONIC r HOST_ZERO;
    double d1, d2, d;
    *ok = 1;
    d1 = sqrt((p3.x - p1.x) * (p3.x - p1.x) + (p3.y - p1.y) * (p3.y - p1.y));
    d2 = sqrt((p3.x - p2.x) * (p3.x - p2.x) + (p3.y - p2.y) * (p3.y - p2.y));
    d1 = fabs(d1 - d2);
    d = sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
    if (d1 < 0.001) {
        *ok = 0;
        return r;
    }
    if (d < 0.001) {
        *ok = 0;
        return r;
    }
    if (d - d1 <= 1e-6) {
        *ok = 0;
        return r;
    }
    return _Matrix_of_hyperbolic(p1, p2, d1);
}

// foci p1, p2, distance difference d
tag_CDMSCONIC _Matrix_of_hyperbolic(tag_CDMSPOINT p1, tag_CDMSPOINT p2, double d)
{
    tag_CDMSCONIC r HOST_ZERO;
    double x1 = p1.x, y1 = p1.y, x2 = p2.x, y2 = p2.y, a = d / 2;
    r.a[0] = -4 * x2 * x2 - 4 * x1 * x1 + 16 * a * a + 8 * x1 * x2;
    r.a[1] = 16 * a * a + (-4 * y2 * y2 - 4 * y1 * y1) + 8 * y1 * y2;
    r.a[2] = 2 * x1 * x1 * x2 * x2 + 2 * x1 * x1 * y2 * y2 + 2 * y1 * y1 * x2 * x2 + 2 * y1 * y1 * y2 * y2
             + 8 * a * a * x1 * x1 + 8 * a * a * y1 * y1 + 8 * a * a * x2 * x2 + 8 * a * a * y2 * y2 - 2 * x1 * x1 * y1 * y1
             - 16 * pow(a, 4) - pow(x1, 4) - pow(y1, 4) - pow(x2, 4) - pow(y2, 4) - 2 * x2 * x2 * y2 * y2;
    r.a[3] = 4 * x1 * y2 + 4 * y1 * x2 - 4 * x1 * y1 - 4 * x2 * y2;
    r.a[4] = 2 * pow(x1, 3) - 2 * x1 * x2 * x2 - 2 * x1 * y2 * y2 - 2 * x1 * x1 * x2 - 2 * y1 * y1 * x2 - 8 * a * a * x1
             - 8 * a * a * x2 + 2 * x1 * y1 * y1 + 2 * x2 * y2 * y2 + 2 * pow(x2, 3);
    r.a[5] = -2 * x1 * x1 * y2 - 2 * y1 * x2 * x2 - 2 * y1 * y2 * y2 - 2 * y1 * y1 * y2 - 8 * a * a * y1 - 8 * a * a * y2
             + 2 * x1 * x1 * y1 + 2 * x2 * x2 * y2 + 2 * pow(y1, 3) + 2 * pow(y2, 3);
    r.type = CONIC_HYPERBOLA;
    return r;
}

// intersections with the four edges of the screen
void GetIntersectOfConicWithScreen(tag_CDMSCONIC conic, double left, double bottom, double right, double top,
                                   tag_CDMSPOINT *p, int *count)
{
    Tag_CDMSLine line HOST_ZERO;
    tag_CDMSPOINT *q;
    int n = 0;
    line.x1 = left;
    line.y1 = top;
    line.x2 = right;
    line.y2 = top;
    line.a = 0;
    line.b = 1;
    line.c = -top;
    line.type = 1;
    q = _IntersectLineConic(line, conic);
    if (q != 0) {
        if (_CompareTwoPoint(q[0], q[1]) == 1) {
            p[n] = q[0];
            n++;
        } else {
            p[n] = q[0];
            n++;
            p[n] = q[1];
            n++;
        }
        free(q);
    }
    line.x1 = left;
    line.y1 = bottom;
    line.x2 = right;
    line.y2 = bottom;
    line.a = 0;
    line.b = 1;
    line.c = -bottom;
    line.type = 1;
    q = _IntersectLineConic(line, conic);
    if (q != 0) {
        if (_CompareTwoPoint(q[0], q[1]) == 1) {
            p[n] = q[0];
            n++;
        } else {
            p[n] = q[0];
            n++;
            p[n] = q[1];
            n++;
        }
        free(q);
    }
    line.x1 = left;
    line.y1 = bottom;
    line.x2 = left;
    line.y2 = top;
    line.a = 1;
    line.b = 0;
    line.c = -left;
    line.type = 1;
    q = _IntersectLineConic(line, conic);
    if (q != 0) {
        if (_CompareTwoPoint(q[0], q[1]) == 1) {
            p[n] = q[0];
            n++;
        } else {
            p[n] = q[0];
            n++;
            p[n] = q[1];
            n++;
        }
        free(q);
    }
    line.x1 = right;
    line.y1 = bottom;
    line.x2 = right;
    line.y2 = top;
    line.a = 1;
    line.b = 0;
    line.c = -right;
    line.type = 1;
    q = _IntersectLineConic(line, conic);
    if (q != 0) {
        if (_CompareTwoPoint(q[0], q[1]) == 1) {
            p[n] = q[0];
            n++;
        } else {
            p[n] = q[0];
            n++;
            p[n] = q[1];
            n++;
        }
        free(q);
    }
    *count = n;
}

tag_CDMSPOINTLIST GetPointOnStandardParabolaConic(tag_CDMSCONIC conic, double angle, tag_CDMSPOINT center,
                                                  tag_CDMSPOINT *p, int count)
{
    tag_CDMSPOINTLIST r HOST_ZERO;
    int i, k = 0;
    double c0, s0, x, y;
    for (i = 0; i < count; i++) {
        s0 = sin(angle);
        c0 = cos(angle);
        x = p[i].x;
        p[i].x = s0 * p[i].y - center.x * c0 - center.y * s0 + x * c0;
        p[i].y = p[i].y * c0 - x * s0 - center.y * c0 + center.x * s0;
    }
    r.count = 4;
    if (CompareTwoDoubleData(conic.a[0], 0) != 0) {
        if (conic.a[5] * conic.a[0] > 0) {
            for (i = 0; i < count; i++)
                if (p[i].y < p[k].y)
                    k = i;
        } else {
            for (i = 0; i < count; i++)
                if (p[k].y < p[i].y)
                    k = i;
        }
        x = p[k].x;
        y = p[k].y;
        r.point[0].y = y;
        r.point[0].x = x;
        r.point[1].x = x / 3;
        r.point[1].y = -y / 3;
        r.point[2].y = -y / 3;
        r.point[2].x = -x / 3;
        r.point[3].y = y;
        r.point[3].x = -x;
    } else {
        if (conic.a[5] * conic.a[0] > 0) {
            for (i = 0; i < count; i++)
                if (p[i].x < p[k].x)
                    k = i;
        } else {
            for (i = 0; i < count; i++)
                if (p[i].x > p[k].x)
                    k = i;
        }
        x = p[k].x;
        y = p[k].y;
        r.point[0].x = x;
        r.point[0].y = y;
        r.point[1].x = -x / 3;
        r.point[1].y = y / 3;
        r.point[2].x = -x / 3;
        r.point[2].y = -y / 3;
        r.point[3].x = x;
        r.point[3].y = -y;
    }
    return r;
}

void ConvertToOrignalPointCoordinate(tag_CDMSPOINTLIST *list, double angle, tag_CDMSPOINT center)
{
    int i;
    double c, s, x, y;
    for (i = 0; i < list->count; i++) {
        c = cos(angle);
        s = sin(angle);
        x = list->point[i].x;
        y = list->point[i].y;
        list->point[i].x = x * c - s * y + center.x;
        list->point[i].y = center.y + (c * y + x * s);
    }
}

// end points and control points of the four Bezier curves
tag_CDMSPOINTLIST GetPointOnStandardEllipseConic(tag_CDMSCONIC conic)
{
    tag_CDMSPOINTLIST r HOST_ZERO;
    double a = sqrt(-conic.a[2] / conic.a[0]);
    double c = sqrt(-conic.a[2] / conic.a[1]);
    double k = 0.5522847498307935;      // 4 * (sqrt(2) - 1) / 3
    r.count = 16;
    r.point[0].x = 0;
    r.point[0].y = c;
    r.point[1].x = a * k + 0 * (1 - k);
    r.point[1].y = c * k + c * (1 - k);
    r.point[2].x = a * k + a * (1 - k);
    r.point[2].y = c * k + 0 * (1 - k);
    r.point[3].x = a;
    r.point[3].y = 0;
    r.point[4].x = 0;
    r.point[4].y = -c;
    r.point[5].x = r.point[1].x;
    r.point[5].y = -r.point[1].y;
    r.point[6].x = r.point[2].x;
    r.point[6].y = -r.point[2].y;
    r.point[7].x = a;
    r.point[7].y = 0;
    r.point[8].x = 0;
    r.point[8].y = c;
    r.point[9].x = -r.point[1].x;
    r.point[9].y = r.point[1].y;
    r.point[10].x = -r.point[2].x;
    r.point[10].y = r.point[2].y;
    r.point[11].x = -a;
    r.point[11].y = 0;
    r.point[12].x = 0;
    r.point[12].y = -c;
    r.point[13].x = -r.point[1].x;
    r.point[13].y = -r.point[1].y;
    r.point[14].x = -r.point[2].x;
    r.point[14].y = -r.point[2].y;
    r.point[15].x = -a;
    r.point[15].y = 0;
    return r;
}

static void setEigenvectorsOfConic(void)
{
    vecLength = GeoVec2DLength(eigenvecX, eigenvecY);
    if (vecLength != 1) {
        eigenvecX = eigenvecX / vecLength;
        eigenvecY = eigenvecY / vecLength;
    }
    eigenvec[0].x = eigenvecX;
    eigenvec[0].y = eigenvecY;
    eigenvec[1].x = -eigenvecY;
    eigenvec[1].y = eigenvecX;
}

void GetCircleParametersEquation(tag_CDMSCONIC conic, double *radius, tag_CDMSPOINT *center)
{
    center->x = -conic.a[4] / conic.a[0];
    center->y = -conic.a[5] / conic.a[0];
    *radius = sqrt(center->x * center->x + center->y * center->y - conic.a[2] / conic.a[0]);
}

double GeoVec2DLength(double x, double y)
{
    return sqrt(x * x + y * y);
}

// divides by the first coefficient that is not 0
tag_CDMSCONIC SymplifyCoeffOfConic(tag_CDMSCONIC conic)
{
    tag_CDMSCONIC r HOST_ZERO;
    double a[6] HOST_ZERO;
    int i, j;
    r = conic;
    a[0] = conic.a[1];
    a[1] = conic.a[0];
    a[2] = conic.a[3];
    a[3] = conic.a[5];
    a[4] = conic.a[4];
    a[5] = conic.a[2];
    if (conic.type == CONIC_SINGLE_POINT || conic.type == CONIC_EMPTY)
        return r;
    {
        for (i = 0; i < 5; i++) {
            if (fabs(a[i]) > 1e-5) {
                double k = a[i];
                for (j = 0; j < 6; j++)
                    a[j] = a[j] / k;
                break;
            }
        }
        r.a[0] = a[1];
        r.a[1] = a[0];
        r.a[2] = a[5];
        r.a[3] = a[2];
        r.a[4] = a[4];
        r.a[5] = a[3];
    }
    return r;
}

// p1 focus, p2 and p3 on the directrix; *ok is 0 if they are too close
tag_CDMSCONIC Matrix_of_parabolic(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3, int *ok)
{
    tag_CDMSCONIC r HOST_ZERO;
    *ok = 1;
    if ((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y) < 0.05
        || (p1.x - p3.x) * (p1.x - p3.x) + (p1.y - p3.y) * (p1.y - p3.y) < 0.05
        || (p2.x - p3.x) * (p2.x - p3.x) + (p2.y - p3.y) * (p2.y - p3.y) < 0.05) {
        *ok = 0;
        return r;
    }
    if (fabs(p1.x * p2.y - p1.x * p3.y - p2.x * p1.y + p3.x * p1.y - p3.x * p2.y + p2.x * p3.y) < 0.1) {
        *ok = 0;
        return r;
    }
    return _Matrix_of_parabolic(p1, p2, p3);
}

// from the expansion of the focus-directrix equation
tag_CDMSCONIC _Matrix_of_parabolic(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    tag_CDMSCONIC r HOST_ZERO;
    double x1 = p1.x, y1 = p1.y, x2 = p2.x, y2 = p2.y, x3 = p3.x, y3 = p3.y;
    r.a[0] = x2 * x2 - 2 * x2 * x3 + x3 * x3;
    r.a[1] = y2 * y2 - 2 * y2 * y3 + y3 * y3;
    r.type = CONIC_PARABOLA;
    r.a[2] = -2 * y2 * y3 * x1 * x1 - 2 * x2 * x3 * y1 * y1 - 2 * y2 * y3 * y1 * y1 - 2 * x2 * x3 * x1 * x1
             - x2 * x2 * y3 * y3 - x3 * x3 * y2 * y2 + x2 * x2 * x1 * x1 + y3 * y3 * y1 * y1 + y2 * y2 * x1 * x1
             + y3 * y3 * x1 * x1 + y2 * y2 * y1 * y1 + 2 * x2 * y3 * x3 * y2 + x2 * x2 * y1 * y1 + x3 * x3 * y1 * y1
             + x3 * x3 * x1 * x1;
    r.a[3] = x2 * y2 - x3 * y2 - x2 * y3 + x3 * y3;
    r.a[4] = -y3 * y3 * x1 - y2 * y2 * x1 - x2 * x2 * x1 - x3 * x3 * x1 - x3 * y3 * y2 - x2 * y2 * y3 + y2 * y2 * x3
             + y3 * y3 * x2 + 2 * x2 * x3 * x1 + 2 * y2 * y3 * x1;
    r.a[5] = -x2 * x2 * y1 - x3 * x3 * y1 - y3 * y3 * y1 - y2 * y2 * y1 - x2 * y3 * x3 - x3 * x2 * y2 + x2 * x2 * y3
             + x3 * x3 * y2 + 2 * x2 * x3 * y1 + 2 * y2 * y3 * y1;
    return r;
}

int KernelIsZero(double x)
{
    return -1e-8 < x && x < 1e-8;
}

// m = a * b (column by row)
static void lineProduct(GeoVec3D a, GeoVec3D b, double *m)
{
    m[0] = a.x * b.x;
    m[1] = a.x * b.y;
    m[2] = a.x * b.z;
    m[3] = a.y * b.x;
    m[4] = a.y * b.y;
    m[5] = a.y * b.z;
    m[6] = a.z * b.x;
    m[7] = a.z * b.y;
    m[8] = a.z * b.z;
}

static double evaluate(double *m, GeoVec3D v)
{
    return v.x * m[0] * v.x + v.y * m[4] * v.y + v.z * m[8] * v.z + (m[1] + m[3]) * v.x * v.y
           + (m[2] + m[6]) * v.x * v.z + (m[5] + m[7]) * v.y * v.z;
}

static GeoVec3D crossProduct(GeoVec3D a, GeoVec3D b)
{
    GeoVec3D r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

static void intersectingLinesOfConic(double *mu)
{
    type = CONIC_INTERSECTING_LINES;
    temp1 = eigenvec[0].x * mu[0];
    temp2 = eigenvec[0].y * mu[0];
    nx = eigenvec[1].x - temp1;
    ny = eigenvec[1].y - temp2;
    // take line with smallest change of direction
    if (fabs(nx * lines[0].x + ny * lines[0].y) < fabs(nx * lines[1].x + ny * lines[1].y))
        lineIndex = 1;
    else
        lineIndex = 0;
    lines[lineIndex].x = nx;
    lines[lineIndex].y = ny;
    lines[lineIndex].z = -(nx * b.x + ny * b.y);
    nx = eigenvec[1].x + temp1;
    ny = eigenvec[1].y + temp2;
    lineIndex = 1 - lineIndex;
    lines[lineIndex].x = nx;
    lines[lineIndex].y = ny;
    lines[lineIndex].z = -(nx * b.x + ny * b.y);
}

static void empty(void)
{
    type = CONIC_EMPTY;
}

static void doubleLineOfConic(void)
{
    type = CONIC_DOUBLE_LINE;
    nx = -eigenvec[0].y;
    ny = eigenvec[0].x;
    lines[0].x = nx;
    lines[0].y = ny;
    lines[0].z = -(nx * b.x + ny * b.y);
    lines[1].x = lines[0].x;
    lines[1].y = lines[0].y;
    lines[1].z = lines[0].z;
}

int KernelIsEqual(double x, double y)
{
    return x - 1e-8 < y && y < x + 1e-8;
}

tag_CDMSPOINTLIST GetTowLine(void)
{
    tag_CDMSPOINTLIST r HOST_ZERO;
    double a1 = lines[0].x, b1 = lines[0].y, c1 = lines[0].z;
    double a2 = lines[1].x, b2 = lines[1].y, c2 = lines[1].z;
    double x1, y1, x2, y2, x3, y3, x4, y4;
    if (fabs(a1) < 1e-8) {
        x1 = 0;
        y1 = -c1 / b1;
        x2 = 1;
        y2 = -c1 / b1;
    } else {
        y1 = 0;
        x1 = (-c1 - b1 * y1) / a1;
        y2 = 1;
        x2 = (-c1 - b1 * y2) / a1;
    }
    if (fabs(a2) < 1e-8) {
        x3 = 0;
        y3 = -c2 / b2;
        x4 = 1;
        y4 = -c2 / b2;
    } else {
        y3 = 0;
        x3 = (-c2 - b2 * y3) / a2;
        y4 = 1;
        x4 = (-c2 - b2 * y4) / a2;
    }
    r.count = 4;
    r.point[0].x = x1;
    r.point[0].y = y1;
    r.point[1].x = x2;
    r.point[1].y = y2;
    r.point[2].x = x3;
    r.point[2].y = y3;
    r.point[3].x = x4;
    r.point[3].y = y4;
    return r;
}

tag_CDMSCIRCLE TowPathPointCircle(tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    tag_CDMSCIRCLE r HOST_ZERO;
    tag_CDMSPOINT m HOST_ZERO;
    r.center = _CTwoPointMidPoint(p1, p2);
    m = r.center;
    r.r = sqrt((m.x - p1.x) * (m.x - p1.x) + (m.y - p1.y) * (m.y - p1.y));
    return r;
}

tag_CDMSPOINT *CenterPiontAndTwoPointMakeArcPiont(tag_CDMSPOINT center, tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    tag_CDMSPOINT *r;
    tag_CDMSANGLEVALUE a HOST_ZERO;
    if (_CompareTwoPoint(center, p2) == 1)
        return 0;
    r = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT));
    if (r == 0)
        return 0;
    a = _TreePointAngle(p1, center, p2);
    *r = _AngleSpinFormPoint(p1, center, a.angle);
    return r;
}

double *CenterPiontAndTwoPointMakeArc(tag_CDMSPOINT center, tag_CDMSPOINT p1, tag_CDMSPOINT p2)
{
    double *r;
    tag_CDMSANGLEVALUE a HOST_ZERO;
    if (_CompareTwoPoint(center, p2) == 1)
        return 0;
    r = (double *)malloc(sizeof(double));
    if (r == 0)
        return 0;
    a = _TreePointAngle(p1, center, p2);
    *r = a.angle;
    return r;
}

tag_CDMSCIRCLE *TreePointCircle(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    return _TreePointCircle(p1, p2, p3);
}

tag_CDMSCIRCLE *_TreePointCircle(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    tag_CDMSCIRCLE *r;
    double x1 = p1.x, y1 = p1.y, x2 = p2.x, y2 = p2.y, x3 = p3.x, y3 = p3.y;
    double d = x1 * y2 - x1 * y3 - x2 * y1 + x3 * y1 - x3 * y2 + x2 * y3;
    if (_CompareTwoDoubleData(0, d) == 0)
        return 0;
    r = (tag_CDMSCIRCLE *)malloc(sizeof(tag_CDMSCIRCLE));
    if (r == 0)
        return 0;
    r->center.x = (-y1 * x2 * x2 + x2 * y3 * x2 + y1 * y2 * y1 - y2 * y2 * y1 + y2 * y2 * y3 + x3 * y1 * x3 + y3 * y3 * y1
                   - y2 * y3 * y3 - y1 * y3 * y1 - x1 * x1 * y3 + x1 * x1 * y2 - x3 * x3 * y2) * 0.5 / d;
    r->center.y = -0.5 * (x1 * x1 * x2 - x1 * x1 * x3 - x2 * x1 * x2 - x1 * y2 * y2 + x3 * x1 * x3 + x1 * y3 * y3 + y1 * y1 * x2
                   - y1 * y1 * x3 - x3 * x3 * x2 + x3 * x2 * x2 + x3 * y2 * y2 - y3 * y3 * x2) / d;
    r->r = sqrt((r->center.x - x1) * (r->center.x - x1) + (r->center.y - y1) * (r->center.y - y1));
    return r;
}

int TangentConicPointToConic(tag_CDMSCONIC conic, tag_CDMSPOINT p, Tag_CDMSLine *line)
{
    switch (conic.type) {
    case CONIC_ELLIPSE:
    case CONIC_CIRCLE:
    case CONIC_HYPERBOLA:
    case CONIC_PARABOLA:
        line->a = conic.a[0] * p.x + conic.a[3] * p.y + conic.a[4];
        line->b = conic.a[3] * p.x + conic.a[1] * p.y + conic.a[5];
        line->c = conic.a[4] * p.x + conic.a[5] * p.y + conic.a[2];
        if (CompareTwoDoubleData(line->b, 0) == 0) {
            line->x1 = -line->c / line->a;
            line->y1 = 0;
            line->x2 = -line->c / line->a;
            line->y2 = 240;
        } else {
            line->x1 = 0;
            line->y1 = -line->c / line->b;
            line->x2 = 280;
            line->y2 = -(line->a * 280 + line->c) / line->b;
        }
        return 1;
    }
    return 0;
}

int TangentPointToConic(tag_CDMSCONIC conic, tag_CDMSPOINT p, Tag_CDMSLine *line)
{
    switch (conic.type) {
    case CONIC_ELLIPSE:
    case CONIC_CIRCLE:
    case CONIC_HYPERBOLA:
    case CONIC_PARABOLA: {
        Tag_CDMSLine polar HOST_ZERO;
        tag_CDMSPOINT *q;
        if (_CompareTwoDoubleData(conic.a[0] * conic.a[0] + conic.a[1] * conic.a[1] + conic.a[3] * conic.a[3], 0) == 0)
            return -1;
        polar.a = conic.a[0] * p.x + conic.a[3] * p.y + conic.a[4];
        polar.b = conic.a[3] * p.x + conic.a[1] * p.y + conic.a[5];
        polar.c = conic.a[4] * p.x + conic.a[5] * p.y + conic.a[2];
        if (_CompareTwoDoubleData(polar.a, 0) == 0 && _CompareTwoDoubleData(polar.b, 0) == 0 && _CompareTwoDoubleData(polar.c, 0) != 0)
            return 0;
        polar.type = 0;
        q = _IntersectLineConic(polar, conic);
        if (q == 0)
            return 0;
        if (CompareTwoPoint(q[0], q[1]) == 1) {
            line[0].x1 = p.x;
            line[0].y1 = p.y;
            if (CompareTwoPoint(q[0], p) == 0) {
                line[0].x1 = q[0].x;    // sic, not x2, y2
                line[0].y1 = q[0].y;
            } else if (_CompareTwoDoubleData(polar.b, 0) == 0) {
                line[0].x2 = p.x;
                line[0].y2 = p.y + 1;
            } else {
                line[0].x2 = p.x + 1;
                line[0].y2 = -(polar.a * line[0].x2 + polar.c) / polar.b;
            }
            free(q);
            return 1;
        }
        line[0].x1 = p.x;
        line[0].y1 = p.y;
        line[0].x2 = q[0].x;
        line[0].y2 = q[0].y;
        line[1].x1 = p.x;
        line[1].y1 = p.y;
        line[1].x2 = q[1].x;
        line[1].y2 = q[1].y;
        free(q);
        return 2;
    }
    }
    return 0;
}

int PointCircleMakeTangent(tag_CDMSPOINT p, tag_CDMSCIRCLE circle, Tag_CDMSLine *line)
{
    int i;
    tag_CDMSPOINT a HOST_ZERO, b HOST_ZERO;
    int n = _PointCircleMakeTangent(p, circle, line);
    for (i = 0; i < n; i++) {
        Line_two(line[i], &a, &b);
        line[i].x1 = a.x;
        line[i].y1 = a.y;
        line[i].x2 = b.x;
        line[i].y2 = b.y;
    }
    return n;
}

int TwoCircleMakeInnerTangent(tag_CDMSCIRCLE c1, tag_CDMSCIRCLE c2, Tag_CDMSLine *line)
{
    tag_CDMSPOINT *p;
    double r1, r2, x1, d, y1, x2, y2;
    tag_CDMSCIRCLE c HOST_ZERO;
    tag_CDMSPOINT p1 HOST_ZERO, p2 HOST_ZERO, a HOST_ZERO, b HOST_ZERO;
    int n, i;
    if (_CompareTwoDoubleData(c1.r, c2.r) > 0) {
        x1 = c1.center.x;
        r1 = c1.r;
        y1 = c1.center.y;
        x2 = c2.center.x;
        y2 = c2.center.y;
        r2 = c2.r;
        p1 = c1.center;
        p2 = c2.center;
        c = c1;
    } else {
        x1 = c2.center.x;
        r1 = c2.r;
        y1 = c2.center.y;
        x2 = c1.center.x;
        r2 = c1.r;
        y2 = c1.center.y;
        p1 = c2.center;
        p2 = c1.center;
        c = c2;
    }
    if (_CompareTwoDoubleData(r2, 0) == 0)
        return 0;
    d = sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
    if (_CompareTwoDoubleData(d, r1 + r2) > 0) {
        if (_CompareTwoDoubleData(r1, r2) == 0) {
            p = _CTwoPointRatioPoint(p1, p2, 1);
            i = _PointCircleMakeTangent(*p, c, line);
            free(p);
            n = i;
        } else {
            p = _CTwoPointRatioPoint(p1, p2, r1 / r2);
            i = _PointCircleMakeTangent(*p, c, line);
            free(p);
            n = i;
        }
    } else if (_CompareTwoDoubleData(d, r1 + r2) == 0) {
        if (_CompareTwoDoubleData(r1, r2) == 0) {
            p = _CTwoPointRatioPoint(p1, p2, 1);
            i = _PointCircleMakeTangent(*p, c, line);
            free(p);
            n = i;
        } else {
            p = _CTwoPointRatioPoint(p1, p2, r1 / r2);
            i = _PointCircleMakeTangent(*p, c, line);
            free(p);
            n = i;
        }
    } else {
        return 0;
    }
    for (i = 0; i < n; i++) {
        Line_two(line[i], &a, &b);
        line[i].x1 = a.x;
        line[i].y1 = a.y;
        line[i].x2 = b.x;
        line[i].y2 = b.y;
    }
    return n;
}

int TwoCircleMakeOutTangent(tag_CDMSCIRCLE c1, tag_CDMSCIRCLE c2, Tag_CDMSLine *line)
{
    tag_CDMSPOINT *p;
    double r1, r2, x1, d, y1, x2, y2;
    tag_CDMSCIRCLE c HOST_ZERO;
    tag_CDMSPOINT p1 HOST_ZERO, p2 HOST_ZERO, q1 HOST_ZERO, q2 HOST_ZERO;
    int n = 0, i;
    if (_CompareTwoDoubleData(c1.r, c2.r) > 0) {
        x1 = c1.center.x;
        r1 = c1.r;
        y1 = c1.center.y;
        x2 = c2.center.x;
        y2 = c2.center.y;
        r2 = c2.r;
        p1 = c1.center;
        p2 = c2.center;
        c = c1;
    } else {
        x1 = c2.center.x;
        r1 = c2.r;
        y1 = c2.center.y;
        x2 = c1.center.x;
        r2 = c1.r;
        y2 = c1.center.y;
        p1 = c2.center;
        p2 = c1.center;
        c = c2;
    }
    if (_CompareTwoDoubleData(r2, 0) == 0)
        return 0;
    d = sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
    if (_CompareTwoDoubleData(d, r1 + r2) > 0) {
        if (fabs(r1 - r2) < 1e-6) {
            p = _CTwoPointRatioPoint(p1, p2, r1 / (d - r1));
            q1 = _AngleSpinFormPoint(*p, p1, M_PI / 2);
            q2 = _AngleSpinFormPoint(*p, p1, 3 * M_PI / 2);
            free(p);
            line[0].x1 = q1.x;
            line[0].y1 = q1.y;
            line[0].x2 = q1.x + (x2 - x1);
            line[0].y2 = q1.y + (y2 - y1);
            line[1].x1 = q2.x;
            line[1].y1 = q2.y;
            line[1].x2 = q2.x + (x2 - x1);
            line[1].y2 = q2.y + (y2 - y1);
            n = 2;
        } else {
            p = _CTwoPointRatioPoint(p1, p2, -r1 / r2);
            i = _PointCircleMakeTangent(*p, c, line);
            free(p);
            n = i;
        }
    } else if (_CompareTwoDoubleData(d, r1 + r2) == 0) {
        if (fabs(r1 - r2) < 1e-6) {
            p = _CTwoPointRatioPoint(p1, p2, 1);
            q1 = _AngleSpinFormPoint(*p, p1, M_PI / 2);
            q2 = _AngleSpinFormPoint(*p, p1, 3 * M_PI / 2);
            free(p);
            line[0].x1 = q1.x;
            line[0].y1 = q1.y;
            line[0].x2 = q1.x + (x2 - x1);
            line[0].y2 = q1.y + (y2 - y1);
            line[1].x1 = q2.x;
            line[1].y1 = q2.y;
            line[1].x2 = q2.x + (x2 - x1);
            line[1].y2 = q2.y + (y2 - y1);
            n = 2;
        } else {
            p = _CTwoPointRatioPoint(p1, p2, -r1 / r2);
            i = _PointCircleMakeTangent(*p, c, line);
            free(p);
            n = i;
        }
    } else if (_CompareTwoDoubleData(d, r1 + r2) < 0 && _CompareTwoDoubleData(d, r1 - r2) > 0) {
        if (fabs(r1 - r2) < 1e-6) {
            if (_CompareTwoDoubleData(d, r1) == 0) {
                q1 = _AngleSpinFormPoint(p2, p1, M_PI / 2);
                q2 = _AngleSpinFormPoint(p2, p1, 3 * M_PI / 2);
            } else {
                p = _CTwoPointRatioPoint(p1, p2, r1 / (d - r1));
                q1 = _AngleSpinFormPoint(*p, p1, M_PI / 2);
                q2 = _AngleSpinFormPoint(*p, p1, 3 * M_PI / 2);
                free(p);
            }
            line[0].x1 = q1.x;
            line[0].y1 = q1.y;
            line[0].x2 = q1.x + (x2 - x1);
            line[0].y2 = q1.y + (y2 - y1);
            line[1].x1 = q2.x;
            line[1].y1 = q2.y;
            line[1].x2 = q2.x + (x2 - x1);
            line[1].y2 = q2.y + (y2 - y1);
            // the same once more
            if (_CompareTwoDoubleData(d, r1) == 0) {
                q1 = _AngleSpinFormPoint(p2, p1, M_PI / 2);
                q2 = _AngleSpinFormPoint(p2, p1, 3 * M_PI / 2);
            } else {
                p = _CTwoPointRatioPoint(p1, p2, r1 / (d - r1));
                q1 = _AngleSpinFormPoint(*p, p1, M_PI / 2);
                q2 = _AngleSpinFormPoint(*p, p1, 3 * M_PI / 2);
                free(p);
            }
            line[0].x1 = q1.x;
            line[0].y1 = q1.y;
            line[0].x2 = q1.x + (x2 - x1);
            line[0].y2 = q1.y + (y2 - y1);
            line[1].x1 = q2.x;
            line[1].y1 = q2.y;
            line[1].x2 = q2.x + (x2 - x1);
            line[1].y2 = q2.y + (y2 - y1);
            n = 2;
        } else {
            p = _CTwoPointRatioPoint(p1, p2, -r1 / r2);
            n = _PointCircleMakeTangent(*p, c, line);
            free(p);
        }
    } else if (_CompareTwoDoubleData(d, r1 - r2) == 0) {
        if (fabs(r1 - r2) < 1e-6)
            return 0;
        p = _CTwoPointRatioPoint(p1, p2, -r1 / r2);
        n = _PointCircleMakeTangent(*p, c, line);
        free(p);
    } else {
        n = 0;
    }
    for (i = 0; i < n; i++) {
        tag_CDMSPOINT a HOST_ZERO, b HOST_ZERO;
        Line_two(line[i], &a, &b);
        line[i].x1 = a.x;
        line[i].y1 = a.y;
        line[i].x2 = b.x;
        line[i].y2 = b.y;
    }
    return n;
}

// all tangents of two circles; 5 if they are the same circle
int TwoCircleMakeTangent(tag_CDMSCIRCLE c1, tag_CDMSCIRCLE c2, Tag_CDMSLine *line)
{
    tag_CDMSPOINT *p;
    double r1, r2, x1, d, y1, x2, y2;
    tag_CDMSCIRCLE c HOST_ZERO;
    tag_CDMSPOINT p1 HOST_ZERO, p2 HOST_ZERO, q1 HOST_ZERO, q2 HOST_ZERO;
    int n;
    if (_CompareTwoDoubleData(c1.r, c2.r) > 0) {
        x1 = c1.center.x;
        r1 = c1.r;
        y1 = c1.center.y;
        x2 = c2.center.x;
        y2 = c2.center.y;
        r2 = c2.r;
        p1 = c1.center;
        p2 = c2.center;
        c = c1;
    } else {
        x1 = c2.center.x;
        r1 = c2.r;
        y1 = c2.center.y;
        x2 = c1.center.x;
        r2 = c1.r;
        y2 = c1.center.y;
        p1 = c2.center;
        p2 = c1.center;
        c = c2;
    }
    d = sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
    if (_CompareTwoDoubleData(d, r1 + r2) > 0) {
        if (_CompareTwoDoubleData(r1, r2) == 0) {
            p = _CTwoPointRatioPoint(p1, p2, 0.5);
            n = _PointCircleMakeTangent(*p, c1, line);
            free(p);
            p = _CTwoPointRatioPoint(p1, p2, r1 / (d - r1));
            q1 = _AngleSpinFormPoint(*p, p1, M_PI / 2);
            q2 = _AngleSpinFormPoint(*p, p1, 3 * M_PI / 2);
            free(p);
            line[n].x1 = q1.x;
            line[n].y1 = q1.y;
            line[n].x2 = q1.x + (x2 - x1);
            line[n].y2 = q1.y + (y2 - y1);
            line[n + 1].x1 = q2.x;
            line[n + 1].y1 = q2.y;
            line[n + 1].x2 = q2.x + (x2 - x1);
            line[n + 1].y2 = q2.y + (y2 - y1);
            return 4;
        }
        p = _CTwoPointRatioPoint(p1, p2, r1 / r2);
        n = _PointCircleMakeTangent(*p, c1, line);
        free(p);
        p = _CTwoPointRatioPoint(p1, p2, -r1 / r2);
        _PointCircleMakeTangent(*p, c1, &line[n]);
        free(p);
        return 4;
    }
    if (_CompareTwoDoubleData(d, r1 + r2) == 0) {
        if (_CompareTwoDoubleData(r1, r2) == 0) {
            p = _CTwoPointRatioPoint(p1, p2, 0.5);
            n = _PointCircleMakeTangent(*p, c1, line);
            q1 = _AngleSpinFormPoint(*p, p1, M_PI / 2);
            q2 = _AngleSpinFormPoint(*p, p1, 3 * M_PI / 2);
            free(p);
            line[n].x1 = q1.x;
            line[n].y1 = q1.y;
            line[n].x2 = q1.x + (x2 - x1);
            line[n].y2 = q1.y + (y2 - y1);
            line[n + 1].x1 = q2.x;
            line[n + 1].y1 = q2.y;
            line[n + 1].x2 = q2.x + (x2 - x1);
            line[n + 1].y2 = q2.y + (y2 - y1);
            return 3;
        }
        p = _CTwoPointRatioPoint(p1, p2, r1 / r2);
        n = _PointCircleMakeTangent(*p, c1, line);
        free(p);
        p = _CTwoPointRatioPoint(p1, p2, -r1 / r2);
        _PointCircleMakeTangent(*p, c1, &line[n]);
        free(p);
        return 3;
    }
    if (_CompareTwoDoubleData(d, r1 + r2) < 0 && _CompareTwoDoubleData(d, r1) >= 0) {
        if (_CompareTwoDoubleData(r1, r2) == 0) {
            if (_CompareTwoDoubleData(d, r1) == 0) {
                q1 = _AngleSpinFormPoint(p2, p1, M_PI / 2);
                q2 = _AngleSpinFormPoint(p2, p1, 3 * M_PI / 2);
            } else {
                p = _CTwoPointRatioPoint(p1, p2, r1 / (d - r1));
                q1 = _AngleSpinFormPoint(*p, p1, M_PI / 2);
                q2 = _AngleSpinFormPoint(*p, p1, 3 * M_PI / 2);
                free(p);
            }
            line[0].x1 = q1.x;
            line[0].y1 = q1.y;
            line[0].x2 = q1.x + (x2 - x1);
            line[0].y2 = q1.y + (y2 - y1);
            line[1].x1 = q2.x;
            line[1].y1 = q2.y;
            line[1].x2 = q2.x + (x2 - x1);
            line[1].y2 = q2.y + (y2 - y1);
            return 2;
        }
        p = _CTwoPointRatioPoint(p1, p2, -r1 / r2);
        _PointCircleMakeTangent(*p, c1, line);
        free(p);
        return 2;
    }
    if (_CompareTwoDoubleData(d, r1 - r2) == 0) {
        if (_CompareTwoDoubleData(r1, r2) == 0)
            return 5;
        p = _CTwoPointRatioPoint(p1, p2, -r1 / r2);
        _PointCircleMakeTangent(*p, c1, line);
        free(p);
        return 1;
    }
    return 0;
}

int _PointCircleMakeTangent(tag_CDMSPOINT p, tag_CDMSCIRCLE circle, Tag_CDMSLine *line)
{
    double d, a;
    int c;
    d = sqrt((p.x - circle.center.x) * (p.x - circle.center.x) + (p.y - circle.center.y) * (p.y - circle.center.y));
    if (_CompareTwoDoubleData(0, circle.r) == 0)
        return 0;
    c = _CompareTwoDoubleData(d, circle.r);
    if (c < 0)
        return 0;
    if (c == 0) {
        line[0] = _AngleSpinFormLine(circle.center, p, M_PI / 2);
        return 1;
    }
    a = asin(circle.r / d);
    line[0] = _AngleSpinFormLine(circle.center, p, a);
    line[1] = _AngleSpinFormLine(circle.center, p, 2 * M_PI - a);
    return 2;
}

tag_CDMSCIRCLE CenterPointPointCircle(tag_CDMSPOINT p, tag_CDMSPOINT q)
{
    tag_CDMSCIRCLE r HOST_ZERO;
    r.center = p;
    r.r = sqrt((p.x - q.x) * (p.x - q.x) + (p.y - q.y) * (p.y - q.y));
    return r;
}

tag_CDMSCIRCLE CenterPSegmentCircle(tag_CDMSPOINT p, Tag_CDMSLine line)
{
    tag_CDMSCIRCLE r HOST_ZERO;
    r.center = p;
    r.r = sqrt((line.x2 - line.x1) * (line.x2 - line.x1) + (line.y2 - line.y1) * (line.y2 - line.y1));
    return r;
}

int PointCircleMakeInnerCircle(tag_CDMSPOINT p, tag_CDMSCIRCLE circle, tag_CDMSCIRCLE *r)
{
    double d = sqrt((p.x - circle.center.x) * (p.x - circle.center.x) + (p.y - circle.center.y) * (p.y - circle.center.y));
    int c = _CompareTwoDoubleData(d, circle.r);
    if (c == 0) {
        r[0].center.y = p.y;
        r[0].center.x = p.x;
        r[0].r = 2 * circle.r;
        return 1;
    } else if (c < 0) {
        r[0].center.x = p.x;
        r[0].center.y = p.y;
        r[0].r = circle.r - d;
        r[1].center.x = p.x;
        r[1].center.y = p.y;
        r[1].r = d + circle.r;
        return 2;
    } else {
        r[0].center.y = p.y;
        r[0].center.x = p.x;
        r[0].r = d + circle.r;
        return 1;
    }
}

/* Circle around p that touches the circle from outside; 0 if there is none (inside, the vendor writes r[1] instead of r[0]). */
int PointCircleMakeOutCircle(tag_CDMSPOINT p, tag_CDMSCIRCLE circle, tag_CDMSCIRCLE *r)
{
    double d = sqrt((p.x - circle.center.x) * (p.x - circle.center.x) + (p.y - circle.center.y) * (p.y - circle.center.y));
    int c = _CompareTwoDoubleData(d, circle.r);
    if (c == 0) {
        r[0].center.y = p.y;
        r[0].center.x = p.x;
        r[0].r = 0;
        return 0;
    } else if (c < 0) {
        r[1].center.x = p.x;
        r[1].center.y = p.y;
        r[1].r = 0;
        return 0;
    } else {
        r[0].center.y = p.y;
        r[0].center.x = p.x;
        r[0].r = d - circle.r;
        return 1;
    }
}

int PointCircleMakeCircle(tag_CDMSPOINT p, tag_CDMSCIRCLE circle, tag_CDMSCIRCLE *r)
{
    double d = sqrt((p.x - circle.center.x) * (p.x - circle.center.x) + (p.y - circle.center.y) * (p.y - circle.center.y));
    int c = _CompareTwoDoubleData(d, circle.r);
    if (c == 0) {
        r[0].center.y = p.y;
        r[0].center.x = p.x;
        r[0].r = 2 * circle.r;
        return 1;
    } else if (c < 0) {
        r[0].center.x = p.x;
        r[0].center.y = p.y;
        r[0].r = circle.r - d;
        r[1].center.x = p.x;
        r[1].center.y = p.y;
        r[1].r = d + circle.r;
        return 2;
    } else {
        r[0].center.x = p.x;
        r[0].center.y = p.y;
        r[0].r = d - circle.r;
        r[1].center.x = p.x;
        r[1].center.y = p.y;
        r[1].r = circle.r + d;
        return 2;
    }
}

double GetCircleRadius(tag_CDMSCIRCLE circle)
{
    return circle.r;
}

Tag_CDMSLine GetRotateLine(Tag_CDMSLine line, tag_CDMSPOINT center, double angle)
{
    return _GetRotateLine(line, center, angle);
}

Tag_CDMSLine _GetRotateLine(Tag_CDMSLine line, tag_CDMSPOINT center, double angle)
{
    Tag_CDMSLine r HOST_ZERO;
    tag_CDMSPOINT p1 HOST_ZERO, p2 HOST_ZERO, q1 HOST_ZERO, q2 HOST_ZERO;
    p1.x = line.x1;
    p1.y = line.y1;
    p2.x = line.x2;
    p2.y = line.y2;
    q1 = _GetRotatePoint(p1, center, angle);
    q2 = _GetRotatePoint(p2, center, angle);
    r.x1 = q1.x;
    r.y1 = q1.y;
    r.x2 = q2.x;
    r.y2 = q2.y;
    return r;
}

tag_CDMSPOINT GetRotatePoint(tag_CDMSPOINT p, tag_CDMSPOINT center, double angle)
{
    return _GetRotatePoint(p, center, angle);
}

tag_CDMSPOINT _GetRotatePoint(tag_CDMSPOINT p, tag_CDMSPOINT center, double angle)
{
    tag_CDMSPOINT r HOST_ZERO;
    angle = (360 - angle) * (M_PI / 180);
    r.x = (p.x - center.x) * cos(angle) - (p.y - center.y) * sin(angle) + center.x;
    r.y = (p.x - center.x) * sin(angle) + (p.y - center.y) * cos(angle) + center.y;
    return r;
}

/* Vendor bug: the result has no memory of its own, the number of points is taken for its address (never called). */
tag_CDMSPOLYGON GetRotatePolygon(tag_CDMSPOLYGON polygon, tag_CDMSPOINT center, double angle)
{
    int i;
    tag_CDMSPOLYGON r HOST_ZERO;
#ifdef __mips__
    tag_CDMSPOINT *q = (tag_CDMSPOINT *)polygon.count;
#else
    tag_CDMSPOINT *q = (tag_CDMSPOINT *)malloc(polygon.count * sizeof(tag_CDMSPOINT));
#endif
    for (i = 0; i < polygon.count; i++) {
        double t41 = polygon.point[i].x - center.x;
        double t2 = polygon.point[i].y - center.y;
        q[i].x = t41 * cos(angle) - t2 * sin(angle) + center.x;
        q[i].y = t41 * sin(angle) + t2 * cos(angle) + center.y;
    }
    r.point = q;
    r.count = polygon.count;
    return r;
}

/* The five points of a conic, rotated. Vendor bug: room for 20 bytes, 80 are written. */
tag_CDMSPOINT *GetRotateConic(tag_CDMSPOINT *p, tag_CDMSPOINT center, double angle)
{
    int i;
#ifdef __mips__
    tag_CDMSPOINT *r = (tag_CDMSPOINT *)malloc(sizeof(int) * 5);
#else
    tag_CDMSPOINT *r = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT) * 5);
#endif
    for (i = 0; i < 5; i++) {
        double t32 = p[i].x - center.x;
        double t79 = p[i].y - center.y;
        r[i].x = cos(angle) * (t32) - sin(angle) * (t79) + center.x;
        r[i].y = sin(angle) * (t32) + (t79) * (cos(angle)) + center.y;
    }
    return r;
}

double min(double a, double b)
{
    return a > b ? b : a;
}

double max(double a, double b)
{
    return a > b ? a : b;
}

Tag_CDMSLine GetLineMirrorLine(Tag_CDMSLine l, Tag_CDMSLine line)
{
    return _GetLineMirrorLine(l, line);
}

tag_CDMSPOINT GetLineMirrorPoint(tag_CDMSPOINT p, Tag_CDMSLine line)
{
    return _GetLineMirrorPoint(p, line);
}

tag_CDMSPOINT GetPointMirrorPoint(tag_CDMSPOINT p, tag_CDMSPOINT center)
{
    return _GetPointMirrorPoint(p, center);
}

Tag_CDMSLine _GetLineMirrorLine(Tag_CDMSLine l, Tag_CDMSLine line)
{
    Tag_CDMSLine r HOST_ZERO;
    tag_CDMSPOINT p1 HOST_ZERO, p2 HOST_ZERO, q1 HOST_ZERO, q2 HOST_ZERO;
    p1.x = l.x1;
    p1.y = l.y1;
    p2.x = l.x2;
    p2.y = l.y2;
    q1 = _GetLineMirrorPoint(p1, line);
    q2 = _GetLineMirrorPoint(p2, line);
    r.x1 = q1.x;
    r.y1 = q1.y;
    r.x2 = q2.x;
    r.y2 = q2.y;
    return r;
}

tag_CDMSPOINT _GetLineMirrorPoint(tag_CDMSPOINT p, Tag_CDMSLine line)
{
    tag_CDMSPOINT r HOST_ZERO;
    double a = line.y2 - line.y1;
    double c = (line.x2 - line.x1) * line.y1 - a * line.x1;
    double b = line.x1 - line.x2;
    double e;
    double d = a * a + b * b;
    if (d == 0)
        return p;
    e = c + (a * p.x + b * p.y);
    r.x = -2 * (a * e) / d + p.x;
    r.y = p.y - 2 * b * e / d;
    return r;
}

tag_CDMSPOINT _GetPointMirrorPoint(tag_CDMSPOINT p, tag_CDMSPOINT center)
{
    tag_CDMSPOINT r HOST_ZERO;
    r.x = 2 * center.x - p.x;
    r.y = 2 * center.y - p.y;
    return r;
}

int TwoLineAngle(Tag_CDMSLine line1, Tag_CDMSLine line2, tag_CDMSANGLEVALUE *angle)
{
    return _TwoLineAngle(line1, line2, angle);
}

int _TwoLineAngle(Tag_CDMSLine line1, Tag_CDMSLine line2, tag_CDMSANGLEVALUE *angle)
{
    int n;
    tag_CDMSPOINT *q;
    tag_CDMSPOINT p1 HOST_ZERO, p2 HOST_ZERO, p3 HOST_ZERO;
    Tag_CDMSLine l1 HOST_ZERO, l2 HOST_ZERO;

    l1 = _Coefficient(line1);
    l2 = _Coefficient(line2);
    q = _IntersectLines(l1, l2, &n);
    if (n == 0) {
        angle->angle = 0;
        return 0;
    }
    if (n == 1) {
        p1.x = line1.x2 - line1.x1;
        p1.y = line1.y2 - line1.y1;
        p3.x = line2.x2 - line2.x1;
        p3.y = line2.y2 - line2.y1;
        angle->p2.x = line1.x1;
        angle->p2.y = line1.y1;
        angle->p1.x = p1.x + line1.x1;
        angle->p1.y = p1.y + line1.y1;
        angle->p3.x = p3.x + line1.x1;
        angle->p3.y = p3.y + line1.y1;
        angle->angle = 0;
        return 2;
    }
    angle->p2 = *q;
    p2 = *q;
    free(q);
    p1.x = line1.x2 - line1.x1;
    p1.y = line1.y2 - line1.y1;
    p3.y = line2.y2 - line2.y1;
    p3.x = line2.x2 - line2.x1;
    p1.x += p2.x;
    p1.y += p2.y;
    p3.x += p2.x;
    p3.y += p2.y;
    *angle = _TreePointAngle(p1, p2, p3);
    int cmp = _CompareTwoDoubleData(angle->angle, M_PI);
    if (cmp >= 0)
        angle->angle -= M_PI;
    return 1;
}

int TwoVectorAngle(Tag_CDMSLine line1, Tag_CDMSLine line2, tag_CDMSANGLEVALUE *angle)
{
    return _TwoVectorAngle(line1, line2, angle);
}

int XAxisWithVector(Tag_CDMSLine v, tag_CDMSANGLEVALUE *angle)
{
    Tag_CDMSLine x HOST_ZERO;
    x.x1 = 0;
    x.y1 = 0;
    x.x2 = 1;
    x.y2 = 0;
    return _TwoVectorAngle(x, v, angle);
}

int _TwoVectorAngle(Tag_CDMSLine line1, Tag_CDMSLine line2, tag_CDMSANGLEVALUE *angle)
{
    int n;
    tag_CDMSPOINT *q;
    tag_CDMSPOINT p1 HOST_ZERO, p2 HOST_ZERO, p3 HOST_ZERO;
    Tag_CDMSLine l1 HOST_ZERO, l2 HOST_ZERO;

    l1 = _Coefficient(line1);
    l2 = _Coefficient(line2);
    q = _IntersectLines(l1, l2, &n);
    if (n == 0)
        return 0;
    if (n == 1) {
        p1.x = line1.x2 - line1.x1;
        p1.y = line1.y2 - line1.y1;
        p3.x = line2.x2 - line2.x1;
        p3.y = line2.y2 - line2.y1;
        angle->p2.x = line1.x1;
        angle->p2.y = line1.y1;
        angle->p1.x = p1.x + line1.x1;
        angle->p1.y = p1.y + line1.y1;
        angle->p3.x = p3.x + line1.x1;
        angle->p3.y = p3.y + line1.y1;
        if ((line1.x2 - line1.x1) * (line2.x2 - line2.x1) < 0 || (line1.y2 - line1.y1) * (line2.y2 - line2.y1) < 0)
            angle->angle = M_PI;
        else
            angle->angle = 0;
        return 2;
    }
    angle->p2 = *q;
    p2 = *q;
    free(q);
    p1.x = line1.x2 - line1.x1;
    p1.y = line1.y2 - line1.y1;
    p3.y = line2.y2 - line2.y1;
    p3.x = line2.x2 - line2.x1;
    p1.x += p2.x;
    p1.y += p2.y;
    p3.x += p2.x;
    p3.y += p2.y;
    *angle = _TreePointAngle(p1, p2, p3);
    return 1;
}

tag_CDMSANGLEVALUE TreePointAngle(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    return _TreePointAngle(p1, p2, p3);
}

Tag_CDMSLine AngularBisector(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    return _AngularBisector(p1, p2, p3);
}

int TwoLineAngularBisector(Tag_CDMSLine line1, Tag_CDMSLine line2, Tag_CDMSLine *line)
{
    int n;
    tag_CDMSPOINT *q;
    Tag_CDMSLine l1 HOST_ZERO, l2 HOST_ZERO;
    tag_CDMSPOINT p1 HOST_ZERO, p2 HOST_ZERO, p3 HOST_ZERO;
    tag_CDMSANGLEVALUE a HOST_ZERO;
    double dx1 = line1.x2 - line1.x1;
    double t4 = line1.y2 - line1.y1;
    l1 = _Coefficient(line1);
    l2 = _Coefficient(line2);
    q = _IntersectLines(l1, l2, &n);
    if (n == 0)
        return 0;
    if (n == 1) {
        p2.x = line1.x1;
        p2.y = line1.y1;
    } else {
        p2.y = q->y;
        p2.x = q->x;
        free(q);
    }
    p1.x = dx1 + p2.x;
    p1.y = p2.y + t4;
    p3.x = line2.x2 - line2.x1 + p2.x;
    p3.y = line2.y2 - line2.y1 + p2.y;
    a = _TreePointAngle(p1, p2, p3);
    *line = _AngularBisector(a.p1, a.p2, a.p3);
    return 1;
}

Tag_CDMSLine _AngularBisector(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    tag_CDMSANGLEVALUE a = _TreePointAngle(p1, p2, p3);
    return _AngleSpinFormLine(p1, p2, a.angle / 2);
}

int AngularNBisector(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3, Tag_CDMSLine *line, int count)
{
    int i;
    tag_CDMSANGLEVALUE a = _TreePointAngle(p1, p2, p3);
    for (i = 0; i < count - 1; i++) {
        line[i] = _AngleSpinFormLine(p1, p2, (i + 1) * a.angle / count);
        line[i].type = 0;
    }
    return 1;
}

int TwoLineAngularNBisector(Tag_CDMSLine line1, Tag_CDMSLine line2, Tag_CDMSLine *line, int count)
{
    int n = 1, i;
    tag_CDMSPOINT *q;
    Tag_CDMSLine l1 HOST_ZERO, l2 HOST_ZERO;
    tag_CDMSPOINT p1 HOST_ZERO, p2 HOST_ZERO, p3 HOST_ZERO;
    tag_CDMSANGLEVALUE a HOST_ZERO;
    double dx2 = line2.x2 - line2.x1;
    l1 = _Coefficient(line1);
    l2 = _Coefficient(line2);
    q = _IntersectLines(l1, l2, &n);
    if (n == 0)
        return 0;
    if (n == 1) {
        p2.x = line1.x1;
        p2.y = line1.y1;
    } else {
        p2.y = q->y;
        p2.x = q->x;
        free(q);
    }
    p1.x = (line1.x2 - line1.x1) + p2.x;
    p1.y = (line1.y2 - line1.y1) + p2.y;
    p3.x = dx2 + p2.x;
    p3.y = p2.y + (line2.y2 - line2.y1);
    a = _TreePointAngle(p1, p2, p3);
    for (i = 0; i < count - 1; i++) {
        line[i] = _AngleSpinFormLine(p1, p2, (i + 1) * a.angle / count);
        line[i].type = 0;
    }
    return 1;
}

int RayLineArcWithXAxis(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3, double *a1, double *a2)
{
    tag_CDMSANGLEVALUE a HOST_ZERO;
    tag_CDMSPOINT x HOST_ZERO;
    if (_CompareTwoPoint(p1, p2) == 1 || _CompareTwoPoint(p3, p2) == 1)
        return 0;
    x.x = p2.x + 1;
    x.y = p2.y;
    a = _TreePointAngle(x, p2, p1);
    *a1 = a.angle;
    a = _TreePointAngle(x, p2, p3);
    *a2 = a.angle;
    if (_CompareTwoDoubleData(*a1, 0) != 0 && _CompareTwoDoubleData(*a2, 0) == 0)
        *a2 = 2 * M_PI;
    return 1;
}

tag_CDMSANGLEVALUE XAxisWithPoint(tag_CDMSPOINT p)
{
    tag_CDMSPOINT x HOST_ZERO, o HOST_ZERO;
    x.x = 1;
    x.y = 0;
    o.x = 0;
    o.y = 0;
    return _TreePointAngle(x, o, p);
}

void PolygonAngle(tag_CDMSPOLYGON polygon, tag_CDMSANGLEVALUE *angle)
{
    int i;
    for (i = 0; i < polygon.count; i++)
        angle[i] = _TreePointAngle(polygon.point[(i + 1) % polygon.count], polygon.point[i],
                                   polygon.point[(i + polygon.count - 1) % polygon.count]);
}

// angle from p1 to p3 around p2, 0 .. 2 pi
tag_CDMSANGLEVALUE _TreePointAngle(tag_CDMSPOINT p1, tag_CDMSPOINT p2, tag_CDMSPOINT p3)
{
    tag_CDMSANGLEVALUE r HOST_ZERO;
    double s, area;
    double t54 = p3.x * p2.y;
    double t96 = p1.x * p2.y - p1.x * p3.y + p2.x * p3.y - p2.x * p1.y + p3.x * p1.y - t54;
    area = t96;
    s = (area > 0 ? area : -area) / sqrt((((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y))
                 * ((p3.x - p2.x) * (p3.x - p2.x) + (p3.y - p2.y) * (p3.y - p2.y))));
    double angle = 0;
    if (s > 1)
        s = 1;
    if ((((p3.x - p2.x) * (p3.x - p2.x) + (p3.y - p2.y) * (p3.y - p2.y))
                 * ((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y))) > 1e-9)
        angle = asin(s);
    if ((p3.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p3.y - p2.y) < 0)
        angle = M_PI - angle;
    r.p2 = p2;
    r.p1 = p1;
    r.p3 = p3;
    if (0 < area)
        r.angle = 2 * M_PI - angle;
    else
        r.angle = angle;
    return r;
}

tag_CDMSPOINT AngleSpinFormPoint(tag_CDMSPOINT p, tag_CDMSPOINT center, double angle)
{
    return _AngleSpinFormPoint(p, center, angle);
}

tag_CDMSPOINT _AngleSpinFormPoint(tag_CDMSPOINT p, tag_CDMSPOINT center, double angle)
{
    tag_CDMSPOINT r HOST_ZERO;
    double t81 = p.x - center.x;
    double t4 = p.y - center.y;
    r.x = (t81) * cos(angle) - sin(angle) * (t4) + center.x;
    r.y = (t81) * sin(angle) + t4 * cos(angle) + center.y;
    return r;
}

Tag_CDMSLine AngleSpinFormLine(tag_CDMSPOINT p, tag_CDMSPOINT center, double angle)
{
    return _AngleSpinFormLine(p, center, angle);
}

Tag_CDMSLine _AngleSpinFormLine(tag_CDMSPOINT p, tag_CDMSPOINT center, double angle)
{
    Tag_CDMSLine r HOST_ZERO;
    r.type = 0;
    double dx = p.x - center.x;
    double dy = p.y - center.y;
    r.x2 = dx * cos(angle) - dy * sin(angle) + center.x;
    r.y2 = dx * sin(angle) + cos(angle) * dy + center.y;
    r.x1 = center.x;
    r.y1 = center.y;
    return r;
}

tag_CDMSANGLEVALUE AngleSpinFormAngle(tag_CDMSPOINT p, tag_CDMSPOINT center, double angle)
{
    return _AngleSpinFormAngle(p, center, angle);
}

tag_CDMSANGLEVALUE _AngleSpinFormAngle(tag_CDMSPOINT p, tag_CDMSPOINT center, double angle)
{
    tag_CDMSANGLEVALUE r HOST_ZERO;
    tag_CDMSPOINT q HOST_ZERO;
    double t5 = p.x - center.x;
    double t98 = p.y - center.y;
    double t27 = t98 * sin(angle);
    q.x = (t5) * cos(angle) - t27 + center.x;
    q.y = sin(angle) * (t5) + t98 * cos(angle) + center.y;
    r.angle = angle;
    r.p1 = p;
    r.p3 = q;
    r.p2 = center;
    return r;
}

// f(x) moved by a vector: x becomes (x-dx), dy is added at the end; malloc'ed
char *FounctionMoveByVector(char *text, Tag_CDMSLine v)
{
    int len = strlen(text);
    double dx = -(v.x2 - v.x1);
    double dy = -(v.y2 - v.y1);
    char *sx = _ConvertDoubleToStr(dx);
    char *sy = _ConvertDoubleToStr(dy);     // the same buffer as sx, vendor bug
    int lenx = strlen(sx);
    int leny = strlen(sy);
    int size = len + 100;
    char *r = (char *)malloc(size);
    int i, j;
    if (r == NULL)
        return NULL;
    j = 0;
    for (i = 0; i < len; i++) {
        if (j + lenx + 3 >= size) {
            size += 100;
            r = (char *)realloc(r, size);
            if (r == NULL)
                return NULL;
        }
        if (_IsVariable(text, i) == 1) {
            r[j++] = '(';
            r[j++] = text[i];
            r[j] = 0;
            strcat(r, sx);
            j = strlen(r);
            r[j++] = ')';
        } else {
            r[j++] = text[i];
        }
    }
    r[j] = 0;
    if (j + leny >= size) {
        size += leny;
        r = (char *)realloc(r, size);
        if (r == NULL)
            return NULL;
    }
    strcat(r, sy);
    return r;
}

// is s[i] the variable x, that is not a letter of a longer name?
int _IsVariable(char *s, int i)
{
    if (s[i] == 'x') {
        if (i == 0) {
            if ((int)strlen(s) > 1) {
                if ((s[1] >= 'a' && s[1] <= 'z') || (s[1] >= 'A' && s[1] <= 'Z') || s[1] == '(')
                    return 0;
            }
            return 1;
        } else if ((int)strlen(s) <= i + 1) {
            if ((s[i - 1] >= 'a' && s[i + 1] <= 'z') || (s[i - 1] >= 'A' && s[i + 1] <= 'Z'))
                return 0;
            return 1;
        } else {
            if ((s[i - 1] >= 'a' && s[i - 1] <= 'z') || (s[i - 1] >= 'A' && s[i - 1] <= 'Z')
            || (s[i + 1] >= 'a' && s[i + 1] <= 'z') || (s[i + 1] >= 'A' && s[i + 1] <= 'Z')
            || s[i + 1] == '(')
                return 0;
            return 1;
        }
    }
    return 0;
}

// the 14 digits of ecvt() with sign and decimal point; writes into the buffer of ecvt()
char *_ConvertDoubleToStr(double value)
{
    int decpt, sign, i;
    char *s = ecvt(value, 14, &decpt, &sign);
    if (decpt < 0) {
        int n = -decpt;
        for (i = 10 - n; i >= 0; i--)
            s[i + n + 3] = s[i];
        s[1] = '0';
        s[2] = '.';
        for (i = 0; i < n; i++)
            s[i + 3] = '0';
    } else if (decpt == 0) {
        for (i = 10; i >= decpt; i--)
            s[i + 3] = s[i];
        s[decpt + 2] = '.';
        s[decpt + 1] = '0';
    } else if (decpt == 1) {
        for (i = 13; i >= decpt; i--)
            s[i + 2] = s[i];
        s[i + 1] = s[i];
        s[decpt + 1] = '.';
    } else {
        for (i = 13; i >= decpt; i--)
            s[i + 2] = s[i];
        s[i + 1] = s[i];
        for (; i >= 0; i--)
            s[i + 1] = s[i];
        s[decpt + 1] = '.';
    }
    if (sign == 0)
        s[0] = '+';
    else
        s[0] = '-';
    for (i = strlen(s) - 1; s[i] == '0'; i--)
        s[i] = 0;
    if (s[i] == '.')
        s[i] = 0;
    return s;
}

tag_CDMSPOLYGON PolygonMoveByVector(tag_CDMSPOLYGON polygon, Tag_CDMSLine v)
{
    int i;
    double dx, dy;
    tag_CDMSPOINT *q = (tag_CDMSPOINT *)malloc(sizeof(tag_CDMSPOINT) * polygon.count);
    dx = v.x2 - v.x1;
    dy = v.y2 - v.y1;
    for (i = 0; i < polygon.count; i++) {
        q[i].x = dx + polygon.point[i].x;
        q[i].y = dy + polygon.point[i].y;
    }
    polygon.point = q;
    return polygon;
}

tag_CDMSCONIC ConicMoveByVector(tag_CDMSCONIC conic, Tag_CDMSLine v)
{
    return _ConicMoveByVector(conic, v);
}

tag_CDMSCONIC _ConicMoveByVector(tag_CDMSCONIC conic, Tag_CDMSLine v)
{
    tag_CDMSCONIC r HOST_ZERO;
    double dx = v.x2 - v.x1;
    double dy = v.y2 - v.y1;
    r = conic;
    r.center.x -= dx;
    r.center.y -= dy;
    r.a[3] = conic.a[0] * -2 * dx - conic.a[2] * dy + conic.a[3];
    r.a[4] = conic.a[1] * -2 * dy - dx * conic.a[2] + conic.a[4];
    r.a[5] = conic.a[0] * dx * dx + dy * conic.a[1] * dy + dx * conic.a[2] * dy - conic.a[3] * dx
             - dy * conic.a[4] + conic.a[5];
    return r;
}

void ConicFivePointMoveByVector(tag_CDMSPOINT *p, Tag_CDMSLine v, tag_CDMSPOINT *r)
{
    int i;
    for (i = 0; i < 5; i++) {
        r[i].x = v.x1 - v.x2 + p[i].x;      // vendor bug: moves against the vector
        r[i].y = v.y1 - v.y2 + p[i].y;
    }
}

Tag_CDMSLine VectorMoveToPoint(Tag_CDMSLine v, tag_CDMSPOINT p)
{
    Tag_CDMSLine r HOST_ZERO;
    r = v;
    r.x1 = p.x;
    r.y1 = p.y;
    r.x2 = v.x2 + (p.x - v.x1);
    r.y2 = v.y2 + (p.y - v.y1);
    return r;
}

tag_CDMSCIRCLE CircleMoveByVector(tag_CDMSCIRCLE circle, Tag_CDMSLine v)
{
    circle.center.x = v.x2 + circle.center.x - v.x1;
    circle.center.y = v.x2 + circle.center.y - v.x1;      // vendor bug: x instead of y
    return circle;
}

Tag_CDMSLine LineMoveByVector(Tag_CDMSLine line, Tag_CDMSLine v)
{
    line.x1 = v.x2 + line.x1 - v.x1;
    line.y1 = v.y2 + line.y1 - v.y1;
    line.x2 = v.x2 + line.x2 - v.x1;
    line.y2 = v.y2 + line.y2 - v.y1;
    return line;
}

tag_CDMSPOINT PointMoveByVector(tag_CDMSPOINT p, Tag_CDMSLine v)
{
    tag_CDMSPOINT r HOST_ZERO;
    r.x = p.x + v.x2 - v.x1;
    r.y = p.y + v.y2 - v.y1;
    return r;
}

double AngleToArc(double angle)
{
    return _AngleToArc(angle);
}

double _AngleToArc(double angle)
{
    return angle * M_PI / 180.0;
}

double ArcToAngle(double arc)
{
    return _ArcToAngle(arc);
}

double _ArcToAngle(double arc)
{
    return arc * 180.0 / M_PI;
}
