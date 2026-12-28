/*
 * FileSelectWnd.cpp: FileSelectWnd (see FileSelectWnd.h). The books are the .txt and
 * .noh files that find(1) finds; their list is kept in EBFileInfo.dat.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <qapplication.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qheader.h>
#include <qlabel.h>
#include <qmessagebox.h>
#include <qregexp.h>
#include <qstringlist.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qwindowsystem_qws.h>
#include <qwidgetlist.h>
#include <qpe/config.h>
#include <nmal.h>
#include <nmfilebrowser.h>
#include "FileSelectWnd.h"
#include "ReadOperationWnd.h"
#include "SearchFileNameByKeyWnd.h"
#include "WndController.h"

#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#include <qpe/noahrootfs.h>
#define access(name, mode) access(NOAH_PATH_C(name), mode)
#endif
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif

/* "Entertainment/Noah library" in GBK */
#define BOOK_DIR "\xd3\xe9\xc0\xd6/\xc5\xb5\xd1\xc7\xca\xe9\xd4\xb7/"
#define FLASH_BOOKS "/mnt/UsrDisk/" BOOK_DIR
#define CARD_BOOKS "/mnt/mmc/" BOOK_DIR
#define TMP_FILE "/Settings/searchTmpFile"

/* Vendor: the paths go to the shell as they are */
#ifndef NOAH_HOST_PORT
#define FIND_TXT "find %s -name '*.[Tt][Xx][Tt]' -type\tf >\t%s"
#define FIND_NOH "find %s  -name\t'*.[Nn][Oo][Hh]' -type f >> %s"
#endif

inline void FileSelectWnd::ClearList()
{
    m_list->setUpdatesEnabled(FALSE);
    m_list->clear();
    m_list->setUpdatesEnabled(TRUE);
    m_list->triggerUpdate();
    m_list->repaint();
}

inline void FileSelectWnd::RepaintTitle()
{
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

FileSelectWnd::FileSelectWnd(QWidget *parent) : AbstractWnd(parent)
{
    resize(320, 194);
    InitConstructData();
}

FileSelectWnd::~FileSelectWnd()
{
    if (m_timer)
        delete m_timer;
    if (m_hint)
        delete m_hint;
}

int FileSelectWnd::InitConstructData()
{
#ifndef __mips__
    m_busy = 0;
#endif
    m_list = 0;
    m_files = 0;
    m_info = 0;
    m_item = 0;
    m_unusedE8[0] = 0;
    m_unusedE8[1] = 0;
    m_unusedE8[2] = 0;
    m_unusedE8[3] = 0;
    m_browser = 0;
    m_search = 0;
    m_hint = 0;
    m_unusedFC[0] = 0;
    m_unusedFC[1] = 0;
    m_files = (T_FileInfo **)Malloc(sizeof(T_FileInfo *));
    if (!m_files) {
        delete WndController::Instance();
        return 0;
    }
    memset(m_files, 0, sizeof(T_FileInfo *));
    *m_files = 0;
#ifdef NOAH_HOST_RESIZE
    noahOwnLayout(this);
#else
    setFixedSize(320, 214);
#endif
    setCaption(QObject::tr("Noah EBook"));
    setName("FileSelectWnd");
    setGeometry(0, 26, 320, 214);
    if (!m_list) {
        m_list = new NMQListView(this);
        m_list->setGeometry(0, 0, 320, 214);
        m_list->addColumn("textFileId", 0);
        m_list->addColumn("id", 0);
        m_list->addColumn("fileName", 316);
        m_list->addColumn("dirPath", 0);
        m_list->setSorting(2, TRUE);
        m_list->setAllColumnsShowFocus(TRUE);
        m_list->setStaticBackground(TRUE);
        m_list->setHScrollBarMode(QScrollView::Auto);
        m_list->SetMode(2);
        m_list->clear();
        m_list->header()->hide();
        connect(m_list, SIGNAL(clicked(QListViewItem *)), this, SLOT(procDoubleClicked(QListViewItem *)));
        connect(m_list, SIGNAL(returnPressed(QListViewItem *)), this, SLOT(procDoubleClicked(QListViewItem *)));
    }
    setFocusProxy(m_list);
    SetCustomButtons(5);
    clearWFlags(WStyle_Minimize);
    setWFlags(getWFlags() | WStyle_ContextHelp);
    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(procTimeOut()));
    showMaximized();
    m_first = TRUE;
    QTimer::singleShot(0, this, SLOT(procCreateHint()));
    return 0;
}

