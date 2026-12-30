#include "mscollectsubjectlist.h"
#include "mscheckbox.h"
#include "msbutton.h"
#include "msreadtest.h"
#include "msfavorites.h"
#include "mstester.h"
#include "msglobal.h"
#include "mathsyncdriver.h"
#include <qapplication.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qtextview.h>
#include <qwidgetstack.h>
#include <iostream>
#include <qpopupmenu.h>          // not needed; with it the compiler makes the same code as the vendor's

QString MSCollectSubjectList::s_strSection = QString::null;
int MSCollectSubjectList::s_iErrorType = 0;
void MSCollectSubjectList::deleteBtnClicked()
{
    if (m_iSelected > 0) {
        if (showMSG(this, tr("确定删除吗？"), 1) != 0)
            return;
        int list[m_iSelected];
        int old[m_iSelected];
        for (int i = 0; i < m_iSelected; i++) {
            list[i] = m_pSelected[i];
            old[i] = m_pSelected[i];
        }
        getDeleteIndex(list, m_iSelected);
        m_pFavorites->removeFavoritesSub(list, m_iSelected);
        m_checks.clear();
        m_contents.clear();
        m_labels.clear();
        for (int i = 1; i <= m_iPage; i++) {
            m_pStack->raiseWidget(i);
            m_pStack->removeWidget(m_pView);
            if (m_pView) {
                delete m_pView;
                m_pView = 0;
            }
        }
        m_iCount -= m_iSelected;
        m_iPages = m_iCount / 5 + (m_iCount % 5 > 0 ? 1 : 0);
        if (m_iPage >= m_iPages)
            m_iPage = m_iPages;
        if (m_pFavorites->m_items.count() == 0) {
            usableFalse();
            close();
        } else {
            getListSubNum(m_pFavorites, MSFavorites::accordCount);
            if (m_iPages == 0) {
                usableFalse();
                close();
            } else {
                for (int i = 1; i <= m_iPage; i++)
                    setListContent(i);
            }
            update();
        }
    } else {
        showMSG(this, tr("没有选中题目！"), 0);
    }
}

QString MSCollectSubjectList::getChapterString(int index)
{
    QString path;
    favSubject item = m_pFavorites->ReadDataFromFile(index);
    path = item.m_strPath;
    if (!path.isNull())
        return getCurrChapter(item.m_strPath);
    return path;
}

void MSCollectSubjectList::openBtnClicked()
{
    if (m_iSelected <= 0) {
        showMSG(this, tr("没有选中题目！"), 0);
        return;
    }
    m_pTester = new MSTester(this, tr("m_pScan"));
    m_pTester->setCaption(tr("收藏题目"));
    m_pTester->m_iMode = 3;
    m_iTest = getSubTestNum(m_pSelected[m_iCurr]);
    m_pTester->m_range.m_iLast = m_iSelected - 1;
    m_pTester->m_range.m_iFirst = 0;
    m_pTester->m_iCurrArg = 0;
    if (m_iConfig == -1)
        m_pTester->LoadTest(m_iTest, false);
    else
        m_pTester->LoadFavConfigTest(m_iTest, m_iConfig);
    connect(m_pTester, SIGNAL(prev()), this, SLOT(previousSub()));
    connect(m_pTester, SIGNAL(next()), this, SLOT(nextSub()));
    m_pTester->exec(true);
    if (m_pTester) {
        delete m_pTester;
        m_pTester = 0;
    }
    m_iCurr = 0;
}

MSCheckBox::MSCheckBox(QWidget *parent, const char *name)
    : NMCheckBox(parent, name)
{
    QPalette pal = palette();
    pal.setColor(QColorGroup::Text, black);
    pal.setColor(QColorGroup::Foreground, black);
    setPalette(pal);
    m_iIndex = 0;
}

