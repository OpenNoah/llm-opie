#include "mschooseerr.h"
#include "mserrfavorite.h"
#include "msglobal.h"
#include "mstester.h"
#include "msupgradedlg.h"
#include "msuserinfodoc.h"
#include "nk2pushbutton.h"
#include <qapplication.h>
#include <qlayout.h>
#include <qscrollview.h>
#include <iostream>

MSChooseErr::~MSChooseErr()
{
    m_indexs.clear();
    m_oldSubs.clear();
    m_newOnes.clear();
    m_oneMarks.clear();
    m_newTwos.clear();
    m_twoMarks.clear();
    if (m_pTest) {
        delete m_pTest;
        m_pTest = 0;
    }
    if (m_pOneRight) {
        delete[] m_pOneRight;
        m_pOneRight = 0;
    }
    if (m_pTwoRight) {
        delete[] m_pTwoRight;
        m_pTwoRight = 0;
    }
}

void MSChooseErr::getListSubNum(MSErrFavorite *favorite, int count)
{
    m_pErrFavorite = favorite;
    m_iCount = count;
    if (count <= 0) {
        QApplication::postEvent(this, new QCloseEvent);
        return;
    }
    if (m_pOneRight) {
        delete[] m_pOneRight;
        m_pOneRight = 0;
    }
    if (m_pTwoRight) {
        delete[] m_pTwoRight;
        m_pTwoRight = 0;
    }
    m_pOneRight = new bool[count];
    m_pTwoRight = new bool[count];
    for (int i = 0; i < count; i++) {
        m_pOneRight[i] = false;
        m_pTwoRight[i] = false;
    }
    if (count > 4)
        m_pView->setFixedWidth(m_pGuideBtn->width() + 15);
    setListContent(count);
}

void MSChooseErr::setListContent(int count)
{
    m_pView->viewport()->setBackgroundColor(white);
    m_pPage = new QWidget(m_pView->viewport());
    m_pView->addChild(m_pPage);
    m_pPage->setBackgroundColor(gray);
    int x, y = 0;
    while (m_indexs.count() < count) {
        m_pIndex = new MSLabel(m_pPage);
        m_pIndex->m_iState = m_indexs.count();
        m_pIndex->m_bPress = false;
        m_pIndex->setBackgroundColor(white);
        m_pOldSub = new MSLabel(m_pPage);
        m_pOldSub->setBackgroundPixmap(getLocalImg("subBackGround"));
        connect(m_pOldSub, SIGNAL(clicked()), this, SLOT(m_pOldSubClicked()));
        m_pOldSub->m_iState = m_indexs.count();
        m_pOldSub->setText(tr("原题"));
        m_pNewOne = new MSLabel(m_pPage);
        m_pNewOne->setBackgroundPixmap(getLocalImg("subBackGround"));
        connect(m_pNewOne, SIGNAL(clicked()), this, SLOT(m_pNewOneClicked()));
        m_pNewOne->m_iState = m_indexs.count();
        m_pNewOne->setText(tr("攻克1"));
        m_pOneMark = new MSLabel(m_pPage);
        connect(m_pOneMark, SIGNAL(clicked()), this, SLOT(m_pNewOneClicked()));
        m_pOneMark->setBackgroundPixmap(getLocalImg("subBackGround"));
        m_pOneMark->m_iState = m_indexs.count();
        m_pNewTwo = new MSLabel(m_pPage);
        m_pNewTwo->setBackgroundPixmap(getLocalImg("subBackGround"));
        connect(m_pNewTwo, SIGNAL(clicked()), this, SLOT(m_pNewTwoClicked()));
        m_pNewTwo->m_iState = m_indexs.count();
        m_pNewTwo->setText(tr("攻克2"));
        m_pTwoMark = new MSLabel(m_pPage);
        connect(m_pTwoMark, SIGNAL(clicked()), this, SLOT(m_pNewTwoClicked()));
        m_pTwoMark->setBackgroundPixmap(getLocalImg("subBackGround"));
        m_pTwoMark->m_iState = m_indexs.count();
        m_pIndex->setFixedSize(33, 30);
        m_pIndex->move(0, y);
        x = m_pIndex->width() + 1;
        m_pOldSub->setFixedSize(50, 30);
        m_pOldSub->move(x, y);
        x += m_pOldSub->width() + 1;
        m_pNewOne->setFixedSize(50, 30);
        m_pNewOne->move(x, y);
        x += m_pNewOne->width();
        m_pOneMark->setFixedSize(33, 30);
        m_pOneMark->move(x, y);
        x += m_pOneMark->width() + 1;
        m_pNewTwo->setFixedSize(50, 30);
        m_pNewTwo->move(x, y);
        x += m_pNewTwo->width();
        m_pTwoMark->setFixedSize(33, 30);
        m_pTwoMark->move(x, y);
        y += m_pNewTwo->height() + 1;
        m_indexs.append(m_pIndex);
        m_oldSubs.append(m_pOldSub);
        m_newOnes.append(m_pNewOne);
        m_oneMarks.append(m_pOneMark);
        m_newTwos.append(m_pNewTwo);
        m_twoMarks.append(m_pTwoMark);
        setSubIndexFlag(m_indexs.count() - 1);
        m_pPage->update();
        m_pPage->setFixedSize(320, y);
        m_pView->resizeContents(m_pPage->width(), m_pPage->height());
        m_pPage->show();
        m_pPage->move(0, 0);
    }
}

