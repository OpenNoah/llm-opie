#include "msexammarkingscore.h"
#include "mssubjectthememarking.h"
#include "msthemelookingback.h"
#include "msnotesheet.h"
#include "msscrollview.h"
#include "mstester.h"
#include "myqtextview.h"
#include "msbutton.h"
#include "nk2pushbutton.h"
#include "msuserlogin.h"
#include "examanswer.h"
#include "msglobal.h"
#include "mathsyncdriver.h"
#include <qapplication.h>
#include <qframe.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qscrollview.h>
#include <qtabwidget.h>
#include <qtextcodec.h>
#include <qvbox.h>
#include <iostream>

void MSExamMarkingScore::themeScoreBtnClicked()
{
    bool ok;
    int score = m_pScore->text().toInt(&ok);
    if (m_iMarkType == 2) {
        m_pExamAnswer->m_pThemeState[m_iSelCount + m_iMulSelCount + m_iMarkIndex] = 1;
        m_pExamAnswer->m_pAnswerScore[m_iMarkIndex] = score;
        if (score == m_iMarkScore) {
            m_fillMark.at(m_iMarkIndex)->setPixmap(getLocalImg("rightMark"));
            m_fillMark.at(m_iMarkIndex)->setBackgroundColor(QColor(0x74, 0xf1, 0x77));
            m_fillLabel.at(m_iMarkIndex)->setBackgroundColor(QColor(0x74, 0xf1, 0x77));
        } else if (score == 0) {
            setErrNumIsTrue(m_iReadIndex);
            m_fillMark.at(m_iMarkIndex)->setPixmap(getLocalImg("rongMark"));
            m_fillMark.at(m_iMarkIndex)->setBackgroundColor(QColor(0xf5, 0x79, 0x79));
            m_fillLabel.at(m_iMarkIndex)->setBackgroundColor(QColor(0xf5, 0x79, 0x79));
        } else {
            setErrNumIsTrue(m_iReadIndex);
            m_fillMark.at(m_iMarkIndex)->setPixmap(getLocalImg("halfRightMark"));
            m_fillMark.at(m_iMarkIndex)->setBackgroundColor(QColor(0x38, 0x86, 0xf6));
            m_fillLabel.at(m_iMarkIndex)->setBackgroundColor(QColor(0x38, 0x86, 0xf6));
        }
        if (m_iMarkIndex < m_iFillCount - 1) {
            m_iMarkIndex++;
            MathTestClass *test = m_pDriver->m_pTest;
            int all = m_iSelCount + m_iMulSelCount + m_iFillCount + m_iOtherCount;
            int index;
            int num = 0;
            for (index = 0; index < all; index++) {
                m_pDriver->setReadTest(index);
                if (test->m_iType == 45) {
                    if (num == m_iMarkIndex) {
                        m_iReadIndex = index;
                        break;
                    }
                    num++;
                }
            }
            m_iTestIndex = index;
            m_iMarkScore = test->m_iScore;
            QString main;
            QString answer;
            main += "第" + QString::number(m_iMarkIndex + 1) + "/" + QString::number(m_iFillCount) + "题：";
            main += test->getTestMain() + "<br/>";
            answer = answer + "【答案】" + "<br/>" + test->getTestAnswer() + "<br/>";
            if (test->getTestParse().stripWhiteSpace() != QString(""))
                answer = answer + "【解析】" + "<br/>" + test->getTestParse() + "<br/>";
            m_pMainView->setText(QTextCodec::codecForName("GBK")->toUnicode(main));
            m_pAnswerView->setText(QTextCodec::codecForName("GBK")->toUnicode(answer));
            QString text = "此题" + QString::number(m_iMarkScore) + "分,得分:";
            m_pScoreText->setText(QTextCodec::codecForName("GBK")->toUnicode(text));
            m_pScore->setText(QString::number(0));
            setDecAddBtnState();
            loadDraftWidget();
        } else {
            m_pFillBtn->setEnabled(false);
            m_pExamAnswer->m_iAnswerDone = 1;
            if (m_pThemeMarking) {
                delete m_pThemeMarking;
                m_pThemeMarking = 0;
            }
        }
    } else if (m_iMarkType == 3) {
        m_pExamAnswer->m_pThemeState[m_iSelCount + m_iMulSelCount + m_iFillCount + m_iMarkIndex] = 1;
        m_pExamAnswer->m_pProveScore[m_iMarkIndex] = score;
        if (score == m_iMarkScore) {
            m_otherMark.at(m_iMarkIndex)->setPixmap(getLocalImg("rightMark"));
            m_otherLabel.at(m_iMarkIndex)->setBackgroundColor(QColor(0x74, 0xf1, 0x77));
            m_otherMark.at(m_iMarkIndex)->setBackgroundColor(QColor(0x74, 0xf1, 0x77));
        } else if (score == 0) {
            setErrNumIsTrue(m_iReadIndex);
            m_otherMark.at(m_iMarkIndex)->setPixmap(getLocalImg("rongMark"));
            m_otherLabel.at(m_iMarkIndex)->setBackgroundColor(QColor(0xf5, 0x79, 0x79));
            m_otherMark.at(m_iMarkIndex)->setBackgroundColor(QColor(0xf5, 0x79, 0x79));
        } else {
            setErrNumIsTrue(m_iReadIndex);
            m_otherMark.at(m_iMarkIndex)->setPixmap(getLocalImg("halfRightMark"));
            m_otherLabel.at(m_iMarkIndex)->setBackgroundColor(QColor(0x38, 0x86, 0xf6));
            m_otherMark.at(m_iMarkIndex)->setBackgroundColor(QColor(0x38, 0x86, 0xf6));
        }
        if (m_iMarkIndex < m_iOtherCount - 1) {
            m_iMarkIndex++;
            MathTestClass *test = m_pDriver->m_pTest;
            int all = m_iSelCount + m_iMulSelCount + m_iFillCount + m_iOtherCount;
            int index;
            int num = 0;
            for (index = 0; index < all; index++) {
                m_pDriver->setReadTest(index);
                if (test->m_iType == 39) {
                    if (num == m_iMarkIndex) {
                        m_iReadIndex = index;
                        break;
                    }
                    num++;
                }
            }
            m_iTestIndex = index;
            m_iMarkScore = test->m_iScore;
            QString main;
            QString answer;
            main += "第" + QString::number(m_iMarkIndex + 1) + "/" + QString::number(m_iOtherCount) + "题：";
            main += test->getTestMain() + "<br/>";
            answer = answer + "【答案】" + "<br/>" + test->getTestAnswer() + "<br/>";
            if (test->getTestParse().stripWhiteSpace() != QString(""))
                answer = answer + "【解析】" + "<br/>" + test->getTestParse() + "<br/>";
            m_pMainView->setText(QTextCodec::codecForName("GBK")->toUnicode(main));
            m_pAnswerView->setText(QTextCodec::codecForName("GBK")->toUnicode(answer));
            QString text = "此题" + QString::number(m_iMarkScore) + "分,得分:";
            m_pScoreText->setText(QTextCodec::codecForName("GBK")->toUnicode(text));
            m_pScore->setText(QString::number(0));
            setDecAddBtnState();
            loadDraftWidget();
        } else {
            m_pOtherBtn->setEnabled(false);
            m_pExamAnswer->m_iProveDone = 1;
            if (m_pThemeMarking) {
                delete m_pThemeMarking;
                m_pThemeMarking = 0;
            }
        }
    }
}

