#include "pewidget.h"

PEWidget::PEWidget(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
}

PEWidget::~PEWidget()
{
}

bool PEWidget::focusNextPrevChild(bool next)
{
    return QWidget::focusNextPrevChild(next);
}
