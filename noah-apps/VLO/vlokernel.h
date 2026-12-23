#ifndef VLOKERNEL_H
#define VLOKERNEL_H

/* vlokernel.h -- the VLO ray tracer (vendor TU 0x51F940..0x52CBB8).
 *
 * The utensils describe their optical surfaces to the kernel as lines
 * (VLOKernelLineData: segments, arcs, ideal lenses) and their light
 * sources as rays (VLOKernelLightData). VLOKernel keeps them in
 * file-static lists; commit() traces every ray through the surfaces
 * (VLOKernelLight builds the chain of reflected/refracted rays) and
 * addImaging() finds where the rays of a lamp or object meet again.
 *
 * Angles are in degrees, 0..360, counter-clockwise; 3600 means "no
 * outgoing ray". The type names are the vendor's (mangled names); the
 * enumerator and member names are ours. */

#include "vlodefs.h"
#include <qlist.h>
#include <qvaluelist.h>
#include <qpoint.h>

class VLOUtensil;
class QPainter;

struct VLOPoint
{
    VLOPoint() : x(0), y(0) {}
    VLOPoint(double ax, double ay) : x(ax), y(ay) {}
    VLOPoint(const QPoint& p) : x(p.x()), y(p.y()) {}
    VLOPoint(const VLOPoint& p) : x(p.x), y(p.y) {}
    double x;
    double y;
};
bool operator==(const VLOPoint& a, const VLOPoint& b);
bool operator!=(const VLOPoint& a, const VLOPoint& b);

inline double vloAngle(const VLOPoint& a, const VLOPoint& b)
{
    return vloAngle(a.x, a.y, b.x, b.y);
}

/* The kinds of surface. 0/1 and 5/6 are straight (5/6 with a width:
 * the ideal lenses and mirror), 2..4 are arcs. */
enum KERNEL_LINE_TYPE {
    KLT_REFRACT = 0,        /* a refracting segment (media, real lenses) */
    KLT_REFLECT = 1,        /* a mirror segment */
    KLT_ARC_MIRROR2 = 2,    /* mirror arcs (calOutputAngle2/3: reflecting side differs) */
    KLT_ARC_MIRROR3 = 3,
    KLT_ARC_REFRACT = 4,    /* a refracting arc (real lenses) */
    KLT_IDEAL_CONVEX = 5,   /* ideal (thin) lenses: a segment with a focal length */
    KLT_IDEAL_CONCAVE = 6
};

enum KERNEL_DRAW_TYPE {
    KDT_STATIC = 0,         /* draw everything */
    KDT_ANIM_START = 1,     /* restart the animation */
    KDT_ANIM_STEP = 2,      /* grow every ray by 50 px */
    KDT_ANIM_3 = 3          /* animated, no growth */
};

/* A light source ray (56 bytes). */
class VLOKernelLightData
{
public:
    VLOKernelLightData();
    VLOKernelLightData(VLOUtensil* owner, int id, double ratioMul,
                       const VLOPoint& start, double angle);
    VLOKernelLightData(VLOUtensil* owner, int id, double ratioMul,
                       const VLOPoint& start, double angle, const VLOPoint& from);

    VLOPoint    m_start;    /* +0  */
    double      m_angle;    /* +16 */
    VLOPoint    m_from;     /* +24 where the ray is drawn from */
    VLOUtensil* m_owner;    /* +40 */
    int         m_id;       /* +44 */
    double      m_ratioMul; /* +48 multiplies the surfaces' indices (1.0) */
};
bool operator==(const VLOKernelLightData& a, const VLOKernelLightData& b);
bool operator!=(const VLOKernelLightData& a, const VLOKernelLightData& b);  /* uncalled */

/* An optical surface (168 bytes). */
class VLOKernelLineData
{
public:
    VLOKernelLineData();
    VLOKernelLineData(VLOUtensil* owner, int id, double ratio, const VLOPoint& p1,
                      const VLOPoint& p2, KERNEL_LINE_TYPE type, double width);
    VLOKernelLineData(VLOUtensil* owner, int id, double ratio, const VLOPoint& center,
                      double radius, double angle1, double angle2, KERNEL_LINE_TYPE type);
    void init();

    KERNEL_LINE_TYPE m_type;    /* +0   */
    VLOUtensil* m_owner;        /* +4   */
    int         m_id;           /* +8   */
    double      m_ratio;        /* +16  refractive index (focal length for 5/6) */
    VLOPoint    m_p1;           /* +24  segment ends */
    VLOPoint    m_p2;           /* +40  */
    double      m_angle;        /* +56  direction p1 -> p2 */
    double      m_angleMin;     /* +64  the two normals' directions, sorted */
    double      m_angleMax;     /* +72  */
    double      m_slope;        /* +80  tan(m_angle); 0 when vertical */
    double      m_width;        /* +88  5/6: the lens thickness drawn */
    VLOPoint    m_e1;           /* +96  5/6: the drawn ends */
    VLOPoint    m_e2;           /* +112 */
    VLOPoint    m_center;       /* +128 arcs */
    double      m_radius;       /* +144 */
    double      m_angle1;       /* +152 */
    double      m_angle2;       /* +160 */
};
bool operator==(const VLOKernelLineData& a, const VLOKernelLineData& b);
bool operator!=(const VLOKernelLineData& a, const VLOKernelLineData& b);    /* uncalled */

