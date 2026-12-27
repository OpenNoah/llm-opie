// The serial number as 3 + 1 + 8 digits. The first part cannot be changed.
#include "sninput.h"
#include <qlabel.h>
#include <qlayout.h>
#include "mylineedit.h"
#include "deletepointer.h"

int LENGTH1 = 3;
int LENGTH2 = 1;
int LENGTH3 = 8;

SnInput::SnInput(QWidget *parent)
    : QFrame(parent)
{
    setBackgroundMode(PaletteBase);
    setFrameStyle(Box | Plain);
    setLineWidth(1);

    m_edit1 = new MyLineEdit(this);
    m_edit1->setMaxLength(LENGTH1);
    m_edit1->setMaximumWidth(60);
    m_edit1->installEventFilter(this);
    m_edit1->setReadOnly(TRUE);
    m_edit1->setFocusPolicy(NoFocus);
    m_edit1->setAlignment(AlignCenter);

    m_edit2 = new MyLineEdit(this);
    m_edit2->setMaxLength(LENGTH2);
    m_edit2->setMaximumWidth(20);
    m_edit2->installEventFilter(this);
    m_edit2->setAlignment(AlignCenter);

    m_edit3 = new MyLineEdit(this);
    m_edit3->setMaxLength(LENGTH3);
    m_edit3->setMinimumWidth(100);
    m_edit3->installEventFilter(this);
    m_edit3->setAlignment(AlignLeft);

    m_dash1 = new QLabel("-", this);
    m_dash1->setFixedWidth(7);
    m_dash1->installEventFilter(this);
    m_dash1->setBackgroundMode(PaletteBase);

    m_dash2 = new QLabel("-", this);
    m_dash2->setFixedWidth(7);
    m_dash2->installEventFilter(this);
    m_dash2->setBackgroundMode(PaletteBase);

    m_layout = new QHBoxLayout(this, 2, 2);
    m_layout->addWidget(m_edit1);
    m_layout->addWidget(m_dash1);
    m_layout->addWidget(m_edit2);
    m_layout->addWidget(m_dash2);
    m_layout->addWidget(m_edit3);
}

SnInput::~SnInput()
{
    DELETE(m_layout);
    DELETE(m_edit1);
    DELETE(m_edit2);
    DELETE(m_edit3);
    DELETE(m_dash1);
    DELETE(m_dash2);
}

void SnInput::setText(const QString &text)
{
    if (text.length() >= LENGTH1) {
        m_edit1->setText(text.mid(0, LENGTH1));
        if (text.length() >= LENGTH1 + LENGTH2) {
            m_edit2->setText(text.mid(LENGTH1, LENGTH2));
            m_edit3->setText(text.mid(LENGTH1 + LENGTH2, text.length() - LENGTH1 - LENGTH2));
        } else {
            m_edit2->setText(text.mid(LENGTH1, text.length() - LENGTH1));
            m_edit3->setText(QString::null);
        }
    } else {
        m_edit1->setText(text);
        m_edit2->setText(QString::null);
        m_edit3->setText(QString::null);
    }
}

QString SnInput::text() const
{
    return m_edit1->text() + m_edit2->text() + m_edit3->text();
}

void SnInput::setReadOnly(bool readOnly)
{
    if (readOnly) {
        m_edit2->setReadOnly(TRUE);
        m_edit3->setReadOnly(TRUE);
        m_edit2->setFocusPolicy(NoFocus);
        m_edit3->setFocusPolicy(NoFocus);
    } else {
        m_edit2->setReadOnly(FALSE);
        m_edit3->setReadOnly(FALSE);
        m_edit2->setFocusPolicy(StrongFocus);
        m_edit3->setFocusPolicy(StrongFocus);
        m_edit2->setFocus();
    }
}

// The cursor goes from one part to the next.
bool SnInput::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::MouseButtonPress) {
        if (o == m_dash1) {
            m_edit2->setFocus();
            return FALSE;
        } else if (o == m_dash2) {
            m_edit3->setFocus();
            return FALSE;
        }
    } else if (e->type() == QEvent::KeyPress) {
        if (o == m_edit2 || o == m_edit3) {
            QKeyEvent *k = (QKeyEvent *)e;
            if (k->key() == Key_Left) {
                if (((QLineEdit *)o)->cursorPosition() == 0) {
                    focusNextPrevChild(FALSE);
                    return TRUE;
                }
            } else if (k->key() == Key_Right) {
                if (((QLineEdit *)o)->cursorPosition() == ((QLineEdit *)o)->text().length()) {
                    focusNextPrevChild(TRUE);
                    return TRUE;
                }
            } else
                return QObject::eventFilter(o, e);
        }
    }
    return QObject::eventFilter(o, e);
}
