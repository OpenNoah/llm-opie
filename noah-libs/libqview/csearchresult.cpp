// CSearchResult: the questions the search has found so far, and what is searched (libqview.so).
#include "csearchresult.h"

#include <iostream>
#include <string.h>

int g_TotalCount;
QString g_sKeyword;
int g_nOption;
int g_nLevel;
QStringList g_slPackage;
QList<CPackageResult> g_psrList;
QList<CRubricIndex> g_rlResult;
unsigned int g_currentPkgIndex;
CThreadMutex bt_mutex;

int CSearchResult::total()
{
    int n = 0;
    if (bt_mutex.trylock()) {
        n = g_TotalCount;
        bt_mutex.unlock();
    }
    return n;
}

void CSearchResult::addTotalCount(int n)
{
    bt_mutex.trylock();
    g_TotalCount += n;
    bt_mutex.unlock();
}

int CSearchResult::count()
{
    int n = 0;
    if (bt_mutex.trylock()) {
        n = g_rlResult.count();
        bt_mutex.unlock();
    }
    return n;
}

void CSearchResult::clear()
{
    if (bt_mutex.lock()) {
        g_rlResult.clear();
        bt_mutex.unlock();
    }
}

void CSearchResult::append(QString file, int offset, int size)
{
    g_rlResult.append(new CRubricIndex(QString(file.local8Bit().data()), offset, size));
}

// The question i. The places of the questions of a pack are read from the engine when they are needed
CRubricIndex CSearchResult::getItem(int i)
{
    CRubricIndex r;
    if (bt_mutex.lock()) {
        if (i <= g_TotalCount - 1) {
            if (i >= (int)g_rlResult.count()) {
                while (i > (int)g_rlResult.count() - 1 && (g_nOption == 0 || g_nOption == 1)) {
                    if (!g_sqSearch)
                        break;
                    int offset = 0, size = 0;
                    if (g_sqSearch->NextResult(&offset, &size)) {
                        append(g_slPackage[g_currentPkgIndex], offset, size);
                    } else {
#ifndef __mips__
                        if ((int)g_psrList.count() - 1 <= (int)g_currentPkgIndex)
                            break;
#endif
                        // RE: vendor: after the last pack the outer loop goes on for ever if there are fewer questions than counted
#ifndef __mips__
                        bool more = false;
#endif
                        while ((int)g_psrList.count() - 1 > (int)g_currentPkgIndex) {
                            g_currentPkgIndex++;
                            CPackageResult *p = g_psrList.at(g_currentPkgIndex);
                            if (p->status == 0 && p->count != 0) {
                                KeyChar *key = new KeyChar[g_sKeyword.length() + 1];
                                for (uint k = 0; k < g_sKeyword.length(); k++)
                                    key[k] = g_sKeyword.at(k).unicode();
                                key[g_sKeyword.length()] = 0;
                                int status = 0;
                                QString &package = g_slPackage[g_currentPkgIndex];
                                char *file = new char[package.local8Bit().length() + 1];
                                strcpy(file, package.local8Bit());
                                file[package.local8Bit().length()] = 0;
                                if (g_sqSearch) {
                                    BTDestroy(g_sqSearch);
                                    g_sqSearch = NULL;
                                }
                                g_sqSearch = BTCreate();
#ifdef NOAH_HOST_ROOTFS
                                g_sqSearch->Search(NOAH_PATH_C(file), (wchar_t *)key, g_nOption, g_nLevel, &status);
#else
                                g_sqSearch->Search(file, (wchar_t *)key, g_nOption, g_nLevel, &status);
#endif
                                delete[] file;
                                delete[] key;
#ifndef __mips__
                                more = true;
#endif
                                break;
                            }
                        }
#ifndef __mips__
                        if (!more)
                            break;
#endif
                    }
                }
                if (g_rlResult.count() > 0)
                    r = *g_rlResult.at(g_rlResult.count() - 1);
            } else if (i >= 0)
                r = *g_rlResult.at(i);
            else if (g_rlResult.count() > 0)
                r = *g_rlResult.at(0);
        }
        bt_mutex.unlock();
    }
    return r;
}
