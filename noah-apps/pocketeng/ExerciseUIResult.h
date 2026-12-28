#ifndef EXERCISEUIRESULT_H
#define EXERCISEUIRESULT_H

#include "NMFullscreenDialog.h"
#include "PLObject.h"

class ExerciseControl;
struct ExerciseUIResultPrivate;

// The result of an exercise and of its group so far
class ExerciseUIResult : public NMFullscreenDialog
{
    Q_OBJECT
public:
    ExerciseUIResult(ExerciseControl *control, bool &group);
    ~ExerciseUIResult();
    void updateView(List<ExerciseRecord> *records);
    ExerciseControl *control() { return m_control; }

private slots:
    void procHelp();
    void procBack();
    void doResume();
    void procTimer();

protected:
    void paintEvent(QPaintEvent *e);
    void mousePressEvent(QMouseEvent *e);

private:
    ExerciseControl *m_control;
    ExerciseUIResultPrivate *d;
    bool m_perfect;
    int m_right;
    int m_count;
    int m_groupPassed;
    int m_groupTips;
    int m_groupTotal;
    bool &m_group;                      // the whole group is done
};

#endif