void MSExamMarkingScore::getThemeText(int type, int index, QString &main, QString &answer, int &test_index, int &score)
{
    MathTestClass *test = m_pDriver->m_pTest;
    int all = m_iSelCount + m_iMulSelCount + m_iFillCount + m_iOtherCount;
    int count;
#ifndef __mips__
    count = 0; // The vendor leaves it unset for an unknown kind
#endif
    int kind = 45;
    switch (type) {
    case 0:
        score = m_pExamAnswer->m_pSelectScore[index];
        count = m_iSelCount;
        kind = 6;
        break;
    case 1:
        score = m_pExamAnswer->m_pFillScore[index];
        count = m_iMulSelCount;
        kind = 12;
        break;
    case 2:
        score = m_pExamAnswer->m_pAnswerScore[index];
        count = m_iFillCount;
        kind = 45;
        break;
    case 3:
        score = m_pExamAnswer->m_pProveScore[index];
        count = m_iOtherCount;
        kind = 39;
        break;
    }
    int num = 0;
    int i;
    for (i = 0; i < all; i++) {
        m_pDriver->setReadTest(i);
        if (test->m_iType == kind) {
            if (index == num)
                break;
            num++;
        }
    }
    test_index = i;
    QString text1 = "";
    QString text2 = "";
    text1 += "第" + QString::number(index + 1) + "/" + QString::number(count) + "题：";
    text1 += test->getTestMain() + "<br/>";
    text2 = text2 + "【答案】" + "<br/>" + test->getTestAnswer() + "<br/>";
    if (test->getTestParse().stripWhiteSpace() != QString(""))
        text2 = text2 + "【解析】" + "<br/>" + test->getTestParse() + "<br/>";
    main = text1;
    answer = text2;
}

void MSExamMarkingScore::themeDisplayUI(int type, int index)
{
    MathTestClass *test = m_pDriver->m_pTest;
    int all = m_iSelCount + m_iMulSelCount + m_iFillCount + m_iOtherCount;
    QString score = "当前未评分";
    int count;
#ifndef __mips__
    count = 0; // The vendor leaves it unset for an unknown kind
#endif
    int kind = 45;
    switch (type) {
    case 0:
        if (m_pExamAnswer->m_pThemeState[index] == 1)
            score = "得分:" + QString::number(m_pExamAnswer->m_pSelectScore[index]);
        count = m_iSelCount;
        kind = 6;
        break;
    case 1:
        count = m_iMulSelCount;
        kind = 12;
        break;
    case 2:
#ifdef NOAH_HOST_PORT           // the multiple choice ones stand between
        if (m_pExamAnswer->m_pThemeState[m_iSelCount + m_iMulSelCount + index] == 1)
#else
        if (m_pExamAnswer->m_pThemeState[m_iSelCount + index] == 1)
#endif
            score = "得分:" + QString::number(m_pExamAnswer->m_pAnswerScore[index]);
        count = m_iFillCount;
        kind = 45;
        break;
    case 3:
#ifdef NOAH_HOST_PORT
        if (m_pExamAnswer->m_pThemeState[m_iSelCount + m_iMulSelCount + m_iFillCount + index] == 1)
#else
        if (m_pExamAnswer->m_pThemeState[m_iSelCount + m_iFillCount + index] == 1)
#endif
            score = "得分:" + QString::number(m_pExamAnswer->m_pProveScore[index]);
        count = m_iOtherCount;
        kind = 39;
        break;
    }
    int num = 0;
    int i;
    for (i = 0; i < all; i++) {
        m_pDriver->setReadTest(i);
        if (test->m_iType == kind) {
            if (index == num)
                break;
            num++;
        }
    }
    m_iTestIndex = i;
    QString main = "";
    QString answer = "";
    main += "第" + QString::number(index + 1) + "/" + QString::number(count) + "题：";
    main += test->getTestMain() + "<br/>";
    answer = answer + "【答案】" + "<br/>" + test->getTestAnswer() + "<br/>";
    if (test->getTestParse().stripWhiteSpace() != QString(""))
        answer = answer + "【解析】" + "<br/>" + test->getTestParse() + "<br/>";
    m_pLookingback = new MSThemeLookingback(this, QTextCodec::codecForName("GBK")->toUnicode(""), 1);
    m_pLookingback->setFont(font());
    m_pLookingback->setCaption(QTextCodec::codecForName("GBK")->toUnicode("试题回顾"));
    m_pLookTab = new QTabWidget(m_pLookingback);
    QFrame *mainPage = new QFrame(m_pLookTab);
    MyQTextView *mainView = new MyQTextView(mainPage);
    mainView->setLineWidth(1);
    mainView->setPaper(QBrush(white));
    mainView->setFont(QFont("times", 16));
    mainView->setHScrollBarMode(QScrollView::AlwaysOff);
    mainView->setTextFormat(RichText);
    QWidget *bar;
    if (type == 0) {
        bar = new QWidget(mainPage);
        bar->setBackgroundMode(FixedPixmap);
        bar->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
        MSButton *btnA = new MSButton(QTextCodec::codecForName("GBK")->toUnicode("A"), bar);
        btnA->setFixedSize(45, 25);
        MSButton *btnB = new MSButton(QTextCodec::codecForName("GBK")->toUnicode("B"), bar);
        btnB->setFixedSize(45, 25);
        MSButton *btnC = new MSButton(QTextCodec::codecForName("GBK")->toUnicode("C"), bar);
        btnC->setFixedSize(45, 25);
        MSButton *btnD = new MSButton(QTextCodec::codecForName("GBK")->toUnicode("D"), bar);
        btnD->setFixedSize(45, 25);
        QHBoxLayout *layout = new QHBoxLayout(bar);
        layout->addStretch();
        layout->addWidget(btnA);
        layout->addSpacing(10);
        layout->addWidget(btnB);
        layout->addSpacing(10);
        layout->addWidget(btnC);
        layout->addSpacing(10);
        layout->addWidget(btnD);
        layout->addSpacing(55);
        switch (m_pExamAnswer->m_pSelectAnswer[index]) {
        case 'A':
            btnA->setEnabled(false);
            break;
        case 'B':
            btnB->setEnabled(false);
            break;
        case 'C':
            btnC->setEnabled(false);
            break;
        case 'D':
            btnD->setEnabled(false);
            break;
        }
        connect(btnA, SIGNAL(clicked()), this, SLOT(onLookingBackABCDClicked()));
        connect(btnB, SIGNAL(clicked()), this, SLOT(onLookingBackABCDClicked()));
        connect(btnC, SIGNAL(clicked()), this, SLOT(onLookingBackABCDClicked()));
        connect(btnD, SIGNAL(clicked()), this, SLOT(onLookingBackABCDClicked()));
    }
    m_pNoteSheet = new MSNoteSheet(m_pLookTab);
    m_pNoteSheet->m_pView->setDrawArg(1, 0);
    m_pNoteSheet->m_strFile = "";
    QFrame *answerPage = new QFrame(m_pLookTab);
    MyQTextView *answerView = new MyQTextView(answerPage);
    answerView->setLineWidth(1);
    answerView->setPaper(QBrush(white));
    answerView->setFont(QFont("times", 16));
    answerView->setHScrollBarMode(QScrollView::AlwaysOff);
    answerView->setTextFormat(RichText);
    QLabel *scoreBar = new QLabel(answerPage);
    scoreBar->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
    QString text = "    此题" + QString::number(test->m_iScore) + "分," + score;
    scoreBar->setText(QTextCodec::codecForName("GBK")->toUnicode(text));
    MSButton *back = new MSButton(QTextCodec::codecForName("GBK")->toUnicode("返回"), scoreBar);
    connect(m_pLookingback, SIGNAL(saveThemeClicked()), this, SLOT(saveTheme()));
    connect(m_pLookTab, SIGNAL(currentChanged(QWidget *)), this, SLOT(lookbackOnCurrentChanged(QWidget *)));
    connect(back, SIGNAL(clicked()), m_pLookingback, SLOT(accept()));
    mainView->setText(QTextCodec::codecForName("GBK")->toUnicode(main));
    answerView->setText(QTextCodec::codecForName("GBK")->toUnicode(answer));
    m_pLookTab->addTab(mainPage, QTextCodec::codecForName("GBK")->toUnicode("题目"));
    m_pLookTab->addTab(m_pNoteSheet, QTextCodec::codecForName("GBK")->toUnicode("稿纸"));
    m_pLookTab->addTab(answerPage, QTextCodec::codecForName("GBK")->toUnicode("答案"));
    m_pLookTab->setCurrentPage(0);
    if (type == 0) {
        mainView->setGeometry(0, 0, 318, 156);
        bar->setGeometry(0, 156, 318, 32);
    } else {
        mainView->setGeometry(0, 0, 318, 188);
    }
    m_pLookTab->setGeometry(0, 0, 320, 215);
    mainPage->setFixedSize(318, 188);
    m_pNoteSheet->setFixedSize(318, 188);
    answerPage->setFixedSize(318, 188);
    answerView->setGeometry(0, 0, 318, 156);
    scoreBar->setGeometry(0, 156, 318, 32);
    back->setGeometry(250, 3, 45, 25);
    m_pLookingback->exec(true);
    if (m_pLookingback) {
        delete m_pLookingback;
        m_pLookingback = 0;
        m_pNoteSheet = 0;
    }
}

