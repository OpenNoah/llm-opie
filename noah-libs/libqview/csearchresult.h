// The questions the search has found so far, and what is searched (libqview.so).
#ifndef CSEARCHRESULT_H
#define CSEARCHRESULT_H

#include <qlist.h>
#include <qstringlist.h>

#include "crubric.h"
#include "cthreadmutex.h"
#include "../libbtsoft/read_zip.h"

// What the search in one pack gave
struct CPackageResult
{
    CPackageResult(int p, int s, int c) : package(p), status(s), count(c) {}

    int package;                // its number in the list of packs
    int status;                 // 0: found
    int count;
};

class CSearchResult
{
public:
    static int total();
    static void addTotalCount(int n);
    static int count();
    static void clear();
    static void append(QString file, int offset, int size);
    static CRubricIndex getItem(int i);
};

// The search takes the text as wchar_t; the vendor filled it as unsigned int
#if defined(_WIN32)
typedef wchar_t KeyChar;
#else
typedef unsigned int KeyChar;
#endif

extern QString g_msgblank;                  // before each message of the search windows
extern int g_TotalCount;                    // of all packs
extern QString g_sKeyword;
extern int g_nOption;
extern int g_nLevel;
extern QStringList g_slPackage;             // the packs
extern QList<CPackageResult> g_psrList;
extern QList<CRubricIndex> g_rlResult;
extern unsigned int g_currentPkgIndex;      // the pack g_sqSearch works on
extern CThreadMutex bt_mutex;

extern void *m_libHandle;                   // libbtsoft
extern SearchQuestion *(*BTCreate)();
extern void (*BTDestroy)(SearchQuestion *);
extern SearchQuestion *g_sqSearch;

#endif
