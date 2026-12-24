#ifndef VLPUTENSIL_H
#define VLPUTENSIL_H

/* VLPUtensil: the base of every piece of apparatus on the bench (vendor
 * 0x4CA1F0..0x4CFE24). 48 bytes. The two links are the pieces this one hangs
 * on or stands in; while a file is read they hold the pieces' ids, until
 * resetLinkPointer().
 *
 * The virtuals defined in the class body are the ones the vendor emits
 * after the unit's static initialiser (inline). */

#include "vlpdefs.h"
#include <qimage.h>
#include <qrect.h>
#include <qcolor.h>
#include <qpointarray.h>
#include <qstringlist.h>
#include <qvaluelist.h>

class VLPUtensil
{
public:
    VLPUtensil(UTENSIL_TYPE type, int x, int y);
    virtual ~VLPUtensil();

    virtual void envTemperatueChanged() {}
    virtual void atmPressureChanged() {}
    virtual void atmDensityChanged() {}
    virtual void gravityAccelChanged() {}
    virtual void attrChanged();
    virtual void timeChanged(long) {}
    virtual long hasSelectedPart() { return 0; }
    virtual long selectPart(int, int) { return 0; }
    virtual QRect selectedPartRect() { return QRect(); }
    virtual QPointArray selectedPartRegion();
    virtual QRect tryToMoveSelectedPart(int, int) { return QRect(); }
    virtual void endMoveSelectedPart(int, int) {}
    virtual long isVisible() { return m_bVisible; }
    virtual void setVisible(long b) { m_bVisible = b; }
    virtual void someUtensilWillBeRemoved(VLPUtensil*) {}
    virtual long tryToLinkSomeUtensil(VLPUtensil*) { return 0; }
    virtual void linkUtensilChanged() {}
    virtual void beLinkedByFirstUtensil(VLPUtensil* u) { m_pFirst = u; }
    virtual void beLinkedBySecondUtensil(VLPUtensil* u) { m_pSecond = u; }
    virtual double weight() { return 0; }
    virtual double volume() { return 0; }
    virtual QRect baseRect() { return m_rect; }
    virtual long containsPoint(int x, int y)
    {
        QRect r = baseRect();
        return x >= r.left() && x <= r.right() && y >= r.top() && y <= r.bottom();
    }
    virtual void saveDataToStringList(QStringList& list);
    virtual void readDataFromStringList(QStringList& list, int& n);
    virtual void saveDataToImageList(QValueList<QImage>&) {}
    virtual void readDataFromImageList(QValueList<QImage>&, int&) {}
    virtual void resetLinkPointer(long clear);
    virtual void readDataOK() {}
    virtual void positionChanged(int, int) {}

    void setPosition(int x, int y);
    void setPosition(const QPoint& p);
    void setX(int x);
    void setY(int y);
    void moveBy(int dx, int dy);
    void mainImageChanged();
    void setOnlyId(int id);

    static VLPUtensil* findUtensil(int id);
    void addUtensilToStringList(QStringList& list, const VLPUtensil* u);
    static void transResImg(QImage& img, const QColor& c, double alpha);
    static void rotateImage(QImage& src, QImage& dst, double angle);
    static void paintTransImage(QImage& src, QImage& dst, double alpha, int x, int y, int w, int h);
    static QPoint rotatePoint(const QSize& sz, const QPoint& pos, double angle);
    static long loadResImg(QImage& img, const QString& name, long trans);

    /* Inline getters (names ours). */
    UTENSIL_TYPE getType() const { return m_type; }
    int          getOnlyId() const { return m_iOnlyId; }
    QString      getName() const { return m_strName; }
    QImage*      getImage() const { return m_pImage; }
    QRect        getRect() const { return m_rect; }
    int          getX() const { return m_rect.left(); }
    int          getY() const { return m_rect.top(); }
    VLPUtensil*  getFirst() const { return m_pFirst; }
    VLPUtensil*  getSecond() const { return m_pSecond; }

protected:
    QImage*      m_pImage;        /* +4  the rendered picture (owned) */
    QRect        m_rect;          /* +8  place on the bench */
    long         m_bVisible;      /* +24 */
    VLPUtensil*  m_pFirst;        /* +28 */
    VLPUtensil*  m_pSecond;       /* +32 */
    UTENSIL_TYPE m_type;          /* +36 */
    int          m_iOnlyId;       /* +40 unique; m_strName = type name + id */
    QString      m_strName;       /* +44 */
};

#endif /* VLPUTENSIL_H */
