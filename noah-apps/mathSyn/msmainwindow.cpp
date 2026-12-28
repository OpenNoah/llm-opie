#include "msmainwindow.h"
#include "msheadlabel.h"
#include "msbutton.h"
#include "msfontbutton.h"
#include "msglobal.h"
#include "msuserinfodoc.h"
#include "mathsyncdriver.h"
#include "examanswer.h"
#include "msupgradedlg.h"
#include "msexammarkingscore.h"
#include "mstextviewerdialog.h"
#include "mstextview.h"
#include "msuserlogin.h"
#include "msstartinterface.h"
#include "msfinaldlg.h"
#include "mssearchlib.h"
#include "mstester.h"
#include "msexam.h"
#include "msmycollection.h"
#include "mserrtrain.h"
#include "msmenuforfun.h"
#include "msmenuchooser.h"
#include "msgradeandchapter.h"
#include "msuserinfo.h"
#include <qapplication.h>
#include <qgroupbox.h>
#include <qlayout.h>
#include <qtimer.h>
#include <qfileinfo.h>
#include <stdlib.h>
#include <iostream>

bool MSMainWindow::Run(QString file)
{
    playBranchSound();
    int user = hasUser();
    if (!startInterface()) {
        CallExit();
        return false;
    }
    loadResourceFile(file);
    setGradeAndChapter(!user);
    ReadyToGo();
    return true;
}

void MSMainWindow::preLoadKnowedgeClum(int index)
{
    if (index < 0)
        return;
    m_pDriver->setReadKnowledge(index);
    DMSTechKnowledge *know = m_pDriver->m_pKnow;
    if (know) {
        know->execParse();
        playSound("points_background.mp3");
        QString title = know->m_strTitle;
        MSTextViewerDialog *dlg = getTextViewer(true);
        dlg->setName("Points_viewer");
        QString caption = tr("知识理解:" + title);
        int width = MSGlobal::ScreenWidth - 90;
        caption = getsectionStr(caption, width);
        dlg->setCaption(caption);
        QString content = tr(know->getTestContent());
        QString space = "                    ";
        if (content.stripWhiteSpace() != "") {
            dlg->m_pView->insertTitle(tr(title));
            dlg->m_pView->insertText(content);
        }
        int count = know->m_teachFiles.size();
        if (count > 0) {
            dlg->m_pView->insertTitle(tr("老师讲解:"));
            int i = 0;
            while (i < count) {
                QString file = know->m_teachFiles.at(i);
                dlg->m_pView->insertBtn(tr("讲  解  " + QString::number(i + 1)), file);
                i++;
            }
        }
        int steps = know->m_buttons.size();
        if (steps > 0) {
            dlg->m_pView->insertTitle(tr("动手做做看:"));
            QString number[11] = { "一", "二", "三", "四", "五", "六", "七", "八", "九", "十", "..." };
            for (int i = 0; i < steps; i++) {
                QString file = know->m_strDmsFile;
                dlg->m_pView->insertBtn(tr("第  " + number[i > 10 ? 10 : i] + "  步"),
                                        QString("dms ") + file + " " + QString::number(i) + "  0");
            }
        }
        dlg->exec(false);
        delete dlg;
        playBranchSound();
    } else {
        showMSG(this, tr("资源包数据错误。"), 10);
    }
}

void MSMainWindow::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 5:
        playBranchSound();
        if (!m_pDriver) {
            QString file = searchResource("\"*.syn\"");
            if (file == "")
                return;
            if (!tryToOpenPackage(file))
                return;
        }
        setGradeAndChapter(1);
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
        playSound("main_background.mp3");
        break;
    case 4:
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
        break;
    }
    updateMainTitle();
}

bool MSMainWindow::userLogin()
{
    MSUserLogin *dlg = new MSUserLogin(this);
    int ret = dlg->exec(true);
    if (dlg)
        delete dlg;
    return ret == QDialog::Accepted;
}

