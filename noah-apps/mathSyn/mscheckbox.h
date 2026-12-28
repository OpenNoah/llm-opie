#ifndef MSCHECKBOX_H
#define MSCHECKBOX_H

#include "nmcheckbox.h"

class MSCheckBox : public NMCheckBox
{
public:
    MSCheckBox(QWidget *parent = 0, const char *name = 0);
    ~MSCheckBox();

    int m_iIndex;
};

#endif
