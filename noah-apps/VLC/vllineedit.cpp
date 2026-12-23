/* VLLineEdit. */

#include "vllineedit.h"
#include "vlkeyboardpanel.h"
#include "nk2window.h"
#include "nk2dialog.h"
#include <stdlib.h>   /* getenv */

VLKeyboardPanel* VLLineEdit::s_pKbPanel = 0;
int  VLLineEdit::s_iKbPanelCount = 0;
bool VLLineEdit::s_bTaskTarVisible = false;

static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLLineEdit::showKbPanel()
{
}

void VLLineEdit::recoverTaskBar()
{
}

void VLLineEdit::focusOutEvent(QFocusEvent* e)
{
    NK2LineEdit::focusOutEvent(e);
}

void VLLineEdit::focusInEvent(QFocusEvent* e)
{
    NK2LineEdit::focusInEvent(e);
}

void VLLineEdit::init()
{
    if (!s_pKbPanel) {
        s_pKbPanel = new VLKeyboardPanel(0, 0);
        s_pKbPanel->move((uint)(320 - s_pKbPanel->width()) / 2, 240 - s_pKbPanel->height());
        for (QObject* p = parent(); p; p = p->parent()) {
            if (p->inherits("NK2Window")) {
                s_bTaskTarVisible = ((NK2Window*)p)->taskbarIsVisible();
                break;
            }
            if (p->inherits("NK2Dialog")) {
                s_bTaskTarVisible = ((NK2Dialog*)p)->taskbarIsVisible();
                break;
            }
        }
    }
    s_iKbPanelCount++;
    connect(this, SIGNAL(focusIn()), this, SLOT(showKbPanel()));
    connect(this, SIGNAL(clicked()), this, SLOT(showKbPanel()));
    connect(this, SIGNAL(focusOut()), s_pKbPanel, SLOT(hide()));
    connect(s_pKbPanel, SIGNAL(signalHide()), this, SLOT(recoverTaskBar()));
    connect(this, SIGNAL(textChanged(const QString &)),
            this, SLOT(procTextChanged(const QString &)));
    setMaxLength(16);
    setDefInputMethods(29, 16);
}

VLLineEdit::~VLLineEdit()
{
    if (--s_iKbPanelCount < 1) {
        if (s_pKbPanel)
            delete s_pKbPanel;
        s_pKbPanel = 0;
    }
}

VLLineEdit::VLLineEdit(const QString& text, QWidget* parent, const char* name)
    : NK2LineEdit(text, parent, name)
{
    init();
}

VLLineEdit::VLLineEdit(QWidget* parent, const char* name)
    : NK2LineEdit(parent, name)
{
    init();
}

void VLLineEdit::procTextChanged(const QString& s)
{
    QString t(s);
    bool changed = false;
    int ne = s.contains(QChar('e'));
    int nd = s.contains(QChar('.'));
    if (ne >= 2) {
        t.remove(t.findRev(QChar('e')), 1);
        changed = true;
    }
    if (nd >= 2) {
        t.remove(t.findRev(QChar('.')), 1);
        changed = true;
    }
    if (t == ".") {
        t = "0.";
        changed = true;
    }
    if (changed)
        setText(t);
}

VLLineEdit::VLLineEdit(int value, QWidget* parent, const char* name)
    : NK2LineEdit(QString::number(value), parent, name)
{
    init();
}

VLLineEdit::VLLineEdit(double value, QWidget* parent, const char* name)
    : NK2LineEdit(QString::number(value), parent, name)
{
    init();
}

