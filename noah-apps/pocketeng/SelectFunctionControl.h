#ifndef SELECTFUNCTIONCONTROL_H
#define SELECTFUNCTIONCONTROL_H

#include "PLCommon.h"

class SelectFunctionUI;

class SelectFunctionControl
{
public:
    SelectFunctionControl();
    ~SelectFunctionControl();
    void showView();
    void closeView();
    void gotoExercise();
    void gotoStudy();
    void gotoTest();

private:
    void selectFunction(E_PL_FunctionMode mode);

    SelectFunctionUI *m_ui;
};

#endif
