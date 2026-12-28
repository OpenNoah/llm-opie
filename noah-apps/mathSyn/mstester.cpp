#include "mstester.h"
#include "msinfopad.h"
#include "msnotesheet.h"
#include "msscrollview.h"
#include "myqtextview.h"
#include "msbutton.h"
#include "msdialog.h"
#include "nk2pushbutton.h"
#include "msfavorites.h"
#include "examanswer.h"
#include "msglobal.h"
#include "msuserinfodoc.h"
#include "mathsyncdriver.h"
#include "nmcheckbox.h"
#include <qapplication.h>
#include <qfile.h>
#include <qlabel.h>
#include <qtabwidget.h>
#include <qtextbrowser.h>
#include <qtextcodec.h>
#include <qtextview.h>
#include <iostream>

int MSTester::getTestLeft()
{
    int count = getCount();
    if (count == 1)
        return 0;
    if (m_iMode == 3)
        return count - m_iCurrArg - 1;
    if (!m_pExamAnswer)
        return 0;
    int left = 0;
    if (m_args.count() == 0) {
        for (int i = m_range.m_iFirst; i <= m_range.m_iLast; i++) {
            if (m_pExamAnswer->m_pThemeState[i] == 0)
                left++;
        }
    } else {
        for (int i = 0; i < m_args.count(); i++) {
            if (m_pExamAnswer->m_pThemeState[m_args.at(i)->m_iTest] == 0)
                left++;
        }
    }
    return left;
}

int MSTester::getLeft_Backward()
{
    int count = getCount();
    if (count == 1)
        return 0;
    if (m_iMode == 3)
        return count - m_iCurrArg - 1;
    if (!m_pExamAnswer)
        return 0;
    int left = 0;
    if (m_args.count() == 0) {
        for (int i = m_range.m_iFirst + m_iCurrArg + 1; i <= m_range.m_iLast; i++) {
            if (m_pExamAnswer->m_pThemeState[i] == 0)
                left++;
        }
    } else {
        for (uint i = m_iCurrArg + 1; i <= m_args.count() - 1; i++) {
            if (m_pExamAnswer->m_pThemeState[m_args.at(i)->m_iTest] == 0)
                left++;
        }
    }
    return left;
}

int MSTester::loadTestArg(int index)
{
    TestLoadArg *arg = m_args.at(index);
    if (!arg || arg->m_iTest < 0)
        return 0;
    if (m_iMode == 1)
        LoadTest(arg->m_iTest);
    else
        CheckAndLoad(arg, true);
    return 1;
}

void MSTester::onNext()
{
    onLeaveThisTest();
    if (m_iCurrArg < getCount() - 1)
        m_iCurrArg++;
    else
        m_iCurrArg = 0;
    if (m_args.count() != 0)
        CheckAndLoad(m_args.at(m_iCurrArg), true);
    else
        CheckAndLoad(m_iCurrArg, true);
}

void MSTester::languageChange()
{
}

void MSTester::onPrev()
{
    onLeaveThisTest();
    if (m_iCurrArg > 0)
        m_iCurrArg--;
    else
        m_iCurrArg = getCount() - 1;
    if (m_args.count() != 0)
        CheckAndLoad(m_args.at(m_iCurrArg), false);
    else
        CheckAndLoad(m_iCurrArg, false);
}

void MSTester::onBtn()
{
    const QObject *button = sender();
    if (button == m_buttons.at(0)) {
        if (m_answer.m_iScore == -1) {
            m_pScore->setText("0");
            checkAnswer("0");
        }
        updateABCD(false, -1);
        iniAnswerPage(false, true);
    } else if (button == m_buttons.at(1)) {
        QString text = tr(m_info.m_strPrompt);
        if (text == tr(""))
            text = tr("无提示信息。");
        else
            m_answer.m_bPrompt = true;
        MSDialog *dlg = getInfoPad(text);
        dlg->m_pOKBtn->setText(tr("确定"));
        dlg->m_pOKBtn->setFixedSize(50, 20);
        dlg->doModel();
        delete dlg;
    } else if (button == m_buttons.at(2)) {
        if (m_answer.m_iScore != -1) {
            showMSG(this, tr("此题已做答。"), 0);
            return;
        }
        updateABCD(true, 2);
        m_buttons.at(0)->setEnabled(false);
        CheckResult result = checkAnswer("A");
        if (!m_bQuit)
            SetInco(result.m_iResult);
    } else if (button == m_buttons.at(3)) {
        if (m_answer.m_iScore != -1) {
            showMSG(this, tr("此题已做答。"), 0);
            return;
        }
        updateABCD(true, 3);
        m_buttons.at(0)->setEnabled(false);
        CheckResult result = checkAnswer("B");
        if (!m_bQuit)
            SetInco(result.m_iResult);
    } else if (button == m_buttons.at(4)) {
        if (m_answer.m_iScore != -1) {
            showMSG(this, tr("此题已做答。"), 0);
            return;
        }
        updateABCD(true, 4);
        m_buttons.at(0)->setEnabled(false);
        CheckResult result = checkAnswer("C");
        if (!m_bQuit)
            SetInco(result.m_iResult);
    } else if (button == m_buttons.at(5)) {
        if (m_answer.m_iScore != -1) {
            showMSG(this, tr("此题已做答。"), 0);
            return;
        }
        updateABCD(true, 5);
        m_buttons.at(0)->setEnabled(false);
        CheckResult result = checkAnswer("D");
        if (!m_bQuit)
            SetInco(result.m_iResult);
    } else if (button == m_buttons.at(6)) {
        prev();
    } else if (button == m_buttons.at(7)) {
        next();
    } else if (button == m_buttons.at(8)) {
        m_buttons.at(0)->setEnabled(false);
        iniAnswerPage(m_answer.m_iScore == -1, true);
    } else if (button == m_buttons.at(9)) {
        CheckAndLoad(m_iCurrArg, false);
    } else if (button == m_buttons.at(10)) {
        return;
    } else if (button == m_buttons.at(11)) {
        if (!(m_iAllDone || getTestLeft() <= 0))
            next();
        else
            submitTest();
    } else if (button == m_buttons.at(12)) {
        if (m_answer.m_iScore == -1)
            checkAnswer("0");
        iniAnswerPage(false, true);
    }
}

