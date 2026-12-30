#include "msexam.h"
#include "msexamoperation.h"
#include "msexammarkingscore.h"
#include "msexamresultcommentsdlg.h"
#include "msmenuforfun.h"
#include "msupgradedlg.h"
#include "myqtextview.h"
#include "msbutton.h"
#include "examanswer.h"
#include "msglobal.h"
#include "msuserinfodoc.h"
#include <qapplication.h>
#include <qfile.h>
#include <qlabel.h>
#include <qtextcodec.h>
#include <iostream>

MSExam::MSExam(int type, QWidget *parent, const char *name, WFlags f)
    : NMQDialog(parent, name, f)
{
    if (parent)
        setFont(parent->font());
    m_iType = type;
    m_pExamAnswer = 0;
    m_pMenu = 0;
    examClicked();
}

MSExam::~MSExam()
{
    if (m_pExamAnswer) {
        delete m_pExamAnswer;
        m_pExamAnswer = 0;
    }
}

void MSExam::setExamType(int type)
{
    m_iType = type;
    switch (type) {
    case 1:
        setCaption(QTextCodec::codecForName("GBK")->toUnicode("期中期末试题"));
        break;
    case 2:
        setCaption(QTextCodec::codecForName("GBK")->toUnicode("中高考试题"));
        break;
    case 3:
        setCaption(QTextCodec::codecForName("GBK")->toUnicode("单元练习"));
        break;
    }
}

void MSExam::examClicked()
{
    m_pMenu = new MSMenuForFun(this);
    m_pMenu->setName("MSMenuForFun_Test");
    m_pMenu->showMaximized();
    m_pMenu->setGuideMedia(3, "");
    m_pMenu->AddItem(tr("开始答题"));
    m_pMenu->AddItem(tr("接上次继续"));
    connect(m_pMenu, SIGNAL(ButtonClicked(int)), this, SLOT(examStartOrContinueClicked(int)));
    switch (m_iType) {
    case 1:
        m_pMenu->setCaption(QTextCodec::codecForName("GBK")->toUnicode("期中期末试题"));
        break;
    case 2:
        m_pMenu->setCaption(QTextCodec::codecForName("GBK")->toUnicode("中高考试题"));
        break;
    case 3:
        m_pMenu->setCaption(QTextCodec::codecForName("GBK")->toUnicode("单元练习"));
        break;
    }
    if (!hasDoExam())
        m_pMenu->m_buttons.at(1)->setEnabled(false);
    if (m_pMenu->exec(true) == 0 && m_pMenu) {
        delete m_pMenu;
        m_pMenu = 0;
    }
}

void MSExam::examStartOrContinueClicked(int index)
{
    if (index == 0)
        startExamClicked();
    else
        continueExamClicked();
}

void MSExam::startExamClicked()
{
    QString caption;
    if (m_pMenu) {
        delete m_pMenu;
        m_pMenu = 0;
    }
    if (m_pExamAnswer)
        delete m_pExamAnswer;
    int type;
    if (m_iType == 1) {
        caption = "期中期末:测试";
        type = 2;
    } else if (m_iType == 2) {
        caption = "中高考试题:测试";
        type = 2;
    } else {
        caption = "单元练习:测试";
        type = 1;
    }
    m_pExamAnswer = getExamAnswerInfo(type);
    m_pOperation = new MSExamOperation(m_pExamAnswer, this, QTextCodec::codecForName("GBK")->toUnicode(""), 1);
    m_pOperation->setCaption(QTextCodec::codecForName("GBK")->toUnicode(caption));
    m_pOperation->exec(true);
    if (m_pOperation) {
        delete m_pOperation;
        m_pOperation = 0;
    }
    playSound("child_folder.mp3");
    omExamFinished();
}

void MSExam::ExamContinueClicked()
{
    if (continueExamClicked() && m_pMenu) {
        delete m_pMenu;
        m_pMenu = 0;
    }
}

int MSExam::continueExamClicked()
{
    QString caption;
    if (m_pExamAnswer)
        delete m_pExamAnswer;
    int type;
    if (m_iType == 1) {
        caption = "期中期末:测试";
        type = 2;
    } else if (m_iType == 2) {
        caption = "中高考试题:测试";
        type = 2;
    } else {
        caption = "单元练习:测试";
        type = 1;
    }
    m_pExamAnswer = getExamAnswerInfo(type);
    if (!loadAnswerPaper(m_pExamAnswer)) {
        showMSG(this, tr("试题加载失败"), 0);
        return 0;
    }
    if (m_pExamAnswer->m_iState == 1) {
        if (m_pMenu) {
            delete m_pMenu;
            m_pMenu = 0;
        }
        m_pOperation = new MSExamOperation(m_pExamAnswer, this, QTextCodec::codecForName("GBK")->toUnicode(""), 1);
        m_pOperation->setCaption(QTextCodec::codecForName("GBK")->toUnicode(caption));
        m_pOperation->exec(true);
        if (m_pOperation) {
            delete m_pOperation;
            m_pOperation = 0;
        }
        playSound("child_folder.mp3");
        omExamFinished();
        return 1;
    }
    if (m_pExamAnswer->m_iState == 2) {
        if (m_pMenu) {
            delete m_pMenu;
            m_pMenu = 0;
        }
        startExamMarking();
        return 1;
    }
    return 0;
}

