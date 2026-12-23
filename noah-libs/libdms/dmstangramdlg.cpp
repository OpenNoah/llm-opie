// Dialog: the pieces of the tangram.

#include <qdialog.h>

#include "dmstangram.h"
#include "dmstangramdlg.h"

DMSTangramDlg *DMSTangramDlg::currentObj;

void DMSTangramDlg::SelfKilled()
{
    currentObj = 0;
    QWidget *dlg = this;
    delete dlg;
}

void DMSTangramDlg::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Qt::Key_Escape) {
        if (m_168)
            m_168->Exit();
        else
            SelfKilled();
    }
}

DMSTangramDlg::~DMSTangramDlg()
{
    currentObj = 0;
}

DMSTangramDlg::DMSTangramDlg(QWidget *parent, const char *name)
    : QDialog(parent, name, false, 17)
{
    m_168 = 0;
}
