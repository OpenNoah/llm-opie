#ifndef DMSBASEATTRIBUTE_H
#define DMSBASEATTRIBUTE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmshostcanvas.h"
#include <list>
#include <qbrush.h>
#include <qcanvas.h>
#include <qcolor.h>
#include <qlist.h>
#include <qobject.h>
#include <qpen.h>
#include <qstring.h>
#include <string.h>
#include <vector>

class DMSExpressionText;
class DMSFormulaImage;
class DMSVariables;
class QDataStream;
class QTimerEvent;

class DMSBaseAttribute : public QObject
{
    Q_OBJECT
public:
#ifndef __mips__
    // The vendor's constructors leave many members unset, and save() writes some of them. They are 0 here.
    static void *operator new(size_t size) { return memset(::operator new(size), 0, size); }
    static bool exists(const DMSBaseAttribute *);
#endif
    DMSBaseAttribute(QCanvas *);
    virtual ~DMSBaseAttribute();
    virtual void setDmsLineWidth(int value) { m_84 = value; m_100.setWidth(value); }
    virtual void setDmsColor(QColor value) { m_92 = value; m_100.setColor(m_92); }
    virtual void setDmsHide(bool);
    virtual void setDmsRelHide(bool);
    virtual void save(QDataStream &);
    virtual void load(QDataStream &);
    virtual void saveNoPic(QDataStream &);
    virtual void loadNoPic(QDataStream &);
    virtual void saveBaseAttr(QDataStream &);
    virtual void loadBaseAttr(QDataStream &);
    virtual void saveBaseAttrNoPic(QDataStream &);
    virtual void loadBaseAttrNoPic(QDataStream &);
    virtual int getRTTI();
    virtual void setModified(bool);
    virtual bool getModified() { return m_44; }
    virtual void compute();
    virtual void ComputePoint();
    virtual void SetFocus(bool);
    virtual QCanvasItem *getThisPointer() = 0;
    virtual void AnimateFocus(int, int);
    virtual void setDetXY(double, double) {}
    virtual void setExist(bool);

public slots:
    void addTimerNumber();
    virtual void drawMoveCartoon() {}
    virtual void drawMarkCartoon() {}

public:
    virtual bool isMoveCycleChange() { return false; }
    virtual void timerEvent(QTimerEvent *);
    void setDmsNameStr(QString);
    QString expression();
    void setExpression(QString);
    static void clearItemList();
    void setDmsHideNameAndEnable(bool);
    void RemoveFromRel(DMSBaseAttribute *);
    static void removeFromBaseItemList(DMSBaseAttribute *);
    void AddToRel(DMSBaseAttribute *);
    void setNameObject(QCanvasText *);
    void setRelModified(bool);
    void setDmsBrush(QBrush);
    void setDmsPen(QPen);
    void setFormulaPos(int, int);
    void setDmsHideExp(unsigned char);
    void setDmsHideExp1(unsigned char);
    void initExpressObject();
    void setDmsInterval(int);
    void setDmsHideAndEnable(bool);
    void setExpressForm(unsigned char);
    void setDmsID(int);
    // inline in the vendor's header, names ours
    int dmsLineWidth() { return m_84; }
    int dmsLineStyle() { return m_88; }
    QPen dmsPen() { return m_100; }
    QBrush dmsBrush() { return m_112; }
    QString dmsName() { return m_124; }
    QColor dmsColor() { return m_92; }
    bool dmsNameShown() { return m_116; }
    QCanvasItem *dmsNameItem() { return m_128; }
    double dmsNameX() { return m_56; }
    double dmsNameY() { return m_64; }
    unsigned char dmsHideExp() { return m_212; }
    bool dmsShown() { return m_117; }
    QList<DMSBaseAttribute> &dmsRelations() { return m_180; }
    bool dmsTrace() { return m_132; }
    bool dmsExist() { return m_165; }
    int dmsFillMode() { return m_228; }     // 2: filled, painted with XorROP into the trace
    void setDmsLineStyle(Qt::PenStyle style) { m_88 = style; m_100.setStyle(style); }
    QColor dmsFillColor() { return m_104; }
    void setDmsFillColor(QColor color) { m_104 = color; m_112.setColor(m_104); }
    int dmsRasterOp() { return m_120; }
    void setDmsFillStyle(Qt::BrushStyle style) { m_140 = style; m_112.setStyle(style); }
    void setDmsRasterOp(int op) { m_120 = op; }
    void setDmsTrace(bool on) { m_132 = on; }
    void setDmsFillMode(int mode) { m_228 = mode; }
    bool dmsEnabled() { return m_164; }
    void setDms80(int value) { m_80 = value; }
    int dms80() { return m_80; }
    int dmsBlinks() { return m_232; }       // blinks left, see AnimateFocus()
    void setDmsBlinks(int n) { m_232 = n; }
    void setDmsHideName(bool on)
    {
        m_116 = on;
        if (m_128)
            m_128->setVisible(on);
    }
    void forceSetDmsID(int);
    static void initObjectID();
    void resetID();
    void startPublicTimer();

    static int iAdjustID;    // 4 bytes
    static int objectId;    // 4 bytes
    static QList<DMSBaseAttribute> m_ItemIdList;    // 32 bytes
    static int iTimeNumber;    // 4 bytes

signals:
    void dmsTimeOut();

public:
    QBrush                  m_36;
    QPen                    m_40;
    bool                    m_44;
    bool                    m_45;
    int                     m_48;
    int                     m_52;    // not seen in use
    double                  m_56;
    double                  m_64;
    unsigned char           m_72;
    int                     m_76;
    int                     m_80;
    int                     m_84;
    int                     m_88;
    QColor                  m_92;
    QPen                    m_100;
    QColor                  m_104;
    QBrush                  m_112;
    bool                    m_116;
    bool                    m_117;
    int                     m_120;
    QString                 m_124;
    QCanvasItem *           m_128;
    bool                    m_132;
    bool                    m_133;
    bool                    m_134;
    bool                    m_135;
    bool                    m_136;
    int                     m_140;
    std::list<double>       m_144;
    int                     m_152;
    int                     m_156;
    int                     m_160;
    bool                    m_164;
    bool                    m_165;
    QColor                  m_168;
    int                     m_176;
    QList<DMSBaseAttribute> m_180;
    unsigned char           m_212;
    DMSExpressionText *     m_216;
    DMSFormulaImage *       m_220;
    bool                    m_224;
    int                     m_228;
    int                     m_232;
    int                     m_236;
    int                     m_240;
    signed char             m_244;    // only written: -1, then 1 for a formula, 0 for a plain text
    bool                    m_245;
    QList<DMSVariables>     m_248;
    std::vector<int>        m_280;
    int                     m_292;
};

#endif