void MSChooseErr::setSubIndexFlag(int index)
{
    m_indexs.at(index)->setPixmap(getLocalImg("red"));
    if (m_pErrFavorite->isSubCapture(index)) {
        m_indexs.at(index)->setPixmap(getLocalImg("green"));
        if (m_pErrFavorite->m_iSub1 == 0) {
            m_oneMarks.at(index)->setPixmap(getLocalImg("withoutDo"));
        } else if (m_pErrFavorite->m_iSub1 == 1) {
            m_pOneRight[index] = true;
            m_oneMarks.at(index)->setPixmap(getLocalImg("rightMark"));
        } else if (m_pErrFavorite->m_iSub1 == 2) {
            m_oneMarks.at(index)->setPixmap(getLocalImg("halfRightMark"));
        } else {
            m_oneMarks.at(index)->setPixmap(getLocalImg("rongMark"));
        }
        if (m_pErrFavorite->m_iSub2 == 0) {
            m_twoMarks.at(index)->setPixmap(getLocalImg("withoutDo"));
        } else if (m_pErrFavorite->m_iSub2 == 1) {
            m_pTwoRight[index] = true;
            m_twoMarks.at(index)->setPixmap(getLocalImg("rightMark"));
        } else if (m_pErrFavorite->m_iSub2 == 2) {
            m_twoMarks.at(index)->setPixmap(getLocalImg("halfRightMark"));
        } else {
            m_twoMarks.at(index)->setPixmap(getLocalImg("rongMark"));
        }
    } else {
        if (m_pErrFavorite->m_iSub1 == 0) {
            m_oneMarks.at(index)->setPixmap(getLocalImg("withoutDo"));
        } else if (m_pErrFavorite->m_iSub1 == 1) {
            m_pOneRight[index] = true;
            m_oneMarks.at(index)->setPixmap(getLocalImg("rightMark"));
        } else if (m_pErrFavorite->m_iSub1 == 2) {
            m_oneMarks.at(index)->setPixmap(getLocalImg("halfRightMark"));
        } else {
            m_oneMarks.at(index)->setPixmap(getLocalImg("rongMark"));
        }
        if (m_pErrFavorite->m_iSub2 == 0) {
            m_twoMarks.at(index)->setPixmap(getLocalImg("withoutDo"));
        } else if (m_pErrFavorite->m_iSub2 == 1) {
            m_pTwoRight[index] = true;
            m_twoMarks.at(index)->setPixmap(getLocalImg("rightMark"));
        } else if (m_pErrFavorite->m_iSub2 == 2) {
            m_twoMarks.at(index)->setPixmap(getLocalImg("halfRightMark"));
        } else {
            m_twoMarks.at(index)->setPixmap(getLocalImg("rongMark"));
        }
    }
}

