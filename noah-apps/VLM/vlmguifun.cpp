/* vlmguifun.cpp: helpers of the attribute dialogs, see vlmguifun.h. */

#include "vlmguifun.h"
#include <qwidget.h>

/* @0x4949f0 */
void hideAllWidget(QWidget* w1, QWidget* w2, QWidget* w3, QWidget* w4, QWidget* w5, QWidget* w6)
{
    if (w1) w1->hide();
    if (w2) w2->hide();
    if (w3) w3->hide();
    if (w4) w4->hide();
    if (w5) w5->hide();
    if (w6) w6->hide();
}

/* @0x494b28: blue is the low byte here, so this is QColor::rgb() without the alpha */
int qcolorToInt(QColor c)
{
    return c.red() * 65536 + c.green() * 256 + c.blue();
}
