#include <qpe/noahrootfs.h>
#include <qpe/noahfileops.h>
#include "msglobal.h"
#include "msmainwindow.h"
#include "mserrfavorite.h"
#include "mathsyncdriver.h"
#include "msuserinfodoc.h"
#include "examanswer.h"
#include "nmmessagedialog.h"
#include "madplayer.h"
#include "madplayerinit.h"
#include <qpe/qpeapplication.h>
#include <qpe/config.h>
#include <qpe/applnk.h>
#include <qpe/global.h>
#include <qtextcodec.h>
#include <qregexp.h>
#include <qfile.h>
#include <qdir.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <iostream>

extern "C" {
bool repeatPlaymp3(const char *, int);
int PauseMp3Play(void);
int ContinueMp3Play(void);
void register_callback(int, void (*)(const char *));
}

int MSGlobal::ScreenWidth = 320;
int MSGlobal::ScreenHeight = 240;
QString MSGlobal::CurPublisherName = "";
QString MSGlobal::CurGradeName = "";
QString MSGlobal::CurChapterName = "";
QString MSGlobal::CurNodeName = "";
QString MSGlobal::CurCatalogLoad = "";
QString MSGlobal::PICSPATH = "pics/np1000.bak/mathsyn/";
MathSyncDriver *m_pDriver = 0;
MSMenuChooser *m_pResourceChoiser = 0;
MSMainWindow *m_pMainWindow = 0;
int *MSGlobal::errFlag = 0;
bool MSGlobal::s_bLeftFlag = false;
bool MSGlobal::s_bRightFlag = false;
bool MSGlobal::SounderCaptured = false;
bool MSGlobal::isMuteMode = false;
bool MSGlobal::ContinueEnable = false;
QString MSGlobal::loopFile = "";
QString MSGlobal::version = "";
int MSGlobal::ExitSignal = 0;
QPixmap getLocalImg(QString name)
{
    return QPixmap((QPEApplication::qpeDir() += MSGlobal::PICSPATH) + name + ".png");
}

QString getsectionStr(QString text, int width)
{
    QString str = "";
    QString dots = "...";
    QFontMetrics fm(QFont("", 16));
    int dotWidth = fm.width(dots);
    uint i = 0;
    while (true) {
        if (i >= text.length()) {
            str = text;
            break;
        }
        if (fm.width(text.left(i + 1)) > width - dotWidth) {
            str = text.left(i) + dots;
            break;
        }
        i++;
    }
    return str;
}

bool hasUser()
{
    QString name = getGlobalConfig("UserName", CONFIG_GROUP);
    qDebug("name=%s", name.latin1());
    return name.length() != 0;
}

void MS_StudyGuidancePlayer(int index, QString name)
{
    stopSound();
    QString files[] = { "Q1-什么是数学同步学习训练平台？.nwf", "Q2-它如何帮助我理解数学知识？.nwf",
                        "Q3-我怎样用它进行同步训练？.nwf", "Q4-它能帮助我应对考试吗？.nwf",
                        "Q5-它怎样帮助我不再做错题？.nwf" };
    QString file;
    switch (index) {
    case 0:
        file = name;
        break;
    case 1:
        file = files[1];
        break;
    case 2:
        file = files[2];
        break;
    case 3:
        file = files[3];
        break;
    case 4:
        file = files[4];
        break;
    default: {
        QString msg = QTextCodec::codecForName("GBK")->toUnicode("播放演示文件类型错误!!");
        showMSG(0, msg);
        return;
    }
    }
    MS_StudyGuidancePlayer(file);
    playSound("child_folder.mp3");
}

void onMainIni()
{
    QWidget *desktop = QApplication::desktop();
    if (desktop) {
        MSGlobal::ScreenWidth = desktop->width();
        MSGlobal::ScreenHeight = desktop->height();
    }
    enablePath();
    getDocHandle();
    MSGlobal::isMuteMode = getGlobalConfig("MuteMode", CONFIG_GROUP) == "YES";
    if (!MSGlobal::isMuteMode)
        tryToCaptureSounder();
}

QString getGlobalConfig(QString key, QString group)
{
    Config cfg(CONFIG_NAME);
    if (group != "")
        cfg.setGroup(group);
    return cfg.readEntry(key, "");
}

void switchSounder()
{
    MSGlobal::isMuteMode = !MSGlobal::isMuteMode;
    if (!MSGlobal::isMuteMode) {
        tryToCaptureSounder();
        if (MSGlobal::ContinueEnable)
            continueSound();
        else
            playSound(MSGlobal::loopFile);
    } else {
        MSGlobal::ContinueEnable = pauseSound();
    }
    setGlobalConfig("MuteMode", MSGlobal::isMuteMode ? "YES" : "NO", CONFIG_GROUP);
}

