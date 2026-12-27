/* VLE (力学实验室, virtuallab suite) — VL framework file/recent/mount layer
 * + the framework/path globals and the static-init wiring.
 *
 * The vendor TU @0x4C26A0..0x4C5898: getRecentList, losetuploop,
 * cleanMountNode, createMountRoot, readRecentFromFile, saveRecentToFile,
 * the static initialiser @0x4C2C98, execNEPlayer, addRecentItemToList.
 * (GCC emits the last two after the initialiser; ours does the same.)
 *
 * The static initialiser is GCC's __static_initialization_and_destruction_0
 * (initialize_p, priority), called from the "global constructors/
 * destructors keyed to gs_Recent" thunks in .ctors/.dtors. With (1,
 * 0xffff) it builds this TU's globals in definition order and runs the
 * inline ctor of the static object at the end of the globals section;
 * with (0, 0xffff) it runs that object's dtor and then destroys the
 * globals in reverse.
 *
 * Observable (qemu): before main, mkdir -p /mnt/vleiso/, the LANG
 * warning and the recent.cfg read; at exit, the umount/rm/losetup x 8
 * cleanup, the recent.cfg write and rm VLM_TEMP_DIR*.
 *
 * DESTRUCTIVE-ORDER WARNING (2026-12-16: a wrong order once wiped the
 * source directory): the exit cleanup reads gs_isonode and VLM_TEMP_DIR
 * via latin1(). If they are already destroyed, "rm -rf %s*" becomes
 * "rm -rf *" in the working directory. gs_isonode is defined above the
 * static object in this TU, so it outlives it. VLM_TEMP_DIR is in
 * vlfree.cpp, which must stay linked AFTER vlfile.o (Makefile GROUPS):
 * .dtors run in link order, so vlfile's cleanup runs first. Do not use
 * __attribute__((destructor)) for the cleanup either: those run after
 * the global destructors.
 */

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
#define GBK_CAPTION     "\xc1\xa6\xd1\xa7\xca\xb5\xd1\xe9\xca\xd2"
#define GBK_FLASHHELP   "\xc1\xa6\xd1\xa7\xb0\xef\xd6\xfa.nwf"

/* The nk2public picture directory (0x647E40, local). Initialised first:
 * the vendor's static initialiser builds it before the framework
 * globals (each nk2public-using TU has its own copy). Unused here. */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

/* ------------------------------------------------------------------ */
/* framework globals: the vendor dynsym cluster @0x647e10-0x647e3c
 * (exported OBJECT QStrings), initialised in definition order by the
 * static initialiser @0x4C2C98. */
/* ------------------------------------------------------------------ */
QString gs_Recent = "recent.cfg"; /* 0x647e10 */
QString PACK_CONFIG_NAME = "package.cfg"; /* 0x647e14 */
QString PACK_CONTENT_NAME = "content.xml"; /* 0x647e18 */
QString PACK_CONFIG_INFO_NAME = "info.xml"; /* 0x647e1c */
// const: one of these names is in the vendor's, which one is not known.
extern const QString PACK_CONFIG_TAG_NAME = "config.xml"; /* 0x647e20 */
QString PACK_ICON_NAME = "icon.png"; /* 0x647e24 */
QString gs_Caption = QTextCodec::codecForName("GBK")->toUnicode(GBK_CAPTION);
    /* 0x647e28: 力学实验室 (GBK \xc1\xa6\xd1\xa7\xca\xb5\xd1\xe9\xca\xd2) */
QString gs_PackageFlag = "lx"; /* 0x647e2c */
QString gs_ModuleFlag = "wl"; /* 0x647e30 */
QString gs_PackageExt = ".ltb"; /* 0x647e34 */
#ifdef NOAH_NO_LOOP_MOUNT
QString gs_isonode = noahUnpackBase("/mnt/vlmiso/");
#else
QString gs_isonode = "/mnt/vlmiso/"; /* 0x647e38 */
#endif
QString gs_flashHelp = QTextCodec::codecForName("GBK")->toUnicode(GBK_FLASHHELP);
    /* 0x647e3c: 力学帮助.nwf (GBK \xc1\xa6\xd1\xa7\xb0\xef\xd6\xfa.nwf) */