int FileSelectWnd::FreeConstructData()
{
    return 0;
}

#ifdef NOAH_HOST_RESIZE
void FileSelectWnd::resizeEvent(QResizeEvent *e)
{
    AbstractWnd::resizeEvent(e);
    if (!m_list)
        return;
    m_list->setGeometry(0, 0, width(), height());
    AdjustColumnWidth();
    if (m_hint)
        m_hint->move((width() - m_hint->width()) / 2, (height() - m_hint->height()) / 2);
}
#endif

E_WndFlag FileSelectWnd::Flag()
{
    return WND_FILESELECT;
}

int FileSelectWnd::Activate()
{
    InitActivateData();
    if (m_item) {
        m_list->setCurrentItem(m_item);
        m_list->setSelected(m_item, TRUE);
    } else {
        QListViewItem *item = m_list->firstChild();
        if (item) {
            m_list->setCurrentItem(item);
            m_list->setSelected(item, TRUE);
        }
    }
    show();
    return 0;
}

int FileSelectWnd::Unactivate()
{
    hide();
    FreeActivateData();
    return 0;
}

/* Adds the files with key in their name. Not used: DealKeyWordsSearch() searches the list */
void FileSelectWnd::SearchFileNameByKey(const char *key)
{
#ifndef NOAH_HOST_PORT           // nobody calls it
    char command[256];
    char name[256];
    char path[256];
    char file[256];
    char line[255];

    memset(command, 0, sizeof(command));
    char tmp[] = TMP_FILE;
    sprintf(command, FIND_TXT, FLASH_BOOKS, tmp);
    system(command);
    sprintf(command, FIND_NOH, FLASH_BOOKS, tmp);
    system(command);
    sprintf(command, "find %s -name '*.[Tt][Xx][Tt]' -type\tf >> %s", "/mnt/mmc/", tmp);
    system(command);
    sprintf(command, "find %s -name '*.[Nn][Oo][Hh]' -type\tf >> %s", "/mnt/mmc/", tmp);
    system(command);
    QFile f(tmp);
    QStringList names;
    names.clear();
    if (f.open(IO_ReadOnly)) {
        QString unused1;
        QString unused2;
        while (f.readLine(line, 254) != -1) {
            QString text = QTextCodec::codecForName("gbk")->toUnicode(line);
            text.replace(QRegExp("[\r\n]"), "");
            memset(file, 0, sizeof(file));
            memset(file, 0, sizeof(file));
            strcpy(file, QTextCodec::codecForName("gbk")->fromUnicode(text));
            char *p = strrchr(file, '/');
            memset(path, 0, sizeof(path));
            memset(path, 0, sizeof(path));
            memset(name, 0, sizeof(name));
            memset(name, 0, sizeof(name));
            memmove(path, file, p - file + 1);
            memmove(name, p + 1, strlen(p) - 1);
            if (strstr(name, key))
                names.append(text);
        }
        f.close();
    }
    if (names.count() != 0) {
        if (QMessageBox::information(this, QObject::tr("Search File Information"), QObject::tr("Search File Yes"),
                                 QObject::tr("Yes"), QObject::tr("No")) == 0) {
            EB_GetUnUsedTextFileId(*m_files, &m_id);
            m_count = 0;
            m_busy = 1;
            QString title = QString::null;
            for (QStringList::Iterator it = names.begin(); it != names.end(); ++it) {
                QString text = *it;
                memset(name, 0, sizeof(name));
                memset(name, 0, sizeof(name));
                strcpy(name, QTextCodec::codecForName("gbk")->fromUnicode(text));
                char *p = strrchr(name, '/');
                memset(path, 0, sizeof(path));
                memset(path, 0, sizeof(path));
                memset(file, 0, sizeof(file));
                memset(file, 0, sizeof(file));
                memmove(path, name, p - name + 1);
                memmove(file, p + 1, strlen(p) - 1);
                if (CreateFileInfo(path, file, m_id)) {
                    title = QTextCodec::codecForName("gbk")->toUnicode(file);
                    title = title.left(title.length() - 4);
                    QListViewItem *item = new QListViewItem(m_list, QString("%1").arg(m_id), QString::null, title, path);
                    m_list->insertItem(item);
                    m_id++;
                    m_count++;
                }
            }
            QScrollBar *bar = m_list->verticalScrollBar();
            bar->setValue(bar->minValue());
            QListViewItem *item = m_list->firstChild();
            if (item) {
                m_list->setCurrentItem(item);
                m_list->setSelected(item, TRUE);
            }
            m_busy = 0;
        }
    } else {
        QMessageBox::information(this, QObject::tr("Search File Information"), QObject::tr("Search File No"),
                                 QObject::tr("Comfirm"));
    }
#endif
}


