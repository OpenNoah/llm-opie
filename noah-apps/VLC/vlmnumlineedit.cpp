/* vlmnumlineedit.cpp: VLMNumLineEdit: the dialogs' number field, see vlmnumlineedit.h. */

#include "vlmnumlineedit.h"

VLMNumLineEdit::~VLMNumLineEdit()
{
}

VLMNumLineEdit::VLMNumLineEdit(QWidget* parent, const char* name)
    : VLLineEdit(parent, name)
{
}

VLMNumLineEdit::VLMNumLineEdit(double value, QWidget* parent, const char* name)
    : VLLineEdit(parent, name)
{
    setText(QString::number(value));
}

VLMNumLineEdit::VLMNumLineEdit(int value, QWidget* parent, const char* name)
    : VLLineEdit(parent, name)
{
    setText(QString::number(value));
}
