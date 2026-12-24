/* vlmnumlineedit.cpp: VLMNumLineEdit: the dialogs' number field, see vlmnumlineedit.h. */

#include "vlmnumlineedit.h"

/* @0x493f78 */
VLMNumLineEdit::~VLMNumLineEdit()
{
}

/* @0x493fc8 */
VLMNumLineEdit::VLMNumLineEdit(QWidget* parent, const char* name)
    : VLLineEdit(parent, name)
{
}

/* @0x4941f0 */
VLMNumLineEdit::VLMNumLineEdit(double value, QWidget* parent, const char* name)
    : VLLineEdit(parent, name)
{
    setText(QString::number(value));
}

VLMNumLineEdit::VLMNumLineEdit(float value, QWidget* parent, const char* name)
    : VLLineEdit(parent, name)
{
    setText(QString::number(value));
}

/* @0x494830 */
VLMNumLineEdit::VLMNumLineEdit(int value, QWidget* parent, const char* name)
    : VLLineEdit(parent, name)
{
    setText(QString::number(value));
}
