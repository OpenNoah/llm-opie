/*
 * cbasewnd.cpp: CBaseWnd (see cbasewnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include "cbasewnd.h"
#include "gdglobal.h"
#include "nmcommondefs.h"

CBaseWnd::CBaseWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    setBackgroundColor(QColor(Qt::white));
    move(-1, -1);
    qt_vendor_reserved = TRUE;
}

CBaseWnd::~CBaseWnd()
{
}

bool CBaseWnd::event(QEvent *e)
{
    return NMQWidget::event(e);
}

/* Vendor quirk: the path of the picture directory, which is no image. */
QImage CBaseWnd::GetButtonImage(WindowDecorationInterface::Button, int) const
{
    QString path;
    path += QString("/pics/np1000/dict/");
    return QImage(Dict_qembed_findData(path.latin1()));
}

void CBaseWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    printf("MyNMQWidget:button %d clicked\n", b);
    printf("============Button b============%d========\n", b);
}

int CBaseWnd::GetButtonWidth(WindowDecorationInterface::Button b)
{
    if (b == WindowDecorationInterface::ExtraE)
        return 60;
    return NMTitleButtonsInterface::GetButtonWidth(b);
}

int CBaseWnd::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    if (b == WindowDecorationInterface::ExtraA)
        return 50;
    if (b == WindowDecorationInterface::ExtraB)
        return 15;
    return NMTitleButtonsInterface::GetButtonIntervalWidth(b);
}

void CBaseWnd::paintEvent(QPaintEvent *)
{
}

void CBaseWnd::closeEvent(QCloseEvent *e)
{
    QWidget::close();
    e->accept();
}
