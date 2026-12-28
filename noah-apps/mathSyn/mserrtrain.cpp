#include "mserrtrain.h"
#include "mstextbox.h"
#include "msmenuview.h"
#include "mskecbutton.h"
#include "mserrfavorite.h"
#include "mschooseerr.h"
#include "msglobal.h"
#include "mathsyncdriver.h"
#include "msuserinfodoc.h"
#include <qapplication.h>
#include <qlayout.h>
#include <iostream>

void MSErrTrain::m_pNodeClicked(int index)
{
    if (index < 0)
        return;
    if (m_pDriver) {
        m_pDriver->backDir();
        m_pDriver->backDir();
        m_pDriver->cdDir(*m_chapters.at(m_pChapterBox->m_iCurrent));
        m_pDriver->cdDir(*m_sections.at(index));
    }
    if (!m_pErrFavorite) {
        m_pErrFavorite = new MSErrFavorite;
    } else {
        MSErrFavorite::subcount = 0;
        if (MSErrFavorite::sublist) {
            delete[] MSErrFavorite::sublist;
            MSErrFavorite::sublist = 0;
        }
    }
    MSErrFavorite::m_currSection = *m_sections.at(index);
    if (m_pErrFavorite->ReadDataFromFile()) {
        MSChooseErr *dlg = new MSChooseErr(this);
        dlg->getListSubNum(m_pErrFavorite, MSErrFavorite::subcount);
        connect(dlg, SIGNAL(captureAllSub()), this, SLOT(setBtnIsUsable()));
        dlg->exec(true);
        if (dlg)
            delete dlg;
        isBtnUsable();
    }
}

MSErrTrain::~MSErrTrain()
{
    if (m_pDriver) {
        while (m_pDriver->backDir())
            m_pDriver->backDir();
        m_pDriver->cdDirAbsPath(m_strPath);
    }
    m_pView->m_buttons.clear();
    m_sections.clear();
    m_chapters.clear();
    if (m_pErrFavorite) {
        delete m_pErrFavorite;
        m_pErrFavorite = 0;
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

bool MSErrTrain::eventFilter(QObject *o, QEvent *e)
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

void MSErrTrain::init()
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

void MSErrTrain::setSection()
{
    m_pView->m_buttons.setAutoDelete(true);
    m_sections.clear();
    m_pView->m_buttons.clear();
    QString chapter = *m_chapters.at(m_pChapterBox->m_iCurrent);
    MSErrFavorite::m_currChapter = chapter;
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

QImage MSErrTrain::GetButtonImage(WindowDecorationInterface::Button button, int state) const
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

MSErrTrain::MSErrTrain(QWidget *parent, const char *name)
    : NMQDialog(parent, name), m_pErrFavorite(0), m_iReserved1(0)
{
    qApp->installEventFilter(this);
    SetCustomButtons(1);
    if (parent)
        setFont(parent->font());
    if (!name)
        setName("MSErrTrain");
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
    m_iReserved2 = 0;
    m_bReserved3 = false;
}

void MSErrTrain::isBtnUsable()
{
    if (!m_pErrFavorite)
        m_pErrFavorite = new MSErrFavorite;
    for (int i = 0; i < m_sections.count(); i++) {
        if (!m_sections.at(i)->isNull()) {
            m_pView->m_buttons.at(i)->setText(tr(*m_sections.at(i)));
            int count = m_pErrFavorite->getErrCurrCount(*m_sections.at(i));
            if (count > 0) {
                m_pView->m_buttons.at(i)->m_iNumber = count;
                m_pView->m_buttons.at(i)->setEnabled(true);
                update();
            } else if (count == 0) {
                m_pView->m_buttons.at(i)->m_iNumber = 0;
                m_pView->m_buttons.at(i)->setEnabled(true);
                update();
            } else {
                m_pView->m_buttons.at(i)->setEnabled(false);
                m_pView->m_buttons.at(i)->m_bFocus = false;
            }
        }
    }
}

void MSErrTrain::setBtnIsUsable()
{
    m_pView->getFocusButton()->m_iNumber = 0;
    updateImage();
    playSound("child_folder.mp3");
}

void MSErrTrain::languageChange()
{
    setCaption(tr("错题特训"));
    m_pView->viewport()->setBackgroundColor(white);
}

void MSErrTrain::ButtonClicked(WindowDecorationInterface::Button button)
{
    if (button == 4) {
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
    }
}

QString MSErrTrain::GetButtonTip(WindowDecorationInterface::Button button)
{
    if (button == 4)
        return tr("声音模式");
    return NMTitleButtonsInterface::GetButtonTip(button);
}
