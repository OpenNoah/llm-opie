/*
 * hrglobal.cpp: see hrglobal.h.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <string.h>
#include <metaengine.h>
#include "hrglobal.h"
#include "nmcommonwidget.h"

tagGlobalVar *g_HR_ptGlobalBar;

int HRInit()
{
    g_HR_ptGlobalBar = new tagGlobalVar;
    g_HR_ptGlobalBar->opieDir = getenv("OPIEDIR");
    if (HR_Init((g_HR_ptGlobalBar->opieDir + "/Settings/" + "HistoryRecord.bin").ascii()) != 0)
        return FALSE;
    QString dir = g_HR_ptGlobalBar->opieDir + "/data/";
    char path[256];
    strcpy(path, dir.ascii());
    if (Meta_DictInit(path) != 0) {
        HR_UnInit();
        return FALSE;
    }
    return TRUE;
}

void HRUnInit()
{
    delete g_HR_ptGlobalBar;
    g_HR_ptGlobalBar = 0;
    Meta_DictFinal();
    HR_UnInit();
}

/* Not used; the name is ours (not in the binary). */
QString HRFindPicture(const char *dir, const char *file)
{
    char path[128] = { 0 };
    strcpy(path, dir);
    strcat(path, file);
    return Dict_qembed_findData(path);
}