void MSMainWindow::headProtrait()
{
    MSUserInfo *dlg = new MSUserInfo(this);
    playBranchSound();
    int ret = dlg->exec(true);
    if (dlg)
        delete dlg;
    if (ret == QDialog::Accepted)
        Run("");
    else
        playSound("main_background.mp3");
}

MSMainWindow::MSMainWindow(QWidget *parent, const char *name)
    : NMQDialog(parent, name), m_pTrainingMenu(0), m_pExamAnswer(0), m_iContinue(-1)
{
    onMainIni();
    SetCustomButtons(3);
    m_pMainWindow = this;
    setBackgroundPixmap(getLocalImg("background"));
    setMaximumSize(QSize(MSGlobal::ScreenWidth, MSGlobal::ScreenHeight));
    setFont(QFont("times", 16));
    if (!name)
        setName("MSMainWindow");
    m_pHeadLabel = new MSHeadLabel(this, "headProtraitBtn");
    m_pHeadLabel->setFixedSize(getLocalImg("mainHeadbd").size());
    m_pPointsBtn = new MSFontButton(tr("知识理解"), "myBtnBackGround", this);
    m_pTrainingBtn = new MSFontButton(tr("同步训练"), "myBtnBackGround", this);
    m_pQizqimoBtn = new MSFontButton(tr("期中期末"), "myBtnBackGround", this);
    m_pZkaogkaoBtn = new MSFontButton(tr("中考高考"), "myBtnBackGround", this);
    m_pStateBox = new QGroupBox(this, "stateBox");
    m_pErrorTrainBtn = new MSButton(m_pStateBox, "errorTrainBtn");
    m_pMyCollectBtn = new MSButton(m_pStateBox, "myCollectBtn");
    m_pStateBox->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
    m_pStateBox->setFixedHeight(32);
    m_pErrorTrainBtn->setFixedSize(70, 25);
    m_pMyCollectBtn->setFixedSize(70, 25);
    m_pErrorTrainBtn->move((MSGlobal::ScreenWidth - 140) / 3, 4);
    m_pMyCollectBtn->move(MSGlobal::ScreenWidth - (MSGlobal::ScreenWidth - 140) / 3 - 70, 4);
    m_pPointsBtn->setFixedSize(150, 40);
    m_pTrainingBtn->setFixedSize(150, 40);
    m_pQizqimoBtn->setFixedSize(150, 40);
    m_pZkaogkaoBtn->setFixedSize(150, 40);
    QVBoxLayout *headLayout = new QVBoxLayout;
    headLayout->addWidget(m_pHeadLabel);
    QVBoxLayout *btnLayout = new QVBoxLayout;
    btnLayout->addWidget(m_pPointsBtn);
    btnLayout->addWidget(m_pTrainingBtn);
    btnLayout->addWidget(m_pQizqimoBtn);
    btnLayout->addWidget(m_pZkaogkaoBtn);
    btnLayout->setSpacing(5);
    QHBoxLayout *topLayout = new QHBoxLayout;
    topLayout->addLayout(headLayout);
    topLayout->addLayout(btnLayout);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addSpacing(5);
    layout->addLayout(topLayout);
    layout->addStretch();
    layout->addWidget(m_pStateBox);
    connect(m_pHeadLabel, SIGNAL(clicked()), this, SLOT(headProtrait()));
    connect(m_pErrorTrainBtn, SIGNAL(clicked()), this, SLOT(errorTrain()));
    connect(m_pMyCollectBtn, SIGNAL(clicked()), this, SLOT(myCollect()));
    connect(m_pPointsBtn, SIGNAL(clicked()), this, SLOT(onPoints()));
    connect(m_pTrainingBtn, SIGNAL(clicked()), this, SLOT(onTraining()));
    connect(m_pQizqimoBtn, SIGNAL(clicked()), this, SLOT(qizqimoExamBtnClicked()));
    connect(m_pZkaogkaoBtn, SIGNAL(clicked()), this, SLOT(zkaogkaoExamBtnClicked()));
    languageChange();
    QTimer::singleShot(20, this, SLOT(Start()));
}

