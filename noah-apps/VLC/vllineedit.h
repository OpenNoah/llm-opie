#ifndef VLLINEEDIT_H
#define VLLINEEDIT_H

#include "nk2lineedit.h"

class VLKeyboardPanel;

class VLLineEdit : public NK2LineEdit
{
    Q_OBJECT
public:
    VLLineEdit(QWidget* parent = 0, const char* name = 0);
    VLLineEdit(const QString& text, QWidget* parent = 0, const char* name = 0);
    VLLineEdit(int value, QWidget* parent = 0, const char* name = 0);   /* unused */
    VLLineEdit(double value, QWidget* parent = 0, const char* name = 0);
    ~VLLineEdit();

    static VLKeyboardPanel* s_pKbPanel;
    static int  s_iKbPanelCount;
    static bool s_bTaskTarVisible;

protected:
    void focusOutEvent(QFocusEvent*);
    void focusInEvent(QFocusEvent*);

private slots:
    void showKbPanel();
    void recoverTaskBar();
    void procTextChanged(const QString&);

private:
    void init();

    int m_unused[5];
};

#endif /* VLLINEEDIT_H */
