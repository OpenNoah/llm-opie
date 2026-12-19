/*
 * prov_u32.h: declarations from other units needed by unit u32's files
 * (provisional.h style: the vendor's size and only the members used).
 */
#ifndef PROV_U32_H
#define PROV_U32_H

#include <qwidget.h>

/* mybutton.h (vendor TU 0x5a87b8), size 184 */
class myButton : public QWidget
{
public:
    myButton(QWidget *parent, const char *name, int x, int y, int w, int h,
             const char *normal, const char *press, const char *sound,
             unsigned char alpha, const char *disable, bool enable);
    void set_enable(bool enable);
private:
    char pad_[184 - sizeof(QWidget)];
};

#endif
