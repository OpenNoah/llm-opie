#include <qlayout.h>
#include <qtextcodec.h>
#include <qvbox.h>
#include <stdlib.h>
#include <string.h>
#include "avtglobal.h"
#include "avtnotewidget.h"
#include "nk2pub.h"
#include "pkgselector.h"
#include "viewsheet.h"
#include "viewtabbar.h"

QList<tagAvxInfo> gs_allAvxPackageList;

/* The film of a lesson: a directory of the kind '1' in it has the number of the film package */
tagAvxInfo *GetAvxByDir(tagDir *dir)
{
    tagAvxInfo *info = 0;
    if (dir->count > 0) {
        for (int i = 0; i < dir->count; i++) {
            tagDir *d = &dir->child[i];
            if (d->type == '1') {
                char *text = AVT_GetTextByAddr(d->addr);
                QString id = QTextCodec::codecForName("GBK")->toUnicode(text);
                free(text);
                for (info = gs_allAvxPackageList.first(); info; info = gs_allAvxPackageList.next()) {
                    if (info->id == id)
                        return info;
                }
                break;
            }
        }
    }
    return info;
}

ViewSheet::ViewSheet(tagDir *dir, QWidget *parent, const char *name)
    : QWidget(parent, name), m_dir(dir), m_unused(0)
{
    ViewTabBar *tabBar = 0;
    m_current = -1;
    QVBoxLayout *layout = new QVBoxLayout(this);
    m_box = new QVBox(this);
    layout->addWidget(m_box);
    if (dir && dir->count > 0) {
        tabBar = new ViewTabBar(m_box);
        tabBar->setFixedHeight(30);
        tabBar->setBackgroundColor(Qt::white);
        for (int i = 0; i < dir->count; i++)
            tabBar->addTab(new QTab(QTextCodec::codecForName("GBK")->toUnicode(dir->child[i].name)));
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
    if (m_dir) {
        if (m_dir->count == 0)
            procSelectTab(0);
        else if (tabBar)
            tabBar->setCurrentTab(0);
    }
}

// Vendor bug: m_pages is not deleted
ViewSheet::~ViewSheet()
{
#ifndef __mips__
    delete[] m_pages;
#endif
}

void ViewSheet::procSelectTab(int no)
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

void ViewSheet::procLoadData(T_Dir *dir, int no)
{
    if (!dir)
        return;
    if (m_current != -1)
        ((AVTNoteWidget *)m_pages[m_current])->hide();
    if (!m_pages[no]) {
        AVTNoteWidget *widget = new AVTNoteWidget(m_box);
        m_pages[no] = (intptr_t)widget;
#ifndef NOAH_HOST_RESIZE
        widget->setFixedWidth(320);
#endif
        ((AVTNoteWidget *)m_pages[no])->view->setTextFormat(Qt::RichText);
        ((AVTNoteWidget *)m_pages[no])->view->setFrameStyle(QFrame::NoFrame);
        ((AVTNoteWidget *)m_pages[no])->view->setFrameShape(QFrame::NoFrame);
        char *text = AVT_GetTextByAddr(dir->addr);
        QString html = TextToHtml(text);
        free(text);
        ((AVTNoteWidget *)m_pages[no])->setText(html);
        if (dir->type == '4') {
            QString fileName = QTextCodec::codecForName("GBK")->toUnicode(AVT_GetPackageFileName());
            fileName += ".note";
            QString flag = QString("%1").arg(dir->pos);
            for (tagDir *d = dir->parent; d; d = d->parent)
                flag = QString("%1").arg(d->pos) + "_" + flag;
            ((AVTNoteWidget *)m_pages[no])->loadNotes(fileName, flag);
        } else {
            ((AVTNoteWidget *)m_pages[no])->hideControlButtons();
        }
    }
    setFocusProxy((QWidget *)m_pages[no]);
    ((AVTNoteWidget *)m_pages[no])->setFocus();
    ((AVTNoteWidget *)m_pages[no])->show();
    m_current = no;
}
