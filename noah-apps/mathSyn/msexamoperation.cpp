#include "msexamoperation.h"
#include "msnotesheet.h"
#include "msscrollview.h"
#include "mstester.h"
#include "myqtextview.h"
#include "msbutton.h"
#include "examanswer.h"
#include "msglobal.h"
#include "mathsyncdriver.h"
#include <qapplication.h>
#include <qframe.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qtabwidget.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>

MSExamOperation::MSExamOperation(ExamAnswer *answer, QWidget *parent, const char *name, WFlags f)
    : NMQDialog(parent, name, f)
{
    if (parent)
        setFont(parent->font());
    setName("MSExamOperationTheme");
    m_iDraft = -1;
    m_iReserved1 = 0;
    m_pDraft = 0;
    m_pExamAnswer = answer;
    m_iSelect = answer->m_iSelectCount;
    m_iFill = answer->m_iFillCount;
    m_iAnswer = answer->m_iAnswerCount;
    m_iProve = answer->m_iProveCount;
    SetCustomButtons(3);
    playSound("intest_background.mp3");
    m_pTimer = new QTimer;
    connect(m_pTimer, SIGNAL(timeout()), this, SLOT(timeReceived()));
    if (m_pExamAnswer->m_iState == 1) {
        m_iTime = m_pExamAnswer->m_iTotalTime;
        m_iType = m_pExamAnswer->m_iCurrType;
        m_iIndex = m_pExamAnswer->m_iCurrIndex;
        m_iTimeState = 2;
    } else {
        m_iTime = m_pExamAnswer->m_iTotalTime;
        initThemeTypeAndIndex();
        m_iTimeState = 1;
    }
    initUI();
    loadTheme();
    if (m_pExamAnswer->m_iState == 1) {
        m_pTypeLabel->hide();
        m_pTimer->start(60000);
    } else {
        QTimer::singleShot(50, this, SLOT(showExamThemeTypeGroupBox()));
        m_pTimer->start(2000);
    }
}

MSExamOperation::~MSExamOperation()
{
    playSound("child_folder.mp3");
    if (m_pTimer) {
        delete m_pTimer;
        m_pTimer = 0;
    }
}

void MSExamOperation::initThemeTypeAndIndex()
{
    int count[4] = { m_iSelect, m_iFill, m_iAnswer, m_iProve };
    for (m_iType = 0; m_iType < 4; m_iType++) {
        if (count[m_iType] > 0) {
            m_iIndex = 0;
            return;
        }
    }
    m_iType = -1;
    m_iIndex = -1;
}

int MSExamOperation::GetButtonWidth(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 4:
    case 5:
        return 20;
    case 6:
        return 40;
    default:
        return 0;
    }
}

