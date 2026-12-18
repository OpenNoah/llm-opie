/* VL free functions — the app-level helpers outside the class tree.
 * Round 3b: isExistsSDCard + showMainWindow (both INSTRUCTION-LEVEL
 * decoded from the vendor bin/VLE). Round 4: addRecentItemToList
 * (0x4c4258, 5696 B) INSTRUCTION-LEVEL. execNEPlayer (0x4c388c) stays
 * call-flow-level; vleLoadPixmap remains a documented stub in
 * vldeps.cpp until its round. */

#include <qapplication.h>
#include "vldeps.h"

#include <qpe/applnk.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <qtextcodec.h>

#include <stdio.h>
#include <string.h>

/* ------------------------------------------------------------------ */
/* execNEPlayer @0x4c388c (2508 B) — CALL-FLOW-LEVEL (APPROXIMATE: the
 * decoded call sequence is exact; the branch structure between the two
 * launch paths — AppLnk/.desktop vs the sprintf marker — is pending the
 * register pass) */
/* ------------------------------------------------------------------ */

void execNEPlayer(const char* path)
{
    /* 1. desktop-file path: QPEApplication::qpeDir() (libqpe static)
     *    + "apps2/undisplay/" (@0x5cf544) + "neplayer.desktop"
     *    (@0x5cf558). */
    QString desktop = QPEApplication::qpeDir();
    desktop += QString::fromLatin1("apps2/undisplay/", -1);
    desktop += QString::fromLatin1("neplayer.desktop", -1);

    /* 2. AppLnk on the .desktop (libqpe — the round-1 audited class). */
    AppLnk lnk(desktop);

    /* 3. terminate any running instance (@0x4c3b10). */
    Global::terminate(&lnk);

    /* 4. command assembly: "%1######%2" (@0x5cf56c) with QString::arg
     *    and the GBK-decoded path (codecForName("gbk") — lowercase,
     *    @0x5cf578 — toUnicode @0x4c3ba0). */
    QTextCodec* gbk = QTextCodec::codecForName("gbk", 0);
    QString cmd = QString("%1######%2");
    cmd = cmd.arg(lnk.exec(), 1).arg(gbk->toUnicode(path), 2);

    /* 5. launch (@0x4c3cf4: Global::xxExecute(exec, document)). */
    Global::xxExecute(cmd);

    /* 6. the process-name variant path (@0x4c3d84-0x4c3df8): memset +
     *    sprintf("neplayer######%s" @0x5cf57c, gbk->toUnicode(path))
     *    → xxExecute — the vendor's second AppLnk/xxExecute block
     *    (@0x4c3d50/@0x4c3fe4 dtors = two paths; branch condition
     *    pending). Reproduced linearly: */
    char buf[512];
    memset(buf, 0, sizeof(buf));
    sprintf(buf, "neplayer######%s", gbk->toUnicode(path).latin1());
    Global::xxExecute(QString(gbk->toUnicode(path)),
                      QString::fromLatin1(buf, -1));
}

/* ------------------------------------------------------------------ */
/* isExistsSDCard @0x4643c8 (232 B) — INSTRUCTION-LEVEL */
/* ------------------------------------------------------------------ */

int isExistsSDCard()
{
    /* JZ4740 MMC/SD driver proc entry: "INSERT" when a card is in. */
    FILE* f = fopen("/proc/jz/mmc", "rb");
    if (!f) {
        puts("open '/proc/jz/mmc'file fail ");   /* vendor literal, sic */
        return 0;
    }
    char buf[8];
    if (fread(buf, 1, 6, f) == 6) {   /* 6 = strlen("INSERT") */
        buf[6] = 0;
        /* vendor quirk: no fclose on this path; the FILE leaks
         * (2026-12-18, Ghidra + objdump: fclose only on a short read) */
        return strcmp(buf, "INSERT") == 0;
    }
    fclose(f);
    return 0;
}

/* ------------------------------------------------------------------ */
/* showMainWindow @0x55c3d0 (384 B) — INSTRUCTION-LEVEL */
/* ------------------------------------------------------------------ */

/* The vendor's g_pMainWindow (main.cpp round-1 global, 0x647f00). */
extern VLEMainWindow* g_pMainWindow;

void showMainWindow(const char* path)
{
    /* Vendor parent-object chain: s0 = *P1, else *P2, else
     * g_pMainWindow (P1 = got slot 0x6475c4, P2 = 0x6466c4 — runtime-
     * filled global slots whose pointees are not statically resolvable;
     * g_pMainWindow is the resolvable last resort and stands in here). */
    /* the parent is the active window, else the focus widget, else the
     * main widget (Ghidra + objdump, 2026-12-18; ours used
     * g_pMainWindow) */
    QWidget* parent = qApp->activeWindow();
    if (!parent)
        parent = qApp->focusWidget();
    if (!parent)
        parent = qApp->mainWidget();
    VLEMainWindow* w;
    if (path) {
        /* new(552) VLEMainWindow(path, parent, 0) —
         * C1EPKcP7QWidgetS1_ with S1_ = PKc → (char*, QWidget*, char*) */
        w = new VLEMainWindow(path, parent, (char*)0);
    } else {
        /* C1EP7QWidgetPKc → (QWidget* parent, char* name=0) */
        w = new VLEMainWindow(parent, (char*)0);
    }
    g_pMainWindow = w;
    w->exec(true);                 /* vendor: devirtualised NK2Dialog::exec */
    if (g_pMainWindow) {
        delete g_pMainWindow;        /* virtual D0 via vtable slot 1 */
        g_pMainWindow = 0;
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
 * their lifetime). p2 = the path (lands in item[1] — the field
 * loadRecent QFile-checks); the re-append restores the original field
 * order because the VLRecentListItem ctor swaps fields 0/1 into
 * members 1/0 (call site passes (m_str3, m_str1, m_str2)).
 *
 * The vendor's "i <= nodes"/"it.node != node" qWarnings + the
 * /home/1500/source/np1500_sdk path come from qvaluelist.h asserts —
 * the same header our asserts-enabled build uses, so the warnings
 * reproduce. The O(n^2)-under-sharing detach-per-access quirk
 * reproduces naturally (same API, same shared global).
 * ------------------------------------------------------------------ */

QStringList* getRecentList();   /* vlfile.cpp — returns &s_recentList */

void addRecentItemToList(QString p1, QString p2, QString p3)
{
    QStringList& list = *getRecentList();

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
