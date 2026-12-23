#ifndef DMSGEOTYPES_H
#define DMSGEOTYPES_H

/* Structs of the geometry functions (dmsgeometry.h), for C and C++. tag_CDMSPOINT, Tag_CDMSLine
 * and tag_CDMSCONIC are the vendor's names, the others and all members are ours. */

typedef struct tag_CDMSPOINT
{
    double x;
    double y;
} tag_CDMSPOINT;

// Line, segment or vector from (x1, y1) to (x2, y2), and the line a * x + b * y + c = 0, which
// is also y = k * x + d. Functions fill in only the members they compute.
typedef struct Tag_CDMSLine
{
    double x1;
    double y1;
    double x2;
    double y2;
    double a;
    double b;
    double c;
    double k;
    double d;
    int type;       // 0 line or segment, 3 vector, 4 parallel to the y axis (no k, d)
} Tag_CDMSLine;

typedef struct tag_CDMSCIRCLE
{
    tag_CDMSPOINT center;
    double r;
} tag_CDMSCIRCLE;

// Conic. The coefficients come in two orders: most functions use the matrix order of GeoGebra's
// GeoConic, a[0] * x^2 + a[1] * y^2 + a[2] + 2 * (a[3] * x * y + a[4] * x + a[5] * y) = 0;
// ConicMoveByVector() uses a[0] * x^2 + a[1] * y^2 + a[2] * x * y + a[3] * x + a[4] * y + a[5] = 0.
typedef struct tag_CDMSCONIC
{
    double a[6];
    tag_CDMSPOINT center;
    int type;       // see ConicType
} tag_CDMSCONIC;

enum ConicType
{
    CONIC_SINGLE_POINT = 1,
    CONIC_INTERSECTING_LINES = 2,
    CONIC_ELLIPSE = 3,
    CONIC_CIRCLE = 4,
    CONIC_HYPERBOLA = 5,
    CONIC_EMPTY = 6,
    CONIC_DOUBLE_LINE = 7,
    CONIC_PARALLEL_LINES = 8,
    CONIC_PARABOLA = 9
};

// angle from the ray p2-p1 to the ray p2-p3, as TreePointAngle() returns it (name ours)
typedef struct tag_CDMSANGLEVALUE
{
    tag_CDMSPOINT p1;
    tag_CDMSPOINT p3;
    tag_CDMSPOINT p2;
    double m_48[4]; // not set
    double angle;
} tag_CDMSANGLEVALUE;

// polygon (name ours)
typedef struct tag_CDMSPOLYGON
{
    int count;
    tag_CDMSPOINT *point;
} tag_CDMSPOLYGON;

// up to 16 points on a conic (name ours)
typedef struct tag_CDMSPOINTLIST
{
    int count;
    tag_CDMSPOINT point[16];
} tag_CDMSPOINTLIST;

#endif
