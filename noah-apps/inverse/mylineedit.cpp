#include <qlabel.h>
#include "mylineedit.h"

const char *clueStr = "<-输入标题";

MyLineEdit::MyLineEdit(QWidget *parent)
    : QLineEdit(parent)
{
    setMinimumSize(100, 20);
    setAlignment(AlignCenter);
    setDefInputMethods(29, 8);
    m_clue = new QLabel(tr(clueStr), this);
    m_clue->installEventFilter(this);
    m_clue->hide();
    m_clue->setBackgroundMode(PaletteBase);
    m_clue->setFont(QFont(font().family(), 12));
}

MyLineEdit::~MyLineEdit()
{
    delete m_clue;
    m_clue = 0;
}

void MyLineEdit::focusOutEvent(QFocusEvent *e)
{
    if (e) {
        QString str = text();
        if (str.length() == 0 || (int)str.length() == str.contains(' '))
            m_clue->show();
        QLineEdit::focusOutEvent(e);
    }
}

void MyLineEdit::focusInEvent(QFocusEvent *e)
{
    if (e) {
        m_clue->hide();
        QLineEdit::focusInEvent(e);
    }
}

bool MyLineEdit::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::MouseButtonPress) {
        setFocus();
        return true;
    }
    return QLineEdit::eventFilter(o, e);
}

void MyLineEdit::resizeEvent(QResizeEvent *)
{
    m_clue->setGeometry(width() - 80, height() / 2 - 7, 70, 15);
}
