/* VL free functions — the app-level helpers outside the class tree.
 * Round 3b: isExistsSDCard + showMainWindow (both INSTRUCTION-LEVEL
 * decoded from the vendor bin/VLE). execNEPlayer (0x4c388c, 2508 B),
 * addRecentItemToList (0x4c4258, 5696 B) and vleLoadPixmap remain
 * documented stubs in vldeps.cpp until their rounds. */

#include "vldeps.h"

#include <stdio.h>
#include <string.h>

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