QImage getLocalImgage(QString name)
{
    return QImage((QPEApplication::qpeDir() += MSGlobal::PICSPATH) + name + ".png");
}

void setGlobalConfig(QString key, QString value, QString group)
{
    Config cfg(CONFIG_NAME);
    if (group != "")
        cfg.setGroup(group);
    cfg.writeEntry(key, value);
#ifndef NOAH_NO_SYNC     // the device's flash
    sync();
    system("cat /proc/jz/ssfdc ");
#endif
}

QString MSGlobal::getImageInfo(int step)
{
    QString str = QString::null;
    if (getIntConfig("UserSex", CONFIG_GROUP) == 0)
        str += QString("F");
    else
        str += QString("M");
    switch (step) {
    case 1:
        str += QString("-L1-N");
        break;
    case 2:
        str += QString("-L2-N");
        break;
    case 3:
        str += QString("-L3-N");
        break;
    case 4:
        str += QString("-L4-N");
        break;
    case 5:
        str += QString("-L5-N");
        break;
    case 6:
        str += QString("-L6-N");
        break;
    default:
        str += QString("-L1-N");
        break;
    }
    return str;
}

int getIntConfig(QString key, QString group)
{
    Config cfg(CONFIG_NAME);
    if (group != "")
        cfg.setGroup(group);
    return cfg.readNumEntry(key, 0);
}

void getPathGlobalConfig(QString *litChapter, QString *chapter, QString *grade, QString *publish, QString group)
{
    Config cfg(CONFIG_NAME);
    if (group != "")
        cfg.setGroup(group);
    *litChapter = cfg.readEntry("litChapter", "");
    *chapter = cfg.readEntry("chapter", "");
    *grade = cfg.readEntry("grade", "");
    *publish = cfg.readEntry("publish", "");
}

QString MSGlobal::getCurrGrade()
{
    QString str = QString::null;
    if (!CurGradeName.isNull() && CurGradeName != "") {
        if (CurGradeName.find("七年级上") != -1)
            str = "C1A";
        else if (CurGradeName.find("七年级下") != -1)
            str = "C1B";
        else if (CurGradeName.find("八年级上") != -1)
            str = "C2A";
        else if (CurGradeName.find("八年级下") != -1)
            str = "C2B";
        else if (CurGradeName.find("九年级上") != -1)
            str = "C3A";
        else if (CurGradeName.find("九年级下") != -1)
            str = "C3B";
    }
    return str;
}

void setGlobalConfig(QString key, int value, QString group)
{
    Config cfg(CONFIG_NAME);
    if (group != "")
        cfg.setGroup(group);
    cfg.writeEntry(key, value);
#ifndef NOAH_NO_SYNC     // the device's flash
    sync();
    system("cat /proc/jz/ssfdc ");
#endif
}

void setPathGlobalConfig(QString litChapter, QString chapter, QString grade, QString publish, QString group)
{
    Config cfg(CONFIG_NAME);
    if (group != "")
        cfg.setGroup(group);
    cfg.writeEntry("litChapter", litChapter);
    cfg.writeEntry("chapter", chapter);
    cfg.writeEntry("grade", grade);
    cfg.writeEntry("publish", publish);
#ifndef NOAH_NO_SYNC     // the device's flash
    sync();
    system("cat /proc/jz/ssfdc ");
#endif
}

bool playSound(QString file, int times)
{
    if (times == -1)
        setLoopFile(file);
    if (MSGlobal::isMuteMode)
        return true;
    stopSound();
    if (times != -1)
        register_callback(0, onMp3Callback);
    return repeatPlaymp3(NOAH_PATH_C((getSndPath(true) + file).latin1()), times);
}

int showMSG(QWidget *parent, QString text, int type, QString b0, QString b1, QString b2)
{
    int count = 0;
    int ret;
    if ((uint)type <= 100)
        count = type % 10;
    ret = NMMessageDialog::warning(parent, text, b0, count > 0 ? b1 : QString(""), count > 1 ? b2 : QString(""));
    if (count == 1)
        ret = ret == 0;
    return ret;
}

