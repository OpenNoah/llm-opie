#include "mstextviewerdialog.h"
#include "mstextview.h"
#include "msglobal.h"
#include <qapplication.h>
#include <iostream>

QImage MSTextViewerDialog::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    int down = 0;
    if (state & 1)
        down = (state & 2) ? 1 : 0;
    QString name = "";
    if (button == 4) {
        name = getImageNameForSounder(down);
    }
    return getLocalImg(name).convertToImage();
}

MSTextViewerDialog::MSTextViewerDialog(bool, QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    m_pView = 0;
    m_iReserved = -1;
    SetCustomButtons(1);
}

MSTextViewerDialog::~MSTextViewerDialog()
{
}

void MSTextViewerDialog::iniView()
{
    if (!m_pView) {
        m_pView = new MSTextView(this);
        m_pView->fullParent(true);
        m_pView->show();
    }
}

void MSTextViewerDialog::ButtonClicked(WindowDecorationInterface::Button button)
{
    if (button == 4) {
        switchSounder();
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -26, width(), 26), false));
    }
}

QString MSTextViewerDialog::GetButtonTip(WindowDecorationInterface::Button button)
{
    if (button == 4)
        return tr("声音模式");
    return NMTitleButtonsInterface::GetButtonTip(button);
}

void MSTextViewerDialog::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Up:
        if (m_pView)
            m_pView->scrollBy(0, -20);
        break;
    case Key_Down:
        if (m_pView)
            m_pView->scrollBy(0, 20);
        break;
    default:
        NMQDialog::keyReleaseEvent(e);
        break;
    }
}