void FileSelectWnd::procHelp()
{
}

/* Not called */
int FileSelectWnd::IsReady()
{
    return 1;
}

/* Adds the file to the list, if it isn't there; the caller changes m_id then */
T_FileInfo *FileSelectWnd::CreateFileInfo(const char *path, const char *name, UINT32 id)
{
    char file[256];

    memset(file, 0, sizeof(file));
    memset(file, 0, sizeof(file));
    if (!path || !name || !path[0])
        return 0;
    unsigned short nameLen = strlen(name);
    unsigned short pathLen = strlen(path);
    if (path[strlen(path) - 1] == '/') {
        pathLen--;
        strcpy(file, path);
    } else {
        strcpy(file, path);
        strcat(file, "/");
    }
    strcat(file, name);
    if (EB_IsExistFileInfo(m_files, file))
        return 0;
    T_FileInfo *info = (T_FileInfo *)Malloc(sizeof(T_FileInfo));
    if (!info)
        return 0;
    memset(info, 0, sizeof(T_FileInfo));
    info->id = id;
    info->flag = 1;
    info->nameLen = nameLen + 1;
    info->pathLen = pathLen + 1;
    info->name = (char *)Malloc(nameLen + 1);
    if (!info->name) {
        free(info);
        return 0;
    }
    memset(info->name, 0, nameLen + 1);
    strcpy(info->name, name);
    info->path = (char *)Malloc(pathLen + 1);
    if (!info->path) {
        free(info->name);
        info->name = 0;
        free(info);
        return 0;
    }
    memset(info->path, 0, pathLen + 1);
    strncpy(info->path, path, pathLen);
    info->next = *m_files;
    *m_files = info;
    return info;
}

void FileSelectWnd::ShowSearchFileNameByKeyWnd()
{
    if (!m_search) {
        m_search = new SearchFileNameByKeyWnd(0, 0, 0, TRUE);
        connect(m_search, SIGNAL(SearchKeyWords(const QString &)), this, SLOT(DealKeyWordsSearch(const QString &)));
    }
    m_search->showMaximized();
}

void FileSelectWnd::SaveFiles(T_FileInfo *list)
{
    EB_SaveFileInfoList(&list);
}

