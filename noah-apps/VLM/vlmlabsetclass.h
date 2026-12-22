#ifndef VLMLABSETCLASS_H
#define VLMLABSETCLASS_H

#include "nk2dialog.h"

/* vlmLabSetClass: the 实验设置 dialog, an NK2Dialog. Skeleton: only the members other units use so far; the
 * class is reconstructed in vlmlabsetclass.cpp. */

class vlmLabSetClass : public NK2Dialog
{
public:
    vlmLabSetClass(QWidget* parent = 0, const char* name = 0, bool modal = false,
                   WFlags fl = 0, bool hasTaskBar = false);
    ~vlmLabSetClass();

    char m_reserved236[632 - 236];   /* layout pending */
};

#endif /* VLMLABSETCLASS_H */