MSExamMarkingScore::MSExamMarkingScore(ExamAnswer *answer, QWidget *parent, const char *name, WFlags f)
    : NMQDialog(parent, name, f)
{
    if (parent)
        setFont(parent->font());
    setName("MSExamMarkingScore");
    m_baseIndex.setAutoDelete(true);
    m_strongIndex.setAutoDelete(true);
    m_extendIndex.setAutoDelete(true);
    m_pExamAnswer = answer;
    setBackgroundMode(FixedPixmap);
    setBackgroundPixmap(getLocalImg("background"));
    SetCustomButtons(1);
    readExamPar();
    if (m_pExamAnswer->m_iTestType == 0)
        initExerciseUI();
    else
        initExamUI();
}

void MSExamMarkingScore::objectThemeMarkingScoreBtnClicked()
{
    m_iMarkType = 3;
    m_iMarkIndex = 0;
    MathTestClass *test = m_pDriver->m_pTest;
    int all = m_iSelCount + m_iMulSelCount + m_iFillCount + m_iOtherCount;
    int i = 0;
    while (i < m_iOtherCount && m_pExamAnswer->m_pThemeState[m_iSelCount + m_iMulSelCount + m_iFillCount + i] == 1)
        i++;
    int index;
    for (index = 0; index < all; index++) {
        m_pDriver->setReadTest(index);
        if (test->m_iType == 39) {
            if (i == m_iMarkIndex) {
                m_iReadIndex = index;
                break;
            }
            m_iMarkIndex++;
        }
    }
    m_iTestIndex = index;
    m_iMarkScore = test->m_iScore;
    QString main;
    QString answer;
    main += "第" + QString::number(m_iMarkIndex + 1) + "/" + QString::number(m_iOtherCount) + "题：";
    main += test->getTestMain() + "<br/>";
    answer = answer + "【答案】" + "<br/>" + test->getTestAnswer() + "<br/>";
    if (test->getTestParse().stripWhiteSpace() != QString(""))
        answer = answer + "【解析】" + "<br/>" + test->getTestParse() + "<br/>";
    subjectThemeMarkingUI(main, answer);
}

void MSExamMarkingScore::fillMarkingScoreBtnClicked()
{
    m_iMarkType = 2;
    m_iMarkIndex = 0;
    MathTestClass *test = m_pDriver->m_pTest;
    int all = m_iSelCount + m_iMulSelCount + m_iFillCount + m_iOtherCount;
    int i = 0;
    while (i < m_iFillCount && m_pExamAnswer->m_pThemeState[m_iSelCount + m_iMulSelCount + i] == 1)
        i++;
    int index;
    for (index = 0; index < all; index++) {
        m_pDriver->setReadTest(index);
        if (test->m_iType == 45) {
            if (i == m_iMarkIndex) {
                m_iReadIndex = index;
                break;
            }
            m_iMarkIndex++;
        }
    }
    m_iTestIndex = index;
    m_iMarkScore = test->m_iScore;
    QString main = "";
    QString answer = "";
    main += "第" + QString::number(m_iMarkIndex + 1) + "/" + QString::number(m_iFillCount) + "题：";
    main += test->getTestMain() + "<br/>";
    answer = answer + "【答案】" + "<br/>" + test->getTestAnswer() + "<br/>";
    if (test->getTestParse().stripWhiteSpace() != QString(""))
        answer = answer + "【解析】" + "<br/>" + test->getTestParse() + "<br/>";
    subjectThemeMarkingUI(main, answer);
}

void MSExamMarkingScore::subjectThemeMarkingUI(QString main, QString answer)
{
    m_pThemeMarking = new MSSubjectThemeMarking(this, QTextCodec::codecForName("GBK")->toUnicode(""), 1);
    m_pThemeMarking->setFont(font());
    m_pThemeMarking->setCaption(QTextCodec::codecForName("GBK")->toUnicode("阅卷"));
    m_pMarkTab = new QTabWidget(m_pThemeMarking);
    m_pMainView = new MyQTextView(m_pMarkTab);
    m_pMainView->setLineWidth(1);
    m_pMainView->setPaper(QBrush(white));
    m_pMainView->setFont(QFont("times", 16));
    m_pMainView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pMainView->setTextFormat(RichText);
    m_pNoteSheet = new MSNoteSheet(m_pMarkTab);
    m_pNoteSheet->m_pView->setDrawArg(1, 0);
    m_pNoteSheet->m_strFile = "";
    QWidget *page = new QWidget(m_pMarkTab);
    m_pAnswerView = new MyQTextView(page);
    m_pAnswerView->setLineWidth(1);
    m_pAnswerView->setPaper(QBrush(white));
    m_pAnswerView->setFont(QFont("times", 16));
    m_pAnswerView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pAnswerView->setTextFormat(RichText);
    m_pMainView->setText(QTextCodec::codecForName("GBK")->toUnicode(main));
    m_pAnswerView->setText(QTextCodec::codecForName("GBK")->toUnicode(answer));
    QLabel *prompt = new QLabel(page);
    prompt->setAlignment(AlignCenter);
    prompt->setText(QTextCodec::codecForName("GBK")->toUnicode("温馨提示:诚实打分才能得到有效提示:)"));
    QWidget *bar = new QWidget(page);
    bar->setBackgroundMode(FixedPixmap);
    bar->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
    QString text = "此题" + QString::number(m_iMarkScore) + "分,得分:";
    m_pScoreText = new QLabel(QTextCodec::codecForName("GBK")->toUnicode(text), bar);
    m_pScoreText->setFixedSize(105, 20);
    m_pScoreText->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
    QPixmap left = getLocalImg("leftsel");
    QPixmap leftClk = getLocalImg("leftsel_clk");
    QPixmap leftGry = getLocalImg("leftsel_gry");
    m_pScoreDecBtn = new NK2PushButton(left, leftClk, leftGry, bar, "btnLeft");
    m_pScoreDecBtn->m_iRepeat = 200;
    m_pScoreDecBtn->setFixedSize(25, 26);
    m_pScoreDecBtn->setPixmap(getLocalImg("leftsel"));
    QPixmap right = getLocalImg("rightsel");
    QPixmap rightClk = getLocalImg("rightsel_clk");
    QPixmap rightGry = getLocalImg("rightsel_gry");
    m_pScoreAddBtn = new NK2PushButton(right, rightClk, rightGry, bar, "btnright");
    m_pScoreAddBtn->m_iRepeat = 200;
    m_pScoreAddBtn->setFixedSize(25, 26);
    m_pScoreAddBtn->setPixmap(getLocalImg("rightsel"));
    QLabel *minus = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("-"), bar);
    minus->setAlignment(AlignCenter);
    minus->setFixedSize(20, 22);
    minus->setBackgroundMode(FixedPixmap);
    minus->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
    QLabel *plus = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("+"), bar);
    plus->setAlignment(AlignCenter);
    plus->setFixedSize(20, 22);
    plus->setBackgroundMode(FixedPixmap);
    plus->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
    MSButton *ok = new MSButton(QTextCodec::codecForName("GBK")->toUnicode("确定"), bar);
    ok->setFixedSize(45, 25);
    m_pScore = new QLabel("", bar);
    m_pScore->setFixedSize(35, 20);
    m_pScore->setFrameStyle(QFrame::Panel | QFrame::Plain);
    m_pScore->setLineWidth(1);
    m_pScore->setBackgroundMode(FixedPixmap);
    m_pScore->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
    m_pScore->setAlignment(AlignCenter);
    m_pScore->setText(QString::number(0));
    setDecAddBtnState();
    connect(m_pMarkTab, SIGNAL(currentChanged(QWidget *)), this, SLOT(markingOnCurrentChanged(QWidget *)));
    connect(m_pScoreDecBtn, SIGNAL(clicked()), this, SLOT(scoreDecBtnClicked()));
    connect(m_pScoreAddBtn, SIGNAL(clicked()), this, SLOT(scoreAddBtnClicked()));
    connect(ok, SIGNAL(clicked()), this, SLOT(themeScoreBtnClicked()));
    connect(m_pThemeMarking, SIGNAL(saveThemeClicked()), this, SLOT(saveTheme()));
    QHBoxLayout *layout = new QHBoxLayout(bar);
    layout->addSpacing(5);
    layout->addWidget(m_pScoreText);
    layout->addWidget(m_pScoreDecBtn);
    layout->addWidget(minus);
    layout->addWidget(m_pScore);
    layout->addWidget(plus);
    layout->addWidget(m_pScoreAddBtn);
    layout->addSpacing(5);
    layout->addWidget(ok);
    layout->addSpacing(5);
    m_pMarkTab->addTab(m_pMainView, QTextCodec::codecForName("GBK")->toUnicode("题目"));
    m_pMarkTab->addTab(m_pNoteSheet, QTextCodec::codecForName("GBK")->toUnicode("稿纸"));
    m_pMarkTab->addTab(page, QTextCodec::codecForName("GBK")->toUnicode("答案"));
    m_pMarkTab->setCurrentPage(2);
    m_pMarkTab->setGeometry(0, 0, 320, 215);
    m_pMainView->setGeometry(0, 0, 318, 188);
    m_pNoteSheet->setFixedSize(318, 188);
    page->setFixedSize(318, 188);
    m_pAnswerView->setGeometry(0, 0, 318, 136);
    prompt->setGeometry(5, 136, 308, 20);
    bar->setGeometry(0, 156, 320, 32);
    if (m_pThemeMarking->exec(true) == 0 && m_pThemeMarking) {
        delete m_pThemeMarking;
        m_pThemeMarking = 0;
        m_pNoteSheet = 0;
    }
}

