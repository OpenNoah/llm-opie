// libSearchEngine.so.1.0.0 (np1501): the full-text index of the desktop search, on CLucene 0.9.20.
// Used by desktopsearch and libdesktopsearch. np1501/notes/60-system-programs.md
#ifndef SEARCHENGINE_H
#define SEARCHENGINE_H

#include <string>
#include <vector>

// The fields of a search, the list ends with NSLD_FIELD_END.
enum { NSLD_FIELD_FILE = 1, NSLD_FIELD_CONTENTS = 2, NSLD_FIELD_END = 3 };
// The index: that of the user's disk or that of the SD card.
enum { NSLD_INDEX_USRDISK = 1, NSLD_INDEX_SD = 2 };
// getIndexThreadState()
enum { NSLD_THREAD_NONE = 0, NSLD_THREAD_RUN = 1, NSLD_THREAD_PAUSE = 2 };

struct NSLD_IndexStatus {
    int usrDisk;                // files that are not yet in the index
    int sd;
    int percent;                // of all files
};

extern "C" {
int getIndexThreadState();
int NSLD_Search_PauseIndex();
int NSLD_Search_ContinueIndex();
int NSLD_Search_StopIndex();
int NSLD_Search_NewIndex();
int NSLD_Search_GetIndexFiles(unsigned short disk, std::vector<std::string> &files);
int NSLD_Search_MFSearchFiles(const char *querytext, const int *iField, std::vector<std::string> &files);
int NSLD_Search_IndexStatus(NSLD_IndexStatus *status);
}

// Converters for other kinds of files. Nothing in the firmware sets them and this library does not call them:
// only *.txt files get their contents into the index.
typedef int (*NSLD_GetText)(const char *file, char *text, int size);     // RE: guessed, only the names are known
extern void *gpPDFHandler;
extern NSLD_GetText NSLD_Search_GetPDFText;
extern void *gpDOCHandler;
extern NSLD_GetText NSLD_Search_GetDOCText;
extern void *gpXLSHandler;
extern NSLD_GetText NSLD_Search_GetXLSText;
extern void *gpPPTHandler;
extern NSLD_GetText NSLD_Search_GetPPTText;
extern void *gpHTMHandler;
extern NSLD_GetText NSLD_Search_GetHTMText;
extern void *gpNWXHandler;
extern NSLD_GetText NSLD_Search_GetNWXText;

#endif