void MSMainWindow::updateMainTitle()
{
    QString title = MSGlobal::CurNodeName;
    title = getsectionStr(tr(title), MSGlobal::ScreenWidth - 170);
    if (!title.isNull())
        setCaption(title);
    else
        setCaption(tr("数学同步"));
    int step = getLastStep(MSGlobal::CurGradeName, MSGlobal::CurPublisherName);
    if (getGlobalConfig("UserPhoto", "USERINFOMATION").isNull() || getGlobalConfig("UserPhoto", "USERINFOMATION") == "") {
        if (MSGlobal::getImageInfo(step).isNull()) {
            if (getIntConfig("UserSex", "USERINFOMATION") == 0)
                m_pHeadLabel->setMap(getLocalImg("womanOne"));
            else
                m_pHeadLabel->setMap(getLocalImg("manOne"));
        } else {
            if (getIntConfig("UserSex", "USERINFOMATION") == 0)
                m_pHeadLabel->setInfo(step, 0);
            else
                m_pHeadLabel->setInfo(step, 1);
            m_pHeadLabel->reLoadMap(getLocalImgage(MSGlobal::getImageInfo(step) + "L"), 0, 0, 90, 115);
        }
    } else {
        m_pHeadLabel->setPixmap(QPixmap(getGlobalConfig("UserPhoto", "USERINFOMATION")));
    }
}

void MSMainWindow::updateImage()
{
    int step = getLastStep(MSGlobal::CurGradeName, MSGlobal::CurPublisherName);
    if (getIntConfig("UserSex", "USERINFOMATION") == 0)
        m_pHeadLabel->setInfo(step, 0);
    else
        m_pHeadLabel->setInfo(step, 1);
    m_pHeadLabel->reLoadMap(getLocalImgage(MSGlobal::getImageInfo(step) + "L"), 0, 0, 90, 115);
    m_pHeadLabel->update();
    playSound("main_background.mp3");
}

void MSMainWindow::onSelectedPoint(int index)
{
    preLoadKnowedgeClum(index);
}

void MSMainWindow::loadResourceFile(QString file)
{
    qDebug("load file:" + file);
    if (file == "") {
        QString resource = getGlobalConfig("CurrentResource", "USERINFOMATION");
        if (resource == "") {
            resource = searchResource("\"*.syn\"");
            if (resource != "")
                loadResourceFile(resource);
        } else {
            tryToOpenPackage(resource);
        }
    } else if (tryToOpenPackage(file)) {
        setGlobalConfig("CurrentResource", file, "USERINFOMATION");
    }
}

bool MSMainWindow::tryToOpenPackage(QString file)
{
    if (!initLibFileDriver(file)) {
        updateFunBtnState();
        showMSG(this, tr("资源包不可用，请重新选择。"), 10);
        return false;
    }
    return true;
}