void MSTester::LoadErrConfigTest(int test, int index)
{
    int *flag;
    if (!m_pDriver) {
        qDebug("Null pointer not to be loaded.");
        goto error;
    }
    if (!m_pDriver->setReadTest(test)) {
        setText("");
        qDebug("setReadTest error");
        goto error;
    }
    flag = MSGlobal::errFlag + index;
    m_iCurrTest = test;
    m_iConfigIndex = index;
    m_iConfig = *flag;
    if (m_iCurrArg == 0) {
        MSGlobal::s_bLeftFlag = true;
        if (getRangeCount() == 1)
            MSGlobal::s_bRightFlag = true;
        else
            MSGlobal::s_bRightFlag = false;
    } else if (m_iCurrArg == getRangeCount() - 1) {
        MSGlobal::s_bRightFlag = true;
        MSGlobal::s_bLeftFlag = false;
    } else {
        MSGlobal::s_bLeftFlag = false;
    }
    if (m_pDriver->setReadConfigTest(*flag)) {
        iniData(m_pDriver->m_pConfigTest);
        readyAndShow();
    } else {
        m_iCurrTest = -1;
    }
    return;
error:
    m_iCurrTest = -1;
}

void MSTester::LoadTest(int test, bool)
{
    if (!m_pDriver) {
        qDebug("Null pointer not to be loaded.");
        goto error;
    }
    if (!m_pDriver->setReadTest(test)) {
        setText("");
        qDebug("setReadTest error");
        goto error;
    }
    if (m_iCurrArg == 0) {
        MSGlobal::s_bLeftFlag = true;
        if (getRangeCount() == 1)
            MSGlobal::s_bRightFlag = true;
        else
            MSGlobal::s_bRightFlag = false;
    } else if (m_iCurrArg == getRangeCount() - 1) {
        MSGlobal::s_bRightFlag = true;
        MSGlobal::s_bLeftFlag = false;
    } else {
        MSGlobal::s_bLeftFlag = false;
    }
    m_iCurrTest = test;
    iniData(m_pDriver->m_pTest);
    readyAndShow();
    return;
error:
    m_iCurrTest = -1;
}

void MSTester::initPages()
{
    if (m_pTab->currentPage() != m_pMainPage)
        m_pTab->showPage(m_pMainPage);
    clearPages();
    QString title = tr("第" + QString::number(m_iCurrArg + 1) + "/" + QString::number(getCount()) + "题:  ");
    setText(title + tr(m_info.m_strMain));
    QString answer = "";
    if (m_info.m_strAnswer.stripWhiteSpace() != "")
        answer += "【答案】<br>" + m_info.m_strAnswer;
    if (m_info.m_strParse.stripWhiteSpace() != "")
        answer += "<br>【解析】<br>" + m_info.m_strParse;
    m_pAnswerView->setText(tr(answer));
    m_pScore->setText("0");
    setDecAddBtnState();
    if (m_iMode == 1 || m_answer.m_iScore != -1) {
        addAnswerPage(false);
        iniAnswerPage(false, false);
    }
}

int MSTester::getTypeIndex(int type)
{
    int index = -1;
    TestRange *range = &m_range;
    for (int i = range->m_iFirst; i <= range->m_iLast; i++) {
        m_pDriver->setReadTest(i);
        if (m_pDriver->m_pTest && m_pDriver->m_pTest->m_iType == type) {
            index++;
            if (i == m_iCurrTest)
                break;
        }
    }
    m_pDriver->setReadTest(m_iCurrTest);
    return index;
}

void MSTester::iniData(MathTestClass *test)
{
    if (test) {
        m_info.m_strPrompt = test->getTestContent();
        m_info.m_strMain = test->getTestMain();
        m_info.m_strAnswer = test->getTestAnswer();
        m_info.m_strParse = test->getTestParse();
        m_info.m_strKnow = QString(test->m_strKnow);
        m_info.m_iType = test->m_iType;
        m_info.m_iScore = test->m_iScore;
        m_info.m_strLevel = QString(test->m_strLevel);
        m_info.m_bConfig = false;
    } else {
        m_info = TestInfo();
    }
}

