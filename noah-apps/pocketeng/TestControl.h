#ifndef TESTCONTROL_H
#define TESTCONTROL_H

#include "PLObject.h"

class SetDifficultyUI;
class TestEntryUI;
class TestResultUI;
class TestUI;

class TestControl
{
public:
    enum State { Difficulty, Entry, Test, Result };

    TestControl(List<Word> *words);
    ~TestControl();
    void showView();
    void closeView();
    void nextView();
    void abort();
    void doReDefy();
    void nextWord();
    void wordCompleted(int status, int time);   // status 0: right
    void setLevel(int level);                   // 0 easy, 1 normal, 2 difficult, 3 like the learner
    int getLevel();
    void setCurrentUI(int ui);
    void setRate(int rate);
    int getRate();
    void setWinNum();
    int getWinNum();
    void setCurrentWordIndex();
    int getCurrentWordIndex();
    int getState() { return m_state; }

private:
    void calculate(List<TestRecord> *records, int &level, int &right, int &time);

    SetDifficultyUI *m_difficultyUI;
    TestEntryUI *m_entryUI;
    TestUI *m_testUI;
    TestResultUI *m_resultUI;
    void *m_unused;
    List<Word> *m_words;
    List<TestRecord> *m_records;
    int m_rate;
    int m_wins;
    int m_state;
    int m_level;
    int m_index;
    int m_total;
};

#endif
