/*
 * mypopmenu.cpp: myPopMenu (vendor TU 0x5ac5b0..0x5ad1e0).
 */
#include "mypopmenu.h"
#include "mybutton.h"

#include <qrect.h>
#include <qpixmap.h>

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

myPopMenu::myPopMenu(QWidget *parent)
    : QWidget(parent, 0)
{
}

/* Never called (both copies are unexported at 0x5acd58 / 0x5aceb4), so the
 * vendor name and parameter types are unknown: a menu with a background
 * picture. */
myPopMenu::myPopMenu(QWidget *parent, const char *back)
    : QWidget(parent, 0)
{
    if (back != NULL) {
        QPixmap pix(back);
        setBackgroundPixmap(pix);
    }
}

myPopMenu::~myPopMenu()
{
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