void MSTester::iniData(MathConfigTestClass *test)
{
    if (test) {
        m_info.m_strPrompt = test->getTestContent();
        m_info.m_strMain = test->getTestMain();
        m_info.m_strAnswer = test->getTestAnswer();
        m_info.m_strParse = test->getTestParse();
        m_info.m_strKnow = QString(test->m_strKnow);
        m_info.m_iType = test->m_iType;
        m_info.m_iScore = test->m_iScore;
        m_info.m_strLevel = QString(test->m_strLevel);
        m_info.m_bConfig = true;
    } else {
        m_info = TestInfo();
    }
}

void MSTester::LoadFavConfigTest(int test, int config)
{
    m_iConfig = config;
    if (!m_pDriver) {
        qDebug("Null pointer not to be loaded.");
        goto error;
    }
    if (m_pDriver->setReadTest(test)) {
        qDebug("index = %d,type = %d", test, config);
        m_iCurrTest = test;
        if (m_iCurrArg == 0) {
            MSGlobal::s_bLeftFlag = true;
            if (getRangeCount() == 1)
                MSGlobal::s_bRightFlag = true;
            else
                MSGlobal::s_bRightFlag = false;
        } else if (m_iCurrArg == getRangeCount() - 1) {
            MSGlobal::s_bRightFlag = true;
            MSGlobal::s_bLeftFlag = false;
        } else {
            MSGlobal::s_bLeftFlag = false;
        }
        if (m_pDriver->setReadConfigTest(config)) {
            iniData(m_pDriver->m_pConfigTest);
            readyAndShow();
        } else {
            goto error;
        }
    } else {
        setText("");
        qDebug("setReadTest error");
        goto error;
    }
    return;
error:
    m_iCurrTest = -1;
}

void MSTester::clearAnswerFiles(int count, ExamAnswer *answer)
{
    for (int i = 0; i < count; i++)
        clearMyAnswerFile(i, answer);
}

MSTester::~MSTester()
{
    if (!m_bQuit)
        playSound("child_folder.mp3");
}

void MSTester::readyAndShow()
{
    m_answer = TestAnswer();
    if (m_pExamAnswer && m_iCurrTest >= 0) {
        if (m_pExamAnswer->m_pThemeState[m_iCurrTest])
            m_answer.m_iScore = m_pExamAnswer->m_pThemeScore[m_iCurrTest];
        m_answer.m_strAnswer = m_pExamAnswer->m_pThemeAnswer[m_iCurrTest] + QString("");
    }
    initPages();
    iniBtns(m_info.m_iType);
}

void MSTester::onLeaveThisTest()
{
    autoSaveNote();
    clearPages();
}

void MSTester::clearMyAnswerFile(int test, ExamAnswer *answer)
{
    QString file = tr(getNotePath(true) + MSGlobal::CurNodeName + QString::number(test) + ".png");
    QFile::remove(file);
    if (answer) {
        answer->m_pThemeState[test] = 0;
        answer->m_pThemeScore[test] = 0;
    }
}

void MSTester::updateTitle()
{
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
}

QString MSTester::GetButtonTip(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 5:
        return tr("收藏");
    case 4:
        return tr("声音模式");
    default:
        return NMTitleButtonsInterface::GetButtonTip(button);
    }
}

void MSTester::iniAnswerPage(bool mark, bool show)
{
    addAnswerPage(false);
    if (mark) {
        m_pScoreDecBtn->show();
        m_pScoreAddBtn->show();
        m_pScore->show();
        m_pMinus->show();
        m_pPlus->show();
        m_buttons.at(12)->show();
    } else {
        m_pScoreDecBtn->hide();
        m_pScoreAddBtn->hide();
        m_pScore->hide();
        m_pMinus->hide();
        m_pPlus->hide();
        m_buttons.at(12)->hide();
    }
    QString text = "此题" + QString::number(m_info.m_iScore) + "分，得分";
    if (mark) {
        m_pScoreText->setText(tr(text));
        bool enable = m_answer.m_iScore == -1;
        m_pScoreDecBtn->setEnabled(enable);
        m_pScoreAddBtn->setEnabled(enable);
        m_buttons.at(12)->setEnabled(enable);
        m_buttons.at(11)->hide();
    } else {
        m_pScoreText->setText(tr(text + QString::number(m_answer.m_iScore < 0 ? 0 : m_answer.m_iScore) + "."));
        m_buttons.at(11)->show();
    }
    m_buttons.at(11)->setText(getTestLeft() > 0 ? tr("下题") : tr("返回"));
    if (show)
        m_pTab->showPage(m_pAnswerPage);
}

