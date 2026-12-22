#ifndef VLMPROGRAMWND_H
#define VLMPROGRAMWND_H

#include "nk2dialog.h"

/* VLMProgramWnd: the 程序编辑器, an NK2Dialog. Skeleton: only the members other units use so far; the
 * class is reconstructed in vlmprogramwnd.cpp. */

class VLMProgramWnd : public NK2Dialog
{
public:
    static int edit(int prog, QWidget* parent);
};

#endif /* VLMPROGRAMWND_H */
