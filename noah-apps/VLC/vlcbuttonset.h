/* vlcbuttonset.h: the properties dialog of a button object. */
#ifndef VLCBUTTONSET_H
#define VLCBUTTONSET_H

#include "nk2dialog.h"

class vlcButtonSet : public NK2Dialog
{
    Q_OBJECT
public:
    vlcButtonSet(QWidget* parent = 0, const char* name = 0);
    ~vlcButtonSet();

private:
    int m_w236[8];   /* 268 B; the members are not reconstructed yet */
};

#endif /* VLCBUTTONSET_H */
