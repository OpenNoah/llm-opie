#include "nk2pub.h"
#include "rtxfriendinfownd.h"

#include <qdatetime.h>
#include <qlabel.h>
#include <qpushbutton.h>
#include <stdio.h>

#include "rtxfacepanel.h"

RTXFriendInfoWnd::RTXFriendInfoWnd(UI_UserInfo *info, QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 1, TRUE)
{
    // vendor: the numbers come from the network, 8 bytes at most fit
#ifdef __mips__
    char buf[16];
#else
    char buf[40];
#endif
    setCaption(tr("好友资料"));
    QWidget *panel = new QWidget(this);
    panel->setBackgroundPixmap(rtxLoadPixmap("friendinfo_bg"));
    panel->setGeometry(3, 3, 313, 207);
    QLabel *label = new QLabel(tr("个人资料"), panel);
    PARENT_BACKGROUND(label, panel)
    label->setGeometry(10, 6, 80, 18);

    label = new QLabel(tr("昵 称 : ") + GBK_QSTRING(info->name), panel);
    PARENT_BACKGROUND(label, panel)
    label->setGeometry(22, 30, 180, 18);

    if (info->sex == 0)
        label = new QLabel(tr("性 别 : 男"), panel);
    else
        label = new QLabel(tr("性 别 : 女"), panel);
    PARENT_BACKGROUND(label, panel)
    label->setGeometry(22, 50, 180, 18);

    sprintf(buf, "%04d-%02d-%02d", info->year, info->month, info->day);
    label = new QLabel(tr("生 日 : ") + GBK_QSTRING(buf), panel);
    PARENT_BACKGROUND(label, panel)
    label->setGeometry(22, 70, 180, 18);

    QDate now = QDate::currentDate();
    int age = now.year() - info->year;
    if (age < 0)
        label = new QLabel(tr("年 龄 : -"), panel);
    else
        label = new QLabel(tr("年 龄 : ") + QString::number(age), panel);
    PARENT_BACKGROUND(label, panel)
    label->setGeometry(22, 90, 180, 18);

    label = new QLabel(tr("学 校 : ") + GBK_QSTRING(info->university), panel);
    PARENT_BACKGROUND(label, panel)
    label->setGeometry(22, 110, 180, 18);

    label = new QLabel(tr("兴 趣 : ") + GBK_QSTRING(info->interest), panel);
    PARENT_BACKGROUND(label, panel)
    label->setGeometry(22, 130, 270, 18);

    label = new QLabel(tr("个性签名 : ") + GBK_QSTRING(info->remark), panel);
    PARENT_BACKGROUND(label, panel)
    label->setGeometry(22, 150, 270, 18);

    QPushButton *ok = new QPushButton(tr("确定"), this);
    ok->setGeometry(135, 180, 50, 23);
    connect(ok, SIGNAL(clicked()), this, SLOT(accept()));

    RTXFaceLabel *face = new RTXFaceLabel(panel);
    QImage normal = rtxLoadImage("facepanel_big");
    face->setBasemapNormal(normal);
    QImage click = rtxLoadImage("facepanel_big_clk");
    face->setBasemapClick(click);
    face->setFocusPolicy(NoFocus);
    QImage img = rtxFaceImage(info->head);
    face->setFace(img);
    face->setGeometry(215, 40, 70, 70);
}
