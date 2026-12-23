// NK2Tool: is a memory card in the slot?
//
// Reconstructed from bin/dms.

#include "nk2tool.h"
#include <qglobal.h>
#include <stdio.h>
#include <string.h>

NK2Tool::NK2Tool()
{
}

bool NK2Tool::isExistsSDCard()
{
    char state[7];
    FILE *fp = fopen("/proc/jz/mmc", "rb");
    if (!fp) {
        printf("open '/proc/jz/mmc'file fail \n");
        return false;
    }
    if (fread(state, 1, 6, fp) != 6) {
        qDebug("read file error");
        fclose(fp);
        return false;
    }
    // vendor: the file stays open on this path
    state[6] = '\0';
    if (strcmp(state, "INSERT") == 0) {
        printf("stateInfo is %s\n", state);
        return true;
    }
    printf("stateInfo is %s\n", state);
    return false;
}
