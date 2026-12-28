#ifndef TESTUI_H
#define TESTUI_H

#include "NMFullscreenDialog.h"
#include "PLObject.h"

class HWPanel;
class TestControl;
class spellword;
struct TestUIPrivate;

// Write the word that is spoken, against the clock
class TestUI : public NMFullscreenDialog
{
    Q_OBJECT
public:
    TestUI(List<Word> *words, TestControl *control);
    ~TestUI();
    void updateView();
    void initParameter();
    void componnentTxt();

public slots:
    void procTimerOver();
    void procFinishWord();
    void procStartWord();
    void doExit();
    void procButtonSound();
    void procNextWord();
    void checkSpeaker();
    void procShowHWFrame();
    void doTimerDelay();

protected:
    bool event(QEvent *e);

private:
    int getRndNum();
    void playTestResultMP3();
    void speak();
    void procSound();
    void calcuLen(QString text);

    List<Word> *m_words;
    TestControl *m_control;
    TestUIPrivate *d;
    HWPanel *m_panel;
    spellword *m_word;
};

#endif
