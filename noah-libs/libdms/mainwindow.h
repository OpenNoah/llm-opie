#ifndef MAINWINDOW_H
#define MAINWINDOW_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqmainwindow.h"
#include <qimage.h>
#include <qmap.h>
#include <qpoint.h>
#include <qstring.h>
#include <vector>
#include <string.h>

class DMS;
class DMathView;
class DMSAction;
class DMSPopupMenu;
class DMSShowWidget;
class DmsSkinButton;
class NK2WaitDialog;
class NMSaveFileDialog;
class QCloseEvent;
class QCustomEvent;
class QEvent;
class QLabel;
class QObject;
class QPushButton;
class QTabBar;
class QTimer;
class QTimerEvent;
class QWidget;

class DMSTechKnowledge
{
public:
    DMSTechKnowledge(QString &);
    void init();
    void load();

public:
    QString                 m_0;    // file name
    QString                 m_4;
    std::vector<QString>    m_8;
    std::vector<QString>    m_20;
    std::vector<QString>    m_32;
    std::vector<QString>    m_44;
    std::vector<QString>    m_56;
};

class MainWindow : public NMQMainWindow
{
    Q_OBJECT
public:
#ifndef __mips__
    // The vendor's constructor leaves members unset that are read later. They are 0 here.
    static void *operator new(size_t size) { return memset(::operator new(size), 0, size); }
#endif
    MainWindow(bool, QString, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    MainWindow(int, QString, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    MainWindow(QString, QString, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    MainWindow(int, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    virtual ~MainWindow();
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual int GetButtonWidth(WindowDecorationInterface::Button);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button);
    virtual void closeEvent(QCloseEvent *);
    virtual bool eventFilter(QObject *, QEvent *);
    virtual void timerEvent(QTimerEvent *);
    virtual void customEvent(QCustomEvent *);
    void saveDmsFile();
    void saveDmsFile(QString);
    int saveMulDocObject(QString &);
    void saveCurrDoc();
    DMSAction *AddActToMenu(QString, DMSPopupMenu *);
    int loadMulDocObject(QString &);
    void initMulDoc();
    void createFunBtn();
    DmsSkinButton *AddButton(QString);
    void initMenuBar();
    DMSAction *AddActToMenu(QString, QString, DMSPopupMenu *);
    void initTechUI();
    void initMulDocValue();
    void loadMenuStringMap();
    DMSPopupMenu *MakeMenu(int);
    DMSPopupMenu *MakeMenu(QString, QString, QPoint &);
    QString openFileDialog();
    QString saveFileDialog(QString);
    void setCurrDmsIndex(int);
    void loadTechDms(int);
    void showButtonStstus();
    void loadDoc();
    void setEnableSend(bool);
    void showTechButton(bool);
    void createActions();

    static QString s_strGlobalStr;    // 4 bytes
    static QString s_workExplain;    // 4 bytes

public slots:
    void loadFile(QString);

private slots:
    void initUI();
    void PointActClicked();
    void CoordPointActClicked();
    void RatioPointActClicked();
    void MPointActClicked();
    void RelatePointActClicked();
    void NamePosActClicked();
    void ExpressionPosActClicked();
    void LineActClicked();
    void ZLineActClicked();
    void RayActClicked();
    void VectorActClicked();
    void LineLabelActClicked();
    void LineLabel1LActClicked();
    void IntersectPointActClicked();
    void ParallelActClicked();
    void PerpendicularActClicked();
    void PerBisectorActClicked();
    void PerSegmentActClicked();
    void ParallelSegmentActClicked();
    void TangentLineActClicked();
    void TangentInLineActClicked();
    void TangentOutLineActClicked();
    void IncircleActClicked();
    void CircumscribedCircleActClicked();
    void ParallelVectorActClicked();
    void LengthLineActClicked();
    void RadiusCircleActClicked();
    void DiameterCircleActClicked();
    void LengthCircleActClicked();
    void ThreeCircleActClicked();
    void DiameterArcActClicked();
    void ThreeArcActClicked();
    void ThreeBowActClicked();
    void RadiusArcActClicked();
    void RadiusFanActClicked();
    void ThreeFanActClicked();
    void FiveConicActClicked();
    void FocusAndOnElliplseActClicked();
    void MidAndTopElliplseActClicked();
    void Parabola1ActClicked();
    void Parabola2ActClicked();
    void Hyperbola1ActClicked();
    void Hyperbola2ActClicked();
    void FunctionConicActClicked();
    void PolygonActClicked();
    void NPolygonActClicked();
    void RegionActClicked();
    void CallptriangleActClicked();
    void CalrtriangleActClicked();
    void CallrtriangleActClicked();
    void EquilateraltriangleActClicked();
    void FocustriangleActClicked();
    void PCentertriangleActClicked();
    void ICentertriangleActClicked();
    void OCentertriangleActClicked();
    void ICircletriangleActClicked();
    void OCircletriangleActClicked();
    void CalparallelogramActClicked();
    void CallozengeActClicked();
    void CalsquareActClicked();
    void CalrectangularActClicked();
    void CaltrapezoidsActClicked();
    void CaltrapezoidsISActClicked();
    void CaltrapezoidsRAActClicked();
    void ShowIterateHandle();
    void ShowRegionHandle();
    void ShowMoveControl();
    void VariableColor();
    void ThreeAngleActClicked();
    void TwoAngleActClicked();
    void LineAngleActClicked();
    void TwoLineAngleActClicked();
    void AngleBisectorActClicked();
    void AngleNBisectorActClicked();
    void AngleMarkActClicked();
    void DoubleArcAngleMarkActClicked();
    void RightArcAngleMarkActClicked();
    void StatisticsSetActClicked();
    void StatisticsTableActClicked();
    void PlanningActClicked();
    void FunctionItrActClicked();
    void FunctionRealActClicked();
    void BinarySolveFunctionActClicked();
    void NewtonSolveFunctionActClicked();
    void IntegralActClicked();
    void FunctionActClicked();
    void TextActClicked();
    void ImageActClicked();
    void showButtonActClicked();
    void cartooonButtonActClicked();
    void moveButtonActClicked();
    void GeoActClicked();
    void AttributeActClicked();
    void ConfigActClicked();
    void HideObjectActClicked();
    void ShowAllObjectActClicked();
    void CommitActClicked();
    void MeasureLineActClicked();
    void CircleActClicked();
    void AreaActClicked();
    void RadiusActClicked();
    void SlopeActClicked();
    void LengthActClicked();
    void ArcAngleActClicked();
    void MeasureAngleActClicked();
    void MeasureAcuteAngleActClicked();
    void MeasureRatioActClicked();
    void MeasureDistanceActClicked();
    void MeasureCoordXActClicked();
    void MeasureCoordYActClicked();
    void MirrorPointActClicked();
    void MirrorLineActClicked();
    void RotateActClicked();
    void ScaleActClicked();
    void OffsetActClicked();
    void IterateActClicked();
    void PntIterateActClicked();
    void FractalActClicked();
    void TangramActClicked();
    void DMSThermometerActClicked();
    void DecimalGuganActClicked();
    void GuganActClicked();
    void CircleGuganActClicked();
    void IntervalStepGuganActClicked();
    void MoveActClicked();
    void MoveObjActClicked();
    void CopyActClicked();
    void PencilClicked();
    void ExitActClicked();
    void moveControlActClicked();
    void AddVectorActClicked();
    void AddVectorAActClicked();
    void MinusVectorAActClicked();
    void MinusVectorActClicked();
    void MultipleActClicked();
    void DivideActClicked();
    void PowActClicked();
    void VectorAddActClicked();
    void VectorMinusClicked();
    void VectorConjectureClicked();
    void Zoomin();
    void Zoomout();
    void MoveAxes();
    void CalActClicked();
    void ParameterActClicked();
    void PluralNRootActClicked();
    void BuffonActClicked();
    void WheelActClicked();
    void IterateFunActClicked();
    void MeasureTwoLineAngleActClicked();
    void MakeMenuOnBtn_move();
    void MakeMenuOnBtn_point();
    void MakeMenuOnBtn_line();
    void MakeMenuOnBtn_arc();
    void MakeMenuOnBtn_circle();
    void MakeMenuOnBtn_conic();
    void MakeMenuOnBtn_polygon();
    void MakeMenuOnBtn_vector();
    void MakeMenuOnBtn_mess();
    void MakeMenuOnBtn_translate();
    void MakeMenuOnBtn_config();
    void MakeMenuOnBtn_courseware();
    void PointLinkActClicked();
    void EndSaveDlg();
    void FunctionTableActClicked();
    void LineRatioActClicked();
    void InequalAreaClicked();

public slots:
    void actNewBoard();
    void actOpenFile();
    void actSaveFile();
    void actQuit();
    void actShowToolBar();
    void actEraseTrace();
    void actUndo();
    void actDeleteObject();
    void actEditTTStext();
    void showDmvQuestion();
    void showMathArithmetic();
    void setExplain(int);
    void actShowStateLabel();
    void actTrace();
    void addNewOptObj(int);
    void addCurrOptObj(QString);
    void addCurrOptItemMenu(QString);
    void dealItemMenuAddOptObj(int);
    void UpdateTitlebar();
    QMap<QString, QString> *getMenuString() { return m_448; }

private slots:
    void loadFileFromDlg();
    void clickedPrefBtn();
    void clickedNextBtn();
    void clickedDemoBtn();
    void clickedConcBtn();
    void clickedVioceBtn();
    void resumeFileFromTech();
    void playTTS();
    void stopTTS();
    void vioceCurrentStep();
    void moveMainWidgetPos();

public slots:
    void actDocument();
    void changeDocument(int);
    void repaintTabBar();

private slots:
    void ObjectInterPointClicked();

signals:
    void sendFile(QString);
    void selectedStutent();
    void signalClose();

public:
    int                     m_204;
    QWidget *               m_208;
    QLabel *                m_212;
    int                     m_216;
    bool                    m_220;    // only written
    DMathView *             m_224;
    DMS *                   m_228;
    QString                 m_232;
    QString                 m_236;
    bool                    m_240;
    QImage                  m_244[30];    // not seen in use
    DmsSkinButton *         m_364[12];
    NMSaveFileDialog *      m_412;
    bool                    m_416;
    QString                 m_420;
    DMSShowWidget *         m_424;
    DMSPopupMenu *          m_428;
    DMSPopupMenu *          m_432;
    DMSPopupMenu *          m_436;
    DMSPopupMenu *          m_440;
    bool                    m_444;
    QMap<QString, QString> * m_448;
    QString                 m_452;
    QTimer *                m_456;
    NK2WaitDialog *         m_460;
    QPushButton *           m_464;
    QPushButton *           m_468;
    QPushButton *           m_472;
    QPushButton *           m_476;
    QPushButton *           m_480;
    QLabel *                m_484;
    DMSTechKnowledge *      m_488;
    QWidget *               m_492;    // never set
    QString                 m_496;
    QString                 m_500;
    int                     m_504;
    int                     m_508;
    int                     m_512;
    int                     m_516;
    bool                    m_520;
    QWidget *               m_524;
    QMap<QString, QString>  m_528;
    std::vector<QString>    m_532;
    QTabBar *               m_544;
    int                     m_548;
};

#endif
