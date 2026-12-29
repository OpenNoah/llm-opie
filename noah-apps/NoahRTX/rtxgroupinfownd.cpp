#include "nk2pub.h"
#include "rtxgroupinfownd.h"

#include <qdatetime.h>
#include <qpushbutton.h>
#include <stdio.h>

#include "ctextedit.h"
#include "rtxfriendpanel.h"

RTXGroupInfoWnd::RTXGroupInfoWnd(RTXGroup *group, QList<RTXFriendItem> *friends, QWidget *parent,
                                 const char *name)
    : NK2Dialog(parent, name, 1, TRUE)
{
    setCaption(tr("会话组资料"));
    CTextEdit *view = new CTextEdit(this);
    view->setHScrollBarMode(QScrollView::AlwaysOff);
    view->setTextFormat(Qt::RichText);
    view->setText("");
    view->setFocusPolicy(NoFocus);
    view->setGeometry(0, 0, 320, 189);
    QPushButton *ok = new QPushButton(tr("确定"), this);
    if (backgroundPixmap()) {
        ok->setBackgroundPixmap(*backgroundPixmap());
        ok->setBackgroundOrigin(ParentOrigin);
    }
    ok->setGeometry(135, 190, 50, 23);
    connect(ok, SIGNAL(clicked()), this, SLOT(accept()));

    QString text = tr("组 名 称 : ") + group->name;
    text += "<br/>";
    QString creator = "";
    if (group->id.host == g_selfInfo.id) {
        creator = GBK_QSTRING(g_selfInfo.name);
    } else {
        for (int i = 0; i < friends->count(); i++) {
            if (friends->at(i)->friendInfo()->id == group->id.host) {
                creator = GBK_QSTRING(friends->at(i)->friendInfo()->name);
                break;
            }
        }
    }
    text += tr("创 建 者 : ") + creator;
    text += "<br/>";
    text += tr("成员信息 :");
    QString table = "<table border=1 cellspacing=0 width=280> ";
    int count = 0;
    for (int i = 0; i < friends->count(); i++) {
        for (int j = 0; j < group->users.count(); j++) {
            if (friends->at(i)->friendInfo()->id == *group->users.at(j)) {
                count++;
                UI_UserInfo *info = friends->at(i)->friendInfo();
                table += "<tr><td colspan=\"2\" bgcolor=\"#99FFFF\" align=center>";
                table += tr("成员%1 详细信息").arg(count);
                table += "</td></tr>";
                table += "<tr>";
                table += "<tr>";
                table += "<td width=\"200\">";
                table += tr("昵 称 : ") + GBK_QSTRING(info->name);
                table += "</td>";
                table += "<td rowspan=\"4\" width=\"80\" align=center valign=middle>";
                QString file = tr(PICS_PATH + "CustomHead/%1.png").arg(info->head);
                table += tr("<img src=\"%1\" />").arg(file);
                table += "</td>";
                table += "</tr>";
                table += "<tr><td width=\"200\">";
                if (info->sex == 0)
                    table += tr("性 别 : 男");
                else
                    table += tr("性 别 : 女");
                table += "</td></tr>";
                table += "<tr><td width=\"200\">";
                // vendor: as in RTXFriendInfoWnd
#ifdef __mips__
                char buf[16];
#else
                char buf[40];
#endif
                sprintf(buf, "%04d-%02d-%02d", info->year, info->month, info->day);
                table += tr("生 日 : ") + GBK_QSTRING(buf);
                table += "</td></tr>";
                table += "<tr><td width=\"200\">";
                QDate now = QDate::currentDate();
                int age = now.year() - info->year;
                if (age < 0)
                    table += tr("年 龄 : -");
                else
                    table += tr("年 龄 : ") + QString::number(age);
                table += "</td></tr>";
                table += "</tr>";
                table += "<tr><td colspan=\"2\">";
                table += tr("学 校 : ") + GBK_QSTRING(info->university);
                table += "</td></tr>";
                table += "<tr><td colspan=\"2\">";
                table += tr("兴 趣 : ") + GBK_QSTRING(info->interest);
                table += "</td></tr>";
                table += "<tr><td colspan=\"2\">";
                table += tr("个性签名 : ") + GBK_QSTRING(info->remark);
                table += "</td></tr>";
                break;
            }
        }
    }
    table += "</table>";
    if (count == 0) {
        view->setText(text + tr("(无)"));
    } else {
        text += "<br/>";
        view->setText(text + table);
    }
}
