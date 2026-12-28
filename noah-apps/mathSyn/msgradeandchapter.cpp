#include "msgradeandchapter.h"
#include "msmainwindow.h"
#include "myqtextview.h"
#include "msbutton.h"
#include "mskecbutton.h"
#include "nk2pushbutton.h"
#include "mstextbox.h"
#include "msglobal.h"
#include "msuserinfodoc.h"
#include "mathsyncdriver.h"
#include <qapplication.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qscrollview.h>
#include <qtextcodec.h>
#include <qvbox.h>
#include <iostream>

static const char *s_btnName = "btnLeft";
void MSGradeAndChapter::initUI()
{
    m_iState = 1;
    setBackgroundMode(FixedPixmap);
    setBackgroundPixmap(getLocalImg("loginBackGround1"));
    setCaption(QTextCodec::codecForName("GBK")->toUnicode("数学同步"));
    m_pTeacher = new QLabel(this);
    m_pTeacher->setBackgroundColor(white);
    m_pTeacher->setPixmap(getLocalImg("teacher"));
    m_pTextView = new MyQTextView(this);
    m_pTextView->setLineWidth(1);
    m_pTextView->setMargin(2);
    m_pTextView->setTextFormat(RichText);
    m_pTextView->setFont(QFont("times", 16));
    m_pTextView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pTextView->setVScrollBarMode(QScrollView::AlwaysOff);
    QString text = QString("    现在继续") + QString("“<b>") + MSGlobal::CurNodeName + QString("</b>”") + QString("吗?");
    m_pTextView->setText(tr("    你好,<b>") + getGlobalConfig("UserName", "USERINFOMATION")
                         + tr("</b>同学,你现在的等级是<b>" + getCurrStepString(getLastStep(MSGlobal::CurGradeName, MSGlobal::CurPublisherName)))
                         + tr("</b>,有<b>") + QString::number(getErrSubCount()) + tr("</b>道错题待攻克，加油!<br/>") + tr(text));
    m_pContinueBtn = new MSButton(this);
    m_pContinueBtn->setText(QTextCodec::codecForName("GBK")->toUnicode("继续"));
    m_pChooseBtn = new MSButton(this);
    m_pChooseBtn->setText(QTextCodec::codecForName("GBK")->toUnicode("选择学习内容"));
    connect(m_pChooseBtn, SIGNAL(clicked()), this, SLOT(studiedBtnClicked()));
    connect(m_pContinueBtn, SIGNAL(clicked()), this, SLOT(notstudiedBtnClicked()));
    m_pTeacher->setGeometry(18, 28, 107, 132);
    m_pTextView->setGeometry(123, 18, 181, 149);
    m_pContinueBtn->setGeometry(250, 173, 50, 25);
    m_pChooseBtn->setGeometry(125, 173, 110, 25);
}

void MSGradeAndChapter::studiedBtnClicked()
{
    m_iState = 2;
    if (m_pContinueBtn)
        delete m_pContinueBtn;
    if (m_pChooseBtn)
        delete m_pChooseBtn;
    if (m_pTextView)
        delete m_pTextView;
    setName("MSGradeAndChapter2");
    m_pTeacher->hide();
    setCaption(QTextCodec::codecForName("GBK")->toUnicode("选择学习内容"));
    setBackgroundPixmap(getLocalImg("background"));
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), false));
    m_pDriver->backDir();
    m_pDir = m_pDriver->m_pDir;
    QString chapter = m_pDriver->getName();
    m_pChapterBox = new MSTextBox(this, "showChapter");
    m_pChapterBox->show();
    initChapterLbl(chapter);
    m_pScrollView = new QScrollView(this);
    m_pScrollView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pScrollView->enableClipper(true);
    m_pBtnBox = new QVBox(m_pScrollView->viewport());
    m_pBtnBox->setFocusPolicy(NoFocus);
    refleshLittleChapterNameAreaUI();
    m_pScrollView->addChild(m_pBtnBox, 5, 2);
    m_pScrollView->show();
    connect(m_pChapterBox, SIGNAL(click()), this, SLOT(reflashChapter()));
    m_pScrollView->setFixedSize(285, 158);
    m_pBtnBox->setMinimumWidth(260);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(m_pChapterBox);
    layout->addWidget(m_pScrollView);
    layout->addSpacing(30);
}

QString MSGradeAndChapter::GetButtonTip(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 4:
        return tr("声音模式");
    case 5:
        if (m_iState == 1)
            return NMTitleButtonsInterface::GetButtonTip(button);
        return tr("搜索资源包");
    default:
        return NMTitleButtonsInterface::GetButtonTip(button);
    }
}

void MSGradeAndChapter::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 5:
        if (m_iState != 1) {
            QString curr = getGlobalConfig("CurrentResource", "USERINFOMATION");
            QString file = m_pMainWindow->searchResource("\"*.syn\"");
            setActiveWindow();
            if (file != "" && curr != file) {
                m_pMainWindow->loadResourceFile(file);
                if (m_pDriver) {
                    m_pDriver->backDir();
                    initChapterLbl(0);
                    reflashChapter();
                    m_iCurrBtn = 0;
                } else {
                    reject();
                }
            }
        }
        break;
    case 4:
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
        break;
    }
}