/* Adds the books in dir and below */
void FileSelectWnd::SearchFiles(char *dir)
{
#ifdef NOAH_HOST_PORT
    QTextCodec *gbk = QTextCodec::codecForName("gbk");
    const QString from = gbk->toUnicode(dir);
    QStringList found = noahFind(from, "*.[Tt][Xx][Tt]") + noahFind(from, "*.[Nn][Oo][Hh]");
    for (QStringList::Iterator it = found.begin(); it != found.end(); ++it) {
        qApp->processEvents();
        if (!m_busy)
            return;
        QCString file = gbk->fromUnicode(*it);
        const int slash = file.findRev('/');
        if (file.length() > 250 || slash < 0 || QFileInfo(*it).isDir())
            continue;                   // the names have 256 bytes everywhere
        if (CreateFileInfo(file.left(slash + 1), file.mid(slash + 1), m_id)) {
            m_id++;
            m_count++;
        }
    }
#else
    char command[513];
    char file[256];
    char path[256];
    char name[256];
    char line[255];

    memset(command, 0, 512);
    char tmp[] = TMP_FILE;
    sprintf(command, "find\t%s -name '*.[Tt][Xx][Tt]'\t-type f\t> %s;find\t%s\t-name '*.[Nn][Oo][Hh]' -type f >>\t%s", dir,
            tmp, dir, tmp);
    system(command);
    QFile f(tmp);
    if (f.open(IO_ReadOnly)) {
        while (f.readLine(line, 254) != -1) {
            qApp->processEvents();
            if (!m_busy)
                return;
            QString text = QTextCodec::codecForName("gbk")->toUnicode(line);
            text.replace(QRegExp("[\r\n]"), "");
            memset(file, 0, sizeof(file));
            memset(file, 0, sizeof(file));
            strcpy(file, QTextCodec::codecForName("gbk")->fromUnicode(text));
            char *p = strrchr(file, '/');
            memset(path, 0, sizeof(path));
            memset(path, 0, sizeof(path));
            memset(name, 0, sizeof(name));
            memset(name, 0, sizeof(name));
            memmove(path, file, p - file + 1);
            memmove(name, p + 1, strlen(p) - 1);
            if (CreateFileInfo(path, name, m_id)) {
                m_id++;
                m_count++;
            }
        }
        f.close();
    }
#endif
}

void FileSelectWnd::RemoveIteminListView()
{
    QListViewItem *item = m_list->currentItem();
    if (!item)
        return;
    QListViewItem *above = item->itemAbove();
    m_list->setUpdatesEnabled(FALSE);
    m_list->takeItem(item);
    if (above) {
        m_list->setCurrentItem(above);
        m_list->setSelected(above, TRUE);
    }
    m_list->setUpdatesEnabled(TRUE);
    m_list->triggerUpdate();
    m_list->repaint();
}

UINT32 FileSelectWnd::GetTextWidth(const char *pcFileName)
{
    QPainter *dc = NM_GetDC(this);
    UINT32 len = strlen(pcFileName);
    UINT32 width = 0;
    UINT32 i = 0;

    while (i < len) {
        int unit = 0;
        if (NM_GetTextFirstUnitLen((const unsigned char *)pcFileName + i, 1, &unit)) {
            printf("\n==UINT32 FileSelectWnd::GetTextWidth(const char *pcFileName)==can\tnot\tGetTextWidth !==\n");
            return 0;
        }
        int fit = 0;
        NM_SIZE size = { 0, 0 };
        NM_GetTextExtentPoint(dc, pcFileName + i, unit, 0x7fffffff, &fit, 0, 0, &size);
        i += unit;
        width += size.cx;
    }
    return width;
}

/* Wide enough for the longest name */
void FileSelectWnd::AdjustColumnWidth()
{
#ifdef NOAH_HOST_RESIZE
    const int full = width();
    const int rows = 10 * height() / 214;
#else
    const int full = 320;
    const int rows = 10;
#endif
    int max = full;
    QListViewItem *item = m_list->firstChild();
    while (item) {
        char file[256];
        QString text = item->text(2);
        memset(file, 0, sizeof(file));
        memset(file, 0, sizeof(file));
        strcpy(file, QTextCodec::codecForName("gbk")->fromUnicode(text));
        UINT32 width = GetTextWidth(file);
        if (width > max)
            max = width;
        item = item->nextSibling();
    }
    if (max == full) {
        if (m_list->childCount() < rows)
            max = full - 4;
        else
            max = full - 20;
    }
    m_list->columnWidth(2);
    m_list->setColumnWidth(2, max);
}