void MSCollectSubjectList::setViewContent(int page)
{
    if (m_checks.count() < m_iCount) {
        int count = m_iCount % 5;
        if (count == 0)
            count = 5;
        if (page < m_iPages)
            count = 5;
        int index = (page - 1) * 5;
        QScrollView *view = (QScrollView *)m_pStack->widget(page);
        view->setBackgroundColor(white);
        m_pPage = new QWidget(view->viewport());
        view->addChild(m_pPage);
        int y = 6;
        uint end = count + index;
        while (m_checks.count() < end) {
            if (m_pLoaded[page - 1])
                return;
            m_pCheck = new MSCheckBox(m_pPage);
            connect(m_pCheck, SIGNAL(toggled(bool)), this, SLOT(getSubNum(bool)));
            m_pCheck->show();
            m_pCheck->m_iIndex = index;
            m_pContent = new QTextView(m_pPage);
            m_pContent->show();
            m_pContent->setVScrollBarMode(QScrollView::AlwaysOff);
            m_pContent->setHScrollBarMode(QScrollView::AlwaysOff);
            m_pContent->setText(tr(readSubContent(getSubTestNum(index), MSFavorites::accordFlag[index])));
            m_pContent->setTextFormat(RichText);
            m_pLabel = new QTextView(m_pPage);
            m_pLabel->show();
            m_pLabel->setVScrollBarMode(QScrollView::AlwaysOff);
            m_pLabel->setHScrollBarMode(QScrollView::AlwaysOff);
            m_pLabel->setTextFormat(RichText);
            QString label = getSectionString(MSFavorites::accordNum[index]) + " " + getSubLabel(MSFavorites::accordNum[index]);
            m_pLabel->setText(tr("标签：  " + label));
            m_pCheck->setFixedSize(20, 20);
            m_pCheck->move(6, y);
            m_pContent->setFixedSize(MSGlobal::ScreenWidth - 45, 55);
            m_pContent->move(m_pCheck->width() + 8, y);
            y = y + m_pContent->height() + 6;
            qDebug("label length = %d", label.length());
            if (label.length() > 36)
                m_pLabel->setFixedSize(MSGlobal::ScreenWidth - 25, 50);
            else
                m_pLabel->setFixedSize(MSGlobal::ScreenWidth - 25, 30);
            m_pLabel->move(6, y);
            m_checks.append(m_pCheck);
            m_contents.append(m_pContent);
            m_labels.append(m_pLabel);
            y = m_pLabel->height() + y + 6;
            m_pPage->move(0, 0);
            m_pPage->update();
            m_pPage->setFixedSize(MSGlobal::ScreenWidth, y);
            view->resizeContents(m_pPage->width(), m_pPage->height());
            m_pPage->show();
            index++;
        }
    }
}

MSCheckBox::~MSCheckBox()
{
}

void MSCollectSubjectList::previousSub()
{
    if (m_iCurr > 0) {
        m_iCurr--;
        m_iTest = getSubTestNum(m_pSelected[m_iCurr]);
        m_pTester->m_iCurrArg = m_iCurr;
        if (m_iConfig == -1)
            m_pTester->LoadTest(m_iTest, false);
        else
            m_pTester->LoadFavConfigTest(m_iTest, m_iConfig);
        m_pTester->update();
    }
}

void MSCollectSubjectList::nextSub()
{
    if (m_iCurr >= m_iSelected - 1)
        return;
    m_iCurr++;
    m_iTest = getSubTestNum(m_pSelected[m_iCurr]);
    m_pTester->m_iCurrArg = m_iCurr;
    if (m_iConfig == -1)
        m_pTester->LoadTest(m_iTest, false);
    else
        m_pTester->LoadFavConfigTest(m_iTest, m_iConfig);
}

QString MSCollectSubjectList::getSectionString(int index)
{
    QString path;
    favSubject item = m_pFavorites->ReadDataFromFile(index);
    if (!item.m_strPath.isNull()) {
        path = item.m_strPath;
        QString str = path;
        int pos = str.find("/");
        while (pos != -1) {
            str = str.right(str.length() - pos - 1);
            pos = str.find("/");
        }
        return str.right(str.length());
    }
    return QString::null;
}

QString MSCollectSubjectList::getCurrChapter(QString path)
{
    QString chapter = QString::null;
    QString str = path;
    int pos = str.find("/");
    str = str.right(str.length() - pos - 1);
    pos = str.find("/");
    if (pos != -1) {
        str = str.right(str.length() - pos - 1);
        pos = str.find("/");
        if (pos != -1) {
            str = str.right(str.length() - pos - 1);
            pos = str.find("/");
            if (pos != -1)
                chapter = str.left(pos);
        }
    }
    return chapter;
}

