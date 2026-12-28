#ifndef WELCOMECONTROL_H
#define WELCOMECONTROL_H

class MainEntryControl;
class WelcomeUI;
class WelcomeWord;

class WelcomeControl
{
public:
    WelcomeControl(WelcomeWord *word, MainEntryControl *entry);
    ~WelcomeControl();
    void showView();
    void closeView();
    void skip();
    void viewHistory();

private:
    WelcomeUI *m_ui;
    WelcomeWord *m_word;
    MainEntryControl *m_entry;
};

#endif
