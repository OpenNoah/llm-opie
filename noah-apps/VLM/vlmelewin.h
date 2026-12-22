#ifndef VLMELEWIN_H
#define VLMELEWIN_H

#include <nmqdialog.h>

/* vlmEleWin: the 绘制电场线 dialog, an NMQDialog. Skeleton: only the members other units use so far; the
 * class is reconstructed in vlmelewin.cpp. */

class vlmEleWin : public NMQDialog
{
public:
    vlmEleWin(QWidget* parent = 0, const char* name = 0, bool modal = false,
       WFlags fl = 0, bool hasTaskBar = false);
    ~vlmEleWin();

#if !defined(__LP64__) && !defined(_LP64)
    char m_reserved[248 - sizeof(NMQDialog)];   /* layout pending (vendor size 248) */
#endif
};

#endif /* VLMELEWIN_H */