void MSExam::omExamFinished()
{
    switch (m_pExamAnswer->m_iState) {
    case 1:
        if (!saveAnswerPaper(m_pExamAnswer))
            showMSG(this, tr("试题保存失败"), 0);
        break;
    case 2:
        startExamMarking();
        break;
    }
}

void MSExam::startExamMarking()
{
    m_pMarking = new MSExamMarkingScore(m_pExamAnswer, this, QTextCodec::codecForName("GBK")->toUnicode(""), 1);
    m_pMarking->exec(true);
    if (m_pMarking) {
        delete m_pMarking;
        m_pMarking = 0;
    }
    switch (m_pExamAnswer->m_iState) {
    case 2:
        if (!saveAnswerPaper(m_pExamAnswer))
            showMSG(this, tr("试题保存失败"), 0);
        break;
    case 3:
        displayExamResult();
        break;
    }
}

void MSExam::omExamMarkingFinished(int)
{
}

void MSExam::displayExamResult()
{
    if (!saveAnswerPaper(m_pExamAnswer))
        showMSG(this, tr("试题保存失败"), 0);
    clearAnswerFiles();
    MSUpGradeDlg *dlg = new MSUpGradeDlg(0, 0, true);
    dlg->iniData(m_pExamAnswer->m_iScore, m_pExamAnswer->m_iTotalScore);
    dlg->exec(true);
    if (dlg)
        delete dlg;
    disResultContinueClicked();
}

void MSExam::clearAnswerFiles()
{
    QString path = getNotePath(true) + MSGlobal::CurNodeName;
    int count = m_pExamAnswer->m_iSelectCount + m_pExamAnswer->m_iAnswerCount + m_pExamAnswer->m_iProveCount;
    for (int i = 0; i < count; i++) {
        QString name = tr(path + QString::number(i) + ".png");
        QFile::remove(name);
    }
}

void MSExam::disResultContinueClicked()
{
    m_pComments = new MSExamResultCommentsDlg(this, QTextCodec::codecForName("GBK")->toUnicode(""), 1);
    m_pComments->setFont(font());
    m_pComments->setCaption(QTextCodec::codecForName("GBK")->toUnicode("测评"));
    m_pComments->setBackgroundMode(FixedPixmap);
    m_pComments->setBackgroundPixmap(getLocalImg("loginBackGround1"));
    QLabel *teacher = new QLabel(m_pComments);
    teacher->setBackgroundColor(white);
    teacher->setPixmap(getLocalImg("teacher"));
    MyQTextView *view = new MyQTextView(m_pComments);
    view->setTextFormat(RichText);
    view->setLineWidth(1);
    view->setMargin(2);
    view->setFont(QFont("times", 16));
    view->setHScrollBarMode(QScrollView::AlwaysOff);
    view->setVScrollBarMode(QScrollView::AlwaysOff);
    MSButton *button = new MSButton(m_pComments);
    button->setText(QTextCodec::codecForName("GBK")->toUnicode("返回"));
    connect(button, SIGNAL(clicked()), m_pComments, SLOT(accept()));
    float score = (float)m_pExamAnswer->m_iScore / (float)m_pExamAnswer->m_iTotalScore;
    if (score < 0.6)
        view->setText(QTextCodec::codecForName("GBK")->toUnicode("    看来你的知识掌握得还不够牢固,建议先在“知识理解”中好好学习,然后去“错题特训”攻克错题,希望下次能看到你的进步!"));
    else if (score < 0.75)
        view->setText(QTextCodec::codecForName("GBK")->toUnicode("    及格了,不过还有几个知识点需要掌握扎实,去“错题特训”巩固一下吧~期待你的进步~"));
    else if (score < 1.0)
        view->setText(QTextCodec::codecForName("GBK")->toUnicode("    表现得不错,不过仍有一些题需要攻克,先去“错题特训”查漏补缺吧~相信你能做得更好!"));
    else
        view->setText(QTextCodec::codecForName("GBK")->toUnicode("    完美的表现,真令人不可置信!希望你能保持下去~"));
    teacher->setGeometry(18, 28, 107, 132);
    view->setGeometry(123, 18, 181, 149);
    button->setGeometry(230, 172, 50, 25);
    m_pComments->exec(true);
    if (m_pComments) {
        delete m_pComments;
        m_pComments = 0;
    }
}

QString MSExam::getScore(QString node, QString chapter, QString grade, QString publisher)
{
    QString score = "";
    getDocHandle();
    score = getNodeAtr("score", node, chapter, grade, publisher);
    return score;
}

// Not used (vendor)
QString MSExam::getState(QString node, QString chapter, QString grade, QString publisher)
{
    QString state = "";
    getDocHandle();
    state = getNodeAtr("state", node, chapter, grade, publisher);
    return state;
}

bool MSExam::saveMedal(QString medal)
{
    getDocHandle();
    if (!setNodeAtr("Medal", medal, MSGlobal::CurNodeName, MSGlobal::CurChapterName, MSGlobal::CurGradeName,
                    MSGlobal::CurPublisherName))
        return false;
    return saveUsrInfoDoc() == 0;
}

void MSExam::closeEvent(QCloseEvent *)
{
    QDialog::accept();
}
