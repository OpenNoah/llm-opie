#ifndef MSGLOBAL_H
#define MSGLOBAL_H

#include <qstring.h>
#include <qobject.h>
#include <qpixmap.h>
#include <qimage.h>

class QWidget;
class MSMainWindow;
class MathSyncDriver;
class MSMenuChooser;
struct ExamAnswer;

#define SETTINGS_PATH "/mnt/Settings/"
#define SOUND_PATH    "/mnt/Data/mathsyn"
#define CONFIG_NAME   "mathsynconfig"
#define CONFIG_GROUP  "USERINFOMATION"

class MSGlobal
{
public:
    static QString getImageInfo(int);
    static QString getCurrGrade();

    static int ScreenWidth;
    static int ScreenHeight;
    static QString CurPublisherName;
    static QString CurGradeName;
    static QString CurChapterName;
    static QString CurNodeName;
    static QString CurCatalogLoad;
    static QString PICSPATH;
    static int *errFlag;
    static bool s_bLeftFlag;
    static bool s_bRightFlag;
    static bool SounderCaptured;
    static bool isMuteMode;
    static bool ContinueEnable;
    static QString loopFile;
    static QString version;
    static int ExitSignal;
};

extern MathSyncDriver *m_pDriver;
extern MSMenuChooser *m_pResourceChoiser;
extern MSMainWindow *m_pMainWindow;

QPixmap getLocalImg(QString);
QPixmap getLocalImg(QString, QString);
QImage getLocalImgage(QString);
QString getSndPath(bool);
QString getRootPath(bool);
QString getMainPath(bool);
QString getNotePath(bool);
int enablePath();
QString strAddChapterPrefix(QString);
int showMSG(QWidget *, QString, int = 0, QString = QObject::tr("确定"), QString = QObject::tr("取消"),
            QString = QObject::tr("忽略"));

void setLoopFile(QString);
QString getImageNameForSounder(int);
QString toLocal(QString);
int continueSound();
int pauseSound();
int stopSound();
bool playSound(QString, int = -1);
void onMp3Callback(const char *);
void tryToCaptureSounder();
void switchSounder();

void clearPathGlobalConfig(QString);
void setPathGlobalConfig(QString, QString, QString, QString, QString);
void getPathGlobalConfig(QString *, QString *, QString *, QString *, QString);
void setGlobalConfig(QString, int, QString);
void setGlobalConfig(QString, QString, QString);
QString getGlobalConfig(QString, QString);
int getIntConfig(QString, QString);

void onMainIni();
void onMainExit();
bool hasUser();
bool IsInUnit();
QString getsectionStr(QString, int);
void setErrNumIsTrue(int *, int);
void setErrNumIsTrue(int);
ExamAnswer *getExamAnswerInfo(int);
void MS_StudyGuidancePlayer(QString);
void MS_StudyGuidancePlayer(int, QString);

#endif