QString strAddChapterPrefix(QString name)
{
    QString num[] = { "一", "二", "三", "四", "五", "六", "七", "八", "九", "十",
                      "十一", "十二", "十三", "十四", "十五", "十六", "十七", "十八", "十九", "二十",
                      "二十一", "二十二", "二十三", "二十四", "二十五", "二十六", "二十七", "二十八", "二十九", "三十",
                      "三十一", "三十二", "三十三", "三十四", "三十五", "三十六", "三十七", "三十八", "三十九", "四十",
                      "四十一", "四十二", "四十三", "四十四", "四十五", "四十六", "四十七", "四十八", "四十九", "五十" };
    QString str = name;
    for (int i = 49; i >= 0; i--)
        str = str.replace(QRegExp(QString::number(i + 1) + QString("-")), QString("第") + num[i] + QString("章-"));
    return str;
}

QString getRootPath(bool slash)
{
    QString path = "/mnt/UsrDisk";
    path += "/";
    path += "数学";
    if (slash)
        path += QString("/");
    return path;
}

QString getMainPath(bool slash)
{
    QString path = getRootPath(true);
    path += "数学同步";
    if (slash)
        path += QString("/");
    return path;
}

QString getNotePath(bool slash)
{
    QString path = getMainPath(true) + "tmp";
    if (slash)
        path += QString("/");
    return path;
}

QString getSndPath(bool slash)
{
    QString path = SOUND_PATH;
    if (slash)
        path += QString("/");
    return path;
}

ExamAnswer *getExamAnswerInfo(int type)
{
    MathContentDir *dir = m_pDriver->m_pContentDir;
    int total;
#ifndef __mips__
    total = 0; // The vendor leaves it unset for a lesson without exercises
#endif
    for (int i = 0; i < dir->m_iCount; i++) {
        if (dir->m_mark.at(i) == 1)
            total = dir->m_number.at(i);
    }
    m_pDriver->setReadTest(0);
    MathTestClass *test = m_pDriver->m_pTest;
    ExamAnswer *answer = new ExamAnswer;
    answer->m_pThemeState = (int *)malloc(total * sizeof(int));
    int prove = 0;
    int fill = 0;
    int note = 0;
    int select = 0;
    for (int i = 0; i < total; i++) {
        m_pDriver->setReadTest(i);
        int score = test->m_iScore;
        answer->m_iTotalScore += score;
        switch (test->m_iType) {
        case 6:
            select++;
            answer->m_iSelectTotal += score;
            break;
        case 12:
            fill++;
            answer->m_iFillTotal += score;
            break;
        case 45:
            note++;
            answer->m_iAnswerTotal += score;
            break;
        case 39:
            prove++;
            answer->m_iProveTotal += score;
            break;
        }
    }
    answer->m_iSelectCount = select;
    if (select > 0) {
        answer->m_pSelectAnswer = (char *)malloc(select);
        answer->m_pSelectScore = (int *)malloc(select * sizeof(int));
        for (int i = 0; i < select; i++) {
            answer->m_pSelectScore[i] = 0;
            answer->m_pSelectAnswer[i] = 0;
        }
    } else {
        answer->m_pSelectAnswer = 0;
        answer->m_pSelectScore = 0;
    }
    answer->m_iFillCount = fill;
    if (fill > 0) {
        answer->m_pFillScore = (int *)malloc(fill * sizeof(int));
        for (int i = 0; i < fill; i++)
            answer->m_pFillScore[i] = 0;
    } else {
        answer->m_pFillScore = 0;
    }
    answer->m_iAnswerCount = note;
    if (note > 0) {
        answer->m_pAnswerScore = (int *)malloc(note * sizeof(int));
        answer->m_pAnswerNote = (char **)malloc(note * sizeof(char *));
        for (int i = 0; i < note; i++) {
            answer->m_pAnswerScore[i] = 0;
            answer->m_pAnswerNote[i] = 0;
        }
    } else {
        answer->m_pAnswerScore = 0;
        answer->m_pAnswerNote = 0;
    }
    answer->m_iProveCount = prove;
    if (prove > 0) {
        answer->m_pProveScore = (int *)malloc(prove * sizeof(int));
        answer->m_pProveNote = (char **)malloc(prove * sizeof(char *));
        for (int i = 0; i < prove; i++) {
            answer->m_pProveScore[i] = 0;
            answer->m_pProveNote[i] = 0;
        }
    } else {
        answer->m_pProveScore = 0;
        answer->m_pProveNote = 0;
    }
    int count = select + fill + prove + note;
    answer->m_iTestType = type;
    for (int i = 0; i < count; i++)
        answer->m_pThemeState[i] = 0;
    if (type == 0) {
        answer->m_pThemeScore = (int *)malloc(count * sizeof(int));
        answer->m_pThemeAnswer = (char *)malloc(count);
        for (int i = 0; i < count; i++) {
            answer->m_pThemeScore[i] = 0;
            answer->m_pThemeAnswer[i] = 0;
        }
    }
    answer->m_iTotalTime = m_pDriver->getTestTotalTime();
    return answer;
}

