#include "pescrollview.h"

PEScrollView::PEScrollView(QWidget *parent, const char *name, WFlags f)
    : QScrollView(parent, name, f)
{
}

bool PEScrollView::focusNextPrevChild(bool next)
{
    return QScrollView::focusNextPrevChild(next);
}
