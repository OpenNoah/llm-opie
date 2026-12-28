#ifndef STUDYUI_H
#define STUDYUI_H

#include "NMFullscreenDialog.h"
#include "PLObject.h"

class HWPanel;
class StudyControl;
class spellword;
struct StudyUIPrivate;

// Shows and speaks the words one after the other
class StudyUI : public NMFullscreenDialog
{
    Q_OBJECT
public:
    StudyUI(List<Word> *words, StudyControl *control);
    ~StudyUI();
    void updateView();

protected:
    bool event(QEvent *e);

protected slots:
    void checkSpeaker();
    void procBack();
    void procHelp();
    void procSound();
    void procAutoPlay();
    void procManualPlay();
    void procPrev();
    void procNext();

private:
    void speak();

    List<Word> *m_words;
    StudyControl *m_control;
    bool m_auto;
    int m_fontSize;
    HWPanel *m_panel;
    spellword *m_word;
    StudyUIPrivate *d;
};

#endif
