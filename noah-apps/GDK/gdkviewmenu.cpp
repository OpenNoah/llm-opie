// GDKViewMenu (see gdkviewmenu.h).

#include <iostream>
#include "gdkviewmenu.h"
#include <qapplication.h>
#include <qlistview.h>
#include <qheader.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include <stdlib.h>
#include <string.h>
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include "nk2inputdialog.h"
#include "nk2waitdialog.h"
#include "nk2noh.h"
#include "gdkpublic.h"
#include "gdkpropreview.h"
#include "gdkviewall.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

static QColor s_white(Qt::white);       // unused

void GDKViewMenu::showEvent(QShowEvent *e)
{
    NK2Window::showEvent(e);
}

void GDKViewMenu::initTitleWidgets()
{
    m_btnSearch = new NK2SkinButton(customBar(), gdkLoadPixmap(QString("search")),
                                    gdkLoadPixmap(QString("search_clk")),
                                    gdkLoadPixmap(QString("search_gry")), tr("搜索目录"));
    connect(m_btnSearch, SIGNAL(clicked()), this, SLOT(procBtnSearchClicked()));
    m_btnUp = new NK2SkinButton(customBar(), gdkLoadPixmap(QString("up")),
                                gdkLoadPixmap(QString("up_clk")),
                                gdkLoadPixmap(QString("up_gry")), tr("返回"));
    connect(m_btnUp, SIGNAL(clicked()), this, SLOT(procBtnUpClicked()));
}

GDKViewMenu::~GDKViewMenu()
{
    if (m_list) {
        delete m_list;
        m_list = 0;
    }
    if (m_btnUp) {
        delete m_btnUp;
        m_btnUp = 0;
    }
    if (m_btnSearch) {
        delete m_btnSearch;
        m_btnSearch = 0;
    }
}

void GDKViewMenu::enterDir(tagDirContentStruct *dir)
{
    if (!dir->hasFolders) {
        GDKProPreview::showWindow(dir, QTextCodec::codecForName("GBK")->toUnicode(dir->path), this, 0);
    } else {
        QString path = QTextCodec::codecForName("GBK")->toUnicode(dir->path);
        if (path.right(1) == "/" && path.length() > 1)
            path.truncate(path.length() - 1);
        if (path.left(1) != "/")
            path.insert(0, QString("/"));
        if (path == m_curDir)
            return;
        QPixmap *pix = &m_folderPix;
        if (!dir->hasFolders)
            pix = &m_filePix;
        NK2WaitDialog *wait = new NK2WaitDialog(QString(""), this, "WaitDlg");
        wait->start();
        qApp->processEvents();
        m_list->clear();
        QListViewItem *current = 0;
        QListViewItem *after = 0;
        if (path != "/") {
            after = new QListViewItem(m_list, QString(".."), QString("%1,%2").arg((nk2_ulong32)-1).arg((nk2_ulong32)-1));
            after->setPixmap(0, m_folderPix);
            current = after;
        }
        {
            nk2_ulong32 offset = (nk2_ulong32)-1;
            nk2_ulong32 size = (nk2_ulong32)-1;
            for (ulong i = 0; i < dir->count; i++) {
                if (!dir->hasFolders) {
                    offset = dir->items[i].offset;
                    size = dir->items[i].size;
                }
                after = new QListViewItem(m_list, after,
                    QTextCodec::codecForName("GBK")->toUnicode(dir->items[i].name),
                    QString("%1,%2").arg(offset).arg(size));
                after->setPixmap(0, *pix);
                if (i == 0)
                    current = after;
            }
        }
        wait->stop();
        delete wait;
        m_list->setSelected(current, true);
        m_curDir = path;
        setCaption(m_curDir);
        m_btnUp->setEnabled(m_curDir != "/");
    }
}

void GDKViewMenu::enterDir(const QString &path)
{
    tagDirContentStruct content;
    memset(&content, 0, sizeof(content));
    if (!NK2_NOH_GetDirContent(QTextCodec::codecForName("GBK")->fromUnicode(path), &content)) {
        QString msg;
        if (!NK2_NOH_GetLastError())
            msg = QTextCodec::codecForName("GBK")->toUnicode("空文件夹！");
        else
            msg = QTextCodec::codecForName("GBK")->toUnicode(NK2_NOH_GetLastErrorString());
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, msg);
    } else {
        if (!content.hasFolders)
            GDKProPreview::showWindow(&content, path, this, 0);
        else
            enterDir(&content);
        if (content.items)
            free(content.items);
    }
}