void MSExamOperation::initUI()
{
    setCaption(QTextCodec::codecForName("GBK")->toUnicode("测试"));
    m_pTab = new QTabWidget(this);
    m_pTab->setFocusPolicy(NoFocus);
    m_pThemePage = new QFrame(m_pTab);
    m_pThemeView = new MyQTextView(m_pThemePage);
    m_pThemeView->setLineWidth(1);
    m_pThemeView->setPaper(QBrush(white));
    m_pThemeView->setFont(QFont("times", 16));
    m_pThemeView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pThemeView->setTextFormat(RichText);
    m_pNoteSheet = new MSNoteSheet(m_pTab);
    m_pNoteSheet->m_pView->setDrawArg(1, 0);
    m_pNoteSheet->m_strFile = "";
    m_pSelBox = new QWidget(m_pThemePage);
    m_pSelBox->setBackgroundMode(FixedPixmap);
    m_pSelBox->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
    QLabel *clock = new QLabel(QTextCodec::codecForName("GBK")->toUnicode(""), this);
    clock->setPixmap(getLocalImg("clock"));
    m_pTimeLabel = new QLabel(QTextCodec::codecForName("GBK")->toUnicode(""), this);
    m_pTimeLabel->setText(QString::number(m_iTime));
    m_selBtns.clear();
    MSButton *selA = new MSButton(QTextCodec::codecForName("GBK")->toUnicode("A"), m_pSelBox);
    m_selBtns.append(selA);
    MSButton *selB = new MSButton(QTextCodec::codecForName("GBK")->toUnicode("B"), m_pSelBox);
    m_selBtns.append(selB);
    MSButton *selC = new MSButton(QTextCodec::codecForName("GBK")->toUnicode("C"), m_pSelBox);
    m_selBtns.append(selC);
    MSButton *selD = new MSButton(QTextCodec::codecForName("GBK")->toUnicode("D"), m_pSelBox);
    m_selBtns.append(selD);
    m_pAnswerBox = new QWidget(m_pThemePage);
    m_pAnswerBox->setBackgroundMode(FixedPixmap);
    m_pAnswerBox->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
    QFrame *lastFrame = new QFrame(m_pThemePage);
    lastFrame->setBackgroundMode(FixedPixmap);
    lastFrame->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
    m_pLastBtn = new MSButton(QTextCodec::codecForName("GBK")->toUnicode("<"), lastFrame);
    QFrame *nextFrame = new QFrame(m_pThemePage);
    nextFrame->setBackgroundMode(FixedPixmap);
    nextFrame->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
    m_pNextBtn = new MSButton(QTextCodec::codecForName("GBK")->toUnicode(">"), nextFrame);
    m_pTypeLabel = new QLabel("", this);
    m_pTypeLabel->setFont(QFont("times", 16));
    m_pTypeLabel->setAlignment(AlignCenter);
    m_pTypeLabel->setBackgroundMode(FixedPixmap);
    m_pTypeLabel->setBackgroundPixmap(getLocalImg("themeTypeBox"));
    QPalette pal = m_pTypeLabel->palette();
    pal.setColor(QColorGroup::Foreground, white);
    m_pTypeLabel->setPalette(pal);
    connect(m_pTab, SIGNAL(currentChanged(QWidget *)), this, SLOT(onCurrentChanged(QWidget *)));
    connect(selA, SIGNAL(clicked()), this, SLOT(selABtnClicked()));
    connect(selB, SIGNAL(clicked()), this, SLOT(selBBtnClicked()));
    connect(selC, SIGNAL(clicked()), this, SLOT(selCBtnClicked()));
    connect(selD, SIGNAL(clicked()), this, SLOT(selDBtnClicked()));
    connect(m_pLastBtn, SIGNAL(clicked()), this, SLOT(lastTheme()));
    connect(m_pNextBtn, SIGNAL(clicked()), this, SLOT(nextTheme()));
    QHBoxLayout *layout = new QHBoxLayout(m_pSelBox);
    layout->addStretch();
    layout->addWidget(selA);
    layout->addSpacing(10);
    layout->addWidget(selB);
    layout->addSpacing(10);
    layout->addWidget(selC);
    layout->addSpacing(10);
    layout->addWidget(selD);
    layout->addSpacing(55);
    m_pTab->addTab(m_pThemePage, QTextCodec::codecForName("GBK")->toUnicode("题目"));
    m_pTab->addTab(m_pNoteSheet, QTextCodec::codecForName("GBK")->toUnicode("稿纸"));
    selA->setFixedSize(45, 25);
    selB->setFixedSize(45, 25);
    selC->setFixedSize(45, 25);
    selD->setFixedSize(45, 25);
    m_pTab->setGeometry(0, 0, 320, 215);
    m_pThemePage->setFixedSize(318, 188);
    m_pThemeView->setGeometry(0, 0, 318, 156);
    m_pSelBox->setGeometry(0, 156, 320, 32);
    m_pAnswerBox->setGeometry(0, 156, 320, 32);
    lastFrame->setGeometry(5, 156, 25, 32);
    m_pLastBtn->setGeometry(0, 3, 25, 25);
    nextFrame->setGeometry(285, 156, 25, 32);
    m_pNextBtn->setGeometry(0, 3, 25, 25);
    clock->setGeometry(240, 1, 25, 22);
    m_pTimeLabel->setGeometry(275, 1, 40, 20);
    m_pTypeLabel->setGeometry(60, 40, 206, 100);
    QString text;
    QString name[4] = { "第一部分：单选题\n", "", "第二部分：填空题\n", "第三部分：解答题\n" };
    text = name[m_iType];
    int score = getThemeTypeTotalScore(m_iType);
    text = text + QString("(分值:") + QString::number(score) + QString("分)");
    m_pTypeLabel->setText(QTextCodec::codecForName("GBK")->toUnicode(text));
    m_pTypeLabel->hide();
    m_pThemeView->show();
    lastFrame->show();
    m_pSelBox->hide();
    m_pAnswerBox->hide();
    m_pTab->show();
}

