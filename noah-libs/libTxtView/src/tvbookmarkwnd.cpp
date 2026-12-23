// TVBookmarkWnd (see tvbookmarkwnd.h): vendor object 14.

#include "tvbookmarkwnd.h"
#include "tvviewwnd.h"
#include "tvmsgwnd.h"
#include "tvconfig.h"
#include "tvpublic.h"
#include "../../libTTS/dictmmap.h"
#include <qapplication.h>
#include <qtextcodec.h>
#include <qheader.h>
#include <qmessagebox.h>
#include <qwsmanager_qws.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <qpe/noahrootfs.h>

QString TVBookmarkWnd::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        return tr("delete");
    case WindowDecorationInterface::ExtraB:
        return tr("clear");
    default:
        return NMTitleButtonsInterface::GetButtonTip(b);
    }
}

int TVBookmarkWnd::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
    case WindowDecorationInterface::ExtraB:
        return 2;
    default:
        return NMTitleButtonsInterface::GetButtonIntervalWidth(b);
    }
}

int TVBookmarkWnd::GetButtonWidth(WindowDecorationInterface::Button b)
{
    // Vendor quirk: the own buttons get the default width too.
    switch (b) {
    case WindowDecorationInterface::ExtraA:
    case WindowDecorationInterface::ExtraB:
        return NMTitleButtonsInterface::GetButtonWidth(b);
    default:
        return NMTitleButtonsInterface::GetButtonWidth(b);
    }
}

QImage TVBookmarkWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    // Grey while the list is empty; _CLK while pressed (mouse over and clicked).
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (m_list->childCount() == 0)
            return tvLoadImage(QString("DELETE_GRY"));
        if ((state & QWSButton::MouseOver) && (state & QWSButton::Clicked))
            return tvLoadImage(QString("DELETE_CLK"));
        return tvLoadImage(QString("DELETE_NOR"));
    case WindowDecorationInterface::ExtraB:
        if (m_list->childCount() == 0)
            return tvLoadImage(QString("CLEAR_GRY"));
        if ((state & QWSButton::MouseOver) && (state & QWSButton::Clicked))
            return tvLoadImage(QString("CLEAR_CLK"));
        return tvLoadImage(QString("CLEAR_NOR"));
    default:
        return NMTitleButtonsInterface::GetButtonImage(b, state);
    }
}

QString TVBookmarkWnd::truncateTextWidth(QString &text)
{
    QString ret;
    QFontMetrics fm(font());
    if (fm.width(text) < 271)
        ret = text;
    else {
        int w = 0;
        for (int i = 0; i < text.length(); i++) {
            w += fm.width(text[i]);
            if (w < 260)
                ret += text[i];
            else {
                ret += QString("...");
                break;
            }
        }
    }
    return ret;
}

