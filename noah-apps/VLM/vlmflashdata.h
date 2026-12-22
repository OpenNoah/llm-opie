#ifndef VLMFLASHDATA_H
#define VLMFLASHDATA_H

#include "nk2dialog.h"

/* VLMFlashData: the 闪照实验数据 dialog, an NK2Dialog. Skeleton: only the members other units use so far; the
 * class is reconstructed in vlmflashdata.cpp. */

class VLMFlashData : public NK2Dialog
{
public:
    VLMFlashData(QWidget* parent);
    ~VLMFlashData();

    char m_reserved236[256 - 236];   /* layout pending */
};

#endif /* VLMFLASHDATA_H */
