/*
 * wblistbox.cpp: WBListBox (see wblistbox.h).
 *
 * Reconstructed from the vendor binary.
 */
#include "wblistbox.h"

WBListBox::WBListBox(QWidget *parent, const char *name)
    : QListBox(parent, name)
{
    setMargins(0, 8, 0, 8);
}

WBListBox::~WBListBox()
{
}
