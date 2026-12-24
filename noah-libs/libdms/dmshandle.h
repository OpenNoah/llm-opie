#ifndef DMSHANDLE_H
#define DMSHANDLE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmstypes.h"
#include <qlist.h>
#include <qobject.h>
#include <qpainter.h>
#include <qpoint.h>
#include <qstring.h>

class DMS4P;
class DMSAngleMark;
class DMSArc;
class DMSAxesAndGridItem;
class DMSBaseAttribute;
class DMSBisectorAngle;
class DMSCalculate;
class DMSCartoonDlg;
class DMSCircle;
class DMSConstrainPoint;
class DMSEllipse;
class DMSEllipseFocusLenght;
class DMSEllipseThreePoint;
class DMSExpressionText;
class DMSFan;
class DMSFiveConic;
class DMSFormulaImage;
class DMSFunction;
class DMSGroup;
class DMSHyperbola;
class DMSHyperbolaFocusLenght;
class DMSHyperbolaFocusOnPoint;
class DMSLine;
class DMSLineConstAngle;
class DMSLink;
class DMSMPoint;
class DMSMeasureItem;
class DMSMeasureMentAcuteAngle;
class DMSMeasureMentAngle;
class DMSMeasureTwoItem;
class DMSMeasurementLine;
class DMSNP;
class DMSParabola;
class DMSParabolaFocusLine;
class DMSParabolaFocusOnLinePoint;
class DMSParallelVector;
class DMSParameterPoint;
class DMSPoint;
class DMSPolygon;
class DMSRadiusArc;
class DMSRadiusFan;
class DMSRay;
class DMSRegion;
class DMSRelatePoint;
class DMSStatTable;
class DMSThreeCircle;
class DMSThreePointAngle;
class DMSTriangle;
class DMSTriangleWithCenter;
class DMSTwoLine;
class DMSTwoPointConstAngle;
class DMSVector;
class DMSVectorAddMinus;
class DMSVectorOP;
class DMSZLine;
class QCanvas;
class QCanvasItem;
class QCanvasItemList;
class QCanvasRectangle;
class QDataStream;

