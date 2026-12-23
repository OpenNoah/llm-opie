/*
 * cclasslistwnd.cpp: CClassListWnd (see cclasslistwnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qiconview.h>
#include <qlabel.h>
#include <qpixmap.h>
#include <qscrollbar.h>
#include <qtextcodec.h>
#include <qpe/applnk.h>
#include <qpe/qpeapplication.h>
#include "cclasslistwnd.h"
#include "cpiclistwnd.h"
#include "gdglobal.h"
#include "nmcommondefs.h"
#include "tjengine.h"
#include "tts.h"

#define CLASS_NAME_SIZE 15
#ifdef NOAH_HOST_RESIZE
#define PAGE_FOLDERS    PageFolders()
#else
#define PAGE_FOLDERS    14
#endif

CClassListWnd::CClassListWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : CBaseWnd(parent, name, f, hasTaskBar)
{
    m_picDir = QString(GetPicDir());
#ifdef NOAH_HOST_RESIZE
    m_pView = 0;
    m_page = 14;
#endif
    setFixedSize(320, 220);

    m_pView = new QIconView(this);
    m_pView->setGeometry(0, 0, 320, 196);
    m_pView->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setStaticBackground(TRUE);
    m_pView->setArrangement(QIconView::LeftToRight);
    m_pView->setItemTextPos(QIconView::Right);
    m_pView->setSelectionMode(QIconView::Single);
    m_pView->setGridX(140);
    connect(m_pView, SIGNAL(clicked ( QIconViewItem *)), this, SLOT(clickedAtItem ( QIconViewItem *)));

    m_pScroll = new QScrollBar(this);
    m_pScroll->setGeometry(305, 0, 15, 196);
    m_pScroll->setTracking(TRUE);
    connect(m_pScroll, SIGNAL(valueChanged(int)), this, SLOT(OnScrollValueChanged(int)));

    QPixmap banner(Dict_qembed_findData("/pics/np1000/dict/deco_attrsbanner_bg.png"));
    m_pBanner = new QLabel(this);
    m_pBanner->setGeometry(0, 196, banner.width(), banner.height());
    m_pBanner->setPixmap(banner);
#ifdef NOAH_HOST_RESIZE
    m_pBanner->setScaledContents(TRUE);
#endif
    m_pBanner->setFocusPolicy(QWidget::ClickFocus);

    m_pPicListWnd = 0;
    m_pNames = 0;
    m_bInited = FALSE;
    m_classNum = 0;
    m_nameNum = 0;
    m_first = 0;
    qt_vendor_reserved = FALSE;
    showMaximized();
    setCaption(tr("DiagramWord"));
    setIcon(AppLnk(QPEApplication::qpeDir() + QString("apps/3Dictionary/graphicdic.desktop")).pixmap());
}

CClassListWnd::~CClassListWnd()
{
    if (m_pView) {
        delete m_pView;
        m_pView = 0;
    }
    if (m_pScroll) {
        delete m_pScroll;
        m_pScroll = 0;
    }
    if (m_pPicListWnd) {
        delete m_pPicListWnd;
        m_pPicListWnd = 0;
    }
    if (m_pNames) {
        free(m_pNames);
        m_pNames = 0;
    }
}

/* The first call also opens the data file and the TTS. */
void CClassListWnd::show()
{
    printf("===========CClassListWnd::show====9999==========\n");
    QString dir;
    QString fileName;
    if (!m_bInited) {
        InitData();
        QString ttsFile = QPEApplication::qpeDir() + "/data/tts/" + "Resource.dat";
        TTS_Init(ttsFile.ascii());
        dir = QString(GetAppPreDir());
        fileName = dir + "data/";
        printf("==========strFileName=====%s======\n", fileName.ascii());
    }
    m_bInited = TRUE;
    QWidget::show();
}

void CClassListWnd::InitData()
{
    m_timer.stop();
    char file[256];
    memset(file, 0, sizeof(file));
    strcpy(file, GD_DATA_USRDISK);
    if (!CheckFileIsExist(file)) {
        strcpy(file, GD_DATA_MMC);
        if (!CheckFileIsExist(file)) {
            strcpy(file, GetAppPreDir());
            strcat(file, GD_DATA_APP);
            CheckFileIsExist(file);
        }
    }
    TJ_EngineInit(file);
    m_classNum = TJ_GetMainClassNum();
    m_pScroll->setMinValue(0);
    m_pScroll->setMaxValue(m_classNum - 1);
    m_pScroll->setLineStep(2);
    m_pScroll->setPageStep(PAGE_FOLDERS);
    if (m_classNum != 0) {
        m_pNames = (char *)malloc((m_classNum + 1) * CLASS_NAME_SIZE);
        memset(m_pNames, 0, (m_classNum + 1) * CLASS_NAME_SIZE);
        m_nameNum = TJ_GetNMainName(1, m_classNum, m_pNames);
        ShowFolder();
    }
}

void CClassListWnd::OnScrollValueChanged(int value)
{
    printf("========CClassListWnd::OnScrollValueChanged==iValue===%d===\n", value);
    m_first = value;
    ShowFolder();
}