QImage MSGradeAndChapter::GetButtonImage(WindowDecorationInterface::Button button, int state) const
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
        if (m_iState == 1)
            image = getLocalImgage("");
        else if (down)
            image = getLocalImgage("grade_clk");
        else
            image = getLocalImgage("grade");
        break;
    }
    return image;
}

void MSGradeAndChapter::setGrade()
{
    QString node = m_pDriver->getName();
    m_pDriver->backDir();
    QString chapter = m_pDriver->getName();
    m_pDriver->backDir();
    QString grade = m_pDriver->getName();
    m_pDriver->backDir();
    m_pGradeDlg = new NMQDialog(this, QTextCodec::codecForName("GBK")->toUnicode("年级设置"), true);
    m_pGradeDlg->setCaption(QTextCodec::codecForName("GBK")->toUnicode("年级设置"));
    m_pGradeDlg->setFixedSize(320, 240);
    QScrollView *view = new QScrollView(m_pGradeDlg);
    view->setFixedSize(320, 220);
    view->enableClipper(true);
    view->viewport()->setBackgroundMode(FixedPixmap);
    view->viewport()->setBackgroundPixmap(getLocalImg("background"));
    QVBox *box = new QVBox(view->viewport());
    box->setBackgroundMode(FixedPixmap);
    box->setBackgroundPixmap(getLocalImg("background"));
    box->setSpacing(5);
    QString name;
    m_pDir = m_pDriver->m_pDir;
    int count = m_pDir->m_iCount;
    QPixmap normal = getLocalImg("filebd");
    QPixmap click = getLocalImg("filebd_clk");
    QPixmap gray = getLocalImg("filebd_clk");
    for (int i = 0; i < count; i++) {
        m_pDriver->cdDir(i);
        m_pDir = m_pDriver->m_pDir;
        int num = m_pDir->m_iCount;
        for (int j = 0; j < num; j++) {
            if (m_pDir->getDirMark(j) == 1) {
                NK2PushButton *button = new NK2PushButton(normal, click, gray, box, s_btnName);
                name = m_pDir->getDirName(j);
                button->setButtonText(QTextCodec::codecForName("GBK")->toUnicode(name));
                button->setFixedSize(256, 46);
                m_gradeBtns.append(button);
                connect(button, SIGNAL(clicked()), this, SLOT(gradeBtnClicked()));
            }
        }
        m_pDriver->backDir();
    }
    view->addChild(box, 30, 10);
    QVBoxLayout *layout = new QVBoxLayout(m_pGradeDlg);
    layout->addWidget(view);
    layout->addStretch();
    m_bCancel = true;
    if (m_pGradeDlg->exec(true) == 0) {
        m_gradeBtns.clear();
        if (m_pGradeDlg) {
            delete m_pGradeDlg;
            m_pGradeDlg = 0;
        }
        if (m_bCancel) {
            m_pDriver->cdDir(grade);
            m_pDriver->cdDir(chapter);
            m_pDriver->cdDir(node);
        }
    }
}

MSGradeAndChapter::~MSGradeAndChapter()
{
}

MSGradeAndChapter::MSGradeAndChapter(QWidget *parent, const char *name, WFlags f)
    : NMQDialog(parent, name, f)
{
    if (parent)
        setFont(parent->font());
    setName("MSGradeAndChapter1");
    m_chapterBtns.setAutoDelete(true);
    m_gradeBtns.setAutoDelete(true);
    m_pGradeDlg = 0;
    SetCustomButtons(2);
    initUI();
}

void MSGradeAndChapter::initChapterLbl(int index)
{
    m_pChapterBox->m_items.setAutoDelete(true);
    m_pChapterBox->m_items.clear();
    QList<QString> chapters = getChaptersByGrade(MSGlobal::CurPublisherName, MSGlobal::CurGradeName);
    int curr = (index >= 0 && index < chapters.count()) ? index : 0;
    for (int i = 0; i < chapters.count(); i++) {
        if (!chapters.at(i)->isNull())
            m_pChapterBox->AddItem(tr(strAddChapterPrefix(*chapters.at(i))));
    }
    m_pChapterBox->setCurrentItem(curr);
    chapters.setAutoDelete(true);
    chapters.clear();
}

void MSGradeAndChapter::initChapterLbl(QString name)
{
    m_pChapterBox->m_items.setAutoDelete(true);
    m_pChapterBox->m_items.clear();
    QList<QString> chapters = getChaptersByGrade(MSGlobal::CurPublisherName, MSGlobal::CurGradeName);
    int index = 0;
    for (int i = 0; i < chapters.count(); i++) {
        if (*chapters.at(i) == name)
            index = i;
        if (!chapters.at(i)->isNull())
            m_pChapterBox->AddItem(tr(strAddChapterPrefix(*chapters.at(i))));
    }
    m_pChapterBox->setCurrentItem(index);
    chapters.setAutoDelete(true);
    chapters.clear();
}

