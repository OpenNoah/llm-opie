#include "ClearHistoryUI.h"

#include <VIcon2Button.h>
#include <qbuttongroup.h>
#include <qcheckbox.h>
#include <qmessagebox.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <qstringlist.h>

#include "ClearHistoryControl.h"
#include "PLCommon.h"

struct ClearHistoryUIPrivate
{
    QButtonGroup *group;
    QCheckBox *exercise;
    QCheckBox *stamp;
    QCheckBox *test;
    QCheckBox *package;
    VIcon2Button *back;
    VIcon2Button *help;
    VIcon2Button *confirm;
    VIcon2Button *cancel;
};

ClearHistoryUI::ClearHistoryUI(ClearHistoryControl *control)
    : NMFullscreenDialog(), m_control(control), d(0)
{
    setBackgroundColor(QColor(Qt::white));
    setBackgroundPixmap(QPixmap(PL_PIC "pl_winbg.png"));
    d = new ClearHistoryUIPrivate;
    d->back = new VIcon2Button(PL_PIC "pl_button_back.png", PL_PIC "pl_button_back_on.png", this);
    d->back->move(2, 5);
    d->help = new VIcon2Button(PL_PIC "pl_button_help.png", PL_PIC "pl_button_help_on.png", this);
    d->help->move(288, 5);
    d->group = new QButtonGroup(tr("清除内容"), this);
    d->group->setGeometry(22, 58, 276, 115);
    d->group->setBackgroundPixmap(QPixmap(PL_PIC "pl_winbg.png"));
    d->group->setBackgroundOrigin(QWidget::ParentOrigin);
    QPalette pal(d->group->palette());
    QColorGroup cg(pal.active());
    cg.setColor(QColorGroup::Foreground, Qt::black);
    pal.setActive(cg);
    d->group->setPalette(pal);

    d->exercise = new QCheckBox(d->group);
    d->exercise->setGeometry(50, 20, 80, 32);
    d->exercise->setText(tr("练习记录"));
    d->exercise->setBackgroundColor(Qt::white);
    d->group->insert(d->exercise);
    QPalette pal1(d->exercise->palette());
    QColorGroup cg1(pal1.active());
    cg1.setColor(QColorGroup::Foreground, Qt::black);
    pal1.setActive(cg1);
    d->exercise->setPalette(pal1);

    d->package = new QCheckBox(d->group);
    d->package->setGeometry(146, 20, 100, 32);
    d->package->setText(tr("资源包记录"));
    d->package->setBackgroundColor(Qt::white);
    d->group->insert(d->package);
    QPalette pal2(d->package->palette());
    QColorGroup cg2(pal2.active());
    // Vendor bug: the colours of the box before are changed
    cg1.setColor(QColorGroup::Foreground, Qt::black);
    pal1.setActive(cg2);
    d->package->setPalette(pal2);

    d->stamp = new QCheckBox(d->group);
    d->stamp->setGeometry(50, 46, 143, 32);
    d->stamp->setBackgroundColor(Qt::white);
    d->stamp->setText(tr("历史考勤"));
    d->group->insert(d->stamp);
    QPalette pal3(d->stamp->palette());
    QColorGroup cg3(pal3.active());
    cg3.setColor(QColorGroup::Foreground, Qt::black);
    pal3.setActive(cg3);
    d->stamp->setPalette(pal3);

    d->test = new QCheckBox(d->group);
    d->test->setGeometry(50, 72, 143, 32);
    d->test->setBackgroundColor(Qt::white);
    d->test->setText(tr("测试成绩"));
    d->group->insert(d->test);
    QPalette pal4(d->test->palette());
    QColorGroup cg4(pal4.active());
    cg4.setColor(QColorGroup::Foreground, Qt::black);
    pal4.setActive(cg4);
    d->test->setPalette(pal4);

    d->confirm = new VIcon2Button(PL_PIC "pl_button_confirm.png", PL_PIC "pl_button_confirm_on.png", this);
    d->confirm->setGeometry(58, 188, 83, 29);
    d->cancel = new VIcon2Button(PL_PIC "pl_button_cancel.png", PL_PIC "pl_button_cancel_on.png", this);
    d->cancel->setGeometry(204, 188, 83, 29);

    connect(d->back, SIGNAL(clicked()), this, SLOT(procClose()));
    connect(d->confirm, SIGNAL(clicked()), this, SLOT(procConfirm()));
    connect(d->cancel, SIGNAL(clicked()), this, SLOT(procCancel()));
    connect(d->help, SIGNAL(clicked()), this, SLOT(openHelp()));
}

ClearHistoryUI::~ClearHistoryUI()
{
    delete d;
}

void ClearHistoryUI::procClose()
{
    m_control->closeView();
}

void ClearHistoryUI::procConfirm()
{
    QStringList names;
    int what = 0;
    if (d->exercise->isChecked()) {
        what += 1;
        names << d->exercise->text();
    }
    if (d->stamp->isChecked()) {
        what += 2;
        names << d->stamp->text();
    }
    if (d->test->isChecked()) {
        what += 4;
        names << d->test->text();
    }
    if (d->package->isChecked())
        what += 8;
    if (what != 0) {
        // Vendor bug: a warning with one button, there is no way back
#ifdef NOAH_HOST_PORT
        if (QMessageBox::warning(this, tr("警告"), tr("确认清除选中记录?"), QMessageBox::Yes,
                                 QMessageBox::No | QMessageBox::Default | QMessageBox::Escape) != QMessageBox::Yes)
            return;
#else
        QMessageBox::warning(this, tr("警告"), tr("确认清除选中记录?"));
#endif
        m_control->clearHistory(what);
    } else {
        QMessageBox::information(this, tr("提示"), tr("请勾选要清除的记录"));
    }
}

void ClearHistoryUI::procCancel()
{
    m_control->closeView();
}