void GDKViewMenu::procBtnUpClicked()
{
    if (m_curDir == "/")
        return;
    QString dir(m_curDir);
    dir.truncate(dir.findRev("/"));
    enterDir(dir);
}

void GDKViewMenu::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    if (e->key() == Key_Escape && !m_curDir.isEmpty() && m_curDir != "/") {
        procBtnUpClicked();
        return;
    }
    NK2Window::keyPressEvent(e);
}

void GDKViewMenu::initUI()
{
    setCaption(m_title);
    initTitleWidgets();
    setFixedSize(320, 214);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    m_list = new QListView(this, 0);
    m_list->setFixedSize(320, 214);
    setCentralWidget(m_list);
#ifdef NOAH_HOST_RESIZE
    m_page->add(m_list, 0, 0, NoahPage::End, NoahPage::End);
#endif
    m_list->header()->hide();
    m_list->addColumn(QString("Name"));
    m_list->addColumn(QString("Index"));
    m_list->setAllColumnsShowFocus(true);
    m_list->setHScrollBarMode(QScrollView::AlwaysOn);
    m_list->setColumnWidth(0, 320);
    m_list->setColumnWidthMode(1, QListView::Manual);
    m_list->setColumnWidth(1, 0);
    m_list->setSelectionMode(QListView::Single);
    m_list->setSorting(-1);
    QFont font(m_list->font());
    font.setPointSize(16);
    m_list->setFont(font);
    connect(m_list, SIGNAL(clicked(QListViewItem *)), this, SLOT(procItemClicked(QListViewItem *)));
    connect(m_list, SIGNAL(doubleClicked(QListViewItem *)), this, SLOT(procItemClicked(QListViewItem *)));
    connect(m_list, SIGNAL(returnPressed(QListViewItem *)), this, SLOT(procItemClicked(QListViewItem *)));
    m_curDir = "";
    enterDir(QString("/"));
}

GDKViewMenu::GDKViewMenu(const QString &title, QWidget *parent, const char *name)
    : NK2Window(parent, "menu", 1, 0), m_title(title)
{
    initUI();
}

void GDKViewMenu::showWindow(const QString &title, QWidget *parent)
{
    GDKViewMenu *w = new GDKViewMenu(title, parent, 0);
    w->exec(true);
    delete w;
}

void GDKViewMenu::procItemClicked(QListViewItem *item)
{
    if (!item)
        return;
    QString dir(m_curDir);
    QString name = item->text(0);
    QString index = item->text(1);
    tagFileItemStruct file;
    int pos = index.find(QChar(','));
    if (pos < 0) {
        file.offset = index.toUInt();
        file.size = (nk2_ulong32)-1;
    } else {
        file.offset = index.left(pos).toUInt();
        file.size = index.right(index.length() - pos - 1).toUInt();
    }
    if (file.offset == (nk2_ulong32)-1) {
        if (name == "..") {
            dir.truncate(dir.findRev("/"));
            if (dir.isEmpty())
                dir = "/";
        } else {
            if (dir.right(1) != "/")
                dir += QString("/");
            dir += name;
        }
        enterDir(dir);
    }
}

void GDKViewMenu::procBtnSearchClicked()
{
    bool ok = false;
    static QString s_text("");
    NK2InputDialog::setPixmap(gdkLoadPixmap(QString("bg_find")));
    s_text = NK2InputDialog::getText(tr("搜索"),
                                     QTextCodec::codecForName("GBK")->toUnicode("请输入目录名称："),
                                     s_text, &ok, this, "input");
    if (s_text == "test") {
        NK2WaitDialog *wait = new NK2WaitDialog(QString(""), this, "WaitDlg");
        wait->start();
        qApp->processEvents();
        GDKViewAll *w = new GDKViewAll(this, 0);
        wait->stop();
        delete wait;
        w->exec(true);
        delete w;
    }
    if (!ok || s_text.isEmpty())
        return;
    tagDirContentStruct content;
    memset(&content, 0, sizeof(content));
    if (!NK2_NOH_FolderSearch(QTextCodec::codecForName("GBK")->fromUnicode(s_text), "/", &content)) {
        QString msg = tr("没有找到:") + "\n" + s_text;
        if (NK2_NOH_GetLastError())
            msg = QTextCodec::codecForName("GBK")->toUnicode(NK2_NOH_GetLastErrorString());
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, msg);
    } else {
        enterDir(&content);
        if (content.items)
            free(content.items);
    }
}
