#ifndef STUDYCONTROL_H
#define STUDYCONTROL_H

#include "PLObject.h"

class StudyUI;
class StudyUICheck;

class StudyControl
{
public:
    enum State { Study, Check };

    StudyControl(List<Word> *words);
    ~StudyControl();
    void showView();
    void closeView();
    void nextWord();
    void prevWord();
    void gotoEexrcise();
    void setAuto();
    void setManual();
    int getCurrentWordIndex();
    int getState() { return m_state; }

private:
    List<Word> *m_words;
    StudyUI *m_ui;
    StudyUICheck *m_check;
    int m_index;
    int m_state;
};

#endif
