#ifndef WELCOMEUI_H
#define WELCOMEUI_H

#include <qstring.h>

#include "NMFullscreenDialog.h"

class WelcomeControl;
struct WelcomeUIPrivate;

// Greets the learner
class WelcomeUI : public NMFullscreenDialog
{
    Q_OBJECT
public:
    WelcomeUI(WelcomeControl *control);
    ~WelcomeUI();
    void updateView(QString text, QString sound, QString emotion);

public slots:
    void procSkip();
    void procExit();
    void procStudyRecord();

protected:
    bool event(QEvent *e);

private:
    WelcomeControl *m_control;
    WelcomeUIPrivate *d;
};

#endif