void MSCollectSubjectList::setBtnIsabled()
{
    m_iCount = MSFavorites::accordCount;
    m_iPages = m_iCount / 5 + (m_iCount % 5 > 0 ? 1 : 0);
    int rest = m_iCount % 5;
    if (m_iCount <= 0) {
        usableFalse();
        QApplication::postEvent(this, new QCloseEvent);
        return;
    }
    if (rest == 0)
        rest = 5;
    if ((m_iPage == 1 && m_iPages > 0) || (m_iPage != 1 && m_iPage < m_iPages))
        rest = 5;
    m_iPageCount = rest;
    m_pNumLabel->setText(tr(QString::number(m_iCount) + "题  " + QString::number(m_iPage) + "/" + QString::number(m_iPages) + "页"));
    m_pNumLabel->update();
    m_iPageCount = m_iCount > m_iPageCount ? m_iPageCount : m_iCount;
    if (m_iPages == 1) {
        m_pPreviousBtn->setEnabled(false);
        m_pNextBtn->setEnabled(false);
    }
}

MSCollectSubjectList::MSCollectSubjectList(QWidget *parent, const char *name)
    : NMQDialog(parent, name), m_pSelected(0), m_pReadTest(0), m_pFavorites(0), m_pTester(0)
{
    if (!name)
        setName("MSCollectSubjectList");
    qApp->installEventFilter(this);
    SetCustomButtons(2);
    if (parent)
        setFont(parent->font());
    m_pStack = new QWidgetStack(this, "listWidget");
    m_pNumLabel = new QLabel(this, "subNumLabel");
    m_pOpenBtn = new MSButton(this, "openBtn");
    m_pDeleteBtn = new MSButton(this, "deleteBtn");
    m_pPreviousBtn = new MSButton(this, "previousBtn");
    m_pNextBtn = new MSButton(this, "nextBtn");
    m_pPreviousBtn->setEnabled(false);
    connect(m_pOpenBtn, SIGNAL(clicked()), this, SLOT(openBtnClicked()));
    connect(m_pDeleteBtn, SIGNAL(clicked()), this, SLOT(deleteBtnClicked()));
    connect(m_pPreviousBtn, SIGNAL(clicked()), this, SLOT(previousBtnClicked()));
    connect(m_pNextBtn, SIGNAL(clicked()), this, SLOT(nextBtnClicked()));
    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->addSpacing(10);
    btnLayout->addWidget(m_pNumLabel);
    btnLayout->addSpacing(40);
    btnLayout->addWidget(m_pOpenBtn);
    btnLayout->addWidget(m_pDeleteBtn);
    btnLayout->addWidget(m_pPreviousBtn);
    btnLayout->addWidget(m_pNextBtn);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(m_pStack);
    layout->addLayout(btnLayout);
    languageChange();
    setBackgroundPixmap(getLocalImg("statusBarBackGround"));
    m_pNumLabel->setBackgroundPixmap(getLocalImg("statusBarBackGround"));
    m_iPage = 1;
    m_iCount = 0;
    m_iPages = 0;
    m_iSelected = 0;
    m_iPageCount = 0;
    m_checks.setAutoDelete(true);
    m_contents.setAutoDelete(true);
    m_labels.setAutoDelete(true);
    m_checks.clear();
    m_contents.clear();
    m_labels.clear();
    m_iConfig = -1;
    m_iCurr = 0;
    m_iTest = 0;
    m_pAllSelected = 0;
    m_pPage = 0;
    m_pLoaded = 0;
    if (m_pDriver)
        m_strPath = m_pDriver->getPath();
    m_strChapter = MSGlobal::CurChapterName;
    m_strSection = MSGlobal::CurNodeName;
}

void MSCollectSubjectList::languageChange()
{
    setCaption(tr("收藏题目列表"));
    m_pOpenBtn->setText(tr("打开"));
    m_pDeleteBtn->setText(tr("删除"));
    m_pPreviousBtn->setText(tr("∧"));
    m_pNextBtn->setText(tr("∨"));
}

int MSCollectSubjectList::getSubTestNum(int index)
{
    if (!m_pFavorites)
        m_pFavorites = new MSFavorites;
    favSubject item = m_pFavorites->ReadDataFromFile(index);
    int test = item.m_iTest;
    m_iConfig = item.m_iConfig;
    if (s_strSection == 0) {
        if (getChapterString(index) != m_strChapter) {
            m_strChapter = getChapterString(index);
            m_strSection = getSectionString(index);
            if (m_pDriver) {
                m_pDriver->backDir();
                m_pDriver->backDir();
                m_pDriver->cdDir(m_strChapter);
                m_pDriver->cdDir(m_strSection);
            }
        } else if (getSectionString(index) != m_strSection) {
            m_strSection = getSectionString(index);
            if (m_pDriver) {
                m_pDriver->backDir();
                m_pDriver->cdDir(m_strSection);
            }
        }
    }
    return test;
}

