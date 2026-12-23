#ifndef VLMGUIFUN_H
#define VLMGUIFUN_H

/* Two helpers of the attribute dialogs (vendor 0x4949f0, 0x494b28). */

#include <qcolor.h>

class QWidget;

void hideAllWidget(QWidget* w1, QWidget* w2, QWidget* w3, QWidget* w4, QWidget* w5, QWidget* w6);
int  qcolorToInt(QColor c);

#endif /* VLMGUIFUN_H */
