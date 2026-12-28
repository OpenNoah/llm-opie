#ifndef EXERCISECONTROL_H
#define EXERCISECONTROL_H

#include <qwidget.h>

#include "PLObject.h"

class ExerciseUI;
class ExerciseUICheck;
class ExerciseUIResult;

// Which words an exercise takes: the next division, the first one again, what is not passed yet
enum E_EXERMODE { Exer_Next, Exer_Again, Exer_Unfinished };

class ExerciseControl : public QWidget
{
    Q_OBJECT
public:
    enum State { Exercise, Result, Unused, Check };

    ExerciseControl(Group *group);
    ~ExerciseControl();
    void showView();
    void closeView();
    void nextWord();
    void redo();
    void wordComplete(int status, int time);    // status 0: without help
    void acceptResult();
    void nextExercise();
    void reExercise();
    void unFinshExercise();
    int getCurrentWordIndex();

private:
    void initExerciseUI(E_EXERMODE mode);
    void divisionCompleted();
    void appendRecord();
    void checkStamp();
    void clear();

    Group *m_group;
    List<Division> *m_divisions;
    List<Word> *m_words;
    int m_index;
    bool m_last;                        // the last division of the group
    ExerciseUI *m_ui;
    ExerciseUIResult *m_result;
    ExerciseUICheck *m_check;
    List<ExerciseRecord> *m_records;
    int m_state;
};

#endif
