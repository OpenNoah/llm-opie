#ifndef VLPTOOLS_H
#define VLPTOOLS_H

/* vlptools.h -- the free functions around the bench (vlptools.cpp). */

#include "vlputensil.h"
#include <qpixmap.h>

UTENSIL_TYPE utensilNameToType(const QString& name);
long PtInRegion(const QPointArray& region, int x, int y);
long isVessel(VLPUtensil* u);
void toLinkFirstUtensil(VLPUtensil* u);
void toLinkSecondUtensil(VLPUtensil* u);
void appendToUtensilList(VLPUtensil* u);
double getNumPrec(double v, int prec);
QPixmap vlpLoadPixmap(const QString& name);     /* vlploadpixmap.cpp */
void initGlobalVar();
void freeGlobalVar();

#endif /* VLPTOOLS_H */
