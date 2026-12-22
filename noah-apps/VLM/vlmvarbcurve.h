#ifndef VLMVARBCURVE_H
#define VLMVARBCURVE_H

#include "nk2widget.h"

/* VLMVarbCurve: the variable-curve plot, an NK2Widget (vlmvarbcurve.cpp).
 * Skeleton: only the members other units use so far; the slots and the
 * rest of the moc table come with the class. */

class VLMVarbCurve : public NK2Widget
{
public:
    /* moc's tr, written out until the class (Q_OBJECT, its moc unit and
     * vtable) is reconstructed */
    static QString tr(const char*);

    VLMVarbCurve(QWidget* parent = 0, const char* name = 0);
    ~VLMVarbCurve();

    void loadSetting();
    void updateWindow();
    static void preparInit();
};

#endif /* VLMVARBCURVE_H */
