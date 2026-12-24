/* vlmcheckbox.cpp: vlmCheckBox: the dialogs' check box, see vlmcheckbox.h. */

#include "vlmcheckbox.h"
#include <qcheckbox.h>
#include <qfont.h>

/* @0x492de0 */
bool vlmCheckBox::isChecked()
{
    return m_b172;
}

/* @0x492dec */
void vlmCheckBox::setChecked(bool a1)
{
    m_b172 = a1;
    QCheckBox::setChecked(a1);
}

/* @0x492e08 */
void vlmCheckBox::setChecked(int a1)
{
    if (a1 > 0)
        m_b172 = true;
    else
        m_b172 = false;
    setChecked(m_b172);
}

/* @0x492e44 */
void vlmCheckBox::setChecked(long a1)
{
    if (a1 > 0)
        m_b172 = true;
    else
        m_b172 = false;
    setChecked(m_b172);
}

/* @0x492e80 */
void vlmCheckBox::vlmReleased()
{
    m_b172 = !m_b172;
    pReleased();
}

/* Nobody calls it. */
void vlmCheckBox::setChecked(double k)
{
    qDebug("double k == %f", k);
    if (k > 0)
        m_b172 = true;
    else
        m_b172 = false;
    setChecked(m_b172);
}

/* @0x492f54 */
vlmCheckBox::vlmCheckBox(int size, const QString& text, QWidget* parent, const char* name)
    : QCheckBox(parent, name)
{
    QFont f(font());
    f.setPointSize(size);
    setFont(f);
    setText(text);
    m_b172 = false;
    connect(this, SIGNAL(released ()), this, SLOT(vlmReleased()));
}

/* @0x4932a4 */
vlmCheckBox::~vlmCheckBox()
{
}
