#ifndef SELECTCATEGORYCONTROL_H
#define SELECTCATEGORYCONTROL_H

#include "PLCommon.h"
#include "PLObject.h"

class SelectCategoryUI;

class SelectCategoryControl
{
public:
    SelectCategoryControl(List<Category> *categories, E_PL_FunctionMode mode);
    ~SelectCategoryControl();
    void showView();
    void closeView();
    void select(int index);
    void selectPackage(bool nflash);
    void openNFlashList();
    void openCatHelp(int index);
    bool isSearching() { return m_searching; }

private:
    E_PL_FunctionMode m_mode;
    SelectCategoryUI *m_ui;
    List<Category> *m_categories;
    List<Category> *m_chosen;           // of another package
    Package *m_package;
    List<Package> *m_packages;
    bool m_searching;
};

#endif
