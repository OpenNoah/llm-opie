/* VLE (电学实验室, virtuallab suite) — VL framework file/recent/mount layer
 * + the framework/path globals and the static-init wiring.
 *
 * Round 2 (2026-12-16): decoded from the vendor bin/VLE. Verification: build +
 * qemu run (side effects around the dead integrity gate match the vendor's —
 * see np1501/notes/16-vle.md §9/§10).
 *
 * The vendor's static-init layer is a family of local dispatcher functions
 * called from .ctors thunks with (a0,a1) argument pairs — a GCC-style
 * ctor/dtor dispatch for the vendor's class layout (≈15 such dispatchers
 * exist across the VL framework: 0x4a95e8, 0x4aecdc, 0x4b1888, 0x4b3308,
 * 0x4b3f80, 0x4b630c, 0x4b7030, 0x4baaf4, 0x4c0128, 0x4c1acc, 0x4c2c98,
 * …). For VLE's file/recent/mount layer the relevant ones are:
 *   0x4c2c98 — (1,1)=init body: framework globals + recent-list init +
 *              createMountRoot + readRecentFromFile; (0,-1)=cleanup:
 *              cleanMountNode + saveRecentToFile + rm VLE_TEMP_DIR*;
 *              .ctors thunk 0x4c386c calls it (1,-1)=noop; the cleanup
 *              thunk 0x4c3858 is referenced nowhere as data (the exit
 *              registration is runtime-built).
 *   0x55c7ec — dir/path globals (CONFIG_PATH etc.); .ctors thunk 0x55d2c8
 *              calls (1,-1)→the OPIEDIR/nk2pub block.
 *   0x55bf4c — OPIEDIR/nk2pub path builder (.ctors thunk 0x55c358, (1,-1)).
 * The observable behaviour (qemu-verified) is: before main — all globals set,
 * recent list initialised, mkdir -p /mnt/vleiso/, LANG warning + recent.cfg
 * read; at exit — umount/rm/losetup×8 cleanup, recent.cfg write, rm
 * VLE_TEMP_DIR*.
 *
 * DESTRUCTIVE-ORDER WARNING (learned the hard way, 2026-12-16): the cleanup
 * reads the QString path globals (gs_isonode/VLE_TEMP_DIR) via latin1() —
 * if the cleanup runs AFTER those globals are destroyed, latin1() returns
 * garbage/empty and "rm -rf %s*" degenerates to "rm -rf *" in the cwd (it
 * wiped the source dir once). __attribute__((destructor)) functions run
 * from .fini_array AFTER the __cxa_atexit-registered QString dtors — WRONG
 * order. The class-based global object below (defined AFTER the QStrings)
 * is constructed after them and hence destroyed BEFORE them (LIFO) — the
 * paths are still valid in the dtor. DO NOT convert this to attribute
 * functions. (The vendor's dispatcher mechanism keeps its globals alive
 * through cleanup; the 4 VLFrameInit C1/C2/D1/D2 export leaks are a
 * documented deviation.)
 */

#include <qstringlist.h>
#include <qfile.h>
#include <qtextstream.h>
#include <qtextcodec.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------------ */
/* framework globals — the vendor dynsym cluster @0x647e10-0x647e3c
 * (all exported OBJECT, 4-byte QString). Values decoded from the init
 * function @0x4c2cf8+; the GBK ones go through codecForName("GBK")->
 * toUnicode() (the vendor does the same — gs_Caption @0x4c2ed4,
 * gs_flashHelp @0x4c2f78). */
/* ------------------------------------------------------------------ */
QString gs_Recent;             /* 0x647e10 = "recent.cfg" */
QString PACK_CONFIG_NAME;      /* 0x647e14 = "package.cfg" */
QString PACK_CONTENT_NAME;     /* 0x647e18 = "content.xml" */
QString PACK_CONFIG_INFO_NAME; /* 0x647e1c = "info.xml" */
QString PACK_CONFIG_TAG_NAME;  /* 0x647e20 = "config.xml" */
QString PACK_ICON_NAME;        /* 0x647e24 = "icon.png" */
QString gs_Caption;            /* 0x647e28 = 电学实验室 (GBK \xb5\xe7\xd1\xa7\xca\xb5\xd1\xe9\xca\xd2) */
QString gs_PackageFlag;        /* 0x647e2c = "dx" */
QString gs_ModuleFlag;         /* 0x647e30 = "wl" */
QString gs_PackageExt;         /* 0x647e34 = ".dtb" */
QString gs_isonode;            /* 0x647e38 = "/mnt/vleiso/" */
QString gs_flashHelp;          /* 0x647e3c = 电学帮助.nwf (GBK \xb5\xe7\xd1\xa7\xb0\xef\xd6\xfa.nwf) */

