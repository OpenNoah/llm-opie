// HBViewMenu (see hbviewmenu.h).

#include "hbviewmenu.h"
#include <qapplication.h>
#include <qlistview.h>
#include <qheader.h>
#include <qtextcodec.h>
#include <qstringlist.h>
#include <qpe/qpeapplication.h>
#include <stdlib.h>
#include <string.h>
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include "nk2inputdialog.h"
#include "nk2waitdialog.h"
#include "nk2config.h"
#include "nk2noh.h"
#include "hbpublic.h"
#include "hbresult.h"
#include "hbbookmark.h"
#include "hbreadhitdialog.h"
#include "hbfolderselected.h"
#include <qlayout.h>

void HBViewMenu::showEvent(QShowEvent *e)
{
    NK2Window::showEvent(e);
}

HBViewMenu::~HBViewMenu()
{
    HBResult::freeWindow();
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

void HBViewMenu::enterDir(tagDirContentStruct *dir, const QString &select)
{
    // RE: same behaviour, not instruction-identical: block order and registers.
    if (!dir)
        return;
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
            QListViewItem *item = new QListViewItem(m_list, after,
                QTextCodec::codecForName("GBK")->toUnicode(dir->items[i].name),
                QString("%1,%2").arg(offset).arg(size));
            item->setPixmap(0, *pix);
            if (current == 0 && i == 0)
                current = item;
            if (select != QString::null
                && select == QTextCodec::codecForName("GBK")->toUnicode(dir->items[i].name))
                current = item;
            after = item;
        }
    }
    wait->stop();
    delete wait;
    m_list->setCurrentItem(current);
    m_list->setContentsPos(0, m_list->itemPos(current));
    m_curDir = path;
    setCaption(m_curDir);
    m_btnUp->setEnabled(m_curDir != "/");
}

void HBViewMenu::enterDir(const QString &path, const QString &select)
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
        enterDir(&content, select);
        if (content.items)
            free(content.items);
    }
}

void HBViewMenu::procItemClicked(QListViewItem *item)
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
        QString select(QString::null);
        if (name == "..") {
            int p = dir.findRev("/");
            select = dir.right(dir.length() - p - 1);
            dir.truncate(p);
            if (dir.isEmpty())
                dir = "/";
        } else {
            if (dir.right(1) != "/")
                dir += QString("/");
            dir += name;
        }
        enterDir(dir, select);
    } else {
        HBResult::setTextPosition(0);
        NK2Config *cfg = new NK2Config(g_strBookmarkName);
        name = QString("%1,%2").arg(file.offset).arg(file.size);
        if (!cfg->groupIsEmpty(name)) {
            HBReadHitDialog *dlg = new HBReadHitDialog(this, 0);
            if (dlg->exec() == 1) {
                tagFileItemStruct mark = HBBookmark::selectFromBook(name, this);
                if (mark.offset != (nk2_ulong32)-1)
                    file = mark;
            }
            delete dlg;
            showMaximized();
            setActiveWindow();
        }
        delete cfg;
        if (file.offset != (nk2_ulong32)-1) {
            HBResult::showWindow(QString(""), file, this, 0);
        }
    }
}

void HBViewMenu::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    if (e->key() == Key_Escape && !m_curDir.isEmpty() && m_curDir != "/") {
        procBtnUpClicked();
        return;
    }
    NK2Window::keyPressEvent(e);
}

void HBViewMenu::initUI()
{
    setCaption(m_title);
    initTitleWidgets();
    m_unused = 0;
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    m_list = new QListView(this, 0);
    setCentralWidget(m_list);
    m_list->header()->hide();
    m_list->addColumn(QString("Name"));
    m_list->addColumn(QString("Index"));
    m_list->setAllColumnsShowFocus(true);
    m_list->setHScrollBarMode(QScrollView::AlwaysOff);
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
    m_folderPix = hbLoadPixmap(QString("folder"));
    m_filePix = hbLoadPixmap(QString("txt"));
    m_curDir = "";
    enterDir(QString("/"), QString::null);
    showMaximized();
}

void HBViewMenu::initTitleWidgets()
{
    m_btnSearch = new NK2SkinButton(customBar(), hbLoadPixmap(QString("search")),
                                    hbLoadPixmap(QString("search_clk")),
                                    hbLoadPixmap(QString("search_gry")), QString(""));
    connect(m_btnSearch, SIGNAL(clicked()), this, SLOT(procBtnSearchClicked()));
    m_btnUp = new NK2SkinButton(customBar(), hbLoadPixmap(QString("up")),
                                hbLoadPixmap(QString("up_clk")),
                                hbLoadPixmap(QString("up_gry")), QString(""));
    connect(m_btnUp, SIGNAL(clicked()), this, SLOT(procBtnUpClicked()));
}

HBViewMenu::HBViewMenu(const QString &title, QWidget *parent, const char *name)
    : NK2Window(parent, "menu", 0, 0), m_title(title)
{
    initUI();
}

void HBViewMenu::showWindow(const QString &title, QWidget *parent)
{
    HBViewMenu *w = new HBViewMenu(title, parent, 0);
    w->exec(true);
    delete w;
}

void HBViewMenu::procBtnSearchClicked()
{
    bool ok = false;
    static QString s_text("");
    NK2InputDialog::setPixmap(hbLoadPixmap(QString("bg_find")));
    s_text = NK2InputDialog::getText(tr("Search"),
                                     QTextCodec::codecForName("GBK")->toUnicode("请输入目录名称："),
                                     s_text, &ok, this, "input");
    if (!ok || s_text.isEmpty())
        return;
    char *folders = 0;
    ulong count = NK2_NOH_FolderSearch(QTextCodec::codecForName("GBK")->fromUnicode(s_text), "/",
                                     &folders);
    if (count != 0 && count != (ulong)-1) {
        tagDirContentStruct content;
        memset(&content, 0, sizeof(content));
        bool found;
        if (count == 1) {
            found = NK2_NOH_GetDirContent(folders, &content) != 0;
        } else {
            QStringList list;
            char *name = folders;
            for (ulong i = 0; i < count; i++) {
                list.append(QTextCodec::codecForName("GBK")->toUnicode(name));
                name += 256;
            }
            QString sel = HBFolderSelected::selected(list, this);
            if (sel == QString::null || sel == "") {
                if (folders) {
                    free(folders);
                    folders = 0;
                }
                return;
            }
            found = NK2_NOH_GetDirContent(QTextCodec::codecForName("GBK")->fromUnicode(sel),
                                          &content) != 0;
        }
        if (folders) {
            free(folders);
            folders = 0;
        }
        if (!found) {
            QString msg;
            if (!NK2_NOH_GetLastError())
                msg = QTextCodec::codecForName("GBK")->toUnicode("空文件夹！");
            else
                msg = QTextCodec::codecForName("GBK")->toUnicode(NK2_NOH_GetLastErrorString());
            NK2MessageBox::setCloseTime(2000);
            NK2MessageBox::information(this, QString::null, msg);
        } else {
            enterDir(&content, QString::null);
            if (content.items)
                free(content.items);
        }
    } else {
        QString msg = tr("Not found:") + "\n" + s_text;
        if (NK2_NOH_GetLastError())
            msg = QTextCodec::codecForName("GBK")->toUnicode(NK2_NOH_GetLastErrorString());
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, msg);
    }
}

void HBViewMenu::procBtnUpClicked()
{
    if (m_curDir == "/")
        return;
    QString dir(m_curDir);
    QString select = QString::null;
    int pos = dir.findRev("/");
    select = dir.right(dir.length() - pos - 1);
    dir.truncate(pos);
    enterDir(dir, select);
}