int MSExamOperation::getThemeTypeTotalScore(int type)
{
    switch (type) {
    case 0:
        return m_pExamAnswer->m_iSelectTotal;
    case 1:
        return m_pExamAnswer->m_iFillTotal;
    case 2:
        return m_pExamAnswer->m_iAnswerTotal;
    case 3:
        return m_pExamAnswer->m_iProveTotal;
    }
    return 0;
}

QString MSExamOperation::GetButtonTip(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 4:
        return tr("声音模式");
    case 5:
        return tr("收藏");
    case 6:
        return tr("交卷");
    default:
        return NMTitleButtonsInterface::GetButtonTip(button);
    }
}

void MSExamOperation::loadTheme()
{
    int count[4] = { m_iSelect, m_iFill, m_iAnswer, m_iProve };
    int type;
#ifndef __mips__
    type = 0; // The vendor leaves it unset for an unknown kind
#endif
    seveDraftWidget();
    switch (m_iType) {
    case 0:
        type = 6;
        if (!m_pSelBox->isVisible()) {
            m_pSelBox->show();
            m_pAnswerBox->hide();
        }
        for (int i = 0; i < m_selBtns.count(); i++)
            m_selBtns.at(i)->setEnabled(true);
        if (m_pExamAnswer->m_pSelectAnswer[m_iIndex] >= 'A' && m_pExamAnswer->m_pSelectAnswer[m_iIndex] <= 'D')
            m_selBtns.at(m_pExamAnswer->m_pSelectAnswer[m_iIndex] - 'A')->setEnabled(false);
        break;
    case 1:
        type = 12;
        if (!m_pSelBox->isVisible()) {
            m_pSelBox->show();
            m_pAnswerBox->hide();
        }
        break;
    case 2:
        type = 45;
        if (!m_pAnswerBox->isVisible()) {
            m_pAnswerBox->show();
            m_pSelBox->hide();
        }
        break;
    case 3:
        type = 39;
        if (!m_pAnswerBox->isVisible()) {
            m_pAnswerBox->show();
            m_pSelBox->hide();
        }
        break;
    }
    MathTestClass *test = m_pDriver->m_pTest;
    int total = m_iSelect + m_iFill + m_iAnswer + m_iProve;
    int n = 0;
    int i;
    for (i = 0; i < total; i++) {
        m_pDriver->setReadTest(i);
        if (test->m_iType == type) {
            if (n == m_iIndex)
                break;
            n++;
        }
    }
    m_iTheme = i;
    QString text;
    text = "第" + QString::number(m_iIndex + 1) + "/" + QString::number(count[m_iType]) + "题:";
    text += test->getTestMain() + "<br/>";
    m_pThemeView->setText(QTextCodec::codecForName("GBK")->toUnicode(text));
    i = m_iType - 1;
    while (i >= 0 && count[i] <= 0)
        i--;
    if (i < 0 && m_iIndex == 0) {
        if (m_pLastBtn->isEnabled())
            m_pLastBtn->setEnabled(false);
        return;
    }
    for (i = m_iType + 1; i < 4; i++) {
        if (count[i] > 0)
            break;
    }
    if (i >= 4 && m_iIndex == count[m_iType] - 1) {
        if (m_pNextBtn->isEnabled())
            m_pNextBtn->setEnabled(false);
        return;
    }
    if (!m_pLastBtn->isEnabled())
        m_pLastBtn->setEnabled(true);
    if (!m_pNextBtn->isEnabled())
        m_pNextBtn->setEnabled(true);
}