/* path/dir globals — vendor dynsym @0x648490-0x6484ac. Defined here (the
 * vendor's dir-init function 0x55c7ec assigns them); main.cpp externs the
 * ones createDefautDir/main use. GBK strings decoded from .rodata:
 *   0x5d23c4 = /mnt/UsrDisk/学习/理化实验室/电学实验室/
 *   0x5d2404 = /mnt/UsrDisk/娱乐/电子相册/ */
QString CONFIG_PATH;           /* 0x648490 = "/mnt/Settings/VLE/" */
QString CONFIG_NAME;           /* 0x648494 = "vledata.conf" */
QString PICS_PATH;             /* 0x648498 = $OPIEDIR "/pics/np1000/VLE/" */
QString DATA_PATH;             /* 0x64849c = $OPIEDIR "/data/vle/" */
QString VLE_DEFAULT_DIR;       /* 0x6484a0 = GBK 学习/理化实验室/电学实验室 path */
QString VLE_TEMP_DIR;          /* 0x6484a4 = "/tmp/vle/" */
QString FILE_EXTENDED_NAME;    /* 0x6484a8 = ".vle" — the right(4) courseware extension */
QString VLE_PICTURE_DIR;       /* 0x6484ac = GBK 娱乐/电子相册 path */

/* vendor-local globals (not exported): the NK2 skin path (0x6483e0 —
 * getenv("OPIEDIR") + "/pics/np1000/nk2pub/", built in three places:
 * 0x55bf4c, inside the 0x4c2c98 init, and the 0x55c7ec (1,-1) block) and
 * the recent list itself (0x647e44, reached only via getRecentList()). */
static QString s_nk2pubPath;
static QStringList s_recentList;

/* GBK byte literals (vendor .rodata, decoded above) */
#define GBK_CAPTION     "\xb5\xe7\xd1\xa7\xca\xb5\xd1\xe9\xca\xd2"
#define GBK_FLASHHELP   "\xb5\xe7\xd1\xa7\xb0\xef\xd6\xfa.nwf"
#define GBK_DEFAULTDIR  "/mnt/UsrDisk/\xd1\xa7\xcf\xb0/\xc0\xed\xbb\xaf\xca\xb5\xd1\xe9\xca\xd2/" \
                        "\xb5\xe7\xd1\xa7\xca\xb5\xd1\xe9\xca\xd2/"
#define GBK_PICDIR      "/mnt/UsrDisk/\xd3\xe9\xc0\xd6/" \
                        "\xb5\xe7\xd7\xd3\xcf\xe0\xb2\xe1/"

/* ------------------------------------------------------------------ */
/* file I/O helpers — the vendor exports these as free functions next to
 * VLStorage (saveDataToFile @0x464860, readDataFromFile @0x46583C). The
 * mangled names do not encode the return type and every decoded caller
 * ignores it → void (documented approximation). The saveDataToFile list
 * arg is a NON-const ref per the vendor's mangled name. The ASSERT
 * strings ("i <= nodes" in qvaluelist.h) the vendor carries come from
 * the QList headers' ASSERT macro compiled in — our build regenerates
 * them with our own include paths (rodata-only difference). */
/* ------------------------------------------------------------------ */
void readDataFromFile(const QString& path, QStringList& list);
void saveDataToFile(const QString& path, QStringList& list);

void readDataFromFile(const QString& path, QStringList& list)
{
    /* the LANG gate + warning live HERE (not in main): every read warns
     * when LANG ≠ zh_CN — operator!=(QString, const char*) per the vendor's
     * _ZneRK7QStringPKc import */
    if (QString(getenv("LANG")) != "zh_CN")
        qWarning("LANG isn't zh_CN, maybe cause to some error!");
    QFile f(path);
    if (!f.open(IO_ReadOnly)) {
        /* the 13 literal dots are in the vendor string (@0x5cdb68) */
        qWarning(".............Open file %s for read failed!", path.latin1());
        return;
    }
    QTextStream ts(&f);
    QString line;
    while (!(line = ts.readLine()).isNull())
        list.append(line);
    f.close();
}

void saveDataToFile(const QString& path, QStringList& list)
{
    QFile f(path);
    if (!f.open(IO_WriteOnly)) {
        qWarning(".............Open file %s for write failed!", path.latin1());
        return;
    }
    /* GBK-encoded lines, each '\n'-terminated, written as raw blocks
     * (the vendor appends the newline manually: lbu from the "\n" constant
     * @0x5cda0c + writeBlock(buf, strlen-with-newline)) */
    QTextCodec* gbk = QTextCodec::codecForName("GBK", 0);
    char buf[1024]; /* vendor: stack buffer, size unobservable */
    for (uint i = 0; i < list.count(); i++) {
        QCString bytes = gbk->fromUnicode(list[i]);
        strcpy(buf, bytes.data());
        strcat(buf, "\n");
        f.writeBlock(buf, strlen(buf));
    }
    f.close();
}