/* The recent list (0x647E44, local; reached from other TUs only via
 * getRecentList()). */
static QStringList s_recentList;


extern QString CONFIG_PATH;    /* vlfree.cpp */
extern QString VLM_TEMP_DIR;   /* vlfree.cpp */

/* readDataFromFile / saveDataToFile (@0x46583C / @0x464860) live in
 * vlstorage.cpp, the vendor's VLStorage TU. */
void readDataFromFile(const QString& path, QStringList& list);
void saveDataToFile(const QString& path, QStringList& list);

/* ------------------------------------------------------------------ */
/* the six exported managers + getRecentList */
/* ------------------------------------------------------------------ */
QStringList* getRecentList()          /* @0x4c26a0 — returns &s_recentList */
{
    return &s_recentList;
}

/* NOAH_NO_LOOP_MOUNT: the ISO courseware packages are unpacked, not loop-
 * mounted (mount, umount, losetup need root; host-native builds) */
void losetuploop()                    /* @0x4c26b8 — detach loop devices 0..7 */
{
#ifndef NOAH_NO_LOOP_MOUNT
    char buf[500];      /* the vendor frame (552 B) fits 500 (2026-12-20) */
    for (int i = 0; i < 8; i++) {
        sprintf(buf, "losetup -d /dev/loop%d", i);
        system(buf);
    }
#endif
}

void cleanMountNode()                 /* @0x4c2744 */
{
    char buf[500];      /* the vendor frame (536 B) fits 500-504, not 512
                           (2026-12-18) */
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

void createMountRoot()                /* @0x4c281c */
{
    char buf[500];      /* as in cleanMountNode */
#ifdef NOAH_HOST_ROOTFS
    noahMakeDirs(gs_isonode);
#else
    sprintf(buf, "mkdir -p %s", gs_isonode.latin1());
    system(NOAH_SHELL_C( buf ));
#endif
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
/* The static object whose inline ctor/dtor the vendor's static
 * initialiser @0x4C2C98 carries: after the globals above are built it
 * creates the mount root and reads recent.cfg; at exit, before the
 * globals are destroyed, it unmounts, writes recent.cfg and empties
 * VLM_TEMP_DIR. The class name is ours (the vendor's has no out-of-line
 * members, so no symbol).
 *
 * Order matters: it is defined after the QStrings of this TU, so it is
 * destroyed before them. VLM_TEMP_DIR and CONFIG_PATH live in vlfree.cpp,
 * which is linked after this TU: its initialiser runs before ours and its
 * destructor after ours (.ctors run in reverse link order, .dtors in
 * link order). If VLM_TEMP_DIR were already destroyed the command would
 * become "rm -rf *" in the working directory. */
/* ------------------------------------------------------------------ */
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
        noahRemoveAll(VLM_TEMP_DIR);
#else
        char buf[500];  /* the vendor frame (552 B) fits 497..504 */
        sprintf(buf, "rm -rf %s*", VLM_TEMP_DIR.latin1());
        system(NOAH_SHELL_C( buf ));
#endif
    }
};

static VLFrameInit s_vlFrameInit;

/* ------------------------------------------------------------------ */
/* execNEPlayer @0x4c388c (2508 B) */
/* ------------------------------------------------------------------ */