class DMSHandle : public QObject
{
public:
#ifndef __mips__
    // The vendor's constructor leaves members unset that are read later. They are 0 here.
    static void *operator new(size_t size) { return memset(::operator new(size), 0, size); }
#endif
    DMSHandle(QCanvas *);
    virtual ~DMSHandle();
    void DmsMouseReleaseEvent(QPoint);
    void DmsMousePressEvent(QPoint);
    void ShowTranslateDlg(QPoint, int, QString);
    void TranslateItem(int, bool, QString, QString);
    DMSParabolaFocusLine *MakeNewParabolaFocusLine();
    DMSLine *MakeNewLine(DMSLine *);
    DMSFiveConic *MakeNewFiveConic();
    DMSEllipseThreePoint *MakeNewEllipseThreePoint();
    DMSEllipseFocusLenght *MakeNewEllipseFocusLenght();
    DMSParabolaFocusOnLinePoint *MakeNewParabolaFocusOnLinePoint();
    DMSHyperbolaFocusOnPoint *MakeNewHyperbolaFocusOnPoint();
    DMSHyperbolaFocusLenght *MakeNewHyperbolaFocusLenght();
    DMSPoint *MakeUnMovePoint(QPoint, DMSPoint *);
    void addratioPoint(QPoint);
    DMSCircle *MakeNewCircle();
    void setDMSshape(int);
    void ShowRegionHandle(bool);
    void addMidAndTopElliplse(QPoint);
    void addDiamond(QPoint);
    void addlengthline(QPoint, double, double);
    void addFocusLenghtHyperbola(QPoint);
    void MakeTangram();
    DMSArc *MakeNewArc();
    DMSFan *MakeNewFan();
    void DmsMouseMoveEvent(QPoint);
    void ShowIterateHandle(DMSGroup *);
    void selectitem(QPoint);
    void addmiddlePoint(QPoint);
    void addsegmentpress(QPoint);
    void addlinepress(QPoint);
    void addraypress(QPoint, double, double);
    void addparallelvector(QPoint, double, double);
    void addcirclepress(QPoint, double, double);
    void addtangentline(QPoint);
    void addtangentcircle(char, QPoint);
    void addpolygon(QPoint);
    void addregion(QPoint);
    void DrawItemByStruct(tag_CDMSPOINT);
    void addFiveConic(QPoint, double, double);
    void addFocusAndOnElliplse(QPoint);
    void addFocusAndLineParabola(QPoint);
    void addFocusAndOnLineParabola(QPoint);
    void addThreePointHyperbola(QPoint);
    void addMeasureMentAngle(QPoint);
    void addMeasureMentAcuteAngle(QPoint);
    void addThreePointAngle(QPoint);
    void addTwoPointConstAngle(QPoint);
    void addAngleBisector(QPoint);
    void addAngleNBisector(QPoint);
    void addparallelline(QPoint, double, double);
    void addperpendicularLine(QPoint, double, double);
    void addperpendicularSegment(QPoint, double, double);
    void addparallelSegment(QPoint, double, double);
    void selectPointAndLine(int, int, QPoint);
    void addvectorpress(QPoint, double, double);
    void addthreecircle(QPoint, double, double);
    void addthreearc(QPoint, double, double);
    void addthreeBow(QPoint, double, double);
    void addarcpress(QPoint, double, double);
    void addthreefan(QPoint, double, double);
    void addradiusarc(QPoint);
    void addradiusfan(QPoint);
    void add4P(QPoint);
    void addParallelogram(QPoint);
    void addSquare(QPoint);
    void addRectangle(QPoint);
    void addTrapezoid(QPoint);
    void addTrapezoidIS(QPoint);
    void addTrapezoidRA(QPoint);
    int selectdrawpoint(QPoint);
    void addRatioLine(QPoint);
    DMSPoint *selectpoint(QPoint);
    DMSPoint *addfreePoint(QPoint);
    void ShowIntersectPoint(QPoint);
    void MakePointByLineConic(DMSLine *, DMSBaseAttribute *, bool, QPoint);
    void MakePointByConicConic(DMSBaseAttribute *, DMSBaseAttribute *, bool, QPoint);
    void MakePointByCircleConic(DMSCircle *, DMSBaseAttribute *, bool, QPoint);
    void MakePointByCircleCircle(DMSCircle *, DMSCircle *, bool, QPoint);
    void MakePointByLineCircle(DMSLine *, DMSCircle *, bool, QPoint);
    void MakePointByLineLine(DMSLine *, DMSLine *);
    void MakePointByLineFunction(DMSLine *, DMSFunction *, bool, QPoint);
    void MakePointByFunctionFunction(DMSFunction *, DMSFunction *, bool, QPoint);
    void MakePointByCircleFunction(DMSCircle *, DMSFunction *, bool, QPoint);
    void MakePointByConicFunction(DMSBaseAttribute *, DMSFunction *, bool, QPoint);
    void MakePointByFunctionLine(DMSFunction *, DMSLine *);
    void addperbisectorLine(QPoint);
    DMSPoint *addUnMovePoint(QPoint, bool);
    DMSPoint *addUnMovePoint(int, QPoint, bool);
    void addLineConstAngle(QPoint);
    QString getInputAngle();
    int getInputRealLenght(double *);
    void addMoveObject(QPoint, double, double);
    void initAxes();
    void initialize();
    void initializeNoUpdate();
    void DrawAxesObjects();
    void ResetConfig(const char *);
    QString openImageDialog();
    void addAngleMark(QPoint);
    void addDoubleArcAngleMark(QPoint);
    void addRightArcAngleMark(QPoint);
    QString ReplaceVariables(QString, int);
    int readConfig();
    void addTrace(QPoint);
    void ShowStatTabel();
    void addCartoonButton();
    void addMoveButton(QPoint);
    void addObjectPoint(QPoint);
    void delSelectedObject(QPoint);
    void addPointLink(QPoint);
    DMSBaseAttribute *getSelectedObject(QPoint);
    int getFunLevelFromFile();
    int getStateIsShow();
    void ShowRelatePoint(QPoint);
    QCanvasItem *onText(QPoint);
    QCanvasItem *onFunctionReal(QPoint);
    int doSelectionByPick(QPoint, bool);
    QCanvasItem *onBow(QPoint);
    QCanvasItem *onHyperbola(QPoint);
    QCanvasItem *onarc(QPoint);
    QCanvasItem *onEllipse(QPoint);
    void ZoomRadio(int, int);
    QCanvasItem *onImage(QPoint);
    QCanvasItem *onpolygon(QPoint);
    QCanvasItem *onFunctionConic(QPoint);
    QCanvasItem *onpoint(QPoint);
    void GetConics(QPoint);
    void addtangenttwocircleline(QPoint);
    QCanvasItem *oncircle(QPoint);
    void zoom();
    void onExpressionText(QPoint, DMSExpressionText *&, DMSFormulaImage *&);
    int doSelectionByRect();
    QCanvasItem *ontriangle(QPoint);
    QCanvasItem *onFiveConic(QPoint);
    QCanvasItem *onvector(QPoint);
    QCanvasItem *onthermometer(QPoint);
    QCanvasItem *onfan(QPoint);
    QCanvasItem *onParabola(QPoint);
    DMSBaseAttribute *onLinkPoint(QPoint);
    void AddLineLabel(QPoint);
    void AddLineLabel1L(QPoint);
    QCanvasItem *online(QPoint);
    QCanvasItem *onFunction(QPoint);
    int onlineandpoint(QPoint, QList<QCanvasItem> &);
    QCanvasItem *onregion(QPoint);
    QCanvasItem *onsegment(QPoint);
    void Filtrate();
    void getAllDelObj(DMSBaseAttribute *, QList<DMSBaseAttribute> &);
    DMSBaseAttribute *SearchLink(DMSPoint *, int);
    void SetTwolineItem(DMSTwoLine *);
    void RemoveAxeObjectFromList(QCanvasItemList &);
    void addInequalArea();
    void DeleteAxesObjects();
    void clearSelList();
    void RecoverState();
    int load(QDataStream &);
    void setAxes(bool);
    bool CheckItemMoveable(QCanvasItem *);
    int issame(double, double, DMSPoint *);
    void DmsKeyPress(int);
    void repaintAxesAndGrid();
    void repaintAxesAndGridNoUpdate();
    void initCartoonStatus();
    int loadCartoon(QDataStream &);
    void saveCartoon(QDataStream &);
    void save(QDataStream &);
    void displayMoveDlg();
    void LoadStatFile(QString);
    void addFunctionTable();
    int getDrawType();
    int GetMyIndex(QCanvasItem *);
    DMSBaseAttribute *convertObjToBaseType(QCanvasItem *);
    DMSBaseAttribute *ItemToBase(QCanvasItem *, int);
    void addLineOnPointConstAngle(QPoint);
    void addTwoLineAngle(QPoint);
    void addTwoPointHyperbola(QPoint);
    void addFocusAndPointParabola(QPoint);
    int DrawItemByStruct(Tag_CDMSLine);
    int GetLineType(int);
    void SetFocus(QCanvasItem *, bool, int);

public:
    int                     m_36;
    int                     m_40;
    int                     m_44;    // not seen in use
    QCanvasRectangle *      m_48;
    QCanvas *               m_52;
    int                     m_56;
    int                     m_60;
    int                     m_64;
    int                     m_68;
    int                     m_72;
    int                     m_76;
    int                     m_80;
    DMSBaseAttribute *      m_84;
    DMSConstrainPoint *     m_88;
    DMSRelatePoint *        m_92;
    QCanvasItem *           m_96;
    int                     m_100;    // not seen in use
    DMSRay *                m_104;
    DMSMPoint *             m_108;
    DMSVector *             m_112;
    DMSTwoLine *            m_116;
    int                     m_120;    // not seen in use
    DMSParallelVector *     m_124;
    int                     m_128;    // not seen in use
    int                     m_132;    // not seen in use
    DMSPolygon *            m_136;
    DMSTriangle *           m_140;
    DMSTriangleWithCenter * m_144;
    int                     m_148;    // not seen in use
    DMSFunction *           m_152;
    int                     m_156;    // not seen in use
    int                     m_160;    // not seen in use
    DMSThreeCircle *        m_164;
    int                     m_168;    // not seen in use
    int                     m_172;    // not seen in use
    DMSRadiusArc *          m_176;
    int                     m_180;    // not seen in use
    int                     m_184;    // not seen in use
    DMSRadiusFan *          m_188;
    DMSFiveConic *          m_192;
    DMSMeasureMentAngle *   m_196;
    DMSMeasureMentAcuteAngle *m_200;
    DMSThreePointAngle *    m_204;
    DMSTwoPointConstAngle * m_208;
    DMSLineConstAngle *     m_212;
    DMSBisectorAngle *      m_216;
    DMSCircle *             m_220;
    DMSArc *                m_224;
    DMSEllipseThreePoint *  m_228;
    DMSEllipseFocusLenght * m_232;
    DMSParabolaFocusLine *  m_236;
    DMSParabolaFocusOnLinePoint *m_240;
    DMSHyperbolaFocusOnPoint *m_244;
    DMSHyperbolaFocusLenght *m_248;
    DMSEllipse *            m_252;
    DMSParabola *           m_256;
    DMSHyperbola *          m_260;
    DMSMeasurementLine *    m_264;
    DMSMeasureItem *        m_268;
    DMSVectorOP *           m_272;
    QList<QString>          m_276;
    QList<QString>          m_308;
    QList<QString>          m_340;
    QList<QCanvasItem>      m_372;
    int                     m_404;    // not seen in use
    DMSCartoonDlg *         m_408;
    DMSBaseAttribute *      m_412;
    DMS4P *                 m_416;
    DMSNP *                 m_420;
    DMSLink *               m_424;
    DMSAngleMark *          m_428;
    QCanvasItem *           m_432;
    QCanvasItem *           m_436;
    QCanvasItem *           m_440;
    DMSMeasureTwoItem *     m_444;
    QCanvasItem *           m_448;
    DMSCalculate *          m_452;
    DMSRegion *             m_456;
    DMSRegion *             m_460;
    DMSVectorAddMinus *     m_464;
    QString                 m_468;
    QCanvasItem *           m_472;
    QPoint                  m_476;    // where the pen was last
    DMSBaseAttribute *      m_484;
    DMSParameterPoint *     m_488;
    DMSZLine *              m_492;
    DMSZLine *              m_496;
    DMSStatTable *          m_500;
    DMSAxesAndGridItem *    m_504;
    bool                    m_508;
    bool                    m_509;
    bool                    m_510;
    bool                    m_511;
    QList<DMSBaseAttribute> m_512;
    int                     m_544;
    int                     m_548;
    int                     m_552;
    int                     m_556;
    double                  m_560;
    QList<DMSBaseAttribute> m_568;
    unsigned int            m_600;
    int                     m_604;    // not seen in use
    QPainter                m_608;
    int                     m_872;
    int                     m_876;    // not seen in use
};

#endif
