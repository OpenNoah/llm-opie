#ifndef EXERCISEUI_H
#define EXERCISEUI_H

#include "NMFullscreenDialog.h"
#include "PLObject.h"

class ExerciseControl;
class HWPanel;
class spellword;
struct ExerciseUIPrivate;

// Write the word that is spoken
class ExerciseUI : public NMFullscreenDialog
{
    Q_OBJECT
public:
    ExerciseUI(List<Word> *words, ExerciseControl *control);
    ~ExerciseUI();
    void updateView();
    int state();                        // 0 writing, 1 right, 2 with help

protected:
    bool event(QEvent *e);

private slots:
    void procBack();
    void procHelp();
    void procSound();
    void procTip();
    void procAnswer();
    void procFinishWord();
    void procNext();
    void procAgain();

private:
    void speak();

    List<Word> *m_words;
    ExerciseControl *m_control;
    ExerciseUIPrivate *d;
    HWPanel *m_panel;
    spellword *m_word;
};

#endif
