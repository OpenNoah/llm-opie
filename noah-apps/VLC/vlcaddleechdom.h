/* vlcaddleechdom.h: the dialog that adds a reagent to a container (添加药品). */
#ifndef VLCADDLEECHDOM_H
#define VLCADDLEECHDOM_H

#include "nk2dialog.h"

class vlcAddLeechdom : public NK2Dialog
{
    Q_OBJECT
public:
    vlcAddLeechdom(bool, QWidget* parent = 0, const char* name = 0);
    ~vlcAddLeechdom();

private:
    int m_w236[33];   /* 368 B; the members are not reconstructed yet */
};

#endif /* VLCADDLEECHDOM_H */
