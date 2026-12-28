#ifndef SELECTGROUPUI_H
#define SELECTGROUPUI_H

#include "NMFullscreenDialog.h"
#include "PLCommon.h"
#include "PLObject.h"

class SelectGroupControl;
struct SelectGroupUIPrivate;

// The groups of a category, with the results so far
class SelectGroupUI : public NMFullscreenDialog
{
    Q_OBJECT
public:
    SelectGroupUI(List<Group> *groups, SelectGroupControl *control, E_PL_FunctionMode mode);
    ~SelectGroupUI();
    void updateView(List<Group> *groups);
    E_PL_FunctionMode mode() { return m_mode; }

public slots:
    void select(int index);
    void procClose();

private:
    void bindData(List<Group> *groups);

    E_PL_FunctionMode m_mode;
    SelectGroupControl *m_control;
    SelectGroupUIPrivate *d;
};

#endif
