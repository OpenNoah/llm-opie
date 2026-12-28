/* vlptools.cpp -- the free functions around the bench (vendor
 * 0x5703D0..0x570AF0). */

#include "vlptools.h"
#include <qregion.h>
#include <stdlib.h>
#include "nk2pub.h"

/* The bench: every piece of apparatus, the selected one, and the kind the
 * next tap creates. */
VLPUtensil*       g_pSelectedOne;
QList<VLPUtensil> g_utensilList;
UTENSIL_TYPE      g_tCreateType;


/* UT_NULL if there is no such name. */
UTENSIL_TYPE utensilNameToType(const QString& name)
{
    for (int i = 1; i < UT_COUNT; i++)
        if (UTENSIL_TYPE_NAME[i] == name)
            return (UTENSIL_TYPE)i;
    return UT_NULL;
}

long PtInRegion(const QPointArray& region, int x, int y)
{
    return QRegion(region).contains(QPoint(x, y));
}

long isVessel(VLPUtensil* u)
{
    if (!u)
        return 0;
    UTENSIL_TYPE type = u->getType();
    if (type == UT_BEAKER)
        return 1;
    if (type == UT_GRADUATED_FLASK)
        return 1;
    if (type == UT_OVERFLOW_CUP)
        return 1;
    return 0;
}

/* Offers u to every piece: the first that takes it becomes u's first link.
 * The present one is asked first. A poise keeps its link meanwhile. */
void toLinkFirstUtensil(VLPUtensil* u)
{
    if (!u)
        return;
    int n = g_utensilList.count();
    VLPUtensil* old = u->getFirst();
    if (old && old->tryToLinkSomeUtensil(u))
        return;
    if (u->getType() != UT_POISE)
        u->beLinkedByFirstUtensil(0);
    for (int i = 0; i < n; i++) {
        VLPUtensil* p = g_utensilList.at(i);
        if (p != u && p != old && p->tryToLinkSomeUtensil(u)) {
            u->beLinkedByFirstUtensil(p);
            return;
        }
    }
    if (u->getType() == UT_POISE)
        u->beLinkedByFirstUtensil(0);
}

void toLinkSecondUtensil(VLPUtensil* u)
{
    if (!u)
        return;
    int n = g_utensilList.count();
    VLPUtensil* first = u->getFirst();
    for (int i = 0; i < n; i++) {
        VLPUtensil* p = g_utensilList.at(i);
        if (p != u && p != first && p->tryToLinkSomeUtensil(u)) {
            u->beLinkedBySecondUtensil(p);
            return;
        }
    }
    u->beLinkedBySecondUtensil(0);
}

/* Puts u on the bench, before the first piece of its layer or higher, with
 * the first free number if it has none. */
void appendToUtensilList(VLPUtensil* u)
{
    if (!u || g_utensilList.find(u) >= 0)
        return;
    if (u->getOnlyId() == 0) {
        for (int id = 1; ; id++) {
            VLPUtensil* p;
            for (p = g_utensilList.first(); p; p = g_utensilList.next())
                if (p->getOnlyId() == id)
                    break;
            if (!p) {
                u->setOnlyId(id);
                break;
            }
        }
    }
    int n = g_utensilList.count();
    int level = UTENSIL_LAYER_LEVEL[u->getType()];
    int i;
    for (i = 0; i < n; i++)
        if (UTENSIL_LAYER_LEVEL[g_utensilList.at(i)->getType()] >= level)
            break;
    g_utensilList.insert(i, u);
}

void initGlobalVar()
{
    g_pSelectedOne = 0;
    g_utensilList.clear();
    g_utensilList.setAutoDelete(TRUE);
    g_tCreateType = UT_NULL;
    g_strFileVersion = FILE_VERSION;
    g_dbEnvTemperatue = 20;     /* degrees C */
    g_dbAtmPressure = 76;       /* cmHg */
    g_dbAtmDensity = 1.29;      /* kg/m3 */
    g_dbGravityAccel = 9.8;
}

void freeGlobalVar()
{
    g_utensilList.clear();
}