void MSTester::onTabchanged(QWidget *page)
{
    if (page == m_pNotePage && !m_answer.m_bNote && m_iCurrTest != -1) {
        ((MSNoteSheet *)m_pNotePage)->newSheet();
        QString suffix[3] = { "", "_1", "_2" };
        QString file = MSGlobal::CurNodeName + QString::number(m_iCurrTest) + suffix[m_iConfig + 1] + ".png";
        ((MSNoteSheet *)m_pNotePage)->loadSheetByName(file);
        ((MSNoteSheet *)m_pNotePage)->m_strFile = file;
        ((MSNoteSheet *)m_pNotePage)->setText(m_info.m_strMain);
        m_answer.m_bNote = true;
    }
    QString name = "MSTester";
    switch (m_iMode) {
    case 1:
        name += "_WrongView";
        break;
    case 2:
        name += "_WrongCapture";
        break;
    case 3:
        name += "_MyFav";
        break;
    default:
        name += "_Training";
        break;
    }
    if (page == m_pNotePage)
        name += "_Note";
    else if (page == m_pAnswerPage)
        name += "_Answer";
    else
        name += "_MainText";
    setName(name);
}

int MSTester::getCount()
{
    if (m_args.count() == 0)
        return getRangeCount();
    return m_args.count();
}

CheckResult MSTester::SingleSelecttionCheck(QString answer)
{
    CheckResult result;
    if (m_info.m_strAnswer.stripWhiteSpace().upper() == answer.upper()) {
        result.m_iResult = 1;
        result.m_iScore = m_info.m_iScore;
    }
    return result;
}

CheckResult MSTester::MultSelectionCheck(QString answer)
{
    return SingleSelecttionCheck(answer);
}

CheckResult MSTester::FillSpaceCheck(QString answer)
{
    return CheckAndScoreSubject(answer);
}

CheckResult MSTester::OtherSubjectCheck(QString answer)
{
    return CheckAndScoreSubject(answer);
}

MSTester::MSTester(QWidget *parent, const char *name, WFlags f)
    : NMQDialog(parent, name, true), m_pTextView(0), m_pExamAnswer(0), m_iCorrect(0), m_iTimeCount(0)
{
    m_bQuit = false;
    m_iMode = 0;
    m_iAllDone = 0;
    if (!name)
        setName("MSTester");
    qApp->installEventFilter(this);
    SetCustomButtons(2);
    m_pTab = new QTabWidget(this);
    for (int i = 0; i < 13; i++)
        m_buttons.append(0);
    m_pMainPage = new QWidget(this);
    m_pNotePage = 0;
    m_pAnswerPage = new QWidget(this);
    m_pMainBar = new QWidget(m_pMainPage);
    m_pAnswerBar = new QWidget(m_pAnswerPage);
    makeBarOnPage(&m_pMainPage, &m_pMainBar);
    makeBarOnPage(&m_pAnswerPage, &m_pAnswerBar);
    makeBarOnPage(&m_pNotePage, &m_pNoteBar);
    m_bMainPage = false;
    m_bAnswerPage = false;
    m_bNotePage = false;
    addMainTextPage(true);
    addNotePage(false);
    m_range.setRange(0, -1);
    m_iCurrTest = -1;
    m_iConfigIndex = 0;
    m_iConfig = -1;
    m_iCurrArg = -1;
    m_pResultPic = new QLabel(this);
    m_pResultPic->hide();
    m_args.setAutoDelete(true);
    playSound("intest_background.mp3");
    connect(m_pTab, SIGNAL(currentChanged (QWidget*)), this, SLOT(onTabchanged(QWidget*)));
}

