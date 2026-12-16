/* VL free functions — the app-level helpers outside the class tree.
 * Round 3b: isExistsSDCard + showMainWindow (both INSTRUCTION-LEVEL
 * decoded from the vendor bin/VLE). execNEPlayer (0x4c388c, 2508 B),
 * addRecentItemToList (0x4c4258, 5696 B) and vleLoadPixmap remain
 * documented stubs in vldeps.cpp until their rounds. */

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
        fclose(f);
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
    QWidget* parent = g_pMainWindow;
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