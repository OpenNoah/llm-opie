// CSTPractiseSetWindow: asks for the difficulty and the number of the exercises (libtutorship.so).
#include <iostream>

#include "cstpractisesetwindow.h"

#include <qaccel.h>
#include <qcombobox.h>
#include <qhbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include <qspinbox.h>
#include <qvbox.h>

#include "tutorship.h"

// What was chosen last
static int lastNumber = 5;
static int lastDifficulty = 0;

CSTPractiseSetWindow::CSTPractiseSetWindow(QString &z, QString &k, QWidget *parent, const char *name)
    : NMQDialog(parent, name, true), zip(z), keyword(k)
{
    qDebug("class CSTPractiseSetWindow: CSTPractiseSetWindow(QString &, QString &) In");
    initUI();
    qDebug("class CSTPractiseSetWindow: CSTPractiseSetWindow(QString &, QString &) Out");
}

void CSTPractiseSetWindow::initUI()
{
    qDebug("class CSTPractiseSetWindow: initUI() In");
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    clearWFlags(WStyle_Minimize | WStyle_ContextHelp);
    setCaption(tr("练习设置"));
    setFixedSize(240, 120);
    QVBox *box = new QVBox(this);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(box);
    QHBox *row = new QHBox(box);
    QLabel *label = new QLabel(tr("难度 :"), row);
    label->setFixedWidth(40);
    label->setAlignment(AlignVCenter | AlignRight);
    difficulty = new QComboBox(row);
    difficulty->setFixedWidth(120);
    difficulty->insertItem(tr("全部难度"));
    difficulty->insertItem(tr("易"));
    difficulty->insertItem(tr("较易"));
    difficulty->insertItem(tr("难"));
    difficulty->insertItem(tr("很难"));
    difficulty->insertItem(tr("超难"));
    difficulty->setCurrentItem(lastDifficulty);
    row = new QHBox(box);
    label = new QLabel(tr("题数 :"), row);
    label->setFixedWidth(40);
    label->setAlignment(AlignVCenter | AlignRight);
    number = new QSpinBox(1, 10, 1, row);
    number->setFixedWidth(120);
    number->setValue(lastNumber);
    row = new QHBox(box);
    QPushButton *ok = new QPushButton(tr("确定"), row);
    ok->setFixedWidth(60);
    connect(ok, SIGNAL(clicked()), this, SLOT(slot_ok()));
    QPushButton *cancel = new QPushButton(tr("取消"), row);
    cancel->setFixedWidth(60);
    connect(cancel, SIGNAL(clicked()), this, SLOT(close()));
    number->setFocus();
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Enter), this, SLOT(slot_ok()));
    qDebug("class CSTPractiseSetWindow: initUI() Out");
}

void CSTPractiseSetWindow::slot_ok()
{
    qDebug("class CSTPractiseSetWindow: slot_ok() In");
    lastNumber = number->value();
    lastDifficulty = difficulty->currentItem();
    int type = difficulty->currentItem();
    if (type)
        type += '0';
    hide();
    st_search(zip, keyword, type, number->value(), this);
    close();
    qDebug("class CSTPractiseSetWindow: slot_ok() Out");
}
