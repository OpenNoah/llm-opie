/*
 * mypopmenu.cpp: myPopMenu (vendor TU 0x5ac5b0..0x5ad1e0).
 */
#include "mypopmenu.h"
#include "mybutton.h"

#include <qrect.h>

/* Show the menu at (x, y), moved left/up when it would leave the 320x240
 * screen. */
void myPopMenu::pop_up(int x, int y)
{
    /* Vendor quirk: r is computed and never used. */
    QRect r;
    r = rect();
    if (320 - x >= width()) {
        if (240 - y < height())
            y -= height();
    } else {
        x -= width();
        if (240 - y < height())
            y -= height();
    }
    hide();
    setGeometry(x, y, width(), height());
    show();
}

/* Add an item button; its clicked(void *) is forwarded as the menu's. */
myButton *myPopMenu::insertItem(int x, int y, int w, int h, const char *normal,
                                const char *press, const char *disable, bool enable,
                                void *data)
{
    myButton *b = new myButton(this, 0, normal, press, disable, enable, data);
    b->setGeometry(x, y, w, h);
    connect(b, SIGNAL(clicked(void *)), this, SIGNAL(clicked(void *)));
    return b;
}

myPopMenu::~myPopMenu()
{
}

myPopMenu::myPopMenu(QWidget *parent)
    : QWidget(parent, 0)
{
}