void TVBookmarkWnd::openBookmark(const char *path, long pos)
{
    if (!path)
        return;
    DictMap *map = (DictMap *)malloc(sizeof(DictMap));
    memset(map, 0, sizeof(DictMap));
    _DictMMap(path, map);
    if (!map->base) {
        // Vendor quirk: the malloc'd map is freed with delete (here and below).
        delete map;
        TVMsgWnd::showWindow(QObject::tr("read file failed\n"), 2000, 0);
        return;
    }

    // Bookmarks go to the general list, under the file's time and size.
    memset(gs_BookmarkInfo, 0, sizeof(gs_BookmarkInfo));
    memcpy(gs_BookmarkInfo, GeneralBookmarkName, strlen(GeneralBookmarkName));
    int fd = open(NOAH_PATH_C(path), O_RDONLY);
    if (fd == -1) {
        _UnmapDict(map);
        delete map;
        TVMsgWnd::showWindow(QObject::tr("open file failed\n"), 2000, 0);
        return;
    }
    struct stat st;
    fstat(fd, &st);
    if (::close(fd) == -1) {
        _UnmapDict(map);
        delete map;
        TVMsgWnd::showWindow(QObject::tr("close file failed\n"), 2000, 0);
        return;
    }
    sprintf(gs_BookmarkInfo + 256, "%ld_%ld", st.st_mtime, st.st_size);

    // The caption: the file name without directories and extension.
    int len = strlen(path);
    char *name = new char[len + 1];
    memset(name, 0, len + 1);
    for (int i = 0; i < len; i++) {
        if (path[i] == '/' || path[i] == '\\')
            memset(name, 0, len + 1);
        else
            name[strlen(name)] = path[i];
    }
    for (int i = strlen(name) - 1; i >= 0; i--) {
        if (name[i] == '.') {
            name[i] = '\0';
            break;
        }
    }

    TVConfig *cfg = new TVConfig(QString(gs_BookmarkInfo));
    cfg->setGroup(gs_FileId_GroupName);
    cfg->writeEntry(QString("%1").arg(QString(gs_BookmarkInfo + 256)),
                    QTextCodec::codecForName("GBK")->toUnicode(path));
    cfg->write(QString::null);
    delete cfg;

    TVViewWnd w(name, map->data, pos, 0, this, 0);
    w.exec(TRUE);
    delete[] name;
    _UnmapDict(map);
    delete map;
}

void TVBookmarkWnd::initUI()
{
    setCaption(tr("my bookmark"));
    qt_vendor_reserved = TRUE;
    SetCustomButtons(2);
    m_list = new QListView(this, 0);
    m_list->setGeometry(0, 0, 320, 214);
    setFocusProxy(m_list);
    m_list->header()->hide();
    m_list->addColumn(QString("Name"), -1);
    m_list->setAllColumnsShowFocus(TRUE);
    m_list->setHScrollBarMode(QScrollView::AlwaysOff);
    m_list->setColumnWidth(0, 304);
    m_list->setSelectionMode(QListView::Single);
    connect(m_list, SIGNAL(clicked(QListViewItem *)), this, SLOT(procItemClicked(QListViewItem *)));
}

// Repaints the title bar (the delete/clear buttons may turn grey).
#define TV_REPAINT_TITLE() \
    QApplication::postEvent(topData()->qwsManager, \
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE))

void TVBookmarkWnd::procDeleteClicked()
{
    QMessageBox mb(tr("delete"), tr("Do you want to delete this item?"), QMessageBox::Warning,
                   QMessageBox::Yes, QMessageBox::No | QMessageBox::Default | QMessageBox::Escape,
                   QMessageBox::NoButton, 0, 0, TRUE, WStyle_DialogBorder);
    if (mb.exec() == QMessageBox::No)
        return;
    TVBookMarkItem *item = (TVBookMarkItem *)m_list->currentItem();
    if (!item)
        return;
    if (item->m_type == 0) {
        // A file: its bookmarks and its entry.
        TVConfig cfg((QString(GeneralBookmarkName)));
        cfg.removeGroup(item->m_key);
        cfg.setGroup(gs_FileId_GroupName);
        cfg.removeEntry(item->m_key);
        cfg.write(QString::null);
    } else {
        TVConfig cfg((QString(GeneralBookmarkName)));
        cfg.setGroup(m_group);
        cfg.removeEntry(item->m_key);
        cfg.write(QString::null);
    }
    // Vendor quirk: the item is taken out of the list but not deleted.
    m_list->takeItem(m_list->currentItem());
    TV_REPAINT_TITLE();
}

void TVBookmarkWnd::loadBook()
{
    m_list->clear();
    TVConfig cfg((QString(GeneralBookmarkName)));
    cfg.setGroup(gs_FileId_GroupName);
    QStringList keys = cfg.readGroupKeys(gs_FileId_GroupName);
    for (QStringList::Iterator it = keys.begin(); it != keys.end(); ++it) {
        QString path = cfg.readEntry(*it);
        TVBookMarkItem *item = new TVBookMarkItem(m_list, path, *it, 0);
        // Shown: the file name without directories and extension.
        for (int i = path.length() - 1; i >= 0; i--) {
            if (path[i] == '/' || path[i] == '\\') {
                path = path.mid(i + 1, path.length() - i);
                break;
            }
        }
        int dot = path.findRev('.', -1, TRUE);
        if (dot != -1)
            path = path.mid(0, dot);
        item->setText(0, truncateTextWidth(path));
        item->setPixmap(0, tvLoadPixmap(QString("FOLDER_NOR")));
    }
}

