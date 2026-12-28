#ifndef STUDYUICHECK_H
#define STUDYUICHECK_H

#include "NMFullscreenDialog.h"

class StudyControl;
struct StudyUICheckPrivate;

// After the last word: on to the exercise, or finish
class StudyUICheck : public NMFullscreenDialog
{
    Q_OBJECT
public:
    StudyUICheck(StudyControl *control);
    ~StudyUICheck();

protected slots:
    void procBack();
    void procHelp();
    void procGotoEex();
    void procExit();

private:
    StudyUICheckPrivate *d;
    StudyControl *m_control;
};

#endif
