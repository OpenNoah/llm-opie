/* VLLineEdit. Reconstructed from the vendor VLE (TU 0x4C12D0..0x4C2698);
 * see vllineedit.h and np1501 notes 16 §55. Checked against the
 * disassembly only; nothing in the gate run opens it. */

#include "vllineedit.h"
#include <qvalidator.h>
#include "vlkeyboardpanel.h"
#include "nk2window.h"
#include "nk2dialog.h"
#include <stdlib.h>   /* getenv */

VLKeyboardPanel* VLLineEdit::s_pKbPanel = 0;     /* .bss 0x647E00 */
int  VLLineEdit::s_iKbPanelCount = 0;            /* 0x647E04 */
bool VLLineEdit::s_bTaskTarVisible = false;      /* 0x647E08 */

/* The TU's static initialiser 0x4C1ACC: the nk2public picture
 * directory at 0x647E0C, unused here. */

void VLLineEdit::showKbPanel()
{
}

void VLLineEdit::recoverTaskBar()
{
}

VLLineEdit::~VLLineEdit()
{
    if (--s_iKbPanelCount < 1) {
        if (s_pKbPanel)
            delete s_pKbPanel;
        s_pKbPanel = 0;
    }
    if (m_pDoubleValidator)
        delete m_pDoubleValidator;
    m_pDoubleValidator = 0;
    if (m_pIntValidator)
        delete m_pIntValidator;
    m_pIntValidator = 0;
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

void VLLineEdit::setInputInt()
{
    setValidator(m_pIntValidator);
}

void VLLineEdit::init()
{
    /* np1380 framework (VLO, np1380's VLE): a double and an int validator,
     * the double one installed; the textChanged -> procTextChanged
     * connection of np1501's revision is gone (procTextChanged stays, but
     * nothing connects it). */
    m_pDoubleValidator = new QDoubleValidator(this, 0);
    m_pIntValidator = new QIntValidator(this, 0);
    setInputDouble();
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
    setMaxLength(16);
    setDefInputMethods(29, 16);
}

void VLLineEdit::focusInEvent(QFocusEvent* e)
{
    NK2LineEdit::focusInEvent(e);
}

void VLLineEdit::focusOutEvent(QFocusEvent* e)
{
    NK2LineEdit::focusOutEvent(e);
}

VLLineEdit::VLLineEdit(int value, QWidget* parent, const char* name)
    : NK2LineEdit(QString::number(value), parent, name)
{
    init();
}

/* Installs the double validator (vendor 0x4c2c28, a tail call to the
 * virtual QLineEdit::setValidator). */
void VLLineEdit::setInputDouble()
{
    setValidator(m_pDoubleValidator);
}

void VLLineEdit::setInputRange(double min, double max)
{
    m_pDoubleValidator->setRange(min, max, 0);
    m_pIntValidator->setRange((int)min, (int)max);
}

VLLineEdit::VLLineEdit(double value, QWidget* parent, const char* name)
    : NK2LineEdit(QString::number(value), parent, name)
{
    init();
}