bool MSMainWindow::initLibFileDriver(QString file)
{
    QString node, chapter, grade, publisher;
    getPathGlobalConfig(&node, &chapter, &grade, &publisher, "USERINFOMATION");
    if (m_pDriver) {
        delete m_pDriver;
        m_pDriver = 0;
    }
    m_pDriver = new MathSyncDriver(file);
    m_iCurrTest = m_iCurrPoint = 0;
    if (!m_pDriver->m_bOk) {
        qDebug("------open file fail!!");
        m_pDriver = 0;
        return false;
    }
    MSGlobal::CurNodeName = node;
    MSGlobal::CurChapterName = chapter;
    MSGlobal::CurGradeName = grade;
    MSGlobal::CurPublisherName = publisher;
    if (!m_pDriver->cdDir(publisher)) {
        if (!m_pDriver->cdDir(0)) {
            delete m_pDriver;
            m_pDriver = 0;
            return false;
        }
        MSGlobal::CurPublisherName = m_pDriver->getName();
    }
    if (!m_pDriver->cdDir(grade)) {
        if (!m_pDriver->cdDir(0)) {
            delete m_pDriver;
            m_pDriver = 0;
            return false;
        }
        MSGlobal::CurGradeName = m_pDriver->getName();
    }
    if (!m_pDriver->cdDir(chapter)) {
        if (!m_pDriver->cdDir(0)) {
            delete m_pDriver;
            m_pDriver = 0;
            return false;
        }
        MSGlobal::CurChapterName = m_pDriver->getName();
    }
    if (!m_pDriver->cdDir(node)) {
        if (!m_pDriver->cdDir(0)) {
            delete m_pDriver;
            m_pDriver = 0;
            return false;
        }
        MSGlobal::CurNodeName = m_pDriver->getName();
    }
    if (MSGlobal::CurNodeName != node || MSGlobal::CurChapterName != chapter || MSGlobal::CurGradeName != grade
        || MSGlobal::CurPublisherName != publisher) {
        setPathGlobalConfig(MSGlobal::CurNodeName, MSGlobal::CurChapterName, MSGlobal::CurGradeName,
                            MSGlobal::CurPublisherName, "USERINFOMATION");
        setGlobalConfig("CurrentResource", file, "USERINFOMATION");
    }
    return true;
}

void MSMainWindow::setGradeAndChapter(int studied)
{
    if (m_pDriver) {
        MSGradeAndChapter *dlg = new MSGradeAndChapter(this);
        if (studied)
            dlg->studiedBtnClicked();
        if (dlg->exec(true) == QDialog::Accepted) {
            MSGlobal::CurNodeName = m_pDriver->getName();
            m_pDriver->backDir();
            MSGlobal::CurChapterName = m_pDriver->getName();
            m_pDriver->backDir();
            MSGlobal::CurGradeName = m_pDriver->getName();
            m_pDriver->backDir();
            MSGlobal::CurPublisherName = m_pDriver->getName();
            m_pDriver->cdDir(MSGlobal::CurGradeName);
            m_pDriver->cdDir(MSGlobal::CurChapterName);
            m_pDriver->cdDir(MSGlobal::CurNodeName);
            setPathGlobalConfig(MSGlobal::CurNodeName, MSGlobal::CurChapterName, MSGlobal::CurGradeName,
                                MSGlobal::CurPublisherName, "USERINFOMATION");
        } else if (m_pDriver) {
            m_pDriver->backDir();
            m_pDriver->backDir();
            m_pDriver->cdDir(MSGlobal::CurGradeName);
            m_pDriver->cdDir(MSGlobal::CurChapterName);
            m_pDriver->cdDir(MSGlobal::CurNodeName);
        }
        if (dlg)
            delete dlg;
    }
    updateFunBtnState();
}

void MSMainWindow::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape)
        close();
}

void MSMainWindow::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Left:
        qDebug("Key_Left");
        break;
    case Key_Right:
        qDebug("Key_Right");
        break;
    case Key_Up:
        qDebug("Key_Up");
        break;
    case Key_Down:
        qDebug("Key_Down");
        break;
    }
}

QPixmap MSMainWindow::getPixmap(QString name)
{
    QString path = getenv("OPIEDIR");
    if (path.right(1) != "/")
        path += "/";
    path += MSGlobal::PICSPATH;
    path += name;
    return QPixmap(path);
}

