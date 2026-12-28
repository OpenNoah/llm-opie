/* The search for files of libDictEngine (srch.c there); found files are kept in a list file. */
#ifndef SRCH_H
#define SRCH_H

struct SrchRecord {
    char path[256];
    char date[33];              /* when the file was changed, as text */
};

extern "C" {
int SRCH_EngineInit(const char *listFile);      // 0: success; the path goes to a shell as it is
void SRCH_EngineUnInit();
int SRCH_CheckIniFileIsExist();
void SRCH_SetSearchFlag();
int SRCH_DoSearchByDirName(const char *dir, const char *ext, unsigned char dates);
unsigned short SRCH_GetFileCount();
unsigned short SRCH_GetFileList(unsigned short index, unsigned short num, SrchRecord *list, unsigned int *size);
}

#endif