void MSExamOperation::lastTheme()
{
    int type = m_iType;
    int count[4] = { m_iSelect, m_iFill, m_iAnswer, m_iProve };
    if (m_iIndex > 0) {
        m_iIndex--;
    } else {
        for (m_iType--; m_iType >= 0; m_iType--) {
            if (count[m_iType] > 0)
                break;
        }
        if (m_iType < 0) {
            m_iType = type;
            return;
        }
        m_iIndex = count[m_iType] - 1;
    }
    loadTheme();
}

void MSExamOperation::selABtnClicked()
{
    m_pExamAnswer->m_pSelectAnswer[m_iIndex] = 'A';
    for (int i = 0; i < m_selBtns.count(); i++)
        m_selBtns.at(i)->setEnabled(true);
    m_selBtns.at(0)->setEnabled(false);
}

void MSExamOperation::nextTheme()
{
    int type = m_iType;
    int count[4] = { m_iSelect, m_iFill, m_iAnswer, m_iProve };
    if (m_iIndex >= count[m_iType] - 1) {
        m_iType++;
        while (m_iType < 4 && count[m_iType] <= 0)
            m_iType++;
        if (m_iType > 3) {
            m_iType = type;
            return;
        }
        m_iIndex = 0;
    } else {
        m_iIndex++;
    }
    loadTheme();
    if (type != m_iType) {
        m_pTypeLabel->show();
        playSound("newtype.mp3", 1);
        m_pTimer->changeInterval(2000);
        if (m_iTime > 0)
            m_iTimeState = 1;
        else
            m_iTimeState = 3;
        QString text;
        QString name[4] = { "第一部分：单选题\n", "", "第二部分：填空题\n", "第三部分：解答题\n" };
        text = name[m_iType];
        int score = getThemeTypeTotalScore(m_iType);
        text = text + QString("(分值:") + QString::number(score) + QString("分)");
        m_pTypeLabel->setText(QTextCodec::codecForName("GBK")->toUnicode(text));
    }
}

void MSExamOperation::selBBtnClicked()
{
    m_pExamAnswer->m_pSelectAnswer[m_iIndex] = 'B';
    for (int i = 0; i < m_selBtns.count(); i++)
        m_selBtns.at(i)->setEnabled(true);
    m_selBtns.at(1)->setEnabled(false);
}

void MSExamOperation::selCBtnClicked()
{
    m_pExamAnswer->m_pSelectAnswer[m_iIndex] = 'C';
    for (int i = 0; i < m_selBtns.count(); i++)
        m_selBtns.at(i)->setEnabled(true);
    m_selBtns.at(2)->setEnabled(false);
}

void MSExamOperation::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        close();
        break;
    case Key_Left:
        if (m_pTab->currentPageIndex() == 0)
            lastTheme();
        break;
    case Key_Right:
        if (m_pTab->currentPageIndex() == 0)
            nextTheme();
        break;
    default:
        QWidget::keyReleaseEvent(e);
        break;
    }
}

void MSExamOperation::showExamThemeTypeGroupBox()
{
    m_pTypeLabel->show();
}

void MSExamOperation::selDBtnClicked()
{
    m_pExamAnswer->m_pSelectAnswer[m_iIndex] = 'D';
    for (int i = 0; i < m_selBtns.count(); i++)
        m_selBtns.at(i)->setEnabled(true);
    m_selBtns.at(3)->setEnabled(false);
}

QImage MSExamOperation::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    int down = 0;
    if (state & 1)
        down = (state & 2) ? 1 : 0;
    QImage image("");
    switch (button) {
    case 4:
        image = getLocalImgage(getImageNameForSounder(down));
        break;
    case 5:
        if (down)
            image = getLocalImgage("fav_clk");
        else
            image = getLocalImgage("fav");
        break;
    case 6:
        if (down)
            image = getLocalImgage("comit_clk");
        else
            image = getLocalImgage("comit");
        break;
    }
    return image;
}

void MSExamOperation::loadDraftWidget(QString text)
{
    if (m_iDraft != m_iTheme) {
        m_pNoteSheet->newSheet();
        QString file = MSGlobal::CurNodeName + QString::number(m_iTheme) + ".png";
        m_pNoteSheet->loadSheetByName(file);
        m_pNoteSheet->m_strFile = file;
        m_pNoteSheet->setText(text);
        m_iDraft = m_iTheme;
    }
}