void MSTester::makeBarOnPage(QWidget **page, QWidget **bar)
{
    if (page == &m_pNotePage) {
        m_pNotePage = new MSNoteSheet(this);
        *bar = ((MSNoteSheet *)m_pNotePage)->m_pBar;
        ((MSNoteSheet *)m_pNotePage)->m_pView->setDrawArg(1, 0);
        m_pNotePage->hide();
        return;
    }
    QSize tabSize(MSGlobal::ScreenWidth, MSGlobal::ScreenHeight - 25);
    QSize barSize(MSGlobal::ScreenWidth, 32);
    QSize viewSize(MSGlobal::ScreenWidth, MSGlobal::ScreenHeight - 83);
    m_pTab->setFixedSize(tabSize);
    (*page)->hide();
    (*page)->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
    (*page)->setFixedSize(tabSize);
    (*bar)->setFixedSize(barSize);
    (*bar)->move(0, viewSize.height());
    (*bar)->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
    if (*page == m_pMainPage) {
        m_pTextView = new MyQTextView(m_pMainPage, "textBrowser1");
        m_pTextView->setHScrollBarMode(QScrollView::AlwaysOff);
        m_pTextView->setTextFormat(RichText);
        m_pTextView->setFixedSize(viewSize);
        m_pTextView->move(0, 0);
        m_pTextView->setFont(QFont("", 16));
        m_pTextView->setLineWidth(1);
        m_pTextView->setPaper(QBrush(white));
        MSButton *button = getBtn(*bar, 6);
        button->move(8, 2);
        button->setFixedSize(22, 25);
        button = getBtn(*bar, 0);
        button->setFixedSize(55, 25);
        button->move((int)(barSize.width() - 67.5 - 20.0 - 6.0), 2);
        for (int i = 2; i < 6; i++) {
            button = getBtn(*bar, i);
            button->setFixedSize(22, 25);
            button->move(tabSize.width() / 2 - (4 - i) * (button->width() + 10) + 3, 2);
        }
        button = getBtn(*bar, 1);
        button->setFixedSize(55, 25);
        button->move(36, 2);
        button = getBtn(*bar, 7);
        button->move(barSize.width() - 32, 2);
        button->setFixedSize(22, 25);
        button = getBtn(*bar, 8);
        button->setFixedSize(100, 25);
        button->move((tabSize.width() - button->width()) / 2 - 2, 2);
        button->hide();
    } else if (*page == m_pAnswerPage) {
        m_pAnswerView = new MyQTextView(m_pAnswerPage);
        m_pAnswerView->setFixedSize(viewSize);
        m_pAnswerView->move(0, 0);
        m_pAnswerView->setHScrollBarMode(QScrollView::AlwaysOff);
        m_pAnswerView->setTextFormat(RichText);
        m_pAnswerView->setFont(QFont("", 16));
        m_pAnswerView->setLineWidth(1);
        m_pAnswerView->setPaper(QBrush(white));
        getBtn(*bar, 11)->move(barSize.width() - 55, 2);
        m_pScoreText = new QLabel("", *bar);
        m_pScoreText->setFixedSize(115, 20);
        m_pScoreText->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
        QPixmap left = getLocalImg("leftsel");
        QPixmap leftClk = getLocalImg("leftsel_clk");
        QPixmap leftGry = getLocalImg("leftsel_gry");
        m_pScoreDecBtn = new NK2PushButton(left, leftClk, leftGry, *bar, "btnLeft");
        m_pScoreDecBtn->setFixedSize(25, 26);
        m_pScoreDecBtn->setPixmap(getLocalImg("leftsel"));
        QPixmap right = getLocalImg("rightsel");
        QPixmap rightClk = getLocalImg("rightsel_clk");
        QPixmap rightGry = getLocalImg("rightsel_gry");
        m_pScoreAddBtn = new NK2PushButton(right, rightClk, rightGry, *bar, "btnright");
        m_pScoreAddBtn->setFixedSize(25, 26);
        m_pScoreAddBtn->setPixmap(getLocalImg("rightsel"));
        m_pMinus = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("-"), *bar);
        m_pMinus->setAlignment(AlignCenter);
        m_pMinus->setFixedSize(20, 22);
        m_pMinus->setBackgroundMode(FixedPixmap);
        m_pMinus->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
        m_pPlus = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("+"), *bar);
        m_pPlus->setAlignment(AlignCenter);
        m_pPlus->setFixedSize(20, 22);
        m_pPlus->setBackgroundMode(FixedPixmap);
        m_pPlus->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
        MSButton *button = getBtn(*bar, 12);
        m_pScore = new QLabel("", *bar);
        m_pScore->setFixedSize(40, 20);
        m_pScore->setFrameStyle(QFrame::Panel | QFrame::Plain);
        m_pScore->setLineWidth(1);
        m_pScore->setBackgroundMode(FixedPixmap);
        m_pScore->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
        m_pScore->setAlignment(AlignCenter);
        m_pScore->setText("0");
        setDecAddBtnState();
        connect(m_pScoreDecBtn, SIGNAL(clicked()), this, SLOT(scoreDecBtnClicked()));
        connect(m_pScoreAddBtn, SIGNAL(clicked()), this, SLOT(scoreAddBtnClicked()));
        m_pScoreDecBtn->m_iRepeat = 200;
        m_pScoreAddBtn->m_iRepeat = 200;
        m_pScoreText->move(2, 2);
        m_pScoreDecBtn->move(m_pScoreText->x() + m_pScoreText->width() + 2, 2);
        m_pMinus->move(m_pScoreDecBtn->x() + m_pScoreDecBtn->width() + 2, 2);
        m_pScore->move(m_pMinus->x() + m_pMinus->width() + 2, 4);
        m_pPlus->move(m_pScore->x() + m_pScore->width() + 2, 2);
        m_pScoreAddBtn->move(m_pPlus->x() + m_pPlus->width() + 2, 2);
        button->move(barSize.width() - button->width() - 10, 2);
    }
}

QImage MSTester::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    int down = 0;
    if (state & 1)
        down = (state & 2) ? 1 : 0;
    QString name = "";
    if (button == 4) {
        name = getImageNameForSounder(down);
    } else if (button == 5) {
        if (down)
            name = "fav_clk";
        else
            name = "fav";
    }
    return getLocalImgage(name);
}

CheckResult MSTester::CheckAndScoreSubject(QString)
{
    CheckResult result;
    int score = m_pScore->text().toInt();
    int max = m_info.m_iScore;
    if (score == 0) {
        result.m_iResult = 3;
        result.m_iScore = score;
    } else {
        result.m_iResult = score < max ? 2 : 1;
        result.m_iScore = score;
    }
    return result;
}

void MSTester::SetInco(int result)
{
    m_iCorrect = result;
    if (result != 0) {
        m_pMainBar->setEnabled(false);
        killTimers();
        m_iTimeCount = 2;
        startTimer(1000);
        QString pic[3] = { "cir", "rect", "cross" };
        QString sound[3] = { "right.mp3", "halfwrong.mp3", "wrong.mp3" };
        playSound(sound[result - 1], 1);
        QPixmap pm = getLocalImg(pic[result - 1]);
        m_pResultPic->setBackgroundPixmap(pm);
        m_pResultPic->move((m_pTextView->viewport()->width() - pm.width()) / 2,
                           (m_pTextView->viewport()->height() - pm.height()) / 2 + 26);
        m_pResultPic->setFixedSize(pm.width(), pm.height());
        m_pResultPic->show();
        return;
    }
    m_pResultPic->hide();
}

