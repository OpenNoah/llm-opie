#include "NMFullscreenDialog.h"

#include <qpe/global.h>
#ifdef NOAH_HOST_PORT
#include <hwpanel.h>
#include <qobjectlist.h>
#include <qpe/noahfileops.h>
#include <spellword.h>
#endif
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahstage.h>
#endif

#include "ExerciseUI.h"
#include "ExerciseUICheck.h"
#include "SelectCategoryUI.h"
#include "SelectGroupUI.h"
#include "SelectPackageUI.h"

NMFullscreenDialog::NMFullscreenDialog(QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    SetTitleVisible(false);
    setGeometry(0, 0, 320, 240);
#ifdef NOAH_HOST_RESIZE
    NOAH_VIEW_SCALED(this)
#endif
}

#ifdef NOAH_HOST_PORT
void NMFullscreenDialog::keyPressEvent(QKeyEvent *e)
{
    const int c = e->ascii();
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
        // Only while letters can be written
        QObjectList *panels = queryList("HWPanel");
        QObjectList *words = queryList("spellword");
        QWidget *panel = (QWidget *)panels->getFirst();
        spellword *word = (spellword *)words->getFirst();
        const bool write = panel && word && panel->isVisible();
        delete panels;
        delete words;
        if (write) {
            word->receiveChar(c);
            return;
        }
    }
    NMQDialog::keyPressEvent(e);
}
#endif

bool NMFullscreenDialog::event(QEvent *e)
{
    return NMQDialog::event(e);
}

void NMFullscreenDialog::keyReleaseEvent(QKeyEvent *e)
{
    if (e->key() == 0x1055)             // RE: the volume key
#ifdef NOAH_HOST_PORT
        noahNotSupported(this);
#else
        Global::execute("VolumeControl");
#endif
}

void NMFullscreenDialog::openHelp()
{
    if (inherits("SelectFunctionUI")) {
        Global::execute("helpbrowser", "SelectFunctionUI.html");
    } else if (inherits("ClearHistoryUI")) {
        Global::execute("helpbrowser", "ClearHistoryUI.html");
    } else if (inherits("SelectCategoryUI")) {
        switch (((SelectCategoryUI *)this)->mode()) {
        case PL_Study:
            Global::execute("helpbrowser", "SelectCategoryUI-Study.html");
            break;
        case PL_Exercise:
            Global::execute("helpbrowser", "SelectCategoryUI-Exercise.html");
            break;
        case PL_Test:
            Global::execute("helpbrowser", "SelectCategoryUI-Test.html");
            break;
        }
    } else if (inherits("SelectGroupUI")) {
        switch (((SelectGroupUI *)this)->mode()) {
        case PL_Study:
            Global::execute("helpbrowser", "SelectGroupUI-Study.html");
            break;
        case PL_Exercise:
            Global::execute("helpbrowser", "SelectGroupUI-Exercise.html");
            break;
        case PL_Test:
            Global::execute("helpbrowser", "SelectGroupUI-Test.html");
            break;
        }
    } else if (inherits("SelectPackageUI")) {
        switch (((SelectPackageUI *)this)->mode()) {
        case PL_Study:
            Global::execute("helpbrowser", "SelectPackageUI-Study.html");
            break;
        case PL_Exercise:
            Global::execute("helpbrowser", "SelectPackageUI-Exercise.html");
            break;
        case PL_Test:
            Global::execute("helpbrowser", "SelectPackageUI-Test.html");
            break;
        }
    } else if (inherits("WelcomeUI")) {
        Global::execute("helpbrowser", "WelcomeUI.html");
    } else if (inherits("ExerciseUI")) {
        switch (((ExerciseUI *)this)->state()) {
        case 0:
            Global::execute("helpbrowser", "ExerciseUI.html");
            break;
        case 1:
            Global::execute("helpbrowser", "ExerciseUI-Right.html");
            break;
        case 2:
            Global::execute("helpbrowser", "ExerciseUI-Wrong.html");
            break;
        }
    } else if (inherits("ExerciseUICheck")) {
        if (((ExerciseUICheck *)this)->isGroup())
            Global::execute("helpbrowser", "ExerciseUICheck-Group.html");
        else
            Global::execute("helpbrowser", "ExerciseUICheck-Division.html");
    } else if (inherits("ExerciseUIResult")) {
        Global::execute("helpbrowser", "ExerciseUIResult.html");
    } else if (inherits("StudyUI")) {
        Global::execute("helpbrowser", "StudyUI.html");
    } else if (inherits("StudyUICheck")) {
        Global::execute("helpbrowser", "StudyUICheck.html");
    } else if (inherits("TestEntryUI")) {
        Global::execute("helpbrowser", "TestEntryUI.html");
    } else if (inherits("SetDifficultyUI")) {
        Global::execute("helpbrowser", "SetDifficultyUI.html");
    } else if (inherits("TestUI")) {
        Global::execute("helpbrowser", "TestUI.html");
    } else if (inherits("TestResultUI")) {
        Global::execute("helpbrowser", "TestResultUI.html");
    }
}