void MSExamOperation::showDraftWidget()
{
    m_pNoteSheet->show();
    m_pTab->hide();
}

void MSExamOperation::onCurrentChanged(QWidget *page)
{
    if (page == m_pNoteSheet) {
        loadDraftWidget("");
        setName("MSExamOperationDraft");
    } else {
        setName("MSExamOperationTheme");
    }
}

void MSExamOperation::subAnswerQuestionBtnClicked()
{
    m_pTab->setCurrentPage(1);
}

void MSExamOperation::commitExam()
{
    if (showMSG(this, tr("确定现在交卷?"), 1, tr("确定"), tr("取消")) == 0) {
        if (m_pTimer) {
            delete m_pTimer;
            m_pTimer = 0;
        }
        m_pExamAnswer->m_iState = 2;
        accept();
    }
}

void MSExamOperation::timeReceived()
{
    switch (m_iTimeState) {
    case 1:
        m_pTypeLabel->hide();
        m_pTimer->changeInterval(60000);
        m_iTimeState = 2;
        break;
    case 2:
        m_pExamAnswer->m_iTotalTime--;
        m_iTime--;
        m_pTimeLabel->setText(QString::number(m_iTime));
        if (m_iTime <= 0) {
            m_pTimer->stop();
            showMSG(this, tr("时间到，现在交卷。"), 0);
            if (m_pTimer) {
                delete m_pTimer;
                m_pTimer = 0;
            }
            m_pExamAnswer->m_iState = 2;
            accept();
        }
        break;
    case 3:
        m_pTypeLabel->hide();
        m_pTimer->changeInterval(60000);
        m_iTimeState = 4;
        break;
    }
}

void MSExamOperation::selDraftBtnClicked()
{
    QString file;
    if (m_iType == 0 || m_iType == 1)
        file = "";
    else
        file = MSGlobal::CurNodeName + QString::number(m_iTheme) + ".png";
    m_pDraft = MSNoteSheet::getNewSheet(file, this);
    if (m_pDraft)
        delete m_pDraft;
    m_pDraft = 0;
    if (m_iType == 2) {
        if (!m_pExamAnswer->m_pAnswerNote[m_iIndex]) {
            int len = strlen(file.latin1());
            m_pExamAnswer->m_pAnswerNote[m_iIndex] = (char *)malloc(len + 1);
            strcpy(m_pExamAnswer->m_pAnswerNote[m_iIndex], file.latin1());
            m_pExamAnswer->m_pAnswerNote[m_iIndex][len] = 0;
        }
    } else if (m_iType == 3) {
        if (!m_pExamAnswer->m_pProveNote[m_iIndex]) {
            int len = strlen(file.latin1());
            m_pExamAnswer->m_pProveNote[m_iIndex] = (char *)malloc(len + 1);
            strcpy(m_pExamAnswer->m_pProveNote[m_iIndex], file.latin1());
            m_pExamAnswer->m_pProveNote[m_iIndex][len] = 0;
        }
    }
}

void MSExamOperation::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 4:
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
        break;
    case 5:
        saveTheme();
        break;
    case 6:
        seveDraftWidget();
        commitExam();
        break;
    }
}

void MSExamOperation::closeEvent(QCloseEvent *)
{
    seveDraftWidget();
    m_pTimer->stop();
    m_pTypeLabel->hide();
    int ret = showMSG(this, tr("确定现在退出?"), 1, tr("确定"), tr("取消"));
    m_pTimer->start(60000);
    if (ret == 0) {
        m_pExamAnswer->m_iState = 1;
        m_pExamAnswer->m_iCurrType = m_iType;
        m_pExamAnswer->m_iCurrIndex = m_iIndex;
        QDialog::accept();
    }
}

void MSExamOperation::saveTheme()
{
    int config = -1;
    MSTester::AddtoFav(m_iTheme, config, this);
}

void MSExamOperation::seveDraftWidget()
{
    if (m_pNoteSheet->m_strFile != "") {
        m_pNoteSheet->saveSheetByName(m_pNoteSheet->m_strFile);
        m_pNoteSheet->m_strFile = "";
    }
}