void MSMainWindow::onPoints()
{
    if (m_pDriver) {
        if (MSGlobal::CurChapterName == QString("期中期末") || MSGlobal::CurChapterName == QString("中考高考")) {
            showMSG(this, tr("当前试题无相关内容。"), 0);
            return;
        }
        MathContentDir *dir = m_pDriver->m_pContentDir;
        int i = 0;
        int num = 0;
        int count = dir->m_iCount;
        qDebug("yyyyyyyyyyyy=%d,%d", count, num);
        for (; i < count; i++) {
            if (dir->m_mark.at(i) == 2)
                num = dir->m_number.at(i);
        }
        if (num) {
            playBranchSound();
            MSMenuForFun *menu = new MSMenuForFun(this);
            menu->setName("MSMenuForFun_Points");
            menu->showMaximized();
            menu->setGuideMedia(1, "");
            menu->setCaption(tr("知识理解"));
            for (int i = 0; i < num; i++) {
                m_pDriver->setReadKnowledge(i);
                if (m_pDriver->m_pKnow) {
                    QString title = m_pDriver->m_pKnow->m_strTitle;
                    bool empty = title.stripWhiteSpace() == "";
                    menu->AddItem(empty ? tr("(无标题)") : tr(title));
                } else {
                    menu->AddItem(tr("(无内容)"));
                }
            }
            connect(menu, SIGNAL(ButtonClicked(int)), this, SLOT(onSelectedPoint(int)));
            menu->exec(false);
            delete menu;
            playSound("main_background.mp3");
        } else {
            showMSG(this, tr("当前章节无相关内容。"), 0);
        }
    } else {
        showMSG(this, tr("没有可用资源包。"), 10);
    }
}

void MSMainWindow::onTrainingCMD(int cmd)
{
    QString type[3] = { "基础题", "强化题", "拓展题" };
    MSTester *tester = new MSTester(this);
    tester->setCaption(tr("同步训练：" + type[cmd]));
    if (m_pDriver) {
        MathContentDir *dir = m_pDriver->m_pContentDir;
        qDebug("dir=" + m_pDriver->getName());
        int num = 0;
        int all = dir->m_iCount;
        for (int i = 0; i < all; i++) {
            if (dir->m_mark.at(i) == 1)
                num = dir->m_number.at(i);
        }
        qDebug("themeNum=%d", num);
        if (num) {
            int curr = -1;
            tester->m_pExamAnswer = m_pExamAnswer;
            int last = tester->m_pExamAnswer->m_iCurrTheme;
            for (int i = 0; i < num; i++) {
                m_pDriver->setReadTest(i);
                MathTestClass *test = m_pDriver->m_pTest;
                bool show = false;
                if (test) {
                    if (test->m_iLevel == cmd + 1)
                        show = true;
                    else if (cmd == 0 && test->m_iLevel == 0)
                        show = true;
                }
                if (show) {
                    TestLoadArg *arg = new TestLoadArg;
                    arg->m_iTest = i;
                    arg->m_iConfig = -1;
                    tester->AddLoadArg(arg);
                    if (last == i || curr == -1)
                        curr = tester->m_args.count() - 1;
                }
            }
            if (curr != -1) {
                tester->m_iCurrArg = curr;
                tester->connectForTrain();
            } else {
                showMSG(this, tr("无相关内容。"), 0);
            }
        }
    }
    tester->checkTestState();
    if (tester->m_iAllDone) {
        if (showMSG(this, tr("此类题目已全部做答，是否确定重做？"), 1)) {
            delete tester;
            return;
        }
        for (int i = 0; i < tester->m_args.count(); i++)
            MSTester::clearMyAnswerFile(tester->m_args.at(i)->m_iTest, m_pExamAnswer);
        tester->m_iCurrArg = 0;
        tester->m_iAllDone = 0;
        saveAnswerPaper(m_pExamAnswer);
    }
    tester->loadTestArg(tester->m_iCurrArg);
    tester->exec(true);
    delete tester;
}

void MSMainWindow::errorTrain()
{
    playBranchSound();
    MSErrTrain *dlg = new MSErrTrain(this);
    connect(dlg, SIGNAL(updateImage()), this, SLOT(updateImage()));
    dlg->exec(true);
    if (dlg)
        delete dlg;
    playSound("main_background.mp3");
}

void MSMainWindow::myCollect()
{
    playBranchSound();
    MSMyCollection *dlg = new MSMyCollection(this);
    dlg->exec(true);
    if (dlg)
        delete dlg;
    playSound("main_background.mp3");
}

