#ifndef SETDIFFICULTYUI_H
#define SETDIFFICULTYUI_H

#include "NMFullscreenDialog.h"
#include "PLObject.h"

class TestControl;
struct SetDifficultyUIPrivate;

// Whom to compete with
class SetDifficultyUI : public NMFullscreenDialog
{
    Q_OBJECT
public:
    SetDifficultyUI(List<Word> *words, TestControl *control);
    ~SetDifficultyUI();

protected:
    bool event(QEvent *e);

protected slots:
    void doExit();
    void setEasyCpt();
    void setNormalCpt();
    void setDifficultCpt();
    void setMeCpt();

private:
    SetDifficultyUIPrivate *d;
};

#endif