/* A surface in the kernel's lists (176 bytes). */
class VLOKernelLine
{
public:
    VLOKernelLine(const VLOKernelLineData& data);
    VLOKernelLine(const VLOPoint& p1, const VLOPoint& p2, KERNEL_LINE_TYPE type);  /* uncalled */
    void init();

    int               m_iHits;  /* +0 */
    VLOKernelLineData m_data;   /* +8 */
};

/* Where a ray meets a surface (48 bytes). */
struct VLOKernelResult
{
    VLOKernelResult() : dist(-1.0), inAngle(0), outAngle(0), bIgnore(0) {}
    VLOPoint pt;        /* +0  */
    double   dist;      /* +16 -1: no hit */
    double   inAngle;   /* +24 incidence relative to the normal; 3600: not set yet */
    double   outAngle;  /* +32 outgoing, relative; 3600: none */
    long     bIgnore;   /* +40 skipped by refreshNearestNo (never set here) */
};

/* A traced ray: a source ray and its continuation chain (128 bytes). */
class VLOKernelLight : public VLOKernelLightData
{
public:
    VLOKernelLight(const VLOKernelLightData& data, VLOKernelLight* prev);
    ~VLOKernelLight();
    void init();
    void commit();
    void addNextOne();
    void addResult(VLOKernelLine* line);
    void removeResult(int i, VLOKernelLine* line);
    void setNearestLine(VLOKernelLine* line, int i);
    void refreshNearestNo();
    VLOKernelResult calculate(VLOKernelLine& line);
    long calCrossPoint(const VLOKernelLine& line, VLOPoint& pt);
    long calBeelineCrossPoint(const VLOKernelLine& line, VLOPoint& pt);
    long calBallCrossPoint(const VLOKernelLine& line, VLOPoint& pt);
    long calBallCrossPoint1(VLOPoint& pt, const VLOPoint& a, const VLOPoint& b, long, long);
    long calBallCrossPoint2(VLOPoint& pt, const VLOPoint& a, const VLOPoint& b, long, long);
    long calBallCrossPoint3(VLOPoint& pt, const VLOPoint& a, const VLOPoint& b, long, long);
    VLOPoint calMeetingPoint(VLOKernelLine& line, const VLOPoint& pt);
    double calOutputAngle(VLOKernelLine& line, double a);
    double calOutputAngle1(VLOKernelLine& line, double a);
    double calOutputAngle2(VLOKernelLine& line, double a);
    double calOutputAngle3(VLOKernelLine& line, double a);
    double calOutputAngle4(VLOKernelLine& line, double a);
    double calOutputAngle5(VLOKernelLine& line, double a);
    double calOutputAngle6(VLOKernelLine& line, double a);

    VLOPoint        m_end;          /* +56  400 px along m_angle */
    double          m_slope;        /* +72  */
    QValueList<VLOKernelResult> m_results;  /* +80 one per kernel line */
    VLOKernelLine*  m_nearestLine;  /* +84  */
    long            m_bChanged;     /* +88  the continuation must be rebuilt */
    VLOKernelLight* m_root;         /* +92  */
    VLOKernelLight* m_next;         /* +96  the continuation */
    VLOKernelLight* m_prev;         /* +100 */
    int             m_iLevel;       /* +104 */
    double          m_dDrawLen;     /* +112 animation: length drawn so far (root ray) */
    long            m_bDrawDone;    /* +120 animation: the whole chain is drawn */
};

/* An image point found by addImaging (48 bytes). */
struct VLOKernelImagimg
{
    VLOKernelImagimg(VLOUtensil* u, const VLOPoint& p, const VLOPoint& p2, long real, long fanYan)
        : owner(u), pt(p), pt2(p2), bReal(real), bFanYan(fanYan) {}
    VLOUtensil* owner;      /* +0  */
    VLOPoint    pt;         /* +8  */
    VLOPoint    pt2;        /* +24 */
    long        bReal;      /* +40 */
    long        bFanYan;    /* +44 */
};

extern QList<VLOKernelImagimg> g_KernelImagingList;

/* The kernel's interface: static members, no instances. */
class VLOKernel
{
public:
    static void init();
    static void uninit();
    static void commit();
    static void clearImage();
    static void addLine(const VLOKernelLineData& d);
    static void delLine(const VLOKernelLineData& d);   /* uncalled */
    static void modifyLine(const VLOKernelLineData& from, const VLOKernelLineData& to);
    static void delLines(const VLOUtensil* owner);
    static VLOKernelLine* findLine(QList<VLOKernelLine>& list, const VLOKernelLineData& d);
    static void addLight(const VLOKernelLightData& d);
    static void delLight(const VLOKernelLightData& d);
    static void modifyLight(const VLOKernelLightData& from, const VLOKernelLightData& to);
    static void delLights(const VLOUtensil* owner);
    static VLOKernelLight* findLight(const VLOKernelLightData& d);
    static void addImaging(VLOUtensil* u);
    static void delImaging(VLOUtensil* u);
    static void updateImaging();
    static long calTwoLightCrossPointExt(const VLOKernelLight& a, const VLOKernelLight& b,
                                         VLOPoint& pt);
    static long judgeRealAndFanYan(QList<VLOKernelLight>& list, VLOKernelLight* l,
                                   const VLOPoint& pt, long& bReal, long& bFanYan);
    static void drawLight(VLOKernelLight* l, QPainter& p);
    static void redraw(QPainter& p, KERNEL_DRAW_TYPE type);
};

#endif /* VLOKERNEL_H */
