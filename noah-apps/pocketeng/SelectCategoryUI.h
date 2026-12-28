#ifndef SELECTCATEGORYUI_H
#define SELECTCATEGORYUI_H

#include "NMFullscreenDialog.h"
#include "PLCommon.h"
#include "PLObject.h"

class SelectCategoryControl;
struct SelectCategoryUIPrivate;

// The categories of a package
class SelectCategoryUI : public NMFullscreenDialog
{
    Q_OBJECT
public:
    SelectCategoryUI(List<Category> *categories, SelectCategoryControl *control, E_PL_FunctionMode mode);
    ~SelectCategoryUI();
    void updateView(List<Category> *categories);
    E_PL_FunctionMode mode() { return m_mode; }
    SelectCategoryControl *control() { return m_control; }

private slots:
    void select(int index);
    void procOpenPkg();
    void procOpenNFlashClick();
    void procOpenNFlashList();
    void procClose();
    void procHelpClicked(int index);

protected:
    bool event(QEvent *e);

private:
    void bindData(List<Category> *categories);

    E_PL_FunctionMode m_mode;
    SelectCategoryControl *m_control;
    SelectCategoryUIPrivate *d;
};

#endif