void MSMainWindow::qizqimoExamBtnClicked()
{
    if (!m_pDriver) {
        showMSG(this, tr("没有可用资源包。"), 10);
        return;
    }
    if (MSGlobal::CurChapterName == QString("期中期末")) {
        playBranchSound();
        MSExam *exam = new MSExam(1, this);
        if (exam)
            delete exam;
        playSound("main_background.mp3");
    } else {
        showMSG(this, tr("当前年级没有期中期末试题"), 0);
    }
}

void MSMainWindow::zkaogkaoExamBtnClicked()
{
    if (!m_pDriver) {
        showMSG(this, tr("没有可用资源包。"), 10);
        return;
    }
    if (MSGlobal::CurChapterName == QString("中考高考")) {
        playBranchSound();
        MSExam *exam = new MSExam(2, this);
        if (exam)
            delete exam;
        playSound("main_background.mp3");
    } else {
        showMSG(this, tr("当前年级没有中高考真题,请下载初三/高三下学期资源包"), 0);
    }
}

QString MSMainWindow::searchResource(QString)
{
    MSSearchLib *dlg = new MSSearchLib(0, "publisher");
    dlg->setName("MSSearchLib");
    dlg->showMaximized();
    QString file = "";
    if (dlg->exec(false) == QDialog::Accepted)
        file = QString(dlg->m_strFile);
    delete dlg;
    return file;
}

void MSMainWindow::addFileName(const QString &name)
{
    m_pResourceChoiser->m_bakData.append(new QString(name));
    QFileInfo info(name);
    QString file = info.fileName();
    QString dir = info.dirPath();
    QString usrDisk = "/mnt/UsrDisk";
    QString mmc = "/mnt/mmc";
    if (dir.startsWith(usrDisk))
        dir = dir.replace(0, usrDisk.length(), "U:");
    else if (dir.startsWith(mmc))
        dir = dir.replace(0, mmc.length(), "SD:");
    for (int i = 0; i < m_pResourceChoiser->m_buttons.count(); i++) {
        if (file == m_pResourceChoiser->m_buttons.at(i)->text()) {
            file += tr("(" + dir + ")");
            qDebug("name conflict:" + info.fileName());
            break;
        }
    }
    m_pResourceChoiser->insertItem(file);
    m_pResourceChoiser->update();
}

void MSMainWindow::CallExit()
{
    MSGlobal::ExitSignal = 1;
    close();
    qApp->quit();
}

MSMainWindow::~MSMainWindow()
{
    if (m_pDriver) {
        delete m_pDriver;
        m_pDriver = 0;
    }
    onMainExit();
}

void MSMainWindow::closeEvent(QCloseEvent *e)
{
    int ret = 0;
    if (!MSGlobal::ExitSignal)
        ret = showMSG(this, tr("退出数学同步?"), 1);
    if (!ret)
        QDialog::closeEvent(e);
}

void MSMainWindow::languageChange()
{
    setCaption(tr("数学同步"));
    m_pErrorTrainBtn->setText(tr("错题特训"));
    m_pMyCollectBtn->setText(tr("我的收藏"));
    m_pPointsBtn->setText(tr("知识理解"));
    m_pTrainingBtn->setText(tr("同步训练"));
    m_pQizqimoBtn->setText(tr("期中期末"));
    m_pZkaogkaoBtn->setText(tr("中考高考"));
}

QImage MSMainWindow::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    int down = 0;
    if (state & 1)
        down = (state & 2) ? 1 : 0;
    QString name = "";
    if (button == 4) {
        name = getImageNameForSounder(down);
    } else if (button == 5) {
        if (down)
            name = "SetUp_clk";
        else
            name = "SetUp";
    }
    return getLocalImg(name).convertToImage();
}

void MSMainWindow::ReadyToGo()
{
    playSound("main_background.mp3");
    updateMainTitle();
}

void MSMainWindow::playBranchSound()
{
    playSound("child_folder.mp3");
}

QString MSMainWindow::GetButtonTip(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 5:
        return tr("选择学习内容");
    case 4:
        return tr("声音模式");
    default:
        return NMTitleButtonsInterface::GetButtonTip(button);
    }
}