/* Vendor: the name and the path of the book are not freed */
void FileSelectWnd::DeleteFileInfo(UINT32 id)
{
    T_FileInfo *after;
    T_FileInfo *info = *m_files;
    T_FileInfo *next = info->next;
    if (info->id == id) {
        free(info);
        *m_files = next;
    } else if (next) {
        do {
            after = next->next;
            if (next->id == id) {
                free(next);
                info->next = after;
                break;
            }
            info = next;
            next = after;
        } while (next);
    }
    if (!EB_GetFileNUM(m_files)) {
        ClearList();
        NM_DeleteFile(QString(EB_FILEINFO_FILE).ascii());
        NM_DeleteFile(QString(EB_BOOKMARK_FILE).ascii());
    } else {
        EB_ClearBookmark(id);
        RemoveIteminListView();
    }
}

QString FileSelectWnd::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch ((int)b) {
    case 8:
        tip = QObject::tr("Add Selected  file");
        break;
    case 7:
        tip = QObject::tr("Auto Add All File");
        break;
    case 6:
        tip = QObject::tr("Delete currunt  file");
        break;
    case 5:
        tip = QObject::tr("Delete All File");
        break;
    case 4:
        tip = QObject::tr("Search File By Key");
        break;
    }
    return tip;
}

void FileSelectWnd::procAutoAdd()
{
    EB_GetUnUsedTextFileId(*m_files, &m_id);
    m_busy = 1;
    m_count = 0;
    SearchFiles(FLASH_BOOKS);
    SearchFiles(CARD_BOOKS);
    m_busy = 0;
}

/* Vendor: the file opened to see if it is there is left open */
int FileSelectWnd::LoadFiles(T_FileInfo **list)
{
    FILE *fp = NM_FileOpen(QString(EB_FILEINFO_FILE).latin1(), "rb");
    if (!fp) {
        procAutoAdd();
        return 0;
    }
#ifndef __mips__
    NM_FileClose(fp);
#endif
    return EB_LoadFileInfoList(list);
}

/* The file browser was closed: adds the marked files and those in the marked directories */
void FileSelectWnd::endOpenFile()
{
    if ( m_browser->result() == 1 ) {
        if ( m_browser->isMultiSelection() ) {
            NMFileItem *item = m_browser->firstChild();
            if (!item)
                return;
            QListViewItem *first = 0;
            EB_GetUnUsedTextFileId(*m_files, &m_id);
            m_busy = 1;
            m_count = 0;
            do {
                QString file;
                QString title = QString::null;
                if (item->isSelected()) {
                    char selected[256];
                    file = item->getFilePath();
                    memset(selected, 0, sizeof(selected));
                    memset(selected, 0, sizeof(selected));
#ifdef __mips__
                    strcpy(selected, QTextCodec::codecForName("gbk")->fromUnicode(file));
#else
                    qstrncpy(selected, QTextCodec::codecForName("gbk")->fromUnicode(file), sizeof(selected));
#endif
                    if (QFileInfo(file).isFile()) {
                        char path[256];
                        char name[256];
                        char *p = strrchr(selected, '/');
                        memset(path, 0, sizeof(path));
                        memset(path, 0, sizeof(path));
                        memset(name, 0, sizeof(name));
                        memset(name, 0, sizeof(name));
                        memmove(path, selected, p - selected + 1);
                        memmove(name, p + 1, strlen(p) - 1);
                        if (CreateFileInfo(path, name, m_id)) {
                            title = QTextCodec::codecForName("gbk")->toUnicode(name);
                            title = title.left(title.length() - 4);
                            QListViewItem *i = new QListViewItem(m_list, QString("%1").arg(m_id), QString::null, title, path);
                            if (!first)
                                first = i;
                            m_list->insertItem(i);
                            m_id++;
                            m_count++;
                            AdjustColumnWidth();
                        }
                    } else {
                        QString last = file.right(3);
                        if (last != "/..") {
#ifdef NOAH_HOST_PORT
                            T_FileInfo *before = *m_files;
                            SearchFiles(selected);
                            for (T_FileInfo *i = *m_files; i != before; i = i->next) {      // the new ones
                                title = QTextCodec::codecForName("gbk")->toUnicode(i->name);
                                title = title.left(title.length() - 4);
                                QListViewItem *item =
                                    new QListViewItem(m_list, QString("%1").arg(i->id), QString::null, title, i->path);
                                if (!first)
                                    first = item;
                            }
#else
                            char command[256];
                            memset(command, 0, sizeof(command));
                            char tmp[] = TMP_FILE;
                            sprintf(command, FIND_TXT, selected, tmp);
                            system(command);
                            sprintf(command, FIND_NOH, selected, tmp);
                            system(command);
                            QFile f(tmp);
                            if (f.open(IO_ReadOnly)) {
                                char line[255];
                                while (f.readLine(line, 254) != -1) {
                                    char found[256];
                                    char path[256];
                                    char name[256];
                                    QString text = QTextCodec::codecForName("gbk")->toUnicode(line);
                                    text.replace(QRegExp("[\r\n]"), "");
                                    memset(found, 0, sizeof(found));
                                    memset(found, 0, sizeof(found));
                                    strcpy(found, QTextCodec::codecForName("gbk")->fromUnicode(text));
                                    char *p = strrchr(found, '/');
                                    memset(path, 0, sizeof(path));
                                    memset(path, 0, sizeof(path));
                                    memset(name, 0, sizeof(name));
                                    memset(name, 0, sizeof(name));
                                    memmove(path, found, p - found + 1);
                                    memmove(name, p + 1, strlen(p) - 1);
                                    if (CreateFileInfo(path, name, m_id)) {
                                        title = QTextCodec::codecForName("gbk")->toUnicode(name);
                                        title = title.left(title.length() - 4);
                                        QListViewItem *i =
                                            new QListViewItem(m_list, QString("%1").arg(m_id), QString::null, title, path);
                                        if (!first)
                                            first = i;
                                        m_list->insertItem(i);
                                        m_id++;
                                        m_count++;
                                    }
                                }
                                f.close();
                            }
#endif
                        }
#endif
                    }
                }
                item = (NMFileItem *)item->nextSibling();
                if (first) {
                    m_list->setCurrentItem(first);
                    m_list->ensureItemVisible(first);
                }
            } while (item);
            m_busy = 0;
        }
    }
}


