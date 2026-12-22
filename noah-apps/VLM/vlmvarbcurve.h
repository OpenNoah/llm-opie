#ifndef VLMVARBCURVE_H
#define VLMVARBCURVE_H

#include "nk2widget.h"

/* VLMVarbCurve: the variable-curve plot, an NK2Widget. Skeleton: only the members other units use so far; the
 * class is reconstructed in vlmvarbcurve.cpp. */

class VLMVarbCurve : public NK2Widget
{
public:
    VLMVarbCurve(QWidget* parent = 0, const char* name = 0);
    ~VLMVarbCurve();

    void loadSetting();
    void updateWindow();
    static void preparInit();
};

#endif /* VLMVARBCURVE_H */
