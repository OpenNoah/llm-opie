/* VLP (初中物理实验室, virtuallab suite) — VL framework file/recent/mount layer + the framework/path globals and the static-init wiring. */

#include "nk2pub.h"
#include <qstringlist.h>
#include <qfile.h>
#include <qtextstream.h>
#include <qtextcodec.h>
#include <qpe/applnk.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qpe/noahrootfs.h>
#ifdef NOAH_NO_LOOP_MOUNT
#include <qpe/noahfileops.h>
#endif

/* GBK byte literals (vendor .rodata) */
#define GBK_CAPTION     "\xb3\xf5\xd6\xd0\xce\xef\xc0\xed\xca\xb5\xd1\xe9\xca\xd2"
#define GBK_FLASHHELP   "\xb3\xf5\xd6\xd0\xce\xef\xc0\xed\xb0\xef\xd6\xfa.nwf"

QString gs_Recent = "recent.cfg";
QString PACK_CONFIG_NAME = "package.cfg";
QString PACK_CONTENT_NAME = "content.xml";
QString PACK_CONFIG_INFO_NAME = "info.xml";
// const: one of these names is in the vendor's, which one is not known.
extern const QString PACK_CONFIG_TAG_NAME = "config.xml";
QString PACK_ICON_NAME = "icon.png";
QString gs_Caption = QTextCodec::codecForName("GBK")->toUnicode(GBK_CAPTION);
    /* 初中物理实验室 */
QString gs_PackageFlag = "czwl";
QString gs_ModuleFlag = "wl";
QString gs_PackageExt = ".wtb";
#ifdef NOAH_NO_LOOP_MOUNT
QString gs_isonode = noahUnpackBase("/mnt/vlpiso/");
#else
QString gs_isonode = "/mnt/vlpiso/";
#endif
QString gs_flashHelp = QTextCodec::codecForName("GBK")->toUnicode(GBK_FLASHHELP);
    /* 初中物理帮助.nwf */

static QStringList s_recentList;

extern QString CONFIG_PATH;    /* vlfree.cpp */
extern QString VLP_TEMP_DIR;   /* vlfree.cpp */

void readDataFromFile(const QString& path, QStringList& list);
void saveDataToFile(const QString& path, QStringList& list);

/* ------------------------------------------------------------------ */
/* the six exported managers + getRecentList */
/* ------------------------------------------------------------------ */
QStringList* getRecentList()
{
    return &s_recentList;
}

/* NOAH_NO_LOOP_MOUNT: the ISO courseware packages are unpacked, not loop-
 * mounted (mount, umount, losetup need root; host-native builds) */
void losetuploop()
{
#ifndef NOAH_NO_LOOP_MOUNT
    char buf[500];
    for (int i = 0; i < 8; i++) {
        sprintf(buf, "losetup -d /dev/loop%d", i);
        system(buf);
    }
#endif
}

void cleanMountNode()
{
    char buf[500];
#ifndef NOAH_NO_LOOP_MOUNT
    sprintf(buf, "umount %s*", gs_isonode.latin1());
    system(NOAH_SHELL_C( buf ));
#endif
#ifdef NOAH_HOST_ROOTFS
    noahRemoveAll(gs_isonode);
#else
    sprintf(buf, "rm -rf %s*", gs_isonode.latin1());
    system(NOAH_SHELL_C( buf ));
#endif
    losetuploop();
}

void createMountRoot()
{
    char buf[500];      /* as in cleanMountNode */
#ifdef NOAH_HOST_ROOTFS
    noahMakeDirs(gs_isonode);
#else
    sprintf(buf, "mkdir -p %s", gs_isonode.latin1());
    system(NOAH_SHELL_C( buf ));
#endif
}

void readRecentFromFile()
{
    s_recentList.clear();
    readDataFromFile(CONFIG_PATH + gs_Recent, s_recentList);
}

void saveRecentToFile()
{
    saveDataToFile(CONFIG_PATH + gs_Recent, s_recentList);
}

class VLFrameInit
{
public:
    VLFrameInit()
    {
        createMountRoot();
        readRecentFromFile();
    }
    ~VLFrameInit()
    {
        cleanMountNode();
        saveRecentToFile();
#ifdef NOAH_HOST_ROOTFS
        noahRemoveAll(VLP_TEMP_DIR);
#else
        char buf[500];
        sprintf(buf, "rm -rf %s*", VLP_TEMP_DIR.latin1());
        system(NOAH_SHELL_C( buf ));
#endif
    }
};

static VLFrameInit s_vlFrameInit;

void execNEPlayer(const char* path)
{
    AppLnk lnk(QPEApplication::qpeDir() + "apps2/undisplay/" + "neplayer.desktop");
    if (lnk.isValid()) {
        Global::terminate(&lnk);
        QString cmd = QString("%1######%2").arg(lnk.exec())
                          .arg(QTextCodec::codecForName("gbk")->toUnicode(path));
        Global::xxExecute(cmd, QString::null);
    } else {
        char buf[500];
        memset(buf, 0, 500);
        sprintf(buf, "neplayer######%s", path);
        Global::xxExecute(QTextCodec::codecForName("gbk")->toUnicode(buf),
                          QString::null);
    }
}

/* ------------------------------------------------------------------ */

void addRecentItemToList(QString p1, QString p2, QString p3)
{
    QStringList& list = s_recentList;   /* direct (same TU) */

    int itemCount = list.count() / 3;
    for (int i = 0; i < itemCount; i++) {
        if (list[i * 3] == p3 &&
            list[i * 3 + 1] == p2 &&
            list[i * 3 + 2] == p1) {
            /* duplicate found: remove the old item node-by-node (each
             * removal shifts the list, so at(i*3) hits the next field);
             * the append below then moves it to the end (MRU). */
            for (int j = 0; j < 3; j++)
                list.remove(list.at(i * 3));
            break;
        }
    }

    list.append(p3);
    list.append(p2);
    list.append(p1);

    while (list.count() >= 16)        /* cap: 15 nodes = 5 items */
        list.remove(list.begin());
}
