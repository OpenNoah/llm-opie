#include "msmycollection.h"
#include "mstextbox.h"
#include "msmenuview.h"
#include "mskecbutton.h"
#include "msfavorites.h"
#include "mscollectsubjectlist.h"
#include "msportbylabel.h"
#include "msglobal.h"
#include "mathsyncdriver.h"
#include "msuserinfodoc.h"
#include <qapplication.h>
#include <qlayout.h>
#include <iostream>

MSMyCollection::~MSMyCollection()
{
    if (m_pDriver) {
        while (m_pDriver->backDir())
            m_pDriver->backDir();
        m_pDriver->cdDirAbsPath(m_strPath);
    }
    if (m_pFavorites) {
        delete m_pFavorites;
        m_pFavorites = 0;
    }
    m_pView->m_buttons.clear();
    m_sections.clear();
    m_chapters.clear();
    if (m_pText) {
        delete m_pText;
        m_pText = 0;
    }
    if (m_pView) {
        delete m_pView;
        m_pView = 0;
    }
    if (m_pChapterBox) {
        delete m_pChapterBox;
        m_pChapterBox = 0;
    }
}

MSMyCollection::MSMyCollection(QWidget *parent, const char *name)
    : NMQDialog(parent, name), m_pFavorites(0), m_pText(0)
{
    qApp->installEventFilter(this);
    SetCustomButtons(2);
    qApp->installEventFilter(this);
    if (parent)
        setFont(parent->font());
    if (!name)
        setName("MSMyCollection");
    m_pChapterBox = new MSTextBox(this, "showChapter");
    connect(m_pChapterBox, SIGNAL(click()), this, SLOT(setSection()));
    m_pView = new MSMenuView(this, "m_pView");
    connect(m_pView, SIGNAL(ButtonClicked(int)), this, SLOT(m_pNodeClicked(int)));
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(m_pChapterBox);
    layout->addWidget(m_pView);
    setBackgroundPixmap(getLocalImg("background"));
    languageChange();
    m_strPath = QString::null;
    m_chapters.setAutoDelete(true);
    m_sections.setAutoDelete(true);
    m_chapters.clear();
    m_sections.clear();
    init();
}

void MSMyCollection::init()
{
    if (!m_pDriver) {
        showMSG(this, tr("没有可用资源包。"), 10);
        QApplication::postEvent(this, new QCloseEvent);
        return;
    }
    m_strPath = m_pDriver->getPath();
    m_pChapterBox->m_items.setAutoDelete(true);
    m_chapters.clear();
    m_pChapterBox->m_items.clear();
    m_chapters = getChaptersByGrade(MSGlobal::CurPublisherName, MSGlobal::CurGradeName);
    for (int i = 0; i < m_chapters.count(); i++) {
        if (!m_chapters.at(i)->isNull())
            m_pChapterBox->AddItem(tr(strAddChapterPrefix(*m_chapters.at(i))));
    }
}

void MSMyCollection::isBtnUsable()
{
    if (!m_pFavorites)
        m_pFavorites = new MSFavorites;
    if (!m_pFavorites->ReadDataFromFile()) {
        for (int i = 0; i < m_sections.count(); i++) {
            m_pView->m_buttons.at(i)->setEnabled(false);
            m_pView->m_buttons.at(i)->m_bFocus = false;
        }
    } else {
        for (int i = 0; i < m_sections.count(); i++) {
            if (!m_sections.at(i)->isNull()) {
                m_pFavorites->getValidSubList(*m_sections.at(i));
                if (MSFavorites::accordCount > 0) {
                    m_pView->m_buttons.at(i)->setText(tr(*m_sections.at(i)));
                    m_pView->m_buttons.at(i)->m_iNumber = MSFavorites::accordCount;
                    m_pView->m_buttons.at(i)->setEnabled(true);
                    update();
                } else {
                    m_pView->m_buttons.at(i)->setEnabled(false);
                    m_pView->m_buttons.at(i)->m_bFocus = false;
                }
            } else {
                m_pView->m_buttons.at(i)->setEnabled(false);
                m_pView->m_buttons.at(i)->m_bFocus = false;
            }
        }
    }
}

void MSMyCollection::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 5:
        {
            MSPortByLabel *dlg = new MSPortByLabel(this);
            dlg->exec(true);
            if (dlg)
                delete dlg;
            isBtnUsable();
        }
        break;
    case 4:
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
        break;
    }
}