void execNEPlayer(const char* path)
{
    /* Plays the flash file `path` (GBK bytes) with neplayer. The AppLnk
     * is $QPEDIR/apps2/undisplay/neplayer.desktop. If it is valid (its
     * link file is known), any running neplayer is terminated and
     * Global::xxExecute("<exec>######<path>") runs it, the path decoded
     * from GBK. Otherwise the command is "neplayer######<path>" built
     * with sprintf from the raw bytes, then decoded from GBK. */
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
/* addRecentItemToList @0x4c4258 (5696 B) — INSTRUCTION-LEVEL (fully
 * decoded 2026-12-16, round 4).
 *
 * The recent-list MRU writer. The vendor's list global sits at
 * 0x647e44 (unnamed .bss between gs_flashHelp @0x647e3c and
 * g_nodeTagList @0x647e70) — the same s_recentList getRecentList()
 * (@0x4c26a0, 24 B = return &s_recentList) exposes; the function
 * indexes its sh pointer directly (lw 32324(0x640000)).
 *
 * Decoded structure — every repeated new(12)/link block is gcc
 * inlining QValueList template code from qvaluelist.h:
 *   detach() = `if (sh->count > 1) { sh->deref();
 *               sh = new QValueListPrivate<T>(*sh); }` — the copy-ctor
 *   inlined: new private (count=1) + new sentinel Node (data =
 *   QString() → shared-null ref++) + insert(i, *b++) per element with
 *   a QString copy-ctor each. gcc dropped deref's dead delete branch
 *   (count >= 2 there → post-decrement >= 1).
 *
 *  1. itemCount = sh->nodes / 3 (0xaaaaaaab mult magic, mfhi, srl —
 *     3 QString nodes per item; recent.cfg = 3 lines/item); <= 0 →
 *     skip the scan (blez @0x4c42c0).
 *  2. Scan i = 0..itemCount-1: list[i*3] == p3 && list[i*3+1] == p2
 *     && list[i*3+2] == p1 (operator== @0x4c4428/0x4c4590/0x4c46fc;
 *     each list[j] = operator[] = detach + sh->at(j), carrying the
 *     "i <= nodes" ASSERT @qvaluelist.h:284).
 *  3. Triple match → 0x4c52a4: remove the whole item node-by-node —
 *     counter @sp+28, three iterations of list.remove(list.at(i*3))
 *     (@0x4c52a8-0x4c55d8): each remove() detaches again, ASSERTs
 *     "it.node != node" (@qvaluelist.h:226), unlinks, derefs the
 *     node's QString (QStringData::deleteSelf when ref hits 0 and
 *     it's not the shared null @0x6467d4), deletes the node, nodes--;
 *     every removal shifts the list so at(i*3) hits the item's next
 *     field — 3 iterations remove all three. Then fall into append.
 *  4. Append p3, p2, p1 (@0x4c4948/0x4c4ba4/0x4c4e00) — each
 *     append() = detach() + end()'s own detach() (hence the pairs of
 *     consecutive detach checks) + sh->insert(end(), x). Item layout
 *     in the list: [p3, p2, p1].
 *  5. Trim cap (@0x4c4e50): nodes < 16 → return; else
 *     while (nodes >= 16) remove(begin()) (@0x4c4e6c-0x4c5118 loop,
 *     re-checking nodes each pass). Cap = 15 nodes = 5 items; MRU at
 *     the end, oldest evicted from the front.
 *
 * Caller: VLMainWnd::procRecentClicked @0x4c84c0 passes the clicked
 * item's three QString members (item+36/+40/+44) by value — three
 * stack temporaries @sp+36/40/44 copy-constructed at the call site,
 * destroyed by the CALLER after the call (the callee never touches
 * their lifetime). The call passes (m_str1, m_str2, m_str3) = (lab
 * file, package, caption), so the re-appended item is [caption,
 * package, lab file], the order loadRecent reads (it checks the
 * package path when non-empty, else the lab-file path).
 *
 * The vendor's "i <= nodes"/"it.node != node" qWarnings + the
 * /home/1500/source/np1500_sdk path come from qvaluelist.h asserts —
 * the same header our asserts-enabled build uses, so the warnings
 * reproduce. The O(n^2)-under-sharing detach-per-access quirk
 * reproduces naturally (same API, same shared global).
 * ------------------------------------------------------------------ */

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