void MSTester::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 5:
        AddtoFav(m_iCurrTest, m_iConfig, this);
        break;
    case 4:
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
        break;
    }
}

void MSTester::AddtoFav(int test, int &config, QWidget *parent)
{
    MSDialog *dlg = new MSDialog(parent);
    dlg->setCaption(tr("添加收藏"));
    QString label[6] = { "知识遗忘", "疑难待解", "粗心大意", "经典好题", "考虑不周", "其它原因" };
    NMCheckBox *box[6];
    QWidget *pad = new QWidget(dlg);
    pad->setFixedSize(200, 75);
    pad->move(7, 15);
    for (int i = 0; i < 6; i++) {
        NMCheckBox *check = new NMCheckBox(tr(label[i]), pad, 0);
        QPalette pal = check->palette();
        pal.setColor(QColorGroup::Text, black);
        pal.setColor(QColorGroup::Foreground, black);
        check->setPalette(pal);
        check->setFixedSize(100, 20);
        check->move(i % 2 ? 102 : 2, i / 2 * 25 + 5);
        check->setBackgroundColor(pad->backgroundColor());
        check->show();
        box[i] = check;
    }
    dlg->m_pOKBtn->setText(tr("确定"));
    dlg->m_pOKBtn->setFixedSize(50, 20);
    if (dlg->doModel() == 1) {
        int count = 0;
        for (int i = 0; i < 6; i++) {
            if (box[i]->isChecked())
                count++;
        }
        if (count) {
            int list[count];
            int n = 0;
            for (int i = 0; i < 6; i++) {
                if (box[i]->isChecked()) {
                    list[n] = i + 1;
                    n++;
                }
            }
            qApp->processEvents();
            MSFavorites::LabelToFav(list, n);
            MSFavorites *favorites = new MSFavorites;
            if (test != -1) {
                favorites->getFavoritesSaveData(test, config);
                config = -1;
            }
            if (favorites)
                delete favorites;
        }
    }
    delete dlg;
}

void MSTester::iniBtns(int type)
{
    if (type == 6 || type == 12) {
        m_buttons.at(8)->hide();
        for (int i = 2; i < 6; i++)
            m_buttons.at(i)->show();
        if (m_answer.m_iScore != -1 || m_iMode == 1) {
            int index = -1;
            QChar c = m_answer.m_strAnswer.at(0);
            if (c == 'A')
                index = 2;
            else if (c == 'B')
                index = 3;
            else if (c == 'C')
                index = 4;
            else if (c == 'D')
                index = 5;
            updateABCD(false, index);
        } else {
            updateABCD(true, -1);
        }
    } else {
        for (int i = 2; i < 6; i++)
            m_buttons.at(i)->hide();
        if (!m_buttons.at(8)->isVisible())
            m_buttons.at(8)->show();
        // Sic: an assignment, not a comparison; the button is always enabled
#ifdef NOAH_HOST_PORT           // the exercise lost its marks when it was shown again
        m_buttons.at(8)->setEnabled(m_answer.m_iScore == -1);
#else
        m_buttons.at(8)->setEnabled(m_answer.m_iScore = -1);
#endif
    }
    m_buttons.at(1)->setEnabled(m_info.m_strPrompt.stripWhiteSpace() != "");
    m_buttons.at(0)->setEnabled(m_answer.m_iScore == -1 && m_iMode != 1);
    if (getCount() == 1) {
        m_buttons.at(7)->hide();
        m_buttons.at(6)->hide();
    } else {
        m_buttons.at(7)->show();
        m_buttons.at(6)->show();
        m_buttons.at(6)->setEnabled((int)getLeft_Forward() > 0);
        m_buttons.at(7)->setEnabled(getLeft_Backward() > 0);
    }
    if (m_iMode == 1) {
        if (m_info.m_iType != 6 && m_info.m_iType != 12)
            m_pMainBar->hide();
    } else if (!m_pMainBar->isVisible()) {
        m_pMainBar->show();
    }
}

void MSTester::CheckAndLoad(TestLoadArg *arg, bool forward)
{
    int test = 0;
    if (arg && arg->m_iTest >= 0)
        test = arg->m_iTest;
    if (m_pExamAnswer) {
        checkTestState();
        if (m_iAllDone) {
            submitTest();
            return;
        }
        if (m_pExamAnswer->m_pThemeState[test] == 1) {
            if (forward)
                next();
            else
                prev();
            return;
        }
    }
    if (test != m_iCurrTest)
        LoadTest(test);
}

