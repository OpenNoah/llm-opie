/* vloglobal.cpp -- the optics model's globals and free functions (vendor
 * TU 0x552160..0x552BB8, static initialiser 0x5526E4; .bss
 * 0x5D7B20..0x5D7BB0). The source name is unknown; the name is ours.
 *
 * Verification: checked against the disassembly only (first pass). */

#include "vlodefs.h"
#include "vloutensil.h"
#include "vlokernel.h"
#include <qpointarray.h>
#include <qregion.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

VLOUtensil*       g_pSelectedOne;
QList<VLOUtensil> g_utensilList;
UTENSIL_TYPE      g_tCreateType;
QString           g_strFileVersion;
QString           g_strExpIntro;
int  g_iCentreX;
int  g_iCentreY;
int  g_iLineWidth;
int  g_iExpSpeed;
int  g_iUtensilColor;
int  g_iBgColor;
int  g_iNormalColor;
long g_bDrawNormal;
long g_bDrawReflection;
long g_bDrawOrigProlong;
long g_bDrawOrigRevProlong;
long g_bDrawReflectRevProlong;
long g_bDrawRefractRevProlong;
int  gnCheckNum;
int  gnRelateNum[10];

/* The NK2 picture directory every NK2 TU gets (0x5D7BB0, unused). */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

/* d rounded to prec decimals (prec digits after the integer part). */
double getNumPrec(double d, int prec)
{
    char buf[100];
    memset(buf, 0, 100);
    sprintf(buf, "%d", (int)d);
    gcvt(d, strlen(buf) + prec, buf);
    return atof(buf);
}

/* The type stored under a name (UT_NULL for an unknown one). */
UTENSIL_TYPE utensilNameToType(const QString& name)
{
    for (int i = 1; i < UT_COUNT; i++) {
        if (UTENSIL_TYPE_NAME[i] == name)
            return (UTENSIL_TYPE)i;
    }
    return UT_NULL;
}

bool PtInRegion(const QPointArray& a, int x, int y)
{
    return QRegion(a, false).contains(QPoint(x, y));
}

/* Adds u (once) with the lowest unused id, before the first utensil of
 * a higher layer. */
void appendToUtensilList(VLOUtensil* u)
{
    if (u == 0)
        return;
    if (g_utensilList.find(u) >= 0)
        return;
    if (u->m_iOnlyId == 0) {
        int id = 1;
        VLOUtensil* w;
        while (1) {
            for (w = g_utensilList.first(); w; w = g_utensilList.next())
                if (id == w->m_iOnlyId)
                    break;
            if (!w)
                break;
            id++;
        }
        u->setOnlyId(id);
    }
    int n = g_utensilList.count();
    int level = UTENSIL_LAYER_LEVEL[u->m_type];
    int pos = n;
    for (int i = 0; i < n; i++) {
        if (UTENSIL_LAYER_LEVEL[g_utensilList.at(i)->m_type] >= level) {
            pos = i;
            break;
        }
    }
    g_utensilList.insert(pos, u);
}

void freeGlobalVar()
{
    VLOKernel::uninit();
    g_utensilList.clear();
}

/* A new experiment: no utensils, the default settings. */
void initGlobalVar()
{
    g_pSelectedOne = 0;
    g_utensilList.clear();
    g_utensilList.setAutoDelete(true);
    g_tCreateType = UT_NULL;
    g_strFileVersion = FILE_VERSION;
    g_strExpIntro = "";
    g_iCentreX = 160;
    g_iCentreY = 107;
    g_iUtensilColor = 0xffffff;
    g_iNormalColor = 0xc8c8c8;
    g_iLineWidth = 1;
    g_iExpSpeed = 1;
    g_iBgColor = 0;
    g_bDrawNormal = 1;
    g_bDrawReflection = 1;
    g_bDrawOrigProlong = 0;
    g_bDrawOrigRevProlong = 0;
    g_bDrawReflectRevProlong = 1;
    gnCheckNum = 0;
    g_bDrawRefractRevProlong = 1;
    for (int i = 0; i < 10; i++)
        gnRelateNum[i] = 0;
    VLOKernel::init();
}