void MSCollectSubjectList::getDeleteIndex(int *list, int count)
{
    for (int i = 0; i < count; i++)
        list[i] = MSFavorites::accordNum[list[i]];
}

QString MSCollectSubjectList::getSubLabel(int index)
{
    QString label;
    if (!m_pFavorites)
        m_pFavorites = new MSFavorites;
    favSubject item = m_pFavorites->ReadDataFromFile(index);
    label = item.m_strLabel;
    if (!label.isNull())
        return getLabelString(label);
    return QString::null;
}

QImage MSCollectSubjectList::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    int down = 0;
    if (state & 1)
        down = (state & 2) ? 1 : 0;
    QString name = "";
    if (button == 4) {
        name = getImageNameForSounder(down);
    } else if (button == 5) {
        if (m_pAllSelected[m_iPage - 1]) {
            if (down)
                name = "cancelSelectAll_clk";
            else
                name = "cancelSelectAll";
        } else {
            if (down)
                name = "selectAll_clk";
            else
                name = "selectAll";
        }
    }
    return getLocalImg(name).convertToImage();
}

QString MSCollectSubjectList::getLabelString(QString label)
{
    QString text = "";
    QString str = label;
    while (str.length() != 0) {
        if (str.left(1) == " ")
            str = str.right(str.length() - 1);
        int type = str.left(1).toInt();
        str = str.right(str.length() - 1);
        switch (type) {
        case 1:
            text += QString("知识遗忘 ");
            break;
        case 2:
            text += QString("疑难待解 ");
            break;
        case 3:
            text += QString("粗心大意 ");
            break;
        case 4:
            text += QString("经典好题 ");
            break;
        case 5:
            text += QString("考虑不周 ");
            break;
        case 6:
            text += QString("其它原因 ");
            break;
        }
    }
    return text;
}

void MSCollectSubjectList::setListContent(int page)
{
    if (!m_pStack->widget(page)) {
        m_pView = new QScrollView(this, "listView");
        m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
        m_pStack->addWidget(m_pView, page);
        m_pView->viewport()->setBackgroundColor(white);
    }
    if (s_strSection != 0) {
        m_pFavorites->setSection(s_strSection);
    } else {
        if (s_iErrorType >= 1 && s_iErrorType <= 6)
            m_pFavorites->setErrorType(s_iErrorType);
    }
    setBtnIsabled();
    if (m_checks.count() < m_iCount) {
        if (!m_pLoaded[page - 1]) {
            setViewContent(page);
            m_pLoaded[page - 1] = true;
        }
    }
    m_pStack->raiseWidget(page);
}

void MSCollectSubjectList::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 5:
        m_pAllSelected[m_iPage - 1] = setCollectAll();
        break;
    case 4:
        switchSounder();
        break;
    }
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
}

MSCollectSubjectList::~MSCollectSubjectList()
{
    if (m_pDriver) {
        while (m_pDriver->backDir())
            m_pDriver->backDir();
        m_pDriver->cdDirAbsPath(m_strPath);
    }
    if (m_pTester) {
        delete m_pTester;
        m_pTester = 0;
    }
    if (m_pAllSelected) {
        delete[] m_pAllSelected;
        m_pAllSelected = 0;
    }
    if (m_pLoaded) {
        delete[] m_pLoaded;
        m_pLoaded = 0;
    }
    m_checks.clear();
    m_contents.clear();
    m_labels.clear();
    m_pFavorites->m_items.clear();
    if (m_pReadTest) {
        delete m_pReadTest;
        m_pReadTest = 0;
    }
    if (m_pSelected) {
        delete[] m_pSelected;
        m_pSelected = 0;
    }
}

void MSCollectSubjectList::getSubNum(bool on)
{
    int index = ((MSCheckBox *)sender())->m_iIndex;
    if (on) {
        m_pSelected[m_iSelected] = index;
        m_iSelected++;
    } else {
        subIsChecked(index);
    }
    int start = (m_iPage - 1) * 5;
    for (int i = start; i < start + m_iPageCount; i++) {
        if (!m_checks.at(i)->isChecked()) {
            m_pAllSelected[m_iPage - 1] = false;
            QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
            return;
        }
    }
    m_pAllSelected[m_iPage - 1] = true;
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
}

