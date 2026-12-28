#ifndef TESTRESULTUI_H
#define TESTRESULTUI_H

#include "NMFullscreenDialog.h"

class TestControl;
struct TestResultUIPrivate;

// Won, lost or drawn
class TestResultUI : public NMFullscreenDialog
{
    Q_OBJECT
public:
    TestResultUI(TestControl *control);
    ~TestResultUI();
    void updateView(int level, int right, int wrong);

public slots:
    void doExit();
    void doReDefy();

protected:
    bool event(QEvent *e);

private:
    TestControl *m_control;
    TestResultUIPrivate *d;
};

#endif
