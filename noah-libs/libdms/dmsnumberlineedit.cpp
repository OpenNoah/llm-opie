// Input line for a number, limited to a range.

#include <math.h>
#include <qlineedit.h>

#include "dmsgeometry.h"
#include "dmsnumberlineedit.h"

void DMSNumberLineEdit::keyPressEvent(QKeyEvent *e)
{
    int c = e->ascii();
    int key = e->key();
    if (c >= '0' && c <= '9') {
        if (!m_216 || fabs(text().insert(cursorPosition(), QChar(c)).toDouble()) <= m_208)
            QLineEdit::keyPressEvent(e);
        return;
    } else if (m_217 && c == '.' && text().find(".") == -1 && text().length() != 0) {
        QLineEdit::keyPressEvent(e);
    } else if (m_218 && c == '-' && text().find("-") == -1 && cursorPosition() == 0) {
        QLineEdit::keyPressEvent(e);
    } else if (key == Qt::Key_BackSpace || key == Qt::Key_Delete) {
        QLineEdit::keyPressEvent(e);
    }
}

DMSNumberLineEdit::DMSNumberLineEdit(QWidget *parent, const char *name)
    : QLineEdit(parent, name)
{
    m_217 = false;
    m_218 = true;
    setMaxValue(0.0);
}

DMSNumberLineEdit::DMSNumberLineEdit(const QString &str, QWidget *parent, const char *name)
    : QLineEdit(str, parent, name)
{
    m_217 = false;
    m_218 = true;
    setMaxValue(0.0);
}

DMSNumberLineEdit::~DMSNumberLineEdit()
{
}

void DMSNumberLineEdit::setMaxValue(double d)
{
    if (d <= 0.0001) {
        m_216 = false;
    } else {
        m_216 = true;
        m_208 = d;
    }
}
