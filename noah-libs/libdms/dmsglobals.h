#ifndef DMSGLOBALS_H
#define DMSGLOBALS_H

#include "dmstypes.h"
#include <list>
#include <qcolor.h>
#include <qlist.h>
#include <qrect.h>
#include <qstring.h>
#include <semaphore.h>

/* Global variables and free C++ functions of libdms. All names are the vendor's (exported
 * symbols), spelling included. Each one is defined in the unit named in front of it; the C
 * functions of the geometry units are in dmsgeometry.h. */

class DMathView;
class DMSBaseAttribute;
class DMSCanvas;
class DMSHandle;
class DMSLine;
class DMSObjectList;
class DMSPoint;
class DMSRecord;
class DMSTracePixmap;
class DMSVariables;
class MainWindow;
class QDataStream;
struct hqCharType;

// the open drawing: DMathView, DMSCanvas, DMSHandle, ... (set by their constructors)
extern DMathView *m_pDMathView;
extern DMSCanvas *m_pCanvas;
extern DMSTracePixmap *m_pTracePixmap;
extern DMSObjectList *m_pDMSObjectList;
extern DMSHandle *m_phandle;
extern QString DMSVersionInfo;
extern MainWindow *m_pMainWin;

// MainWindow
extern bool isApp;
extern DMSRecord *m_pRecordObj;
extern int iRecordFlag;
extern int iEventRecordFlag;
extern QString names[12];
extern QString rootMenuText[12];

// coordinate system: origin and scale in pixels, size of the drawing area
extern double DmsSysX;
extern double DmsSysY;
extern double DmsZoomX;
extern double DmsZoomY;
extern double DmsZoom;
extern double DmsWidth;
extern double DmsHeigth;
extern int pointNubmer;
extern int gScreenWidth;
extern int gScreenHeight;
extern int gScreenFlag;

// objects
extern bool bLoadSuccess;       // cleared by every load() that fails
extern int p_ColorArray[30][3];
extern QColor DISSELECTEDCOLOR;
extern bool bCartoonUpdate;
extern sem_t AxesPaintSem;
extern sem_t eventSem;
extern const char *XUNIT[2];
extern bool needShow;
extern int StatValueCount;
extern int isIntegerPoint;
extern int ComputeAll;

// DMSHandle
extern QRect SelectedRect;
extern int animatetime;
extern int intervaltime;
extern int isaliasedLine;
extern int Pointnumber;
extern int PicLevelPresion;
extern int m_dmeasureTextx;
extern int m_dmeasureTexty;
extern QList<DMSVariables> variablelist;
extern QList<DMSPoint> RootList;
extern QList<DMSPoint> CopyList;
extern bool Tran_Check_ReCord;

// dialogs
extern QString bttext[57];              // DMSLinearDialog
extern QString btntext[57];             // DMSInequalDialog
extern QString sFunction[15];           // DMSBinarySolveFunctionDlg
extern double precisionIArray[12];
extern QString precisionSArray[12];
extern double precisionIArray111[12];   // DMSIntegralDlg
extern QString precisionSArray111[3];

// statistics
extern int ROWCOUNT;
extern int COLCOUNT;
extern int SPINWIDTH;
extern int COMBOWIDTH;
extern int SIGNCOMBOWIDTH;

// function values
extern int floorisFirst;
extern int sgnisFirst;
extern int roundisFirst;
extern double STEP;
extern double PolarSTEP;
extern int functionskipPointLabel;
extern double floorskipPoint[10];
extern double sgnskipPoint[10];
extern double roundskipPoint[10];
extern int floorskipPointIndex;
extern int sgnskipPointIndex;
extern int roundskipPointIndex;

// names of the objects: next free index per kind
extern int indexAngleName;
extern int indexName_az;
extern int indexName_AZ;
extern int indexVectorName;
extern int indexCalculateName;
extern int indexMeasureName;
extern int indexTextName;
extern int indexImageName;
extern int indexRatioName;
extern std::list<QString> m_namelist;

// directories
extern QString DMSPATH;
extern QString STATPATH;

// kinds of names for allotName(); the vendor's names of the 14 values are not known
enum NameType { NameTypeFirst = 0, NameTypeLast = 13 };

QString allotName(NameType);
void decNameIndex(NameType);
void saveNameIndex(QDataStream &);
void loadNameIndex(QDataStream &);
void initNameIndex();
void removeObjectName(QString);
int nameCollionCheck(QString);

void createProcess(char *, const char *);
int detect_Process(char *);
void writeQString(int, QArray<char> &, QString &, int);
void writeInt(int, QArray<char> &, int);
QDataStream &operator>>(QDataStream &, DMSBaseAttribute **);
QDataStream &operator<<(QDataStream &, DMSBaseAttribute &);
void onInitMain();
int createUsrDiskDir(QString);

void adjustAngleToPi(double);
void CalPointOnCircle(double, double, double, double, double, double &, double &);
void intersectPointLineScreen(DMSLine *, tag_CDMSPOINT &, tag_CDMSPOINT &);
void adjustAngleToPiA(double);
void CalPointOnCircleA(double, double, double, double, double, double &, double &);
void intersectPointLineScreenA(DMSLine *, tag_CDMSPOINT &, tag_CDMSPOINT &);
bool testPointLink(DMSBaseAttribute *, DMSBaseAttribute *);
int adjustHyperla(tag_CDMSPOINT, tag_CDMSPOINT *, tag_CDMSPOINT *);
bool PointIsOnLine(DMSLine *, DMSPoint *);
int testRatioLine(QList<DMSBaseAttribute> &);
void allotmeasureTextPos();
void delOneMeasureTextPos();

QString fillMultiplicationSymbol(QString);
QString PointSavePos(double);
int ReplaceVariables(QString &, QString, QString &);
bool isstoreOK();
int convertBufferToInt(char *, int);
void FreeTABLELIST(QList<tag_tableList> &);

int getRectHight(char *, double, double, double *, int);
int NewtonRaphsonMethodSolveFounction(char *, char *, double, double, int, tag_CDMSPOINT *);
int NewtonRaphsonMethodSolveFounctionProcess(char *, char *, double, double, int, tag_CDMSPOINT *,
                                             tag_CDMSPOINT **, int *, int *);
int DichotomySolveFounctionProcess(const char *, double, double, double, tag_CDMSPOINT *,
                                   tag_CDMSPOINT **, int *, int *);
int DichotomySolveFounction(const char *, double, double, double, tag_CDMSPOINT *);
double FunctionValue(const char *, int *);
double VariableFunctionValue(char *, double, int *);
char *PolarFunctionCompute(char *);
char *FunctionCompute(char *, int, double, double);
int TestFunction(const char *);
void InitCharTypeTable(hqCharType *, int);
char *TangentFunPoint(char *, char *, tag_CDMSPOINT, int *);

#endif