void FileSelectWnd::ShowFiles(T_FileInfo *list)
{
    QString title = QString::null;
    if (!list || !m_list)
        return;
    m_list->clear();
    m_list->setUpdatesEnabled(FALSE);
    while (list) {
        char file[256];
        memset(file, 0, sizeof(file));
        memset(file, 0, sizeof(file));
        strcpy(file, list->path);
        strcat(file, "/");
        strcat(file, list->name);
        if (access(file, F_OK) == 0) {
            title = QTextCodec::codecForName("gbk")->toUnicode(list->name);
            title = title.left(title.length() - 4);
            new QListViewItem(m_list, QString("%1").arg(list->id), QString::null, title, list->path);
        }
        list = list->next;
    }
    AdjustColumnWidth();
    m_list->setUpdatesEnabled(TRUE);
}

void FileSelectWnd::saveConfigFile()
{
    if (m_list->currentItem())
        m_current = m_list->currentItem()->text(2);
    else
        m_current = QString::null;
    Config config("ebook");
    config.setGroup("config");
    config.writeEntry("CurrItem", m_current);
    config.write();
}

void FileSelectWnd::readConfigFile()
{
    m_current = QString::null;
    Config config("ebook");
    config.setGroup("config");
    m_current = config.readEntry("CurrItem");
}

void FileSelectWnd::procAdd()
{
    if (!m_browser) {
        m_browser = new NMFileBrowser(0, 0, 0, 0);
        connect(m_browser, SIGNAL(lostFocus()), this, SLOT(endOpenFile()));
    }
    QString dir = QTextCodec::codecForName("gbk")->toUnicode(FLASH_BOOKS);
    m_browser->setDir(dir);
    m_browser->setNameFilter("*.txt;*.noh");
    m_browser->setMultiSelection(TRUE);
    m_browser->showMaximized();
}

void FileSelectWnd::SelectFile(QListViewItem *item)
{
    if (!item)
        return;
    UINT32 id = item->text(0).toUInt();
    T_FileInfo *info = EB_GetFileInfobyTextFileId(*m_files, id);
    if (info)
        m_info = info;
}

