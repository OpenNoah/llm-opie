// Spin box of the statistics dialogs.

#include <qlineedit.h>
#include <qspinbox.h>

#include "dmsstatspinbox.h"

DMSStatSpinBox::~DMSStatSpinBox()
{
}

DMSStatSpinBox::DMSStatSpinBox(int n, int n2, int n3, QWidget *parent, const char *name)
    : QSpinBox(n, n2, n3, parent, name)
{
    editor()->setReadOnly(true);
}

DMSStatSpinBox::DMSStatSpinBox(QWidget *parent, const char *name)
    : QSpinBox(parent, name)
{
    editor()->setReadOnly(true);
}