TVBookmarkWnd::TVBookmarkWnd(QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, 0, FALSE)
{
    m_group = QString::null;
    m_path = QString::null;
    initUI();
    loadBook();
}

void TVBookmarkWnd::loadMark(QString group, QString path)
{
    m_list->clear();
    TVConfig cfg((QString(GeneralBookmarkName)));
    cfg.setGroup(group);
    QStringList keys = cfg.readGroupKeys(group);
    for (QStringList::Iterator it = keys.begin(); it != keys.end(); ++it) {
        QString text = cfg.readEntry(*it);
        TVBookMarkItem *item = new TVBookMarkItem(m_list, path, *it, 1);
        item->setText(0, truncateTextWidth(text));
        item->setPixmap(0, tvLoadPixmap(QString("BOOKMARK_NOR")));
    }
}

void TVBookmarkWnd::procClearClicked()
{
    QMessageBox mb(tr("delete"), tr("Do you want to delete all  items?"), QMessageBox::Warning,
                   QMessageBox::Yes, QMessageBox::No | QMessageBox::Default | QMessageBox::Escape,
                   QMessageBox::NoButton, 0, 0, TRUE, WStyle_DialogBorder);
    if (mb.exec() == QMessageBox::No)
        return;
    TVBookMarkItem *item = (TVBookMarkItem *)m_list->firstChild();
    if (!item)
        return;
    if (item->m_type == 0) {
        // The files: every group goes.
        TVConfig cfg((QString(GeneralBookmarkName)));
        cfg.removeAllGroup();
        cfg.write(QString::null);
        loadBook();
    } else {
        TVConfig cfg((QString(GeneralBookmarkName)));
        cfg.setGroup(m_group);
        cfg.removeGroup(m_group);
        cfg.write(QString::null);
        loadMark(m_group, m_path);
    }
    TV_REPAINT_TITLE();
}

void TVBookmarkWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (m_list->childCount() != 0)
            procDeleteClicked();
        break;
    case WindowDecorationInterface::ExtraB:
        if (m_list->childCount() != 0)
            procClearClicked();
        break;
    default:
        break;
    }
}

TVBookmarkWnd::TVBookmarkWnd(QString group, QString path, QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, 0, FALSE)
{
    m_group = group;
    m_path = path;
    initUI();
    loadMark(m_group, m_path);
}

void TVBookmarkWnd::showWindow(QString group, QString path, QWidget *parent)
{
    TVBookmarkWnd w(group, path, parent, "libTxtView_bookmarkwnd");
    w.exec(TRUE);
}

void TVBookmarkWnd::procItemClicked(QListViewItem *i)
{
    if (!i)
        return;
    TVBookMarkItem *item = (TVBookMarkItem *)i;
    if (item->m_type == 0)
        showWindow(item->m_key, item->m_value, this);
    else if (item->m_type == 1) {
        bool ok = FALSE;
        long pos = item->m_key.toLong(&ok, 10);
        if (!ok)
            pos = 0;
        openBookmark(QTextCodec::codecForName("GBK")->fromUnicode(item->m_value).data(), pos);
        loadMark(m_group, m_path);
    }
}

void TVBookmarkWnd::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Enter) {
        procItemClicked(m_list->currentItem());
        return;
    }
    NMQDialog::keyPressEvent(e);
}

void TVBookmarkWnd::showWindow(QWidget *parent)
{
    TVBookmarkWnd w(parent, "libTxtView_bookmarkwnd");
    w.exec(TRUE);
}