void MSExamMarkingScore::markingOnCurrentChanged(QWidget *page)
{
    if (page == m_pNoteSheet)
        loadDraftWidget();
    switch (m_pMarkTab->currentPageIndex()) {
    case 0:
        m_pThemeMarking->setName("MSThemeLookingback0");
        break;
    case 1:
        m_pThemeMarking->setName("MSThemeLookingback1");
        break;
    default:
        m_pThemeMarking->setName("MSThemeLookingback2");
        break;
    }
}

void MSExamMarkingScore::lookbackOnCurrentChanged(QWidget *page)
{
    if (page == m_pNoteSheet)
        loadDraftWidget();
    switch (m_pLookTab->currentPageIndex()) {
    case 0:
        m_pLookingback->setName("MSThemeLookingback0");
        break;
    case 1:
        m_pLookingback->setName("MSThemeLookingback1");
        break;
    default:
        m_pLookingback->setName("MSThemeLookingback2");
        break;
    }
}

void MSExamMarkingScore::loadDraftWidget()
{
    m_pNoteSheet->newSheet();
    QString file = MSGlobal::CurNodeName + QString::number(m_iTestIndex) + ".png";
    m_pNoteSheet->loadSheetByName(file);
    m_pNoteSheet->m_strFile = file;
}

void MSExamMarkingScore::initExamUI()
{
    setCaption(QTextCodec::codecForName("GBK")->toUnicode("阅卷"));
    m_pScroll = new QScrollView(this);
    m_pScroll->setFixedSize(320, 215);
    m_pScroll->enableClipper(true);
    m_pBox = new QVBox(m_pScroll->viewport());
    m_pScroll->addChild(m_pBox);
    if (m_iSelCount > 0)
        initSelectFrameUI();
    if (m_iMulSelCount > 0)
        initMulSelectFrameUI();
    if (m_iFillCount > 0)
        initFillFrameUI();
    if (m_iOtherCount > 0)
        initOtherObjectThemeFrameUI();
    m_pTotalBtn = new MSButton(QTextCodec::codecForName("GBK")->toUnicode("统计总分"), m_pBox);
    m_pTotalBtn->setFixedSize(80, 25);
    m_pTotalBtn->setFont(QFont("times", 16));
    connect(m_pTotalBtn, SIGNAL(clicked()), this, SLOT(totalScoreBtnClicked()));
}

void MSExamMarkingScore::initMulSelectFrameUI()
{
    m_pMulSelFrame = new QFrame(m_pBox);
    int rows = m_iMulSelCount / 5;
    if (m_iMulSelCount % 5 > 0)
        rows++;
    m_pMulSelFrame->setFixedSize(295, rows * 25 + 65);
    QLabel *label = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("多选题"), m_pMulSelFrame);
    label->setFrameStyle(QFrame::Panel | QFrame::Plain);
    label->setLineWidth(1);
    PressLabel *press;
#ifdef __mips__
    // The vendor places a pointer that is not set yet instead of the title: this calls through
    // whatever the register holds.
    press->setGeometry(15, 5, 100, 25);
#else
    label->setGeometry(15, 5, 100, 25);
#endif
    int width = 50;
    int x = 15;
    int y = 30;
    for (int i = 1; i <= m_iMulSelCount; i++) {
        if (x + width > 294) {
            x = 15;
            y += 25;
        }
        press = new PressLabel(QString::number(i), m_pMulSelFrame);
        m_mulSelLabel.append(press);
        press->setFrameStyle(QFrame::Panel | QFrame::Plain);
        press->setLineWidth(1);
        press->setGeometry(x, y, 50, 25);
        connect(press, SIGNAL(clicked()), this, SLOT(selLableClicked()));
        PressLabel *mark = new PressLabel(QTextCodec::codecForName("GBK")->toUnicode(""), press);
        mark->setGeometry(25, 1, 23, 23);
        m_mulSelMark.append(mark);
        connect(mark, SIGNAL(clicked()), this, SLOT(selLableClicked()));
        x += width;
    }
    m_pMulSelBtn = new MSButton(QTextCodec::codecForName("GBK")->toUnicode("评分"), m_pMulSelFrame);
    m_pMulSelBtn->setFont(QFont("times", 16));
    m_pMulSelBtn->setGeometry(215, rows * 25 + 30, 50, 25);
    connect(m_pMulSelBtn, SIGNAL(clicked()), this, SLOT(mulSelMarkingScoreBtnClicked()));
}

void MSExamMarkingScore::selLableClicked()
{
    const QObject *label = sender();
    bool found = false;
    int type = 0;
    int index = 0;
    {
        for (int i = 0; i < m_selLabel.count(); i++) {
            if (label == m_selLabel.at(i) || label == m_selMark.at(i)) {
                found = true;
                type = 0;
                index = i;
                break;
            }
        }
    }
    if (!found) {
        for (int i = 0; i < m_mulSelLabel.count(); i++) {
            if (label == m_mulSelLabel.at(i) || label == m_mulSelMark.at(i)) {
                found = true;
                type = 1;
                index = i;
                break;
            }
        }
    }
    if (!found) {
        for (int i = 0; i < m_fillLabel.count(); i++) {
            if (label == m_fillLabel.at(i) || label == m_fillMark.at(i)) {
                found = true;
                type = 2;
                index = i;
                break;
            }
        }
    }
    if (!found) {
        for (int i = 0; i < m_otherLabel.count(); i++) {
            if (label == m_otherLabel.at(i) || label == m_otherMark.at(i)) {
                found = true;
                type = 3;
                index = i;
                break;
            }
        }
    }
    if (found) {
        QString main;
        QString answer;
        playSound("intest_background.mp3");
        themeDisplayUI(type, index);
        playSound("child_folder.mp3");
    }
}

