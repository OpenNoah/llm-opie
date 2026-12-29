#include "nk2pub.h"
#include "rtxaboutwnd.h"

#include <qlabel.h>
#include <qpushbutton.h>

#include "nk2skinbutton.h"
#include "noahrtx.h"

RTXAboutWnd::RTXAboutWnd(QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 1, TRUE)
{
    setCaption(tr("关于"));
    QWidget *panel = new QWidget(this);
    panel->setBackgroundPixmap(rtxLoadPixmap("about_bg"));
    panel->setGeometry(3, 3, 313, 207);
    QLabel *label = new QLabel(tr("版本信息"), panel);
    PARENT_BACKGROUND(label, panel)
    label->setGeometry(10, 6, 80, 18);

    QString version;
    version.sprintf("V%0.2f", 1.0);
    label = new QLabel(tr("当前版本 : ") + version, panel);
    PARENT_BACKGROUND(label, panel)
    label->setGeometry(22, 45, 270, 18);

    label = new QLabel(tr("《诺亚即时通》由诺亚舟教育控股有限公司开发"), panel);
    PARENT_BACKGROUND(label, panel)
    label->setGeometry(22, 70, 270, 18);

    label = new QLabel(tr("诺亚教育网站 :"), panel);
    PARENT_BACKGROUND(label, panel)
    label->setGeometry(22, 108, 270, 18);

    // vendor: disabled, a click does not open the page
    QPixmap pm;
    NK2SkinButton *home = new NK2SkinButton(panel, pm, pm, pm, tr("http://www.noahedu.com"));
    home->setEnabled(FALSE);
    home->setGrayTextColor(Qt::blue);
    home->setGeometry(22, 130, 270, 18);
    home->setTextColor(Qt::blue);
    home->setTextUnderLine(TRUE);
    connect(home, SIGNAL(clicked()), this, SLOT(procOpenHome()));

    QPushButton *ok = new QPushButton(tr("确定"), panel);
    ok->setGeometry(135, 170, 50, 23);
    connect(ok, SIGNAL(clicked()), this, SLOT(accept()));
}

void RTXAboutWnd::procOpenHome()
{
    execIE("http://www.noahedu.com");
}
