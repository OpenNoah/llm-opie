#ifndef SELECTGROUPCONTROL_H
#define SELECTGROUPCONTROL_H

#include "PLCommon.h"
#include "PLObject.h"

class SelectGroupUI;

class SelectGroupControl
{
public:
    SelectGroupControl(List<Group> *groups, E_PL_FunctionMode mode);
    ~SelectGroupControl();
    void showView();
    void closeView();
    void select(int index);

private:
    E_PL_FunctionMode m_mode;
    List<Group> *m_groups;
    SelectGroupUI *m_ui;
};

#endif
