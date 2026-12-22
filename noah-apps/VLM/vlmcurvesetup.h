#ifndef VLMCURVESETUP_H
#define VLMCURVESETUP_H

#include "nk2dialog.h"

/* VLMCurveSetup: the 变量曲线 setup dialog, an NK2Dialog. Skeleton: only the members other units use so far; the
 * class is reconstructed in vlmcurvesetup.cpp. */

class VLMCurveSetup : public NK2Dialog
{
public:
    VLMCurveSetup(QWidget* parent);
    ~VLMCurveSetup();

    char m_reserved236[256 - 236];   /* layout pending */
};

#endif /* VLMCURVESETUP_H */
