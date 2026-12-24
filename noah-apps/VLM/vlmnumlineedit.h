#ifndef VLMNUMLINEEDIT_H
#define VLMNUMLINEEDIT_H

#include "vllineedit.h"

class QWidget;

/* VLMNumLineEdit: the dialogs' number field, a VLLineEdit preset with a number
 * Vendor unit from 0x493f78; 224 bytes. */
class VLMNumLineEdit : public VLLineEdit
{
    Q_OBJECT
public:
    ~VLMNumLineEdit();
    VLMNumLineEdit(QWidget* parent = 0, const char* name = 0);
    VLMNumLineEdit(double value, QWidget* parent, const char* name = 0);
    VLMNumLineEdit(float value, QWidget* parent, const char* name = 0);   /* nobody calls it */
    VLMNumLineEdit(int value, QWidget* parent, const char* name = 0);

private:

};

#endif /* VLMNUMLINEEDIT_H */
