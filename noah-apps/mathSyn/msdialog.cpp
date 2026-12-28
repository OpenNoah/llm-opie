#include "msdialog.h"
#include "msbutton.h"
#include "msglobal.h"
#include <qfont.h>
#include <qevent.h>

MSDialog::MSDialog(QWidget *parent, const char *name)
    : NMDialog(parent, name, WStyle_Customize)
{
    if (parent)
        setFont(parent->font());
    setBackgroundMode(FixedPixmap);
    setBackgroundPixmap(getLocalImg("msgdlg_bg0"));
    m_pOKBtn = new MSButton(this);
    setFixedSize(220, 124);
    connect(m_pOKBtn, SIGNAL(clicked()), this, SLOT(accepted()));
}

MSDialog::~MSDialog()
{
}

int MSDialog::doModel()
{
    show();
    m_pOKBtn->move((width() - m_pOKBtn->width()) / 2, height() - m_pOKBtn->height() - 12);
    return exec();
}

void MSDialog::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape)
        close();
    else if (e->key() == Key_Enter)
        accepted();
    else
        NMDialog::keyPressEvent(e);
}

void MSDialog::accepted()
{
    accept();
}