void MSMainWindow::updateFunBtnState()
{
    bool open = m_pDriver != 0;
    bool exam = MSGlobal::CurChapterName == QString("期中期末") || MSGlobal::CurChapterName == QString("中考高考");
    bool qizqimo = MSGlobal::CurChapterName == QString("期中期末");
    bool zkaogkao = MSGlobal::CurChapterName == QString("中考高考");
    int points = 0;
    int training = 0;
    if (m_pDriver) {
        MathContentDir *dir = m_pDriver->m_pContentDir;
        points = dir->getCountOfMark(2) > 0;
        training = dir->getCountOfMark(1) > 0;
    }
    m_pStateBox->setEnabled(open);
    m_pQizqimoBtn->setEnabled(open ? qizqimo : false);
    m_pZkaogkaoBtn->setEnabled(open ? zkaogkao : false);
    m_pPointsBtn->setEnabled(open ? (!exam ? points : false) : false);
    m_pTrainingBtn->setEnabled(open ? (!exam ? training : false) : false);
    if (IsInUnit())
        m_pPointsBtn->setEnabled(false);
}

void MSMainWindow::clearRecord()
{
    MSExamMarkingScore *dlg = (MSExamMarkingScore *)sender();
    if (showMSG(this, tr("确定要清除答题记录吗？"), 11) == 0) {
        if (m_pExamAnswer) {
            MSTester::clearAnswerFiles(m_pExamAnswer->m_iSelectCount + m_pExamAnswer->m_iFillCount
                                       + m_pExamAnswer->m_iAnswerCount + m_pExamAnswer->m_iProveCount, m_pExamAnswer);
            delete m_pExamAnswer;
            m_pExamAnswer = 0;
        }
        m_pExamAnswer = getExamAnswerInfo(0);
        dlg->m_pExamAnswer = m_pExamAnswer;
        dlg->initExerciseLblPixmapUI();
        saveAnswerPaper(m_pExamAnswer);
    }
}

void MSMainWindow::loopLastSound()
{
    if (MSGlobal::loopFile != "")
        playSound(MSGlobal::loopFile);
}

void MSMainWindow::onManageScoreRequest()
{
    if (showScoreDlg(m_pExamAnswer) == 1 && getTotal() == 1) {
        m_iContinue = onContinue();
        if (m_iContinue != 2)
            m_pTrainingMenu->close();
    }
}

void MSMainWindow::Start()
{
    QString file = m_strFile;
    m_strFile = "";
    showMaximized();
    Run(file);
}

int MSMainWindow::GetButtonWidth(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 5:
        return 75;
    case 4:
        return NMTitleButtonsInterface::GetButtonWidth(button);
    default:
        return NMTitleButtonsInterface::GetButtonWidth(button);
    }
}

bool MSMainWindow::startInterface()
{
    MSStartInterface *dlg = new MSStartInterface(this);
    int ret = dlg->exec(true);
    if (dlg)
        delete dlg;
    return ret == QDialog::Accepted;
}

int MSMainWindow::onContinue()
{
    MSFinalDlg *dlg = new MSFinalDlg(this, 0, true);
    dlg->setName("MSFinalDlg");
    dlg->setCaption(tr("数学同步"));
    QString text[3] = {
        getGlobalConfig("UserName", "USERINFOMATION")
            + tr("同学，看来这一小节还掌握得不够牢固，建议去\"知识理解\"学习一下，然后再去\"错题特训\"攻克错题，加油哦~"),
        tr("总体来说还不错，不过有部分题目掌握得不够牢固，建议进行错题特训~"),
        tr("非常优秀哦！~希望能一直维持~")
    };
    int index = 0;
    if (m_pExamAnswer) {
        index = m_pExamAnswer->m_iScore >= m_pExamAnswer->m_iTotalScore ? 2 : m_pExamAnswer->m_iScore >= m_pExamAnswer->m_iTotalScore * 0.6 ? 1 : 0;
    }
    dlg->showText(text[index]);
    dlg->exec(true);
    int ret = dlg->m_iResult;
    delete dlg;
    return ret;
}

