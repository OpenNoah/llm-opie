// TVInputWnd (see tvinputwnd.h): vendor object 11.

#include "tvinputwnd.h"
#include "tvpublic.h"
#include <qlabel.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qaccel.h>

// The last keyword entered (name ours).
static QString s_keyword = QString::null;

void TVInputWnd::proceOkClicked()
{
    if (m_edit->text().stripWhiteSpace() != "") {
        s_keyword = m_edit->text().stripWhiteSpace();
        accept();
    }
}

void TVInputWnd::initUI()
{
    setCaption(tr("Find"));
    QLabel *label = new QLabel(tr("Please enter keyword:"), this, 0, 0);
    m_edit = new QLineEdit(s_keyword, this, 0);
    QPushButton *ok = new QPushButton(tr("OK"), this, 0);
    m_edit->setDefInputMethods(0x1f, 8);
    label->setGeometry(18, 20, 218, 20);
    m_edit->setGeometry(19, 43, 218, 23);
    ok->setGeometry(246, 43, 40, 23);
    QPixmap bg = tvLoadPixmap(QString("FIND_UI_BG"));
    if (!bg.isNull()) {
        setBackgroundPixmap(bg);
        label->setBackgroundOrigin(QWidget::ParentOrigin);
        label->setBackgroundPixmap(bg);
    }
    m_edit->setFrame(FALSE);
    connect(ok, SIGNAL(clicked()), this, SLOT(proceOkClicked()));
    QAccel *accel = new QAccel(this);
    int id = accel->insertItem(Key_Enter, -1);
    accel->connectItem(id, this, SLOT(proceOkClicked()));
}

TVInputWnd::TVInputWnd(QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, 0, TRUE)
{
    initUI();
}

QString TVInputWnd::showWindow(QWidget *parent)
{
    TVInputWnd w(parent, "findwindow");
    if (w.exec(TRUE) == 1)
        return s_keyword;
    return QString::null;
}