void MSChooseErr::m_pOldSubClicked()
{
    int index = ((MSLabel *)sender())->m_iState;
    m_pTest = new MSTester(this, tr("m_pTest"));
    if (!m_pTest)
        m_pTest = new MSTester(this, tr("m_pTest"));
    m_pTest->setCaption(tr("错题浏览"));
    m_iCurrTest = getSubTestNum(index);
    m_pTest->m_iMode = 1;
    m_pTest->m_iCurrArg = 0;
    m_pTest->m_range.m_iLast = m_pTest->m_range.m_iFirst = m_iCurrTest;
    m_pTest->LoadTest(m_iCurrTest);
    m_pTest->m_iCurrTest = m_iCurrTest;
    m_pTest->exec(true);
    if (m_pTest) {
        delete m_pTest;
        m_pTest = 0;
    }
}

void MSChooseErr::m_pNewOneClicked()
{
    int index = ((MSLabel *)sender())->m_iState;
    m_iCurrTest = getSubTestNum(index);
    if (!m_pTest)
        m_pTest = new MSTester(this, tr("m_pTest"));
    connect(m_pTest, SIGNAL(removeErrIndex(int,int,int)), this, SLOT(setErrIndex(int,int,int)));
    m_pTest->setCaption(tr("错题攻克"));
    m_pTest->m_iMode = 2;
    m_pTest->m_iCurrArg = 0;
    m_pTest->m_range.m_iLast = m_pTest->m_range.m_iFirst = m_iCurrTest;
    m_pTest->LoadFavConfigTest(MSErrFavorite::sublist[index], 0);
    m_pTest->m_iCurrTest = m_iCurrTest;
    m_pTest->exec(true);
    if (m_pTest) {
        delete m_pTest;
        m_pTest = 0;
    }
    if (m_bUpgrade)
        upgrade();
}

void MSChooseErr::m_pNewTwoClicked()
{
    int index = ((MSLabel *)sender())->m_iState;
    m_iCurrTest = getSubTestNum(index);
    if (!m_pTest)
        m_pTest = new MSTester(this, tr("m_pTest"));
    connect(m_pTest, SIGNAL(removeErrIndex(int,int,int)), this, SLOT(setErrIndex(int,int,int)));
    m_pTest->setCaption(tr("错题攻克"));
    m_pTest->m_iMode = 2;
    m_pTest->m_iCurrArg = 0;
    m_pTest->m_range.m_iLast = m_pTest->m_range.m_iFirst = m_iCurrTest;
    m_pTest->LoadFavConfigTest(MSErrFavorite::sublist[index], 1);
    m_pTest->m_iCurrTest = m_iCurrTest;
    m_pTest->exec(true);
    if (m_pTest) {
        delete m_pTest;
        m_pTest = 0;
    }
    if (m_bUpgrade)
        upgrade();
}

void MSChooseErr::setErrIndex(int index, int type, int result)
{
    if (!m_pErrFavorite)
        m_pErrFavorite = new MSErrFavorite;
    int i = m_pErrFavorite->searchIndexFromFile(index);
    m_pErrFavorite->setSubFlag(index, type, result);
#ifndef __mips__
    if (i < 0) // The vendor goes on with entry -1
        return;
#endif
    switch (result) {
    case 1:
        if (type == 0) {
            m_oneMarks.at(i)->setPixmap(getLocalImg("rightMark"));
            if (!m_pOneRight[i])
                m_pOneRight[i] = true;
        } else if (type == 1) {
            m_twoMarks.at(i)->setPixmap(getLocalImg("rightMark"));
            if (!m_pTwoRight[i])
                m_pTwoRight[i] = true;
        }
        if (m_pErrFavorite->getErrFavCount() <= 0) {
            emit captureAllSub();
            int last = getLastStep(MSGlobal::CurGradeName, MSGlobal::CurPublisherName);
            int curr = getCurrStep();
            if (last < curr) {
                m_bUpgrade = true;
                if (m_pTest) {
                    m_pTest->CallQuit(true);
                    setLoopFile("child_folder.mp3");
                }
                close();
            }
        }
        break;
    case 2:
        if (type == 0) {
            m_oneMarks.at(i)->setPixmap(getLocalImg("halfRightMark"));
            m_pErrFavorite->setSubFlag(index, 0, 2);
            if (m_pOneRight[i])
                m_pOneRight[i] = false;
        } else if (type == 1) {
            m_twoMarks.at(i)->setPixmap(getLocalImg("halfRightMark"));
            m_pErrFavorite->setSubFlag(index, 1, 2);
            if (m_pTwoRight[i])
                m_pTwoRight[i] = false;
        }
        break;
    case 3:
        if (type == 0) {
            m_oneMarks.at(i)->setPixmap(getLocalImg("rongMark"));
            m_pErrFavorite->setSubFlag(index, 0, 3);
            if (m_pOneRight[i])
                m_pOneRight[i] = false;
        } else if (type == 1) {
            m_twoMarks.at(i)->setPixmap(getLocalImg("rongMark"));
            m_pErrFavorite->setSubFlag(index, 1, 3);
            if (m_pTwoRight[i])
                m_pTwoRight[i] = false;
        }
        break;
    }
    if (m_pOneRight[i] || m_pTwoRight[i])
        m_indexs.at(i)->setPixmap(getLocalImg("green"));
    else
        m_indexs.at(i)->setPixmap(getLocalImg("red"));
}

