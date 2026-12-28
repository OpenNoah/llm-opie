// CSTJudgeGroup: two buttons, right and wrong (libtutorship.so).
#include "cstjudgegroup.h"

#include <qlayout.h>
#include <qpixmap.h>

#include "tutorship.h"

CSTJudgeGroup::CSTJudgeGroup(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    if (parentWidget()->backgroundPixmap()) {
        QPixmap back(size());
        back.fill(parentWidget(), pos());
        setBackgroundPixmap(back);
    }
    QHBoxLayout *layout = new QHBoxLayout(this);
    right = new QRadioButton(tr("对"), this);
    right->setBackgroundPixmap(QPixmap(nk2_qembed_findData("widget_bg.png")));
    right->setPixmap(QPixmap(nk2_qembed_findData("RIGHT.png")));
    layout->addWidget(right);
    right->setChecked(true);
    right->setFixedWidth(60);
    connect(right, SIGNAL(released()), this, SLOT(right_state()));
    connect(right, SIGNAL(clicked()), this, SLOT(right_state()));
    wrong = new QRadioButton(tr("错"), this);
    wrong->setBackgroundPixmap(QPixmap(nk2_qembed_findData("widget_bg.png")));
    wrong->setPixmap(QPixmap(nk2_qembed_findData("WRONG.png")));
    layout->addWidget(wrong);
    wrong->setFixedWidth(60);
    wrong->setChecked(false);
    connect(wrong, SIGNAL(released()), this, SLOT(wrong_state()));
    connect(wrong, SIGNAL(clicked()), this, SLOT(wrong_state()));
}

void CSTJudgeGroup::right_state()
{
    wrong->setChecked(!right->isChecked());
}

void CSTJudgeGroup::wrong_state()
{
    right->setChecked(!wrong->isChecked());
}

void CSTJudgeGroup::setValue(QString &value)
{
    if (value.find(tr("对")) >= 0)
        right->setChecked(true);
    else
        right->setChecked(false);
    wrong->setChecked(!right->isChecked());
}
