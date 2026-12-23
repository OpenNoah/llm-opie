/* vlccaseattr.h: the properties dialog of a container (容器属性). */
#ifndef VLCCASEATTR_H
#define VLCCASEATTR_H

#include "nk2dialog.h"

class vlcCaseAttr : public NK2Dialog
{
    Q_OBJECT
public:
    vlcCaseAttr(QWidget* parent = 0, const char* name = 0);
    ~vlcCaseAttr();

    void showRqYpLiang();   /* the amounts, while the experiment runs */

private:
    int m_w236[173];   /* 928 B; the members are not reconstructed yet */
};

#endif /* VLCCASEATTR_H */