void FileSelectWnd::procDelete()
{
    QListViewItem *item = m_list->currentItem();
    if (!item)
        return;
    if (!m_info)
        SelectFile(item);
    UINT32 id = m_info->id;
    if (QMessageBox::information(this, QObject::tr("Delete"), QObject::tr("Delete this file?"), QObject::tr("Yes"),
                                 QObject::tr("No")) == 0)
        DeleteFileInfo(id);
    AdjustColumnWidth();
}

void FileSelectWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch ((int)b) {
    case 8:
        if (m_busy != 1)
            procAdd();
        break;
    case 7:
        if (m_busy != 1) {
            ClearList();
            EB_ReleaseFileInfoList(m_files);
            NM_DeleteFile(QString(EB_FILEINFO_FILE).ascii());
            NM_DeleteFile(QString(EB_BOOKMARK_FILE).ascii());
            m_hint->show();
            m_timer->start(2, TRUE);
        }
        break;
    case 6:
        if (m_busy != 1 && m_list->childCount())
            procDelete();
        break;
    case 5:
        if (m_busy != 1 && m_list->childCount())
            procClear();
        break;
    case 4:
        if (m_busy != 1)
            ShowSearchFileNameByKeyWnd();
        break;
    }
}

/* Not called */
QListViewItem *FileSelectWnd::LocateListViewItem(T_FileInfo *info)
{
    if (!info)
        return 0;
    QListViewItem *item = m_list->firstChild();
    while (item) {
        if (item->text(0).toUInt() == info->id) {
            m_list->setCurrentItem(item);
            break;
        }
        item = item->nextSibling();
    }
    return item;
}

void FileSelectWnd::DealKeyWordsSearch(const QString &words)
{
    QListViewItem *item = m_list->firstChild();
    while (item) {
        if (item->text(2).contains(words, FALSE) > 0) {
            m_list->ensureItemVisible(item);
            m_list->setCurrentItem(item);
            m_list->setSelected(item, TRUE);
            return;
        }
        item = item->nextSibling();
    }
}

/* Saves the list and closes the program */
inline void FileSelectWnd::Quit()
{
    if (m_files && *m_files)
        SaveFiles(*m_files);
    if (m_files && *m_files)
        EB_ReleaseFileInfoList(m_files);
    if (m_files) {
        free(m_files);
        m_files = 0;
    }
    if (m_browser) {
        delete m_browser;
        m_browser = 0;
    }
    if (m_search) {
        delete m_search;
        m_search = 0;
    }
#ifdef NOAH_HOST_PORT           // the windows go in main()
    qApp->quit();
#else
    delete WndController::Instance();
#endif
}

void FileSelectWnd::ReturnMainProg()
{
    if (m_busy == 1)
        m_busy = 0;
    saveConfigFile();
    Quit();
}

void FileSelectWnd::procBack()
{
    ReturnMainProg();
}

void FileSelectWnd::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        if (m_busy == 1)
            m_busy = 0;
        saveConfigFile();
        Quit();
        break;
    case Key_F6:
        Quit();
        break;
    }
}

void FileSelectWnd::procTimeOut()
{
    m_busy = 1;
    LoadFiles(m_files);
    SaveFiles(*m_files);
    ShowFiles(*m_files);
    m_busy = 0;
    m_hint->hide();
    bool found = 0;
    if (m_first) {
        m_first = FALSE;
        readConfigFile();
        if (m_current.length() != 0) {
            for (QListViewItem *item = m_list->firstChild(); item; item = item->nextSibling()) {
                if (m_current == item->text(2)) {
                    m_list->ensureItemVisible(item);
                    m_list->setCurrentItem(item);
                    m_list->setSelected(item, TRUE);
                    int y = m_list->itemPos(item);
                    m_list->verticalScrollBar()->setValue(y);
                    found = 1;
                    break;
                }
            }
        }
    }
    if (!found) {
        QListViewItem *item = m_list->firstChild();
        if (item) {
            m_list->setCurrentItem(item);
            m_list->setSelected(item, TRUE);
        }
    }
    RepaintTitle();
}

