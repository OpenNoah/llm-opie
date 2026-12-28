// desktopsearch (np1501): the input field with the list of the last searches. np1501/notes/60-system-programs.md
#include <stdio.h>
#include <qpe/global.h>
#include "dsinputcombo.h"

DSInputCombo::DSInputCombo(QWidget *parent)
    : QComboBox(parent), m_clue(false)
{
    setEditable(TRUE);
    m_listBox = new QListBox(this);
    m_listBox->setFixedHeight(65);
    setListBox(m_listBox);
    m_edit = lineEdit();
    m_edit->setFrame(FALSE);
    m_edit->installEventFilter(this);
    m_edit->setDefInputMethods(31, 16);
}

DSInputCombo::~DSInputCombo()
{
    if (m_listBox)
        delete m_listBox;
    m_listBox = 0;
}

void DSInputCombo::setClueText()
{
    m_clue = true;
    setEditText(tr("please input key"));
    m_edit->setSelection(0, m_edit->text().length());
    connect(this, SIGNAL(textChanged( const QString & )), this, SLOT(clearFlag()));
}

bool DSInputCombo::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::KeyPress) {
        if (o == m_edit) {
            QKeyEvent *k = (QKeyEvent *)e;
            if (k->key() == Key_Return || k->key() == Key_Enter) {
                puts("get keyenter keyreturn");
                emit sigReceiveEnter();
                return TRUE;
            }
            printf("key is %d\n", k->key());
        }
    } else if (e->type() == QEvent::MouseButtonRelease || e->type() == QEvent::MouseButtonDblClick) {
        if (o == m_edit) {
            puts("acces m_pinputlindeEdit mousebuttonRelease");
            if (m_clue) {
                m_clue = false;
                clearEdit();
            }
            Global::showInputMethod();
        }
    }
    return QComboBox::eventFilter(o, e);
}

void DSInputCombo::resizeEvent(QResizeEvent *e)
{
    QComboBox::resizeEvent(e);
}

void DSInputCombo::clearFlag()
{
    if (m_clue) {
        m_clue = false;
        disconnect(this, SIGNAL(textChanged( const QString & )), this, SLOT(clearFlag()));
    }
}

QString DSInputCombo::searchKey()
{
    if (!m_clue)
        return currentText();
    else {
        clearEdit();
        m_clue = false;
    }
    return currentText();
}
