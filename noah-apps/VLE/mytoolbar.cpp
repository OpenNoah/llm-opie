/* MyToolBar — stub bodies (see mytoolbar.h). Documented placeholders for
 * the vendor's ~4.5 KB implementation; dead behind the integrity gate.
 * Behaviour note: the stubs return defaults, so any NK2Dialog code path
 * that reaches them would differ from the vendor — none can (gate). */

#include "mytoolbar.h"

MyToolBar::MyToolBar(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
}

MyToolBar::~MyToolBar()
{
}

NK2SkinButton *MyToolBar::childButton(int)
{
    return 0;
}

int MyToolBar::buttonChildNum()
{
    return 0;
}

void MyToolBar::setCanAddCustom(int)
{
}

void MyToolBar::setChildNo(QObject *, int)
{
}