CheckResult MSTester::checkAnswer(QString answer)
{
    CheckResult result;
    switch (m_info.m_iType) {
    case 6:
        result = SingleSelecttionCheck(answer);
        break;
    case 12:
        result = MultSelectionCheck(answer);
        break;
    case 45:
        result = FillSpaceCheck(answer);
        break;
    case 39:
        result = OtherSubjectCheck(answer);
        break;
    }
    m_answer.m_iScore = result.m_iScore;
    m_answer.m_iState = result.m_iResult;
    m_answer.m_strAnswer = answer;
    m_buttons.at(8)->setEnabled(false);
    if (m_iMode != 1 && m_iMode != 3) {
        saveExamScore(result.m_iScore, answer.at(0));
        if (result.m_iResult != 1 && m_iMode != 2)
            setErrNumIsTrue(m_iCurrTest);
        removeErrIndex(m_iCurrTest, m_iConfig, result.m_iResult);
    }
    return result;
}

void MSTester::closeEvent(QCloseEvent *e)
{
    if (!m_iAllDone && m_iMode != 1 && m_iMode != 2) {
        int ret = showMSG(this, tr("确定现在退出?"), 1, tr("确定"), tr("取消"));
        if (ret)
            return;
    }
    if (m_pExamAnswer) {
        m_pExamAnswer->m_iCurrTheme = m_iCurrTest;
        m_pExamAnswer->m_iState = 2;
        saveAnswerPaper(m_pExamAnswer);
    }
    autoSaveNote();
    QDialog::closeEvent(e);
}

int MSTester::AddLoadArg(TestLoadArg *arg)
{
    m_args.append(arg);
    return m_args.count();
}

void MSTester::addMainTextPage(bool show)
{
    if (!m_bMainPage) {
        m_pTab->addTab(m_pMainPage, tr("题目"));
        m_bMainPage = true;
    }
    if (show)
        m_pTab->showPage(m_pMainPage);
}

void MSTester::addNotePage(bool show)
{
    bool note = m_answer.m_bNote;
    m_answer.m_bNote = true;
    if (!m_bNotePage) {
        m_pTab->addTab(m_pNotePage, tr("稿纸"));
        m_bNotePage = true;
    }
    if (show)
        m_pTab->showPage(m_pNotePage);
    m_answer.m_bNote = note;
}

void MSTester::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape) {
        close();
        return;
    }
    QDialog::keyPressEvent(e);
}

void MSTester::addAnswerPage(bool show)
{
    if (!m_bAnswerPage) {
        m_pTab->addTab(m_pAnswerPage, tr("答案"));
        m_bAnswerPage = true;
    }
    if (show)
        m_pTab->showPage(m_pAnswerPage);
}

void MSTester::autoSaveNote()
{
    if (m_iCurrTest != -1) {
        MSNoteSheet *sheet = (MSNoteSheet *)m_pNotePage;
        if (sheet->m_strFile != "")
            sheet->saveSheetByName(sheet->m_strFile);
    }
}

void MSTester::scoreDecBtnClicked()
{
    bool ok;
    int score = m_pScore->text().toInt(&ok);
    if (score > 0) {
        m_pScore->setText(QString::number(score - 1));
        setDecAddBtnState();
    }
}

void MSTester::setABCDState(char c)
{
    switch (c) {
    case 'A':
        m_buttons.at(2)->setEnabled(false);
        break;
    case 'B':
        m_buttons.at(3)->setEnabled(false);
        break;
    case 'C':
        m_buttons.at(4)->setEnabled(false);
        break;
    case 'D':
        m_buttons.at(5)->setEnabled(false);
        break;
    }
}

void MSTester::saveExamScore(int score, QChar answer)
{
    if (m_pExamAnswer) {
        m_pExamAnswer->m_pThemeState[m_iCurrTest] = 1;
        m_pExamAnswer->m_pThemeScore[m_iCurrTest] = score;
        m_pExamAnswer->m_pThemeAnswer[m_iCurrTest] = answer;
    }
}

int MSTester::getRangeCount()
{
    if (m_range.m_iLast == -1)
        return 0;
    return m_range.m_iLast - m_range.m_iFirst + 1;
}

void MSTester::setDecAddBtnState()
{
    int score = m_pScore->text().toInt();
    m_pScoreAddBtn->setDown(score >= m_info.m_iScore);
    m_pScoreDecBtn->setDown(score <= 0);
}

MSButton *MSTester::getBtn(QWidget *parent, int index)
{
    QString text[13] = { "看答案", "看提示", "A", "B", "C", "D", "<", ">", "核对评分", "提交", "评分", "下题", "确定" };
    QSize btnSize(45, 25);
    MSButton *button = new MSButton(parent);
    button->setFixedSize(btnSize);
    button->setText(tr(text[index]));
    button->move(400, 0);
    connect(button, SIGNAL(clicked()), this, SLOT(onBtn()));
    m_buttons.remove(index);
    m_buttons.insert(index, button);
    return button;
}

void MSTester::CheckAndLoad(int index, bool forward)
{
    int test = index + m_range.m_iFirst;
    if (m_pExamAnswer) {
        checkTestState();
        if (m_iAllDone) {
            submitTest();
            return;
        }
        if (m_pExamAnswer->m_pThemeState[test] == 1) {
            if (forward)
                next();
            else
                prev();
            return;
        }
        if (test != m_iCurrTest)
            LoadTest(test);
    } else {
        if (test != m_iCurrTest)
            LoadTest(test);
    }
}

