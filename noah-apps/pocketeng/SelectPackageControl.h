#ifndef SELECTPACKAGECONTROL_H
#define SELECTPACKAGECONTROL_H

#include "PLCommon.h"
#include "PLObject.h"

class SelectPackageUI;

class SelectPackageControl
{
public:
    SelectPackageControl(List<Package> *packages, E_PL_FunctionMode mode);
    virtual ~SelectPackageControl();
    void showView();
    void closeView();
    void select(int index);
    void searchPackage();
    void searchNFlash();
    void openPkgHelp(int index);
    bool isSearching() { return m_searching; }

private:
    SelectPackageUI *m_ui;
    List<Package> *m_packages;
    List<Package> *m_found;             // after a search
    E_PL_FunctionMode m_mode;
    bool m_searching;
};

#endif