void FileSelectWnd::procClear()
{
    if (!*m_files)
        return;
    if (QMessageBox::information(this, QObject::tr("All Delete"), QObject::tr("Delete this files?"),
                                 QObject::tr("Yes"), QObject::tr("No")))
        return;
    EB_ReleaseFileInfoList(m_files);
    NM_DeleteFile(QString(EB_FILEINFO_FILE).ascii());
    NM_DeleteFile(QString(EB_BOOKMARK_FILE).ascii());
    ClearList();
}

void FileSelectWnd::ShowReadOperationWnd(T_FileInfo *info)
{
    char file[256];

    if (!info)
        return;
    memset(file, 0, 255);
    UINT32 id = info->id;
    if (!id || !info->name || !info->name[0])
        return;
    strcpy(file, info->path);
    if (file[strlen(file) - 1] != '/')
        strcat(file, "/");
    strcat(file, info->name);
    if (!EB_FileExists(file)) {
        QMessageBox::information(this, QString::null, QObject::tr("Fail to open file!"));
        DeleteFileInfo(id);
        return;
    }
    QString name = QTextCodec::codecForName("gbk")->toUnicode(file);
    name = name.stripWhiteSpace();
    QFile f(name);
    if (f.size() == 0) {
        QMessageBox::information(0, QObject::tr("ErrorInfo"),
                                 QObject::tr("EmptyFile") + "\n" + QObject::tr("PleaseChooseAgain"),
                                 QObject::tr("Comfirm"));
        return;
    }
    ReadOperationWnd *w = (ReadOperationWnd *)WndController::Instance()->GetWnd(WND_READ);
    if (w && w->TransferFileName(info))
        WndController::Instance()->SetActiveWndAndBackupSelf(WND_READ);
}

void FileSelectWnd::procDoubleClicked(QListViewItem *item)
{
    if (!item)
        return;
    m_item = item;
    SelectFile(item);
    ShowReadOperationWnd(m_info);
}

#define PICTURE(name) QImage(QString(EB_PICTURES) + name)

QImage FileSelectWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QImage image("");
    switch ((int)b) {
    case 8:
        if ((state & 1) && (state & 2))
            image = PICTURE("add_clk.png");
        else
            image = PICTURE("add.png");
        break;
    case 7:
        if ((state & 1) && (state & 2))
            image = PICTURE("autoadd_clk.png");
        else
            image = PICTURE("autoadd.png");
        break;
    case 6: {
        bool down = (state & 1) && (state & 2);
        if (m_list->childCount() == 0)
            image = PICTURE("delete_gry.png");
        else if (down)
            image = PICTURE("delete_clk.png");
        else
            image = PICTURE("delete.png");
        break;
    }
    case 5: {
        bool down = (state & 1) && (state & 2);
        if (m_list->childCount() == 0)
            image = PICTURE("clear_gry.png");
        else if (down)
            image = PICTURE("clear_clk.png");
        else
            image = PICTURE("clear.png");
        break;
    }
    case 4:
        if ((state & 1) && (state & 2))
            image = PICTURE("btnsearch_clk.png");
        else
            image = PICTURE("btnsearch.png");
        break;
    default:
        image = QImage();
        break;
    }
    return image;
}

/* The files are searched after the hint is on the screen */
void FileSelectWnd::procCreateHint()
{
    if (!m_hint) {
        m_hint = new QLabel(QObject::tr("Searching Text Files in USB and SD Card Space"), this);
        QPixmap picture;
        picture.convertFromImage(PICTURE("search1.png"));
        m_hint->setBackgroundPixmap(picture);
        m_hint->setAlignment(AlignCenter);
        m_hint->setGeometry((width() - picture.width()) / 2, (height() - picture.height()) / 2, picture.width(),
                            picture.height());
        QPalette pal = m_hint->palette();
        pal.setColor(QColorGroup::Foreground, white);
        m_hint->setPalette(pal);
        m_hint->setText(QObject::tr("Searching Files ......") + "\n" + QObject::tr("Please Waiting ......"));
    }
    m_hint->show();
    m_timer->start(10, TRUE);
}
