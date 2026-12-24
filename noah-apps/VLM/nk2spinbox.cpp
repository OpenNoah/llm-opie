/* Nobody calls it. */

#include "nk2spinbox.h"
#include "nk2skinbutton.h"
#include <qlineedit.h>
#include <qpushbutton.h>

extern QPixmap nk2LoadPixmap(const QString&);   /* nk2pub.cpp */

void NK2SpinBox::initUI()
{

    editor()->setAlignment(Qt::AlignCenter);
    upButton()->hide();
    downButton()->hide();
    m_btnLeft = new NK2SkinButton(this,
        nk2LoadPixmap("left"), nk2LoadPixmap("left_clk"),
        nk2LoadPixmap("left_gry"), QString(""), 1, 0);

    m_btnLeft->setFocusPolicy(QWidget::NoFocus);
    m_btnLeft->setMargin(0);
    m_btnRight = new NK2SkinButton(this,
        nk2LoadPixmap("right"), nk2LoadPixmap("right_clk"),
        nk2LoadPixmap("right_gry"), QString(""), 1, 0);
    m_btnRight->setFocusPolicy(QWidget::NoFocus);
    m_btnRight->setMargin(0);
    connect(m_btnLeft, SIGNAL(clicked()), this, SLOT(enableFocus()));
    connect(m_btnLeft, SIGNAL(clicked()), this, SLOT(stepDown()));
    connect(m_btnRight, SIGNAL(clicked()), this, SLOT(enableFocus()));
    connect(m_btnRight, SIGNAL(clicked()), this, SLOT(stepUp()));
    setWrapping(true);
}

void NK2SpinBox::updateDisplay()
{

    QSpinBox::updateDisplay();
    m_btnLeft->setEnabled(downButton()->isEnabled());
    m_btnRight->setEnabled(upButton()->isEnabled());
}

void NK2SpinBox::keyPressEvent(QKeyEvent* e)
{

    if (!e) return;
    if (e->key() == Qt::Key_Enter)
        updateDisplay();
    QWidget::keyPressEvent(e);
}

void NK2SpinBox::resizeEvent(QResizeEvent*)
{

    const QRect& r = geometry();
    int w = r.width() - 1;      /* x2-x1 — the vendor's no-+1 quirk */
    int h = r.height();         /* y2-y1+1 */
    editor()->setGeometry(15, 0, w - 29, h);
    m_btnRight->setGeometry(w - 14, 1, 15, h);
    m_btnLeft->setGeometry(0, 1, 15, h);
}

void NK2SpinBox::focusOutEvent(QFocusEvent*)
{

    updateDisplay();
}

void NK2SpinBox::textChanged()
{

    updateDisplay();
}

void NK2SpinBox::enableFocus()
{

    setFocus();
}

NK2SpinBox::~NK2SpinBox()
{

    delete m_btnRight;
    m_btnRight = 0;
    delete m_btnLeft;
    m_btnLeft = 0;
}

NK2SpinBox::NK2SpinBox(int minValue, int maxValue, int step,
                       QWidget* parent, const char* name)
    : QSpinBox(minValue, maxValue, step, parent, name)
{
    initUI();
}

NK2SpinBox::NK2SpinBox(QWidget* parent, const char* name)
    : QSpinBox(parent, name)
{
    initUI();
}

