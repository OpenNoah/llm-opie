#ifndef TESTENTRYUI_H
#define TESTENTRYUI_H

#include "NMFullscreenDialog.h"
#include "PLObject.h"

class TestControl;
struct TestEntryUIPrivate;

// Ready, or not
class TestEntryUI : public NMFullscreenDialog
{
    Q_OBJECT
public:
    TestEntryUI(List<Word> *words, TestControl *control);
    ~TestEntryUI();

public slots:
    void showTestUI();
    void abort();
    void doExit();

protected:
    bool event(QEvent *e);

private:
    TestEntryUIPrivate *d;
};

#endif
