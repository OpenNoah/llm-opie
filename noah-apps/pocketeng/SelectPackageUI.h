#ifndef SELECTPACKAGEUI_H
#define SELECTPACKAGEUI_H

#include "NMFullscreenDialog.h"
#include "PLCommon.h"
#include "PLObject.h"

class SelectPackageControl;
struct SelectPackageUIPrivate;

// The packages of the device
class SelectPackageUI : public NMFullscreenDialog
{
    Q_OBJECT
public:
    SelectPackageUI(List<Package> *packages, SelectPackageControl *control, E_PL_FunctionMode mode);
    ~SelectPackageUI();
    void updateView(List<Package> *packages);
    E_PL_FunctionMode mode() { return m_mode; }
    SelectPackageControl *control() { return m_control; }

public slots:
    void select(int index);
    void procSearchClick();
    void procClose();
    void procHelpClicked(int index);
    void procSearch();

protected:
    bool event(QEvent *e);

private:
    void bindData(List<Package> *packages);

    SelectPackageUIPrivate *d;
    SelectPackageControl *m_control;
    E_PL_FunctionMode m_mode;
};

#endif
