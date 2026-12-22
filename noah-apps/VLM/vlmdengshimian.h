#ifndef VLMDENGSHIMIAN_H
#define VLMDENGSHIMIAN_H

#include <nmqdialog.h>

/* vlmDengShiMian: the 绘制等势面 dialog, an NMQDialog. Skeleton: only the members other units use so far; the
 * class is reconstructed in vlmdengshimian.cpp. */

class vlmDengShiMian : public NMQDialog
{
public:
    vlmDengShiMian(QWidget* parent = 0, const char* name = 0, bool modal = false,
       WFlags fl = 0, bool hasTaskBar = false);
    ~vlmDengShiMian();

#if !defined(__LP64__) && !defined(_LP64)
    char m_reserved[256 - sizeof(NMQDialog)];   /* layout pending (vendor size 256) */
#endif
};

#endif /* VLMDENGSHIMIAN_H */