MSTextViewerDialog *MSMainWindow::getTextViewer(bool flag)
{
    MSTextViewerDialog *dlg = new MSTextViewerDialog(flag, this);
    dlg->showMaximized();
    dlg->iniView();
    return dlg;
}

void MSMainWindow::onResourceSelected(int index)
{
    if (m_pResourceChoiser) {
        m_pResourceChoiser->close();
        loadResourceFile(m_pResourceChoiser->getBakData(index));
    }
}

int MSMainWindow::showScoreDlg(ExamAnswer *answer)
{
    MSExamMarkingScore *dlg = new MSExamMarkingScore(answer, this, "", 1);
    dlg->setName("Training_view");
    connect(dlg, SIGNAL(clearRecordClick()), this, SLOT(clearRecord()));
    int ret = dlg->exec(true);
    delete dlg;
    return ret;
}

int MSMainWindow::getTotal()
{
    saveAnswerPaper(m_pExamAnswer);
    MSUpGradeDlg *dlg = new MSUpGradeDlg(0, 0, true);
    connect(dlg, SIGNAL(upgrade()), this, SLOT(updateImage()));
    dlg->iniData(m_pExamAnswer->m_iScore, m_pExamAnswer->m_iTotalScore);
    int ret = dlg->exec(true);
    if (dlg)
        delete dlg;
    return ret;
}

void MSMainWindow::onTraining()
{
    if (!m_pDriver) {
        showMSG(this, tr("没有可用资源包。"), 10);
        return;
    }
    if (MSGlobal::CurChapterName == QString("期中期末") || MSGlobal::CurChapterName == QString("中考高考")) {
        showMSG(this, tr("当前试题无相关内容。"), 0);
        return;
    }
    if (IsInUnit()) {
        playBranchSound();
        MSExam *exam = new MSExam(3, this);
        if (exam)
            delete exam;
        playSound("main_background.mp3");
        return;
    }
    playBranchSound();
    if (!m_pTrainingMenu) {
        m_pTrainingMenu = new MSMenuForFun(this);
        m_pTrainingMenu->setName("MSMenuForFun_Training");
        m_pTrainingMenu->setCaption(tr("同步训练"));
        m_pTrainingMenu->setFont(font());
        m_pTrainingMenu->showMaximized();
        m_pTrainingMenu->setGuideMedia(2, "");
        m_pTrainingMenu->AddItem(tr("基础题"));
        m_pTrainingMenu->AddItem(tr("强化题"));
        m_pTrainingMenu->AddItem(tr("拓展题"));
        m_pTrainingMenu->insertViewAndManageBtn();
        connect(m_pTrainingMenu->m_pManageBtn, SIGNAL(clicked()), this, SLOT(onManageScoreRequest()));
        connect(m_pTrainingMenu, SIGNAL(ButtonClicked(int)), this, SLOT(onTrainingCMD(int)));
    }
    if (m_pExamAnswer) {
        delete m_pExamAnswer;
        m_pExamAnswer = 0;
    }
    m_pExamAnswer = getExamAnswerInfo(0);
    if (hasDoExam())
        loadAnswerPaper(m_pExamAnswer);
    m_iContinue = -1;
    m_pTrainingMenu->exec(true);
    if (m_pTrainingMenu) {
        delete m_pTrainingMenu;
        m_pTrainingMenu = 0;
    }
    if (m_pExamAnswer) {
        delete m_pExamAnswer;
        m_pExamAnswer = 0;
    }
    playSound("main_background.mp3");
    switch (m_iContinue) {
    case 0:
        errorTrain();
        break;
    case 1:
        onPoints();
        break;
    }
}

void MSMainWindow::waitSoundStopToLoopLast(int time)
{
    QTimer::singleShot(time, this, SLOT(loopLastSound()));
}