MSChooseErr::MSChooseErr(QWidget *parent, const char *name)
    : NMQDialog(parent, name)
{
    m_pErrFavorite = 0;
    m_pTest = 0;
    m_pOneRight = 0;
    m_pTwoRight = 0;
    if (!name)
        setName("MSChooseErr");
    SetCustomButtons(1);
    setFont(QFont("times", 16));
    QPixmap pm = getLocalImg("guideBackGround");
    m_pGuideBtn = new NK2PushButton(pm, pm, pm, this);
    m_pView = new QScrollView(this, "listView");
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pGuideBtn->setFixedSize(257, 46);
    m_pView->setFixedWidth(m_pGuideBtn->width());
    connect(m_pGuideBtn, SIGNAL(clicked()), this, SLOT(guideBtnClicked()));
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addSpacing(5);
    layout->addWidget(m_pGuideBtn);
    layout->addSpacing(5);
    layout->addWidget(m_pView);
    layout->addSpacing(5);
    languageChange();
    setBackgroundPixmap(getLocalImg("background"));
    m_iCurrTest = -1;
    m_iCount = 0;
    m_indexs.clear();
    m_oldSubs.clear();
    m_newOnes.clear();
    m_oneMarks.clear();
    m_newTwos.clear();
    m_twoMarks.clear();
    m_bUpgrade = false;
}

QImage MSChooseErr::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    int down = 0;
    if (state & 1)
        down = (state & 2) ? 1 : 0;
    QString name = "";
    if (button == 4) {
        name = getImageNameForSounder(down);
    }
    return getLocalImg(name).convertToImage();
}

void MSChooseErr::guideBtnClicked()
{
    MS_StudyGuidancePlayer(4, "");
}

QString MSChooseErr::GetButtonTip(WindowDecorationInterface::Button button)
{
    if (button == 4)
        return tr("声音模式");
    return NMTitleButtonsInterface::GetButtonTip(button);
}

void MSChooseErr::languageChange()
{
    QString section = MSErrFavorite::m_currSection;
    section = getsectionStr(tr(section), MSGlobal::ScreenWidth - 165);
    setCaption(tr("错题列表:") + section);
    m_pGuideBtn->setButtonText(tr("使用指南"));
}

void MSChooseErr::ButtonClicked(WindowDecorationInterface::Button button)
{
    if (button == 4) {
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
    }
}

int MSChooseErr::getSubTestNum(int index)
{
    if (!m_pErrFavorite)
        m_pErrFavorite = new MSErrFavorite;
    return m_pErrFavorite->ReadDataFromFile(index);
}

void MSChooseErr::upgrade()
{
    MSUpGradeDlg *dlg = new MSUpGradeDlg(0, 0, true);
    dlg->iniData(0, 0);
    dlg->exec(true);
    delete dlg;
    emit captureAllSub();
}
