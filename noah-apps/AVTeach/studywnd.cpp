#include <qaccel.h>
#include <qfont.h>
#include <qhbox.h>
#include <qlabel.h>
#include <qtextcodec.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "answertab.h"
#include "avtglobal.h"
#include "nk2tabbar.h"
#include "nk2tabitem.h"
#include "pkgselector.h"
#include "studywnd.h"
#include "viewsheet.h"
#include "vlesson.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#include <qpe/noahpage.h>
#endif

extern const char *pAVTAPPName[];

StudyWnd::StudyWnd(tagDir *dir, QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 9, true), m_dir(dir)
{
    m_current = -1;
    initUI();
}

// Vendor bug: m_pages is not deleted
StudyWnd::~StudyWnd()
{
#ifdef NOAH_HOST_PORT
    noahRemoveAll(TEMP_DIR);
    delete[] m_pages;
#else
    char cmd[128];
    sprintf(cmd, "rm -f %s*", TEMP_DIR.ascii());
    system(cmd);
#endif
}

void StudyWnd::initUI()
{
    setName(pAVTAPPName[GetCurrentSubjectID()]);
#ifdef NOAH_HOST_RESIZE         // the rest is below the screen
    setFixedSize(320, 214);
#else
    setFixedSize(320, 240);
#endif
    if (m_dir)
        setCaption(QTextCodec::codecForName("GBK")->toUnicode(m_dir->name));
    else
        setCaption(tr("视频学习"));
    setBackgroundPixmap(avtLoadPixmap("background"));
    m_pages = 0;
    QAccel *accel = new QAccel(this);
    m_tabBar = new NK2TabBar(this);
    m_tabBar->setFixedSize(320, 21);
    m_tabBar->move(0, 0);
    QFont f(m_tabBar->font());
    f.setPointSize(12);
    m_tabBar->setFont(f);
    connect(m_tabBar, SIGNAL(selected(int)), this, SLOT(procSelectTab(int)));
    accel->connectItem(accel->insertItem(Key_Left), m_tabBar, SLOT(leftbtnClicked()));
    accel->connectItem(accel->insertItem(Key_Right), m_tabBar, SLOT(rightbtnClicked()));
    m_box = new QHBox(this);
    m_box->setFixedSize(320, 193);
    m_box->move(0, 21);
#ifdef NOAH_HOST_RESIZE
    NoahPage *page = new NoahPage(this);
    page->add(m_tabBar, 0, 0, NoahPage::End, 21);
    page->add(m_box, 0, 21, NoahPage::End, NoahPage::End);
#endif
    initTabBar();
    if (m_tabBar->count() != 0)
        m_tabBar->setCurrentItem(0);
    setFocusProxy(m_tabBar);
    m_tabBar->setFocus();
}

void StudyWnd::initTabBar()
{
    QString text;
    QPixmap normal = avtLoadPixmap("tabitem");
    QPixmap clicked = avtLoadPixmap("tabitem_clk");
    if (m_dir && m_dir->count != 0) {
        for (int i = 0; i < m_dir->count; i++) {
            text = QTextCodec::codecForName("GBK")->toUnicode(m_dir->child[i].name);
            NK2TabItem *item = new NK2TabItem(text, m_tabBar->count(), "nk2tabitem", "nk2tabitem_clk");
            item->setFixedWidth(clicked.width());
            item->setDownPixmapData(normal);
            item->setNormalPixmapData(clicked);
            m_tabBar->insertItem(item);
        }
        m_pages = new intptr_t[m_dir->count];
        memset(m_pages, 0, m_dir->count * sizeof(intptr_t));
        m_tabBar->reNew();
    }
}

void StudyWnd::procSelectTab(int no)
{
    if (!m_pages)
        return;
    if (m_current != -1)
        ((QWidget *)m_pages[m_current])->hide();
    if (!m_pages[no]) {
        if (m_dir && m_dir->count > 0) {
            no = QMIN(QMAX(no, 0), m_dir->count - 1);
            tagDir *dir = &m_dir->child[no];
            switch (dir->type) {
            case '1': {
                tagAvxInfo *info = GetAvxByDir(dir->parent);
                if (info) {
                    QCString fileName = QTextCodec::codecForName("GBK")->fromUnicode(info->fileName);
                    VLesson *lesson = new VLesson(fileName, m_box);
                    m_pages[no] = (intptr_t)lesson;
                } else {
                    QString s = tr("<font size=5>没有发现视频文件,请登录以下网站下载<br/><br/></font><font size=8><a href=\"www.noahedu.com\"> http://www.noahedu.com</a></font>");
                    QLabel *label = new QLabel(s, m_box);
                    m_pages[no] = (intptr_t)label;
                    label->setTextFormat(Qt::RichText);
                    ((QLabel *)m_pages[no])->setAlignment(Qt::AlignCenter);
                }
                break;
            }
            case '2': {
                AnswerTab *tab = new AnswerTab(dir, m_box);
                m_pages[no] = (intptr_t)tab;
                break;
            }
            default: {
                ViewSheet *sheet = new ViewSheet(dir, m_box);
                m_pages[no] = (intptr_t)sheet;
            }
            }
        } else {
            QWidget *widget = new QWidget(this);
            m_pages[no] = (intptr_t)widget;
        }
    }
    setFocusProxy((QWidget *)m_pages[no]);
    ((QWidget *)m_pages[no])->setFocus();
    ((QWidget *)m_pages[no])->show();
    m_current = no;
}