void MSExamMarkingScore::initFillFrameUI()
{
    m_pFillFrame = new QFrame(m_pBox);
    int rows = m_iFillCount / 5;
    if (m_iFillCount % 5 > 0)
        rows++;
    m_pFillFrame->setFixedSize(295, rows * 25 + 65);
    QLabel *label = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("填空题"), m_pFillFrame);
    label->setFrameStyle(QFrame::Panel | QFrame::Plain);
    label->setLineWidth(1);
    label->setGeometry(15, 5, 100, 25);
    int width = 50;
    int x = 15;
    int y = 30;
    for (int i = 1; i <= m_iFillCount; i++) {
        if (x + width > 294) {
            x = 15;
            y += 25;
        }
        PressLabel *press = new PressLabel(QString::number(i), m_pFillFrame);
        press->setBackgroundPixmap(getLocalImg("examMarkGridBeckGround1"));
        m_fillLabel.append(press);
        press->setFrameStyle(QFrame::Panel | QFrame::Plain);
        press->setLineWidth(1);
        press->setGeometry(x, y, 50, 25);
        connect(press, SIGNAL(clicked()), this, SLOT(selLableClicked()));
        PressLabel *mark = new PressLabel(QTextCodec::codecForName("GBK")->toUnicode(""), press);
        mark->setBackgroundPixmap(getLocalImg("examMarkGridBeckGround1"));
        mark->setGeometry(25, 1, 23, 23);
        m_fillMark.append(mark);
        connect(mark, SIGNAL(clicked()), this, SLOT(selLableClicked()));
        x += width;
    }
    m_pFillBtn = new MSButton(QTextCodec::codecForName("GBK")->toUnicode("评分"), m_pFillFrame);
    m_pFillBtn->setFont(QFont("times", 16));
    m_pFillBtn->setGeometry(215, rows * 25 + 30, 50, 25);
    connect(m_pFillBtn, SIGNAL(clicked()), this, SLOT(fillMarkingScoreBtnClicked()));
    MathTestClass *test = m_pDriver->m_pTest;
    int all = m_iSelCount + m_iMulSelCount + m_iFillCount + m_iOtherCount;
    for (int i = 0; i < m_iFillCount && m_pExamAnswer->m_pThemeState[m_iSelCount + m_iMulSelCount + i] == 1; i++) {
        int num = 0;
        for (int j = 0; j < all; j++) {
            m_pDriver->setReadTest(j);
            if (test->m_iType == 45) {
                if (num == i)
                    break;
                num++;
            }
        }
        if (test->m_iScore == m_pExamAnswer->m_pAnswerScore[num]) {
            m_fillMark.at(num)->setPixmap(getLocalImg("rightMark"));
            m_fillMark.at(num)->setBackgroundColor(QColor(0x74, 0xf1, 0x77));
            m_fillLabel.at(num)->setBackgroundColor(QColor(0x74, 0xf1, 0x77));
        } else if (m_pExamAnswer->m_pAnswerScore[num] == 0) {
            m_fillMark.at(num)->setPixmap(getLocalImg("rongMark"));
            m_fillMark.at(num)->setBackgroundColor(QColor(0xf5, 0x79, 0x79));
            m_fillLabel.at(num)->setBackgroundColor(QColor(0xf5, 0x79, 0x79));
        } else {
            m_fillMark.at(num)->setPixmap(getLocalImg("halfRightMark"));
            m_fillMark.at(num)->setBackgroundColor(QColor(0x38, 0x86, 0xf6));
            m_fillLabel.at(num)->setBackgroundColor(QColor(0x38, 0x86, 0xf6));
        }
    }
    if (m_pExamAnswer->m_iAnswerDone == 1)
        m_pFillBtn->setEnabled(false);
}

void MSExamMarkingScore::initOtherObjectThemeFrameUI()
{
    m_pOtherFrame = new QFrame(m_pBox);
    int rows = m_iOtherCount / 5;
    if (m_iOtherCount % 5 > 0)
        rows++;
    m_pOtherFrame->setFixedSize(295, rows * 25 + 65);
    QLabel *label = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("解答题"), m_pOtherFrame);
    label->setFrameStyle(QFrame::Panel | QFrame::Plain);
    label->setLineWidth(1);
    label->setGeometry(15, 5, 100, 25);
    int x = 15;
    int y = 30;
    int width = 50;
    for (int i = 1; i <= m_iOtherCount; i++) {
        if (x + width > 294) {
            x = 15;
            y += 25;
        }
        PressLabel *press = new PressLabel(QString::number(i), m_pOtherFrame);
        press->setBackgroundPixmap(getLocalImg("examMarkGridBeckGround1"));
        m_otherLabel.append(press);
        press->setFrameStyle(QFrame::Panel | QFrame::Plain);
        press->setLineWidth(1);
        press->setGeometry(x, y, 50, 25);
        connect(press, SIGNAL(clicked()), this, SLOT(selLableClicked()));
        PressLabel *mark = new PressLabel(QTextCodec::codecForName("GBK")->toUnicode(""), press);
        mark->setBackgroundPixmap(getLocalImg("examMarkGridBeckGround1"));
        mark->setGeometry(25, 1, 23, 23);
        m_otherMark.append(mark);
        connect(mark, SIGNAL(clicked()), this, SLOT(selLableClicked()));
        x += width;
    }
    m_pOtherBtn = new MSButton(QTextCodec::codecForName("GBK")->toUnicode("评分"), m_pOtherFrame);
    m_pOtherBtn->setFont(QFont("times", 16));
    m_pOtherBtn->setGeometry(215, rows * 25 + 30, 50, 25);
    connect(m_pOtherBtn, SIGNAL(clicked()), this, SLOT(objectThemeMarkingScoreBtnClicked()));
    MathTestClass *test = m_pDriver->m_pTest;
    int all = m_iSelCount + m_iMulSelCount + m_iFillCount + m_iOtherCount;
    for (int i = 0; i < m_iOtherCount && m_pExamAnswer->m_pThemeState[m_iSelCount + m_iMulSelCount + m_iFillCount + i] == 1; i++) {
        int num = 0;
        for (int j = 0; j < all; j++) {
            m_pDriver->setReadTest(j);
            if (test->m_iType == 39) {
                if (num == i)
                    break;
                num++;
            }
        }
        if (test->m_iScore == m_pExamAnswer->m_pProveScore[num]) {
            m_otherMark.at(num)->setPixmap(getLocalImg("rightMark"));
            m_otherMark.at(num)->setBackgroundColor(QColor(0x74, 0xf1, 0x77));
            m_otherLabel.at(num)->setBackgroundColor(QColor(0x74, 0xf1, 0x77));
        } else if (m_pExamAnswer->m_pProveScore[num] == 0) {
            m_otherMark.at(num)->setPixmap(getLocalImg("rongMark"));
            m_otherMark.at(num)->setBackgroundColor(QColor(0xf5, 0x79, 0x79));
            m_otherLabel.at(num)->setBackgroundColor(QColor(0xf5, 0x79, 0x79));
        } else {
            m_otherMark.at(num)->setPixmap(getLocalImg("halfRightMark"));
            m_otherMark.at(num)->setBackgroundColor(QColor(0x38, 0x86, 0xf6));
            m_otherLabel.at(num)->setBackgroundColor(QColor(0x38, 0x86, 0xf6));
        }
    }
    if (m_pExamAnswer->m_iProveDone == 1)
        m_pOtherBtn->setEnabled(false);
}

