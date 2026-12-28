#include "msexamresultcommentsdlg.h"
#include "msglobal.h"
#include <qapplication.h>
#include <iostream>

MSExamResultCommentsDlg::MSExamResultCommentsDlg(QWidget *parent, const char *name, WFlags f)
    : NMQDialog(parent, name, f)
{
    if (parent)
        setFont(parent->font());
    setName("MSExamResultCommentsDlg");
    SetCustomButtons(1);
}

MSExamResultCommentsDlg::~MSExamResultCommentsDlg()
{
}

QImage MSExamResultCommentsDlg::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    int down = 0;
    if (state & 1)
        down = (state & 2) ? 1 : 0;
    if (button == 4)
        return getLocalImgage(getImageNameForSounder(down));
    return QImage("");
}

void MSExamResultCommentsDlg::ButtonClicked(WindowDecorationInterface::Button button)
{
    if (button == 4) {
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
    }
}

QString MSExamResultCommentsDlg::GetButtonTip(WindowDecorationInterface::Button button)
{
    if (button == 4)
        return tr("声音模式");
    return NMTitleButtonsInterface::GetButtonTip(button);
}