bool MSCollectSubjectList::setCollectAll()
{
    int start = (m_iPage - 1) * 5;
    for (uint i = start; (int)i < start + m_iPageCount; i++) {
        if (!m_checks.at(i)->isChecked()) {
            for (int j = start; j < start + m_iPageCount; j++)
                m_checks.at(j)->setChecked(true);
            return true;
        }
    }
    for (int i = start; i < start + m_iPageCount; i++)
        m_checks.at(i)->setChecked(false);
    return false;
}

QString MSCollectSubjectList::GetButtonTip(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 5:
        if (m_pAllSelected[m_iPage - 1])
            return tr("取消全选");
        return tr("全选");
    case 4:
        return tr("声音模式");
    default:
        return NMTitleButtonsInterface::GetButtonTip(button);
    }
}

int MSCollectSubjectList::GetButtonWidth(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 5:
        if (m_pAllSelected[m_iPage - 1])
            return 63;
        return 40;
    default:
        return NMTitleButtonsInterface::GetButtonWidth(button);
    }
}

void MSCollectSubjectList::previousBtnClicked()
{
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
    if (m_iPage == 1) {
        m_pPreviousBtn->setEnabled(false);
        if (m_iPages != 1)
            m_pNextBtn->setEnabled(true);
    } else {
        m_iPage--;
        setListContent(m_iPage);
        if (m_iPage == 1)
            m_pPreviousBtn->setEnabled(false);
        if (m_iPages != 1)
            m_pNextBtn->setEnabled(true);
    }
}

void MSCollectSubjectList::getListSubNum(MSFavorites *favorites, int count)
{
    m_iCount = count;
    m_pFavorites = favorites;
    m_iPages = count / 5 + (count % 5 > 0 ? 1 : 0);
    if (m_pSelected) {
        delete[] m_pSelected;
        m_pSelected = 0;
    }
    m_iSelected = 0;
    m_pSelected = new int[m_iCount];
    for (int i = 0; i < m_iCount; i++)
        m_pSelected[i] = -1;
    if (m_pAllSelected) {
        delete[] m_pAllSelected;
        m_pAllSelected = 0;
    }
    m_pAllSelected = new bool[m_iPages];
    for (int i = 0; i < m_iPages; i++)
        m_pAllSelected[i] = false;
    if (m_pLoaded) {
        delete[] m_pLoaded;
        m_pLoaded = 0;
    }
    m_pLoaded = new bool[m_iPages];
    for (int i = 0; i < m_iPages; i++)
        m_pLoaded[i] = false;
}

void MSCollectSubjectList::subIsChecked(int index)
{
#ifdef __mips__
    int list[m_iSelected];
#else
    int list[m_iSelected + 1]; // The vendor reads one entry too many when the last one matches
    list[m_iSelected] = -1;
#endif
    for (int i = 0; i < m_iSelected; i++)
        list[i] = m_pSelected[i];
    bool found = false;
    int n = 0;
    int i = 0;
    while (i < m_iSelected) {
        if (m_pSelected[n] != index) {
            m_pSelected[n++] = list[i++];
        } else {
            m_pSelected[n++] = list[i + 1];
            i += 2;
            found = true;
        }
    }
    if (found) {
        m_pSelected[m_iSelected - 1] = -1;
        m_iSelected--;
    }
}

void MSCollectSubjectList::nextBtnClicked()
{
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
    if (m_iPages == 1)
        return;
    m_pPreviousBtn->setEnabled(true);
    if (m_iPage == m_iPages) {
        m_pNextBtn->setEnabled(false);
    } else {
        m_iPage++;
        setListContent(m_iPage);
        if (m_iPage == m_iPages)
            m_pNextBtn->setEnabled(false);
    }
}

QString MSCollectSubjectList::readSubContent(int test, int config)
{
    QString content = QString::null;
    if (m_pReadTest) {
        content = m_pReadTest->readTestSub(test, config, m_pDriver);
    } else {
        m_pReadTest = new MSReadTest;
        content = m_pReadTest->readTestSub(test, config, m_pDriver);
    }
    return content;
}
