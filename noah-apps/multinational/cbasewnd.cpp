/*
 * cbasewnd.cpp: CBaseWnd (see cbasewnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include "cbasewnd.h"
#include "mulglobal.h"
#include "nmcommondefs.h"

CBaseWnd::CBaseWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    m_basePicDir = QString(GetPicDir());
    setBackgroundColor(QColor(Qt::white));
    qt_vendor_reserved = TRUE;
    move(-1, -1);
}

CBaseWnd::~CBaseWnd()
{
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
