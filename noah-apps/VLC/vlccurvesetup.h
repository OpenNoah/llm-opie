/* vlccurvesetup.h: the properties dialog of the curve window. */
#ifndef VLCCURVESETUP_H
#define VLCCURVESETUP_H

#include "nk2dialog.h"

class VLCCurveSetup : public NK2Dialog
{
    Q_OBJECT
public:
    VLCCurveSetup(QWidget* parent = 0);
    ~VLCCurveSetup();

private:
    int m_w236[5];   /* 256 B; the members are not reconstructed yet */
};

#endif /* VLCCURVESETUP_H */