void MSTester::scoreAddBtnClicked()
{
    bool ok;
    int score = m_pScore->text().toInt(&ok);
    if (score < m_info.m_iScore) {
        m_pScore->setText(QString::number(score + 1));
        setDecAddBtnState();
    }
}

bool MSTester::eventFilter(QObject *o, QEvent *e)
{
    if (isActiveWindow()) if (e->type() == QEvent::KeyPress) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Left:
            if (m_buttons.at(6)->isEnabled() && m_buttons.at(6)->isVisible())
                prev();
            return true;
        case Key_Right:
            if (m_buttons.at(7)->isEnabled() && m_buttons.at(7)->isVisible())
                next();
            return true;
        case Key_Up:
            getCurrentScrollView()->scrollBy(0, -20);
            return true;
        case Key_Down:
            getCurrentScrollView()->scrollBy(0, 20);
            return true;
        }
    }
    return QObject::eventFilter(o, e);
}

void MSTester::CallQuit(bool quit)
{
    m_bQuit = quit;
    submitTest();
}

void MSTester::updateABCD(bool enable, int index)
{
    for (int i = 2; i < 6; i++)
        m_buttons.at(i)->setEnabled(enable);
    if (index >= 0)
        m_buttons.at(index)->setEnabled(!enable);
}

void MSTester::checkTestState()
{
    if (!m_pExamAnswer)
        return;
    m_iAllDone = 1;
    if (m_args.count()) {
        for (int i = 0; i < m_args.count(); i++) {
            TestLoadArg *arg = m_args.at(i);
            if (m_pExamAnswer->m_pThemeState[arg->m_iTest] != 1) {
                m_iAllDone = 0;
                break;
            }
        }
    } else {
        for (int i = m_range.m_iFirst; i <= m_range.m_iLast; i++) {
            if (m_pExamAnswer->m_pThemeState[i] != 1) {
                m_iAllDone = 0;
                break;
            }
        }
    }
}

uint MSTester::getLeft_Forward()
{
    int count = getCount();
    if (count == 1)
        return 0;
    if (m_iMode == 3)
        return m_iCurrArg > 0;
    if (!m_pExamAnswer)
        return 0;
    uint left = 0;
    if (m_args.count() != 0) {
        for (int i = 0; i < m_iCurrArg; i++) {
            if (m_pExamAnswer->m_pThemeState[m_args.at(i)->m_iTest] == 0)
                left++;
        }
    } else {
        for (int i = m_range.m_iFirst; i < m_range.m_iFirst + m_iCurrArg; i++) {
            if (m_pExamAnswer->m_pThemeState[i] == 0)
                left++;
        }
    }
    return left;
}

void MSTester::submitTest()
{
    if (m_pExamAnswer) {
        int count = m_pExamAnswer->m_iSelectCount + m_pExamAnswer->m_iFillCount + m_pExamAnswer->m_iAnswerCount
                    + m_pExamAnswer->m_iProveCount;
        m_pExamAnswer->m_iSelectDone = 1;
        m_pExamAnswer->m_iFillDone = 1;
        m_pExamAnswer->m_iAnswerDone = 1;
        m_pExamAnswer->m_iProveDone = 1;
        ExamAnswer *exam = m_pExamAnswer;
        exam->m_iScore = 0;
        for (int i = 0; i < count; i++)
            exam->m_iScore += exam->m_pThemeScore[i];
    }
    m_iAllDone = 1;
    close();
}

void MSTester::timerEvent(QTimerEvent *)
{
    m_iTimeCount--;
    if (m_iTimeCount <= 0) {
        killTimers();
        m_iCorrect = 0;
        m_iTimeCount = 0;
        m_pResultPic->hide();
        iniAnswerPage(false, true);
        m_pMainBar->setEnabled(true);
    }
}

void MSTester::connectForTrain()
{
    connect(this, SIGNAL(prev()), this, SLOT(onPrev()));
    connect(this, SIGNAL(next()), this, SLOT(onNext()));
}

MSDialog *MSTester::getInfoPad(QString text)
{
    MSDialog *dlg = new MSDialog(this);
    QTextView *view = new QTextView(dlg);
    view->setPaper(QBrush(white));
    view->setFixedSize(200, 75);
    view->move(7, 15);
    view->setHScrollBarMode(QScrollView::AlwaysOff);
    view->setTextFormat(RichText);
    view->setText(text);
    return dlg;
}

void MSTester::clearPages()
{
    m_pTab->removePage(m_pAnswerPage);
    m_bAnswerPage = false;
}

void MSTester::setText(QString text)
{
    if (m_pTextView)
        m_pTextView->setText(text);
}

QScrollView *MSTester::getCurrentScrollView()
{
    if (m_pTab->currentPage() == m_pNotePage)
        return ((MSNoteSheet *)m_pNotePage)->m_pView;
    if (m_pTab->currentPage() == m_pAnswerPage)
        return m_pAnswerView;
    return m_pTextView;
}

// Two functions without a body and without a name in the vendor's program
void MSTester::reserved1()
{
}

void MSTester::reserved2()
{
}
