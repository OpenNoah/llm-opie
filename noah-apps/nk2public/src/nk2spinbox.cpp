// NK2SpinBox (see nk2spinbox.h). Vendor object 7, second part (0x434880..0x436400).

#include "nk2spinbox.h"
#include "nk2skinbutton.h"
#include "nk2common.h"

#include <qlineedit.h>

void NK2SpinBox::enableFocus()
{
    setFocus();
}

void NK2SpinBox::focusOutEvent(QFocusEvent *)
{
    updateDisplay();
}

void NK2SpinBox::textChanged()
{
    updateDisplay();
}

NK2SpinBox::NK2SpinBox(QWidget *parent, const char *name)
    : QSpinBox(parent, name)
{
    initUI();
}

void NK2SpinBox::resizeEvent(QResizeEvent *)
{
    int w = width();
    int h = height();
    editor()->setGeometry(15, 0, w - 30, h);
    m_btnRight->setGeometry(w - 15, 1, 15, h);
    m_btnLeft->setGeometry(0, 1, 15, h);
}

NK2SpinBox::~NK2SpinBox()
{
    if (m_btnRight)
        delete m_btnRight;
    m_btnRight = 0;
    if (m_btnLeft)
        delete m_btnLeft;
    m_btnLeft = 0;
}

// The skin buttons follow the (hidden) up/down buttons' enabled state.
void NK2SpinBox::updateDisplay()
{
    QSpinBox::updateDisplay();
    m_btnLeft->setEnabled(downButton()->isEnabled());
    m_btnRight->setEnabled(upButton()->isEnabled());
}

void NK2SpinBox::initUI()
{
    // RE: same behaviour, not instruction-identical: registers only.
    editor()->setAlignment(AlignHCenter | AlignVCenter);
    upButton()->hide();
    downButton()->hide();

    m_btnLeft = new NK2SkinButton(this, nk2Pixmap("left"), nk2Pixmap("left_clk"),
                                  nk2Pixmap("left_gry"), "", TRUE);
    m_btnLeft->setFocusPolicy(NoFocus);
    m_btnLeft->setMargin(0);
    m_btnRight = new NK2SkinButton(this, nk2Pixmap("right"), nk2Pixmap("right_clk"),
                                   nk2Pixmap("right_gry"), "", TRUE);
    m_btnRight->setFocusPolicy(NoFocus);
    m_btnRight->setMargin(0);

    connect(m_btnLeft, SIGNAL(clicked()), this, SLOT(enableFocus()));
    connect(m_btnLeft, SIGNAL(clicked()), this, SLOT(stepDown()));
    connect(m_btnRight, SIGNAL(clicked()), this, SLOT(enableFocus()));
    connect(m_btnRight, SIGNAL(clicked()), this, SLOT(stepUp()));
    setWrapping(TRUE);
}

NK2SpinBox::NK2SpinBox(int minValue, int maxValue, int step, QWidget *parent,
                       const char *name)
    : QSpinBox(minValue, maxValue, step, parent, name)
{
    initUI();
}

void NK2SpinBox::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    if (e->key() == Key_Enter)
        updateDisplay();
    QSpinBox::keyPressEvent(e);
}