void MSGradeAndChapter::notstudiedBtnClicked()
{
    accept();
}

void MSGradeAndChapter::reflashChapter()
{
    int index = m_pChapterBox->m_iCurrent;
    m_pDriver->backDir();
    m_pDriver->cdDir(index);
    refleshLittleChapterNameAreaUI();
}

void MSGradeAndChapter::refleshLittleChapterNameAreaUI()
{
    QString name, medal, chapter;
    m_iBtnCount = 0;
    m_iCurrBtn = 0;
    m_gradeBtns.clear();
    m_chapterBtns.clear();
    m_pDir = m_pDriver->m_pDir;
    int count = m_pDir->m_iCount;
    chapter = m_pDriver->getName();
    int i;
    for (i = 0; i < count; i++) {
        if (m_pDir->getDirMark(i) == 2) {
            name = m_pDir->getDirName(i);
            MSKecButton *button = new MSKecButton(QTextCodec::codecForName("GBK")->toUnicode(name), m_pBtnBox);
            m_chapterBtns.append(button);
            m_iBtnCount += 1;
            medal = loadMedal("Medal", name, chapter, MSGlobal::CurGradeName, MSGlobal::CurPublisherName);
            if (medal.length() != 0) {
                bool ok;
                int type = medal.toInt(&ok);
                switch (type) {
                case 1:
                    if (chapter != QString("期中期末") && chapter != QString("中考高考"))
                        button->setShowFlag(1);
                    break;
                case 2:
                    if (chapter == QString("期中期末") || chapter == QString("中考高考"))
                        button->setShowFlag(2);
                    break;
                }
            }
            button->show();
            connect(button, SIGNAL(clicked()), this, SLOT(chapterBtnClicked()));
        }
    }
    for (; i < 4; i++) {
        MSKecButton *button = new MSKecButton(QTextCodec::codecForName("GBK")->toUnicode(""), m_pBtnBox);
        m_chapterBtns.append(button);
        button->show();
    }
    m_chapterBtns.at(m_iCurrBtn)->setFocus();
}

void MSGradeAndChapter::chapterBtnClicked()
{
    const QObject *button = sender();
    int i;
    for (i = 0; i < m_chapterBtns.count(); i++) {
        if (button == m_chapterBtns.at(i))
            break;
    }
    if (i < m_chapterBtns.count()) {
        m_pDriver->cdDir(i);
        QString name = m_pDriver->getName();
        accept();
    }
}

void MSGradeAndChapter::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        close();
        break;
    case Key_Enter:
        chapterBtnEnterClicked(m_iCurrBtn);
        break;
    case Key_Left:
        m_pChapterBox->onLeft();
        m_iCurrBtn = 0;
        m_chapterBtns.at(m_iCurrBtn)->setFocus();
        break;
    case Key_Right:
        m_pChapterBox->onRight();
        m_iCurrBtn = 0;
        m_chapterBtns.at(m_iCurrBtn)->setFocus();
        break;
    case Key_Up:
        if (m_iCurrBtn == 0)
            m_iCurrBtn = m_iBtnCount - 1;
        else
            m_iCurrBtn--;
        m_chapterBtns.at(m_iCurrBtn)->setFocus();
        break;
    case Key_Down:
        if (m_iCurrBtn == m_iBtnCount - 1)
            m_iCurrBtn = 0;
        else
            m_iCurrBtn++;
        m_chapterBtns.at(m_iCurrBtn)->setFocus();
        break;
    default:
        QWidget::keyReleaseEvent(e);
        break;
    }
}

void MSGradeAndChapter::gradeBtnClicked()
{
    const QObject *button = sender();
    int i;
    for (i = 0; i < m_gradeBtns.count(); i++) {
        if (button == m_gradeBtns.at(i))
            break;
    }
    if (i < m_gradeBtns.count()) {
        uint grade = i;
        m_pDir = m_pDriver->m_pDir;
        int count = m_pDir->m_iCount;
        for (int j = 0; j < count; j++) {
            m_pDriver->cdDir(j);
            m_pDir = m_pDriver->m_pDir;
            int num = grade - m_pDir->m_iCount;
            if (num < 0)
                break;
            m_pDriver->backDir();
            grade = num;
        }
        m_gradeBtns.clear();
        m_chapterBtns.clear();
        m_bCancel = false;
        if (m_pGradeDlg) {
            delete m_pGradeDlg;
            m_pGradeDlg = 0;
        }
        m_iGrade = grade;
        m_iChapter = 0;
        m_pDriver->cdDir(grade);
        m_pDriver->cdDir(0);
        initChapterLbl(0);
        refleshLittleChapterNameAreaUI();
    }
}

void MSGradeAndChapter::chapterBtnEnterClicked(int index)
{
    m_pDriver->cdDir(index);
    accept();
}

int MSGradeAndChapter::GetButtonWidth(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 5:
        if (m_iState == 1)
            return 1;
        else
            return 40;
    }
    return 20;
}