bool MSMyCollection::eventFilter(QObject *o, QEvent *e)
{
    if (isActiveWindow()) {
        if (e->type() == QEvent::KeyRelease) {
            switch (((QKeyEvent *)e)->key()) {
            case Key_Left:
                m_pChapterBox->onLeft();
                return true;
            case Key_Right:
                m_pChapterBox->onRight();
                return true;
            case Key_Up:
                m_pView->FocusButtonBackward();
                return true;
            case Key_Down:
                m_pView->FocusButtonForward();
                return true;
            case Key_Enter:
                m_pNodeClicked(m_pView->m_iCurrent);
                return true;
            }
        } else if (e->type() == QEvent::KeyPress) {
            switch (((QKeyEvent *)e)->key()) {
            case Key_Left:
            case Key_Right:
            case Key_Enter:
                return true;
            }
        }
    }
    return QObject::eventFilter(o, e);
}

void MSMyCollection::setSection()
{
    m_pView->m_buttons.setAutoDelete(true);
    m_sections.clear();
    m_pView->m_buttons.clear();
    QString chapter = *m_chapters.at(m_pChapterBox->m_iCurrent);
    MSFavorites::ChapterName = chapter;
    m_sections = getLitterChapterssByChapter(MSGlobal::CurPublisherName, MSGlobal::CurGradeName, chapter);
    if (m_sections.count() == 0) {
        for (int i = 0; i < 4; i++) {
            m_pView->AddItem("");
            m_pView->m_buttons.at(i)->setEnabled(false);
        }
    } else {
        for (int i = 0; i < m_sections.count(); i++) {
            m_pView->setFixedSize(278, 156);
            m_pView->AddItem(tr(*m_sections.at(i)));
            m_pView->setFocus();
        }
        if (m_sections.count() < 4) {
            int count = m_sections.count();
            for (int i = count; i < 4; i++) {
                m_pView->AddItem("");
                m_pView->m_buttons.at(i)->setEnabled(false);
            }
        }
        isBtnUsable();
    }
}

void MSMyCollection::m_pNodeClicked(int index)
{
    if (index < 0)
        return;
    MSCollectSubjectList::s_iErrorType = 0;
    MSCollectSubjectList::s_strSection = QString::null;
    MSCollectSubjectList::s_strSection += *m_sections.at(index);
    if (m_pDriver) {
        m_pDriver->backDir();
        m_pDriver->backDir();
        m_pDriver->cdDir(*m_chapters.at(m_pChapterBox->m_iCurrent));
        m_pDriver->cdDir(*m_sections.at(index));
    }
    if (!m_pFavorites)
        m_pFavorites = new MSFavorites;
    m_pFavorites->getValidSubList(MSCollectSubjectList::s_strSection);
    MSCollectSubjectList *dlg = new MSCollectSubjectList(this);
    connect(dlg, SIGNAL(usableFalse()), this, SLOT(setBtnIsUsable()));
    dlg->getListSubNum(m_pFavorites, MSFavorites::accordCount);
    if (MSFavorites::accordCount > 0) {
        dlg->setListContent(1);
        dlg->exec(true);
    }
    if (dlg)
        delete dlg;
    MSCollectSubjectList::s_iErrorType = 0;
    MSCollectSubjectList::s_strSection = QString::null;
    isBtnUsable();
}

QImage MSMyCollection::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    int down = 0;
    if (state & 1)
        down = (state & 2) ? 1 : 0;
    QString name = "";
    if (button == 4) {
        name = getImageNameForSounder(down);
    } else if (button == 5) {
        if (down)
            name = "byLabel_clk";
        else
            name = "byLabel";
    }
    return getLocalImg(name).convertToImage();
}

void MSMyCollection::languageChange()
{
    setCaption(tr("我的收藏"));
    m_pView->viewport()->setBackgroundColor(white);
}

QString MSMyCollection::GetButtonTip(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 5:
        return tr("按标签排序");
    case 4:
        return tr("声音模式");
    default:
        return NMTitleButtonsInterface::GetButtonTip(button);
    }
}

int MSMyCollection::GetButtonWidth(WindowDecorationInterface::Button button)
{
    if (button == 5)
        return 75;
    return NMTitleButtonsInterface::GetButtonWidth(button);
}

void MSMyCollection::setBtnIsUsable()
{
    m_pView->getFocusButton()->m_iNumber = -1;
    update();
    m_pView->getFocusButton()->setEnabled(false);
}
