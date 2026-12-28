#include "PrepareUI.h"

#include <qlabel.h>
#include <qmessagebox.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <stdio.h>

#include "PLCommon.h"
#include "PLObject.h"

struct PrepareUIPrivate
{
    QLabel *label;
};

PrepareUI::PrepareUI()
    : NMFullscreenDialog(0, "PrepareUI", TRUE), d(0)
{
    setBackgroundColor(QColor(Qt::white));
    setBackgroundPixmap(QPixmap(PL_PIC "pl_winbg.png"));
    d = new PrepareUIPrivate;
    d->label = new QLabel(tr("正在为第一次使用做准备\n请稍候..."), this);
    d->label->setBackgroundColor(QColor(Qt::white));
    d->label->setGeometry(53, 111, 219, 54);
    QPalette pal(d->label->palette());
    QColorGroup cg(pal.active());
    cg.setColor(QColorGroup::Background, Qt::white);
    cg.setColor(QColorGroup::Foreground, Qt::black);
    pal.setActive(cg);
    d->label->setPalette(pal);
}

PrepareUI::~PrepareUI()
{
}

void PrepareUI::buildDb()
{
    PackageManagerImpl manager;
    int count = manager.renewPackages();
    QMessageBox box(tr("提示"), tr("已经完成资源包搜索,没有找到资源包。"), QMessageBox::NoIcon, QMessageBox::Yes | QMessageBox::Default,
                    0, 0);
    if (count == 0)
        box.exec();
    close();
}

void PrepareUI::searchNFlash()
{
    PackageManagerImpl manager;
    manager.renewNFlashFileList();
    printf("searchNFlash completed.\n");
    close();
}

bool PrepareUI::event(QEvent *e)
{
    if (e->type() == QEvent::Show)
        QTimer::singleShot(500, this, SLOT(buildDb()));
    return NMQDialog::event(e);
}
