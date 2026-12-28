#include "msthemelookingback.h"
#include "msglobal.h"
#include <qapplication.h>
#include <iostream>

MSThemeLookingback::MSThemeLookingback(QWidget *parent, const char *name, WFlags f)
    : NMQDialog(parent, name, f)
{
    if (parent)
        setFont(parent->font());
    SetCustomButtons(2);
}

MSThemeLookingback::~MSThemeLookingback()
{
}

QImage MSThemeLookingback::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    int down = 0;
    if (state & 1)
        down = (state & 2) ? 1 : 0;
    switch (button) {
    case 4:
        return getLocalImgage(getImageNameForSounder(down));
    case 5:
        if (down)
            return getLocalImgage("fav_clk");
        return getLocalImgage("fav");
    }
    return QImage("");
}

void MSThemeLookingback::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 4:
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
        break;
    case 5:
        emit saveThemeClicked();
        break;
    }
}

QString MSThemeLookingback::GetButtonTip(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 4:
        return tr("声音模式");
    case 5:
        return tr("收藏");
    default:
        return NMTitleButtonsInterface::GetButtonTip(button);
    }
}
