// Dialog with one line of input.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <qlineedit.h>
#include <qpushbutton.h>

#include "dmsglobals.h"
#include "dmsinput.h"
#include "nmqdialog.h"

QString DMSInput::result("");

QString DMSInput::text()
{
    return m_212->text();
}

DMSInput::~DMSInput()
{
}

DMSInput::DMSInput(QString str, QString str2, QWidget *parent)
    : NMQDialog(parent, "DMSInput", true, 0, true)
{
    clearWFlags(WStyle_ContextHelp);
    m_212 = new QLineEdit(this);
    m_212->setText(str2);
    m_212->show();
    m_216 = new QPushButton(this);
    m_216->setText(tr("确定"));
    m_216->setFixedSize(50, 25);
    setCaption(str);
    if (gScreenFlag == 1) {
        setFixedSize(320, 220);
        move(80, 16);
    } else {
        showMaximized();
    }
    m_212->setFixedSize(100, 30);
    m_216->move(105, 5);
    connect(m_216, SIGNAL(clicked()), this, SLOT(Submit()));
    m_212->setDefInputMethods(2, 2);
    m_212->setMaxLength(3);
    setFixedSize(QSize(width(), height()));
}

void DMSInput::Submit()
{
    result = m_212->text();
    accept();
}

void DMSInput::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Qt::Key_Enter)
        Submit();
}
