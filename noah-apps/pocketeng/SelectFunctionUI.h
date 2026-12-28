#ifndef SELECTFUNCTIONUI_H
#define SELECTFUNCTIONUI_H

#include "NMFullscreenDialog.h"

class SelectFunctionControl;
struct SelectFunctionUIPrivate;

// Exercise, study or test
class SelectFunctionUI : public NMFullscreenDialog
{
    Q_OBJECT
public:
    SelectFunctionUI(SelectFunctionControl *control);
    ~SelectFunctionUI();

protected:
    void mouseMoveEvent(QMouseEvent *e);

protected slots:
    void procClose();
    void procClearHistoryClick();
    void gotoExercise();
    void gotoStudy();
    void gotoTest();

private:
    SelectFunctionControl *m_control;
    SelectFunctionUIPrivate *d;
};

#endif