void MS_StudyGuidancePlayer(QString name)
{
    QString path = "/mnt/UsrDisk/数学/数学同步/";
    name = path + name;
    if (!QFile::exists(QTextCodec::codecForName("GBK")->toUnicode(name.latin1()))) {
        QString msg = QTextCodec::codecForName("GBK")->toUnicode("没有找到演示文件!!");
        showMSG(0, msg);
        return;
    }
#ifdef NOAH_HOST_PORT           // no shell, and also without the desktop
    if (noahCanExecute("neplayer"))
        noahLaunch("neplayer", QTextCodec::codecForName("GBK")->toUnicode(name.latin1()));
#else
    AppLnk lnk(QPEApplication::qpeDir() + "apps2/undisplay/" + "neplayer.desktop");
    if (lnk.isValid()) {
        Global::terminate(&lnk);
        QString cmd = QString("%1######%2").arg(lnk.exec()).arg(QTextCodec::codecForName("GBK")->toUnicode(name.latin1()));
        Global::xxExecute(cmd, QString::null);
    } else {
        char cmd[500];
        memset(cmd, 0, sizeof(cmd));
#ifdef __mips__
        // The vendor's program ends here: a QString in place of %s
        sprintf(cmd, "neplayer %s", name);
#else
        snprintf(cmd, sizeof(cmd), "neplayer %s", name.latin1());
#endif
        system(cmd);
    }
#endif
}

QPixmap getLocalImg(QString name, QString type)
{
    return QPixmap((QPEApplication::qpeDir() += MSGlobal::PICSPATH) + name + "." + type);
}

bool IsInUnit()
{
    return MSGlobal::CurNodeName.contains("单元练习") || MSGlobal::CurNodeName.contains("单元训练");
}

int enablePath()
{
    int ret;
    QString path[] = { SETTINGS_PATH, SOUND_PATH, getRootPath(true), getMainPath(true), getSndPath(true),
                       getNotePath(true) };
    for (int i = 0; i < 6; i++) {
        QString name = QObject::tr(path[i]);
        QDir dir(name);
        if (dir.exists()) {
            ret = 2;
        } else {
            ret = 1;
            dir.mkdir(name);
        }
    }
    return ret;
}

void setErrNumIsTrue(int index)
{
    MSErrFavorite *favorite = new MSErrFavorite(0, 0);
    favorite->getErrFavoritesSaveData(index);
    if (favorite)
        delete favorite;
}

void setErrNumIsTrue(int *index, int count)
{
    MSErrFavorite *favorite = new MSErrFavorite(0, 0);
    favorite->SaveERRData(index, count);
    if (favorite)
        delete favorite;
}

void onMainExit()
{
    saveUsrInfoDoc();
    if (!MSGlobal::isMuteMode) {
        stopSound();
        if (MSGlobal::SounderCaptured)
            DestroyMp3();
    }
#ifndef NOAH_NO_SYNC     // the device's flash
    sync();
    system("cat /proc/jz/ssfdc ");
#endif
}

void tryToCaptureSounder()
{
    if (!MSGlobal::SounderCaptured)
        MSGlobal::SounderCaptured = InitMp3();
}

void onMp3Callback(const char *)
{
    if (m_pMainWindow)
        m_pMainWindow->waitSoundStopToLoopLast(100);
}

int stopSound()
{
    if (MSGlobal::SounderCaptured)
        return StopMp3();
    return 1;
}

int pauseSound()
{
    if (MSGlobal::SounderCaptured)
        return PauseMp3Play();
    return 1;
}

void clearPathGlobalConfig(QString group)
{
    Config cfg(CONFIG_NAME);
    if (group != "")
        cfg.setGroup(group);
    cfg.removeEntry("litChapter");
    cfg.removeEntry("chapter");
    cfg.removeEntry("grade");
    cfg.removeEntry("publish");
}

int continueSound()
{
    if (MSGlobal::SounderCaptured && !MSGlobal::isMuteMode)
        return ContinueMp3Play();
    return 1;
}

QString toLocal(QString text)
{
    return QString::fromLocal8Bit(text.latin1());
}

QString getImageNameForSounder(int clicked)
{
    QString name = "";
    if (clicked) {
        if (MSGlobal::isMuteMode)
            name = "sounder_gry";
        else
            name = "sounder_clk";
    } else {
        if (MSGlobal::isMuteMode)
            name = "sounder_gry";
        else
            name = "sounder";
    }
    return name;
}

void setLoopFile(QString file)
{
    MSGlobal::loopFile = file;
    MSGlobal::ContinueEnable = false;
}