/* Fills the view with the folders from m_first on. */
void CClassListWnd::ShowFolder()
{
    QString text;
    if (!m_pNames)
        return;
    QPixmap folder(Dict_qembed_findData("/pics/np1000/dict/deco_folder.png"));
    m_pView->clear();
    char *names = m_pNames;
    for (int i = 0; m_nameNum > i; i++) {
        if (i == PAGE_FOLDERS || i + m_first >= m_nameNum)
            break;
        text = QTextCodec::codecForName("gbk")->toUnicode(names + (i + m_first) * CLASS_NAME_SIZE);
        QIconViewItem *item;
        /* Both branches are the same (vendor). */
        if (i < 9)
            item = new QIconViewItem(m_pView, QString(" %1 ").arg(text), folder);
        else
            item = new QIconViewItem(m_pView, QString(" %1 ").arg(text), folder);
        item->setPixmap(folder);
    }
}

void CClassListWnd::close()
{
    printf("===========CClassListWnd::close=============\n");
    TJ_EngineUninit();
    QWidget::close();
}

bool CClassListWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        switch (ke->key()) {
        case Key_Escape:
            qApp->closeAllWindows();
            break;
        /* Vendor bug: the test is the wrong way round. A page down goes to
           the last page, and from there back by a page. (With fewer than 14
           folders the last page's index is a huge unsigned number.) */
        case Key_PageDown:
        case Key_F10:
            printf("=======Key_PageDown====\n");
#ifdef NOAH_HOST_RESIZE
            m_first = QMIN((int)m_first + PAGE_FOLDERS, LastFirst());
#else
            if (m_first > m_nameNum - PAGE_FOLDERS)
                m_first -= PAGE_FOLDERS;
            else
                m_first = m_nameNum - PAGE_FOLDERS;
#ifndef __mips__
            if (m_nameNum < PAGE_FOLDERS)
                m_first = 0;
#endif
#endif
            m_pScroll->setValue(m_first);
            break;
        case Key_PageUp:
        case Key_F9:
            printf("=======Key_PageUp====\n");
            if (m_first > PAGE_FOLDERS)
                m_first -= PAGE_FOLDERS;
            else
                m_first = 0;
            m_pScroll->setValue(m_first);
            break;
        case Key_Left:
        case Key_Up:
            if (m_first > 0) {
                m_first--;
                m_pScroll->setValue(m_first);
            }
            break;
        case Key_Right:
        case Key_Down:
#ifdef NOAH_HOST_RESIZE
            if ((int)m_first < m_pScroll->maxValue()) {
#else
            if (m_first < m_nameNum - 1) {
#endif
                m_first++;
                m_pScroll->setValue(m_first);
            }
            break;
        case Key_Enter:
            printf("=======Key_Enter====\n");
            if (m_pView)
                clickedAtItem(m_pView->currentItem());
            break;
        }
    }
    return NMQWidget::event(e);
}

void CClassListWnd::closeEvent(QCloseEvent *e)
{
    TTS_PlayStop();
    TTS_Uninit();
    close();
    QWidget::closeEvent(e);
}

/* Opens the pictures of the subject. */
void CClassListWnd::clickedAtItem(QIconViewItem *item)
{
    printf("========CClassListWnd::clickedAtItem===========\n");
    if (!item)
        return;
    int index = m_pView->index(item);
    if (!m_pPicListWnd)
        m_pPicListWnd = new CPicListWnd(this, "Catalog", WType_TopLevel | WStyle_Dialog, FALSE);
    m_pPicListWnd->show();
    m_pPicListWnd->raise();
    int classId = index + 1;
    m_pPicListWnd->ShowPicList(classId + m_first);
}

/* Unused (vendor). */
void CClassListWnd::currentChangedAtItem(QIconViewItem *item)
{
    printf("========CClassListWnd::currentChangedAtItem===========\n");
    if (!item)
        return;
    int index = m_pView->index(item);
    printf("========Item======%d=====\n", index);
}

void CClassListWnd::paintEvent(QPaintEvent *)
{
}

#ifdef NOAH_HOST_RESIZE
/* The vendor's 14 at the device's size, else the rows and columns that fit. */
int CClassListWnd::PageFolders() const
{
    if (!m_pView || (width() <= 324 && height() >= 205 && height() <= 245))
        return 14;
    return QMAX((m_pView->width() - 15) / 145, 1) * QMAX(m_pView->height() / 28, 1);
}

int CClassListWnd::LastFirst() const
{
    return QMAX((int)m_nameNum - PageFolders(), 0);
}

/* Another size, other folders. */
void CClassListWnd::resizeEvent(QResizeEvent *e)
{
    CBaseWnd::resizeEvent(e);
    if (!m_pView || !m_pNames || PageFolders() == m_page)
        return;
    m_page = PageFolders();
    const int last = m_page == 14 ? (int)m_classNum - 1 : LastFirst();
    m_first = QMIN((int)m_first, last);
    m_pScroll->blockSignals(TRUE);
    m_pScroll->setRange(0, last);
    m_pScroll->setSteps(2, m_page);
    m_pScroll->setValue(m_first);
    m_pScroll->blockSignals(FALSE);
    ShowFolder();
}
#endif