void MSExamMarkingScore::exerciseSelLableClicked()
{
    const QObject *label = sender();
    bool found = false;
    int index = 0;
    for (int i = 0; i < m_exerciseLabel.count(); i++) {
        if (label == m_exerciseLabel.at(i) || label == m_exerciseMark.at(i)) {
            index = i;
            found = true;
            break;
        }
    }
    if (found) {
        MSTester *tester = new MSTester(this);
        tester->setCaption(tr("回顾试题"));
        tester->showMaximized();
        tester->m_iMode = m_pExamAnswer->m_pThemeState[index];
        tester->m_pExamAnswer = m_pExamAnswer;
        tester->m_iCurrArg = 0;
        TestLoadArg *arg = new TestLoadArg;
        arg->m_iConfig = -1;
        arg->m_iTest = index;
        tester->AddLoadArg(arg);
        tester->connectForTrain();
        tester->loadTestArg(0);
        tester->exec(true);
        delete tester;
        initExerciseLblPixmapUI();
    }
}

void MSExamMarkingScore::onLookingBackABCDClicked()
{
    showMSG(this, tr("试卷已提交,请勿修改选项!"), 0);
}

void MSExamMarkingScore::selMarkingScoreBtnClicked()
{
    int wrong[m_iSelCount];
    int count = 0;
    MathTestClass *test = m_pDriver->m_pTest;
    int all = m_iSelCount + m_iMulSelCount + m_iFillCount + m_iOtherCount;
    for (int i = 0; i < m_iSelCount; i++) {
        int num = 0;
        for (int j = 0; j < all; j++) {
            m_pDriver->setReadTest(j);
            if (test->m_iType == 6) {
                if (num == i) {
                    m_iReadIndex = j;
                    break;
                }
                num++;
            }
        }
        if (test->getTestAnswer() == QString(QChar(m_pExamAnswer->m_pSelectAnswer[i]))) {
            m_pExamAnswer->m_pSelectScore[i] = test->m_iScore;
            m_selMark.at(i)->setPixmap(getLocalImg("rightMark"));
            m_selMark.at(i)->setBackgroundColor(QColor(0x74, 0xf1, 0x77));
            m_selLabel.at(i)->setBackgroundColor(QColor(0x74, 0xf1, 0x77));
        } else {
            m_pExamAnswer->m_pSelectScore[i] = 0;
            m_selMark.at(i)->setPixmap(getLocalImg("rongMark"));
            m_selMark.at(i)->setBackgroundColor(QColor(0xf5, 0x79, 0x79));
            m_selLabel.at(i)->setBackgroundColor(QColor(0xf5, 0x79, 0x79));
            if (m_pExamAnswer->m_iSelectDone != 1) {
                wrong[count] = m_iReadIndex;
                count++;
            }
        }
        m_pExamAnswer->m_pThemeState[i] = 1;
    }
    if (count > 0)
        setErrNumIsTrue(wrong, count);
    m_pSelBtn->setEnabled(false);
    m_pExamAnswer->m_iSelectDone = 1;
}

void MSExamMarkingScore::mulSelMarkingScoreBtnClicked()
{
    for (int i = 0; i < m_iMulSelCount; i++) {
#ifdef __mips__
        // The vendor clears the pointer, not the score; the total and the review then read through it
        m_pExamAnswer->m_pFillScore = 0;
#else
        m_pExamAnswer->m_pFillScore[i] = 0;
#endif
        m_mulSelMark.at(i)->setPixmap(getLocalImg("rongMark"));
        m_pExamAnswer->m_pThemeState[m_iSelCount + i] = 1;
    }
    m_pMulSelBtn->setEnabled(false);
    m_pExamAnswer->m_iFillDone = 1;
}

void MSExamMarkingScore::scoreDecBtnClicked()
{
    bool ok;
    int score = m_pScore->text().toInt(&ok);
    if (score > 0) {
        m_pScore->setText(QString::number(score - 1));
        setDecAddBtnState();
    }
}

void MSExamMarkingScore::scoreAddBtnClicked()
{
    bool ok;
    int score = m_pScore->text().toInt(&ok);
    if (score < m_iMarkScore) {
        m_pScore->setText(QString::number(score + 1));
        setDecAddBtnState();
    }
}

void MSExamMarkingScore::setDecAddBtnState()
{
    bool ok;
    int score = m_pScore->text().toInt(&ok);
    if (score >= m_iMarkScore) {
        m_pScoreAddBtn->setDown(true);
        m_pScoreDecBtn->setDown(false);
    } else if (score <= 0) {
        m_pScoreDecBtn->setDown(true);
        m_pScoreAddBtn->setDown(false);
    } else {
        m_pScoreDecBtn->setDown(false);
        m_pScoreAddBtn->setDown(false);
    }
}

void MSExamMarkingScore::initExerciseUI()
{
    setCaption(QTextCodec::codecForName("GBK")->toUnicode("查看与管理"));
    m_pScroll = new QScrollView(this);
    m_pScroll->setFixedSize(320, 215);
    m_pScroll->enableClipper(true);
    m_pBox = new QVBox(m_pScroll->viewport());
    m_pScroll->addChild(m_pBox);
    if (m_iBaseCount > 0)
        initExerciseThemeUI(0);
    if (m_iStrongCount > 0)
        initExerciseThemeUI(1);
    if (m_iExtendCount > 0)
        initExerciseThemeUI(2);
    initExerciseLblPixmapUI();
    initExerciseTotalScoreUI();
}

void MSExamMarkingScore::initExerciseThemeUI(int level)
{
    m_pSelFrame = new QFrame(m_pBox);
    QList<int> list;
    QString title = "";
    int count = 0;
    switch (level) {
    case 0:
        count = m_iBaseCount;
        title = "基础题";
        list = m_baseIndex;
        break;
    case 1:
        count = m_iStrongCount;
        title = "强化题";
        list = m_strongIndex;
        break;
    case 2:
        count = m_iExtendCount;
        title = "拓展题";
        list = m_extendIndex;
        break;
    }
    int rows = count / 5;
    if (count % 5 > 0)
        rows++;
    m_pSelFrame->setFixedSize(295, rows * 25 + 35);
    QLabel *label = new QLabel(QTextCodec::codecForName("GBK")->toUnicode(title), m_pSelFrame);
    label->setFrameStyle(QFrame::Panel | QFrame::Plain);
    label->setLineWidth(1);
    label->setGeometry(15, 5, 100, 25);
    int width = 50;
    int x = 15;
    int y = 30;
    for (int i = 1; i <= count; i++) {
        if (x + width > 294) {
            x = 15;
            y += 25;
        }
        PressLabel *press = new PressLabel(QString::number(i), m_pSelFrame);
        m_exerciseLabel.append(press);
        press->setFrameStyle(QFrame::Panel | QFrame::Plain);
        press->setLineWidth(1);
        press->setGeometry(x, y, 50, 25);
        connect(press, SIGNAL(clicked()), this, SLOT(exerciseSelLableClicked()));
        PressLabel *mark = new PressLabel(QTextCodec::codecForName("GBK")->toUnicode(""), press);
        mark->setGeometry(25, 1, 23, 23);
        m_exerciseMark.append(mark);
        connect(mark, SIGNAL(clicked()), this, SLOT(exerciseSelLableClicked()));
        x += width;
    }
}

QImage MSExamMarkingScore::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    int down = 0;
    if (state & 1)
        down = (state & 2) ? 1 : 0;
    QImage image("");
    if (button == 4)
        image = getLocalImgage(getImageNameForSounder(down));
    return image;
}

