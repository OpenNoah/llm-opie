#ifndef VLOUTENSIL_H
#define VLOUTENSIL_H

/* VLOUtensil: the base of every object on the optics bench (vendor TU
 * 0x4C4220..0x4C9D80, vtable 0x5D6ED8 region). 132 bytes:
 *
 *   +0   vptr
 *   +4   QImage*      m_pImage      the rendered picture (owned)
 *   +8   QRect        m_rect        position and size on the canvas
 *   +24  long         m_bVisible
 *   +28  QPoint       m_point1      the geometry's control points
 *   +36  QPoint       m_point2
 *   +44  QPoint       m_point3
 *   +52  QColor       m_lineColor
 *   +60  int          m_iLineWidth
 *   +64  int          m_iSelectPart the control point being dragged
 *   +72  double       m_dRefRatio   refractive index
 *   +80  double       m_dRefRatioMul
 *   +88  double       m_dAngle1
 *   +96  double       m_dAngle2
 *   +104 double       m_dFoci       focal length
 *   +112 double       m_dRadius
 *   +120 UTENSIL_TYPE m_type
 *   +124 int          m_iOnlyId     unique per type; m_strName = type name + id
 *   +128 QString      m_strName
 *
 * The virtuals defined in the class body are the ones the vendor emits
 * after the TU's static initialiser (inline). */

#include <qpe/config.h>
#include "vlodefs.h"
#include "nk2pub.h"
#include <qimage.h>
#include <qrect.h>
#include <qcolor.h>
#include <qpointarray.h>
#include <qstringlist.h>
#include <qvaluelist.h>

class QPainter;

class VLOUtensil
{
public:
    VLOUtensil(UTENSIL_TYPE type);
    virtual ~VLOUtensil();

    virtual QPoint getSomePoint(int) { return QPoint(); }
    virtual void attrChanged();
    virtual void timeChanged(long) {}
    virtual void drawControlPoints(QPainter&) {}
    virtual bool hasSelectedPart() { return m_iSelectPart != 0; }
    virtual int selectPart(int, int) { return 0; }
    virtual QRect selectedPartRect() { return QRect(); }
    virtual QPointArray selectedPartRegion();
    virtual QRect tryToMoveSelectedPart(int, int) { return QRect(); }
    virtual void endMoveSelectedPart(int, int) {}
    virtual long isVisible() { return m_bVisible; }
    virtual void setVisible(long b) { m_bVisible = b; }
    virtual void someUtensilWillBeRemoved(VLOUtensil*) {}
    virtual long tryToLinkSomeUtensil(VLOUtensil*) { return 0; }
    virtual QRect baseRect() const { return m_rect; }
    virtual bool containsPoint(int x, int y) const
    {
        QRect r = baseRect();
        return x >= r.left() && x <= r.right() && y >= r.top() && y <= r.bottom();
    }
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual void saveDataToImageList(QValueList<QImage>&) {}
    virtual void readDataFromImageList(QValueList<QImage>&, int&) {}
    virtual void addKernelObjects() {}
    virtual void modifyKernelObjects() {}
    virtual void deleteKernelObjects() {}
    virtual void redraw() {}
    virtual void positionChanged(int, int) {}

    void setPoint1(const QPoint& p);
    void setPoint2(const QPoint& p);
    void setPoint3(const QPoint& p);
    void setLineWidth(int w);
    void setRefRatio(double r);
    void setAngle1(double a);
    void setAngle2(double a);
    void setSelectPart(int part);
    void setLineColor(const QColor& c);
    void setPosition(int x, int y);
    void setTop(int y);                 /* uncalled */
    void setLeft(int x);                /* uncalled */
    double getAngle() const;
    void setLineLen(double len);
    void setPosition(const QPoint& p);  /* uncalled */
    double getLineLen() const;
    void setRadius(double r);
    void setFoci(double f);
    void setRefRatioMul(double r);
    void moveBy(int dx, int dy);
    void setAngle(double a);
    void mainImageChanged();
    void setOnlyId(int id);
    QRect controlRect(const QPoint& c, int len);
    void appendUtensilId(QStringList& list, VLOUtensil* u);   /* uncalled */

    static void drawControlSquare(QPainter& p, const QPoint& c, long red, int len);
    static void transResImg(QImage& img, const QColor& c, double alpha);

    /* Inline getters (names ours). By value: the vendor's callers copy the
     * string and the rect first, and keep each type test a separate compare. */
    QString      getName() const { return m_strName; }
    UTENSIL_TYPE getType() const { return m_type; }
    int          getOnlyId() const { return m_iOnlyId; }
    QImage*      getImage() const { return m_pImage; }
    QRect        getRect() const { return m_rect; }
    QPoint       getPoint1() const { return m_point1; }

    QImage*      m_pImage;        /* +4 */
    QRect        m_rect;          /* +8 */
    long         m_bVisible;      /* +24 */
    QPoint       m_point1;        /* +28 */
    QPoint       m_point2;        /* +36 */
    QPoint       m_point3;        /* +44 */
    QColor       m_lineColor;     /* +52 */
    int          m_iLineWidth;    /* +60 */
    int          m_iSelectPart;   /* +64 */
    double       m_dRefRatio;     /* +72 */
    double       m_dRefRatioMul;  /* +80 */
    double       m_dAngle1;       /* +88 */
    double       m_dAngle2;       /* +96 */
    double       m_dFoci;         /* +104 */
    double       m_dRadius;       /* +112 */
    UTENSIL_TYPE m_type;          /* +120 */
    int          m_iOnlyId;       /* +124 */
    QString      m_strName;       /* +128 */
};

/* Uncalled vendor helpers of this TU (no caller, so no dynamic symbol;
 * the names are ours). */
VLOUtensil* findUtensilById(int id);
QPoint rotatedPos(const QSize& sz, const QPoint& pos, double angle);
void blendImage(QImage& src, QImage& dst, double alpha, int x, int y, int w, int h);
void orImage(QImage& src, QImage& dst, int x, int y, int w, int h);
void rotateImage(QImage& src, QImage& dst, double angle);
long loadResImage(QImage& img, const QString& name, long trans);

/* Hit test on a rectangle, borders included (the vendor inlines it on the
 * temporary controlRect() returns). */
inline bool vloInRect(const QRect& r, int x, int y)
{
    return x >= r.left() && x <= r.right() && y >= r.top() && y <= r.bottom();
}


#endif /* VLOUTENSIL_H */
