// The C API (see ../txtview.h and ../txtviewfile.h): vendor object 1.

#include "../txtview.h"
#include "../txtviewfile.h"
#include "tvpublic.h"
#include "tvviewwnd.h"
#include "tvoptionwnd.h"
#include "tvbookmarkwnd.h"
#include "tvmsgwnd.h"
#include "tvconfig.h"
#include "../../libTTS/dictmmap.h"
#include <qapplication.h>
#include <qtextcodec.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <qpe/noahrootfs.h>

char GeneralBookmarkName[] = "/Settings/GeneralBookmark.conf";
char gs_BookmarkInfo[512];
QString gs_FileId_GroupName = "FILE_ID";

QWidget *getParentWidget()
{
    if (qApp->activeWindow())
        return qApp->activeWindow();
    if (qApp->focusWidget())
        return qApp->focusWidget();
    return qApp->mainWidget();
}

int TV_OpenFileInSSL(const char *bookmark, const char *id, const char *title,
                     const char *text, unsigned long pos, const char *keyword)
{
    memset(gs_BookmarkInfo, 0, sizeof(gs_BookmarkInfo));
    memcpy(gs_BookmarkInfo, bookmark, strlen(bookmark) > 255 ? 255 : strlen(bookmark));
    memcpy(gs_BookmarkInfo + 256, id, strlen(id) > 255 ? 255 : strlen(id));
    TVViewWnd w((char *)title, (char *)text, pos, (char *)keyword, getParentWidget(), 0);
    w.exec(TRUE);
    return 0;
}

void NK2_TV_OpenGeneralBookmark(void)
{
    TVBookmarkWnd::showWindow(getParentWidget());
}

int TV_SetOption(void)
{
    if (TVOptionWnd::showWindow(getParentWidget()) == 1)
        return 0;
    return 2;
}

int TV_OpenFile(const char *path)
{
    TVViewWnd w((char *)path, 0, 0);
    w.exec(TRUE);
    return 0;
}

void NK2_TV_OpenLocalFile(const char *path, const char *keyword)
{
    if (!path) {
        puts("parameter error: file url is NULL.");
        return;
    }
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
    struct stat st;
    int fd = open(NOAH_PATH_C(path), O_RDONLY);
    fstat(fd, &st);
    close(fd);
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

    TVViewWnd w(name, map->data, 0, (char *)keyword, getParentWidget(), 0);
    w.exec(TRUE);
    delete[] name;
    _UnmapDict(map);
    delete map;
}