/* ------------------------------------------------------------------ */
/* the six exported managers + getRecentList */
/* ------------------------------------------------------------------ */
QStringList* getRecentList()          /* @0x4c26a0 — returns &s_recentList */
{
    return &s_recentList;
}

void losetuploop()                    /* @0x4c26b8 — detach loop devices 0..7 */
{
    char buf[512];
    for (int i = 0; i < 8; i++) {
        sprintf(buf, "losetup -d /dev/loop%d", i);
        system(buf);
    }
}

void cleanMountNode()                 /* @0x4c2744 */
{
    char buf[500];      /* the vendor frame (536 B) fits 500-504, not 512
                           (2026-12-18) */
    sprintf(buf, "umount %s*", gs_isonode.latin1());
    system(buf);
    sprintf(buf, "rm -rf %s*", gs_isonode.latin1());
    system(buf);
    losetuploop();
}

void createMountRoot()                /* @0x4c281c */
{
    char buf[500];      /* as in cleanMountNode */
    sprintf(buf, "mkdir -p %s", gs_isonode.latin1());
    system(buf);
}

void readRecentFromFile()             /* @0x4c2890 */
{
    /* The vendor clears the list first (inline QValueList::clear, with
     * the detach path) — readDataFromFile appends, so without this each
     * call duplicated the recent entries (2026-12-18, Ghidra + objdump). */
    s_recentList.clear();
    readDataFromFile(CONFIG_PATH + gs_Recent, s_recentList);
}

void saveRecentToFile()               /* @0x4c2b74 */
{
    saveDataToFile(CONFIG_PATH + gs_Recent, s_recentList);
}

/* ------------------------------------------------------------------ */
/* the static-init global object (see the DESTRUCTIVE-ORDER WARNING at
 * the top — it MUST stay a class instance defined after the QStrings) */
/* ------------------------------------------------------------------ */
class VLFrameInit
{
public:
    VLFrameInit();
    ~VLFrameInit();
};

VLFrameInit::VLFrameInit()
{
    QTextCodec* gbk = QTextCodec::codecForName("GBK", 0);
    /* framework globals (vendor init body @0x4c2e10-0x4c2f84) */
    gs_Recent           = "recent.cfg";
    PACK_CONFIG_NAME    = "package.cfg";
    PACK_CONTENT_NAME   = "content.xml";
    PACK_CONFIG_INFO_NAME = "info.xml";
    PACK_CONFIG_TAG_NAME  = "config.xml";
    PACK_ICON_NAME      = "icon.png";
    gs_Caption          = gbk->toUnicode(GBK_CAPTION);
    gs_PackageFlag      = "dx";
    gs_ModuleFlag       = "wl";
    gs_PackageExt       = ".dtb";
    gs_isonode          = "/mnt/vleiso/";
    gs_flashHelp        = gbk->toUnicode(GBK_FLASHHELP);
    /* dir/path globals (vendor dir-init @0x55cc58-0x55cf50) */
    CONFIG_PATH         = "/mnt/Settings/VLE/";
    CONFIG_NAME         = "vledata.conf";
    /* (2026-12-18) both are getenv("OPIEDIR") + suffix in the vendor
     * (0x55cc88/0x55cd94); the bare suffixes came from a qemu run without
     * OPIEDIR, so on the device ours looked under /pics and /data. */
    PICS_PATH           = QString(getenv("OPIEDIR")) + "/pics/np1000/VLE/";
    DATA_PATH           = QString(getenv("OPIEDIR")) + "/data/vle/";
    VLE_DEFAULT_DIR     = gbk->toUnicode(GBK_DEFAULTDIR);
    VLE_TEMP_DIR        = "/tmp/vle/";
    FILE_EXTENDED_NAME  = ".vle";
    VLE_PICTURE_DIR     = gbk->toUnicode(GBK_PICDIR);
    /* the NK2 skin path: assign-then-+= (the vendor's copy-ctor +
     * fromLatin1 + operator+= sequence) */
    s_nk2pubPath = QString(getenv("OPIEDIR"));
    s_nk2pubPath += QString::fromLatin1("/pics/np1000/nk2pub/");
    /* mount root + recent read (vendor @0x4c2fe8/0x4c3018 — the observed
     * pre-main order: mkdir vleiso, then LANG warning + recent.cfg read) */
    createMountRoot();
    readRecentFromFile();
}

VLFrameInit::~VLFrameInit()
{
    /* vendor cleanup path @0x4c3034-0x4c3088 */
    cleanMountNode();
    saveRecentToFile();
    char buf[512];
    sprintf(buf, "rm -rf %s*", VLE_TEMP_DIR.latin1());
    system(buf);
}

static VLFrameInit s_vlFrameInit;