void MSExamMarkingScore::initExerciseLblPixmapUI()
{
    MathTestClass *test = m_pDriver->m_pTest;
    QList<int> list = m_baseIndex;
    QList<PressLabel> &mark = m_exerciseMark;
    int index = 0;
    for (int i = 0; i < list.count(); i++) {
        if (m_pExamAnswer->m_pThemeState[index] == 1) {
            m_pDriver->setReadTest(*list.at(i));
            if (test->m_iScore == m_pExamAnswer->m_pThemeScore[index]) {
                mark.at(index)->setPixmap(getLocalImg("rightMark"));
                mark.at(index)->setBackgroundColor(QColor(0x74, 0xf1, 0x77));
                m_exerciseLabel.at(index)->setBackgroundColor(QColor(0x74, 0xf1, 0x77));
            } else if (m_pExamAnswer->m_pThemeScore[index] == 0) {
                mark.at(index)->setPixmap(getLocalImg("rongMark"));
                mark.at(index)->setBackgroundColor(QColor(0xf5, 0x79, 0x79));
                m_exerciseLabel.at(index)->setBackgroundColor(QColor(0xf5, 0x79, 0x79));
            } else {
                mark.at(index)->setPixmap(getLocalImg("halfRightMark"));
                mark.at(index)->setBackgroundColor(QColor(0x38, 0x86, 0xf6));
                m_exerciseLabel.at(index)->setBackgroundColor(QColor(0x38, 0x86, 0xf6));
            }
        } else {
            mark.at(index)->setBackgroundPixmap(getLocalImg("examMarkGridBeckGround1"));
            mark.at(index)->setPixmap(getLocalImg("unApply"));
            m_exerciseLabel.at(index)->setBackgroundPixmap(getLocalImg("examMarkGridBeckGround1"));
        }
        index++;
    }
    list = m_strongIndex;
    for (int i = 0; i < list.count(); i++) {
        if (m_pExamAnswer->m_pThemeState[index] == 1) {
            m_pDriver->setReadTest(*list.at(i));
            if (test->m_iScore == m_pExamAnswer->m_pThemeScore[index]) {
                mark.at(index)->setPixmap(getLocalImg("rightMark"));
                mark.at(index)->setBackgroundColor(QColor(0x74, 0xf1, 0x77));
                m_exerciseLabel.at(index)->setBackgroundColor(QColor(0x74, 0xf1, 0x77));
            } else if (m_pExamAnswer->m_pThemeScore[index] == 0) {
                mark.at(index)->setPixmap(getLocalImg("rongMark"));
                mark.at(index)->setBackgroundColor(QColor(0xf5, 0x79, 0x79));
                m_exerciseLabel.at(index)->setBackgroundColor(QColor(0xf5, 0x79, 0x79));
            } else {
                mark.at(index)->setPixmap(getLocalImg("halfRightMark"));
                mark.at(index)->setBackgroundColor(QColor(0x38, 0x86, 0xf6));
                m_exerciseLabel.at(index)->setBackgroundColor(QColor(0x38, 0x86, 0xf6));
            }
        } else {
            mark.at(index)->setBackgroundPixmap(getLocalImg("examMarkGridBeckGround1"));
            mark.at(index)->setPixmap(getLocalImg("unApply"));
            m_exerciseLabel.at(index)->setBackgroundPixmap(getLocalImg("examMarkGridBeckGround1"));
        }
        index++;
    }
    list = m_extendIndex;
    for (int i = 0; i < list.count(); i++) {
        if (m_pExamAnswer->m_pThemeState[index] == 1) {
            m_pDriver->setReadTest(*list.at(i));
            if (test->m_iScore == m_pExamAnswer->m_pThemeScore[index]) {
                mark.at(index)->setPixmap(getLocalImg("rightMark"));
                mark.at(index)->setBackgroundColor(QColor(0x74, 0xf1, 0x77));
                m_exerciseLabel.at(index)->setBackgroundColor(QColor(0x74, 0xf1, 0x77));
            } else if (m_pExamAnswer->m_pThemeScore[index] == 0) {
                mark.at(index)->setPixmap(getLocalImg("rongMark"));
                mark.at(index)->setBackgroundColor(QColor(0xf5, 0x79, 0x79));
                m_exerciseLabel.at(index)->setBackgroundColor(QColor(0xf5, 0x79, 0x79));
            } else {
                mark.at(index)->setPixmap(getLocalImg("halfRightMark"));
                mark.at(index)->setBackgroundColor(QColor(0x38, 0x86, 0xf6));
                m_exerciseLabel.at(index)->setBackgroundColor(QColor(0x38, 0x86, 0xf6));
            }
        } else {
            mark.at(index)->setBackgroundPixmap(getLocalImg("examMarkGridBeckGround1"));
            mark.at(index)->setPixmap(getLocalImg("unApply"));
            m_exerciseLabel.at(index)->setBackgroundPixmap(getLocalImg("examMarkGridBeckGround1"));
        }
        index++;
    }
}

void MSExamMarkingScore::initExerciseTotalScoreUI()
{
    QFrame *frame = new QFrame(m_pBox);
    MSButton *clear = new MSButton(QTextCodec::codecForName("GBK")->toUnicode("清空记录"), frame);
    clear->setFixedSize(80, 25);
    clear->setFont(QFont("times", 16));
    MSButton *total = new MSButton(QTextCodec::codecForName("GBK")->toUnicode("统计总分"), frame);
    total->setFixedSize(80, 25);
    total->setFont(QFont("times", 16));
    connect(clear, SIGNAL(clicked()), this, SLOT(clearRecordBtnClicked()));
    connect(total, SIGNAL(clicked()), this, SLOT(totalScoreBtnClicked()));
    QHBoxLayout *layout = new QHBoxLayout(frame);
    layout->addStretch();
    layout->addWidget(clear);
    layout->addSpacing(40);
    layout->addWidget(total);
    layout->addSpacing(60);
}

void MSExamMarkingScore::initSelectFrameUI()
{
    m_pSelFrame = new QFrame(m_pBox);
    int rows = m_iSelCount / 5;
    if (m_iSelCount % 5 > 0)
        rows++;
    m_pSelFrame->setFixedSize(295, rows * 25 + 65);
    QLabel *label = new QLabel(QTextCodec::codecForName("GBK")->toUnicode("单选题"), m_pSelFrame);
    label->setFrameStyle(QFrame::Panel | QFrame::Plain);
    label->setLineWidth(1);
    label->setGeometry(15, 5, 100, 25);
    int width = 50;
    int x = 15;
    int y = 30;
    for (int i = 1; i <= m_iSelCount; i++) {
        if (x + width > 294) {
            x = 15;
            y += 25;
        }
        PressLabel *press = new PressLabel(QString::number(i), m_pSelFrame);
        press->setBackgroundPixmap(getLocalImg("examMarkGridBeckGround1"));
        m_selLabel.append(press);
        press->setFrameStyle(QFrame::Panel | QFrame::Plain);
        press->setLineWidth(1);
        press->setGeometry(x, y, 50, 25);
        connect(press, SIGNAL(clicked()), this, SLOT(selLableClicked()));
        PressLabel *mark = new PressLabel(QTextCodec::codecForName("GBK")->toUnicode(""), press);
        mark->setBackgroundPixmap(getLocalImg("examMarkGridBeckGround1"));
        mark->setGeometry(25, 1, 23, 23);
        m_selMark.append(mark);
        connect(mark, SIGNAL(clicked()), this, SLOT(selLableClicked()));
        x += width;
    }
    m_pSelBtn = new MSButton(QTextCodec::codecForName("GBK")->toUnicode("评分"), m_pSelFrame);
    m_pSelBtn->setFont(QFont("times", 16));
    m_pSelBtn->setGeometry(215, rows * 25 + 30, 50, 25);
    connect(m_pSelBtn, SIGNAL(clicked()), this, SLOT(selMarkingScoreBtnClicked()));
    MathTestClass *test = m_pDriver->m_pTest;
    int all = m_iSelCount + m_iMulSelCount + m_iFillCount + m_iOtherCount;
    for (int i = 0; i < m_iSelCount && m_pExamAnswer->m_pThemeState[i] == 1; i++) {
        int j;
        int num = 0;
        for (j = 0; j < all; j++) {
            m_pDriver->setReadTest(j);
            if (test->m_iType == 6) {
                if (num == i)
                    break;
                num++;
            }
        }
        if (test->getTestAnswer() == QString(QChar(m_pExamAnswer->m_pSelectAnswer[num]))) {
            m_selMark.at(num)->setPixmap(getLocalImg("rightMark"));
            m_selMark.at(num)->setBackgroundColor(QColor(0x74, 0xf1, 0x77));
            m_selLabel.at(num)->setBackgroundColor(QColor(0x74, 0xf1, 0x77));
        } else {
            m_selMark.at(num)->setPixmap(getLocalImg("rongMark"));
            m_selMark.at(num)->setBackgroundColor(QColor(0xf5, 0x79, 0x79));
            m_selLabel.at(num)->setBackgroundColor(QColor(0xf5, 0x79, 0x79));
        }
    }
    if (m_pExamAnswer->m_iSelectDone == 1)
        m_pSelBtn->setEnabled(false);
}

