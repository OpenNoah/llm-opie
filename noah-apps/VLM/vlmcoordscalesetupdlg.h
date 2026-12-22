#ifndef VLMCOORDSCALESETUPDLG_H
#define VLMCOORDSCALESETUPDLG_H

/* VLMCoordScaleSetupDlg: the coordinate-scale dialog of 新建, an
 * NK2Dialog (280 B: the operator new size in VLMMainWindow::procNew). Skeleton: only the members other units use so far; the
 * class is reconstructed in vlmcoordscalesetupdlg.cpp. */

#include "nk2dialog.h"

class VLMCoordScaleSetupDlg : public NK2Dialog
{
public:
    VLMCoordScaleSetupDlg(QWidget* parent);
    ~VLMCoordScaleSetupDlg();

    double scale();

    char m_reserved236[280 - 236];   /* layout pending */
};

#endif /* VLMCOORDSCALESETUPDLG_H */
