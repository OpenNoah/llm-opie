#include <qlayout.h>
#include <qtextcodec.h>
#include <qvbox.h>
#include <string.h>
#include "answersheet.h"
#include "answertab.h"
#include "nk2pub.h"
#include "viewtabbar.h"

AnswerTab::AnswerTab(tagDir *dir, QWidget *parent, const char *name)
    : QWidget(parent, name), m_dir(dir)
{
    ViewTabBar *tabBar = 0;
    m_current = -1;
    QVBoxLayout *layout = new QVBoxLayout(this);
    QVBox *box = new QVBox(this);
    layout->addWidget(box);
    if (m_dir && m_dir->count > 0) {
        tabBar = new ViewTabBar(box);
        tabBar->setFixedHeight(30);
        tabBar->setBackgroundColor(Qt::white);
        for (int i = 0; i < m_dir->count; i++)
            tabBar->addTab(new QTab(QTextCodec::codecForName("GBK")->toUnicode(m_dir->child[i].name)));
        connect(tabBar, SIGNAL(selected(int)), this, SLOT(procSelectTab(int)));
        m_pages = new intptr_t[m_dir->count];
        memset(m_pages, 0, m_dir->count * sizeof(intptr_t));
    } else {
#ifdef __mips__
        m_pages = new intptr_t(0);
#else
        m_pages = new intptr_t[1];
        m_pages[0] = 0;
#endif
    }
    m_box = new QVBox(box);
    if (m_dir) {
        if (m_dir->count == 0)
            procSelectTab(0);
        else if (tabBar)
            tabBar->setCurrentTab(0);
    }
}

// Vendor bug: m_pages is not deleted
AnswerTab::~AnswerTab()
{
#ifndef __mips__
    delete[] m_pages;
#endif
}

void AnswerTab::procSelectTab(int no)
{
    if (!m_dir)
        return;
    int count = m_dir->count;
    if (count == 0) {
        procLoadData(m_dir, 0);
    } else {
        if (no < 0)
            no = 0;
        if (no >= count)
            no = count - 1;
        procLoadData(&m_dir->child[no], no);
    }
}

void AnswerTab::procLoadData(T_Dir *dir, int no)
{
    if (!dir)
        return;
    if (m_current != -1)
        ((AnswerSheet *)m_pages[m_current])->hide();
    if (!m_pages[no])
    {
        AnswerSheet *sheet = new AnswerSheet(dir, m_box);
        m_pages[no] = (intptr_t)sheet;
    }
    ((AnswerSheet *)m_pages[no])->show();
    m_current = no;
}