void MSExamMarkingScore::totalScoreBtnClicked()
{
    if (m_pExamAnswer->m_iTestType == 0) {
        int all = m_pExamAnswer->m_iSelectCount + m_pExamAnswer->m_iFillCount + m_pExamAnswer->m_iAnswerCount
                  + m_pExamAnswer->m_iProveCount;
        for (int i = 0; i < all; i++) {
            if (m_pExamAnswer->m_pThemeState[i] == 0) {
                if (showMSG(this, tr("还有试题未完成，确定要计算总分吗？"), 11) != 0)
                    return;
                break;
            }
        }
#ifdef NOAH_HOST_PORT           // the vendor's total of a training is always 0, so it never gives a medal
        int sum = 0;
        for (int i = 0; i < all && m_pExamAnswer->m_pThemeScore; i++)
            sum += m_pExamAnswer->m_pThemeScore[i];
        m_pExamAnswer->m_iScore = sum;
#endif
        addNoMarkingWrongTheme();
        accept();
    } else {
        int score = 0;
        for (int i = 0; i < m_pExamAnswer->m_iSelectCount; i++)
            score += m_pExamAnswer->m_pSelectScore[i];
        for (int i = 0; i < m_pExamAnswer->m_iFillCount; i++)
            score += m_pExamAnswer->m_pFillScore[i];
        for (int i = 0; i < m_pExamAnswer->m_iAnswerCount; i++)
            score += m_pExamAnswer->m_pAnswerScore[i];
        for (int i = 0; i < m_pExamAnswer->m_iProveCount; i++)
            score += m_pExamAnswer->m_pProveScore[i];
        m_pExamAnswer->m_iScore = score;
        if ((m_pExamAnswer->m_iSelectCount > 0 && m_pExamAnswer->m_iSelectDone != 1)
            || (m_pExamAnswer->m_iFillCount > 0 && m_pExamAnswer->m_iFillDone != 1)
            || (m_pExamAnswer->m_iAnswerCount > 0 && m_pExamAnswer->m_iAnswerDone != 1)
            || (m_pExamAnswer->m_iProveCount > 0 && m_pExamAnswer->m_iProveDone != 1)) {
            if (showMSG(this, tr("尚有题目未评分,确定现在统计总分?"), 1, tr("确定"), tr("取消")) == 0) {
                addNoMarkingWrongTheme();
                m_pExamAnswer->m_iState = 3;
                accept();
            }
        } else {
            m_pExamAnswer->m_iState = 3;
            accept();
        }
    }
}

void MSExamMarkingScore::closeEvent(QCloseEvent *e)
{
    if (m_pExamAnswer->m_iTestType != 0) {
        if (showMSG(this, tr("尚未统计总分,确定现在退出?"), 1, tr("确定"), tr("取消")) == 0) {
            m_pExamAnswer->m_iState = 2;
            accept();
        }
    } else {
        QDialog::closeEvent(e);
    }
}

MSExamMarkingScore::~MSExamMarkingScore()
{
    m_baseIndex.clear();
    m_strongIndex.clear();
    m_extendIndex.clear();
}

void MSExamMarkingScore::addNoMarkingWrongTheme()
{
    MathTestClass *test = m_pDriver->m_pTest;
    int all = m_iSelCount + m_iMulSelCount + m_iFillCount + m_iOtherCount;
    int wrong[all];
    int count = 0;
    if (m_pExamAnswer->m_iTestType == 0) {
        for (int i = 0; i < all; i++) {
            if (m_pExamAnswer->m_pThemeState[i] != 1) {
                wrong[count] = i;
                count++;
                m_pExamAnswer->m_pThemeState[i] = 1;
            }
        }
    } else {
        int fill = 0;
        int select = 0;
        int index = 0;
        int other = 0;
#ifdef NOAH_HOST_PORT
        int multiple = 0;
#endif
        for (int i = 0; i < all; i++) {
            m_pDriver->setReadTest(i);
            switch (test->m_iType) {
            case 6:
                index = select;
                select++;
                break;
#ifdef NOAH_HOST_PORT           // the vendor marks the exercise before it instead
            case 12:
                index = m_iSelCount + multiple++;
                break;
#else
            case 12:
                break;
#endif
            case 45:
#ifdef NOAH_HOST_PORT
                index = m_iSelCount + m_iMulSelCount + fill;
#else
                index = m_iSelCount + fill;
#endif
                fill++;
                break;
            default:
#ifdef NOAH_HOST_PORT
                index = m_iSelCount + m_iMulSelCount + m_iFillCount + other;
#else
                index = m_iSelCount + m_iFillCount + other;
#endif
                other++;
                break;
            }
            if (m_pExamAnswer->m_pThemeState[index] != 1) {
                wrong[count] = i;
                count++;
                m_pExamAnswer->m_pThemeState[index] = 1;
            }
        }
    }
    if (count > 0)
        setErrNumIsTrue(wrong, count);
    m_pExamAnswer->m_iSelectDone = 1;
    m_pExamAnswer->m_iAnswerDone = 1;
    m_pExamAnswer->m_iProveDone = 1;
}

void MSExamMarkingScore::readExamPar()
{
    m_iSelCount = m_pExamAnswer->m_iSelectCount;
    m_iMulSelCount = m_pExamAnswer->m_iFillCount;
    m_iFillCount = m_pExamAnswer->m_iAnswerCount;
    m_iOtherCount = m_pExamAnswer->m_iProveCount;
    m_iBaseCount = 0;
    m_iStrongCount = 0;
    m_iExtendCount = 0;
    if (m_pExamAnswer->m_iTestType == 0) {
        int all = m_iSelCount + m_iMulSelCount + m_iFillCount + m_iOtherCount;
        m_baseIndex.setAutoDelete(true);
        m_strongIndex.setAutoDelete(true);
        m_extendIndex.setAutoDelete(true);
        MathTestClass *test = m_pDriver->m_pTest;
        for (int i = 0; i < all; i++) {
            int *index = new int;
            *index = i;
            m_pDriver->setReadTest(i);
            switch (test->m_iLevel) {
            case 0:
            case 1:
                m_iBaseCount++;
                m_baseIndex.append(index);
                break;
            case 2:
                m_iStrongCount++;
                m_strongIndex.append(index);
                break;
            case 3:
                m_iExtendCount++;
                m_extendIndex.append(index);
                break;
            }
        }
    }
}

void MSExamMarkingScore::saveTheme()
{
    int config = -1;
    MSTester::AddtoFav(m_iTestIndex, config, this);
}

void MSExamMarkingScore::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape) {
        close();
        return;
    }
    QDialog::keyPressEvent(e);
}

void MSExamMarkingScore::ButtonClicked(WindowDecorationInterface::Button button)
{
    if (button == 4) {
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
    }
}

QString MSExamMarkingScore::GetButtonTip(WindowDecorationInterface::Button button)
{
    if (button == 4)
        return tr("声音模式");
    return NMTitleButtonsInterface::GetButtonTip(button);
}

void MSExamMarkingScore::clearRecordBtnClicked()
{
    emit clearRecordClick();
}
