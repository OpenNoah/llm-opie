#ifndef EXERCISEUICHECK_H
#define EXERCISEUICHECK_H

#include "NMFullscreenDialog.h"
#include "PLObject.h"

class ExerciseControl;
struct ExerciseUICheckPrivate;

// What to do after an exercise
class ExerciseUICheck : public NMFullscreenDialog
{
    Q_OBJECT
public:
    ExerciseUICheck(ExerciseControl *control, bool &group);
    ~ExerciseUICheck();
    void updateView(List<ExerciseRecord> *records);
    bool isGroup() { return m_group; }

protected slots:
    void procBack();
    void procHelp();
    void procReEex();
    void procUnfinished();
    void procEexNext();

private:
    ExerciseUICheckPrivate *d;
    ExerciseControl *m_control;
    bool &m_group;                      // the whole group is done
    int m_passed;
    int m_total;
};

#endif
