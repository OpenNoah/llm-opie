#ifndef MAINENTRYCONTROL_H
#define MAINENTRYCONTROL_H

class MainEntryUI;
class GuideUI;

class MainEntryControl
{
public:
    MainEntryControl();
    void showView();
    void enter();
    void guideUIClosed();
    void welcomeUIClosed();

private:
    void next();

    MainEntryUI *m_ui;
    GuideUI *m_guide;
};

#endif
