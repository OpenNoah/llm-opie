/* vlcypmanager.h: VLCYpManager, static functions over the reagent file and the equations: which
 * equations a reagent takes part in, which ones fit a container. */
#ifndef VLCYPMANAGER_H
#define VLCYPMANAGER_H

#include "vlcdata.h"

class VLCYpManager
{
public:
    static int  search(const QString&);
    static void clearFcsList();
    static void q_sort(int, int);
    static void sort();
    static int  getFcsPRI(const FANGCHENGSHI&);
    static void addFcsToRq(int, int);
    static void modified(int, const QString&);
    static void added(int);
    static void relateFcs();
    static void resetFcsFanyingType(FANGCHENGSHI&);
    static void resetFcsTypeI(FANGCHENGSHI&);
    static void resortFcsIndex_(int);
    static void resortFcsIndex(int);
    static void procAutoFcs_(int);
    static void procAutoFcs(int);
    static bool del(int);
    static bool del(const QString&);
    static void readData(const QString&);
    static void writeData(const QString&);
};

#endif /* VLCYPMANAGER_H */
