#include "nk2pub.h"
#include "rtxgroupwnd.h"

#include <qfont.h>
#include <qlabel.h>
#include <qpushbutton.h>

#include "nk2messagebox.h"
#include "nk2skinbutton.h"
#include "rtxfriendpanel.h"

RTXListBoxFriend::RTXListBoxFriend(UI_UserInfo *info, QListBox *listbox)
    : QListBoxText(listbox, GBK_QSTRING(info->name))
{
    m_info = info;
    m_fixed = FALSE;
}

RTXGroupWnd::RTXGroupWnd(RTXGroup *group, QList<RTXFriendItem> *friends, int mode, QWidget *parent,
                         const char *name)
    : NK2Dialog(parent, name, 0, TRUE)
{
    m_mode = mode;
    m_group = group;
    m_friends = friends;
    QFont f = font();
    f.setPixelSize(16);
    setFont(f);
    if (m_mode == 0)
        setCaption(tr("创建会话组"));
    else
        setCaption(tr("编辑会话组"));
    QWidget *panel = new QWidget(this);
    panel->setBackgroundPixmap(rtxLoadPixmap("groupwnd_bg"));
    panel->setGeometry(3, 1, 313, 212);
    QLabel *label = new QLabel(tr("会话组名称:"), panel);
    PARENT_BACKGROUND(label, panel)
    label->setGeometry(8, 7, 90, 18);
    label = new QLabel(tr("联系人列表:"), panel);
    PARENT_BACKGROUND(label, panel)
    label->setGeometry(8, 38, 90, 18);
    label = new QLabel(tr("添加成员列表:"), panel);
    PARENT_BACKGROUND(label, panel)
    label->setGeometry(176, 38, 100, 18);
    m_name = new NK2LineEdit(panel);
    m_name->setGeometry(102, 9, 202, 20);
    m_name->setFrame(FALSE);
    m_name->setMaxLength(5);
    m_name->setDefInputMethods(29, 16);
    NK2SkinButton *right = new NK2SkinButton(panel, rtxLoadPixmap("moveright"),
                                             rtxLoadPixmap("moveright_clk"),
                                             rtxLoadPixmap("moveright_gry"), tr("--->"));
    right->setGeometry(138, 82, 31, 23);
    connect(right, SIGNAL(clicked()), this, SLOT(procMoveRightClicked()));
    NK2SkinButton *left = new NK2SkinButton(panel, rtxLoadPixmap("moveleft"),
                                            rtxLoadPixmap("moveleft_clk"),
                                            rtxLoadPixmap("moveleft_gry"), tr("<---"));
    left->setGeometry(138, 120, 31, 23);
    connect(left, SIGNAL(clicked()), this, SLOT(procMoveLeftClicked()));
    m_others = new QListBox(panel);
    m_others->setFrameStyle(0);
    m_others->setGeometry(9, 63, 123, 103);
    m_members = new QListBox(panel);
    m_members->setFrameStyle(0);
    m_members->setGeometry(178, 63, 123, 103);
    QPushButton *ok = new QPushButton(tr("确定"), panel);
    QPushButton *cancel = new QPushButton(tr("取消"), panel);
    ok->setGeometry(80, 178, 50, 23);
    cancel->setGeometry(180, 178, 50, 23);
    connect(ok, SIGNAL(clicked()), this, SLOT(procOkClicked()));
    connect(cancel, SIGNAL(clicked()), this, SLOT(reject()));
    m_name->setText(m_group->name);
    for (int i = 0; i < m_friends->count(); i++) {
        bool member = FALSE;
        for (int j = 0; j < m_group->users.count(); j++) {
            if (m_friends->at(i)->friendInfo()->id == *m_group->users.at(j)) {
                RTXListBoxFriend *item =
                    new RTXListBoxFriend(m_friends->at(i)->friendInfo(), m_members);
                item->m_fixed = TRUE;
                item->setText(GBK_QSTRING(item->m_info->name) + " (*) ");
                member = TRUE;
                break;
            }
        }
        if (!member && m_friends->at(i)->friendInfo()->state != UI_OffLine
            && m_friends->at(i)->friendInfo()->state != UI_Hidden)
            new RTXListBoxFriend(m_friends->at(i)->friendInfo(), m_others);
    }
}

void RTXGroupWnd::procMoveRightClicked()
{
    if (m_others->count() == 0) {
        NK2MessageBox::warning(this, "", tr("联系人列表无记录"));
        return;
    }
    RTXListBoxFriend *item = (RTXListBoxFriend *)m_others->item(m_others->currentItem());
    if (!item) {
        NK2MessageBox::warning(this, "", tr("请从联系人列表中选择一条记录"));
        return;
    }
    UI_UserInfo *info = item->m_info;
    new RTXListBoxFriend(info, m_members);
    m_others->removeItem(m_others->currentItem());
    m_others->setCurrentItem(0);
    m_others->setSelected(0, TRUE);
}

void RTXGroupWnd::procMoveLeftClicked()
{
    if (m_members->count() == 0) {
        NK2MessageBox::warning(this, "", tr("成员列表无记录"));
    } else {
        RTXListBoxFriend *item = (RTXListBoxFriend *)m_members->item(m_members->currentItem());
        if (item) {
            if (item->m_fixed) {
                NK2MessageBox::warning(this, "", tr("已有成员不可以删除"));
            } else {
                UI_UserInfo *info = item->m_info;
                new RTXListBoxFriend(info, m_others);
                m_members->removeItem(m_members->currentItem());
                m_members->setCurrentItem(0);
                m_members->setSelected(0, TRUE);
            }
        } else {
            NK2MessageBox::warning(this, "", tr("请从成员列表中选择一条记录"));
        }
    }
}

void RTXGroupWnd::procOkClicked()
{
    if (m_name->text() == "") {
        NK2MessageBox::warning(this, "", tr("请输入会话组名称"));
        m_name->setFocus();
        return;
    }
    if (m_members->count() == 0) {
        NK2MessageBox::warning(this, "", tr("请选择会话组成员"));
        return;
    }
    m_group->name = m_name->text();
    for (int i = 0; i < m_members->count(); i++) {
        // vendor: lost when the user is a member already
        unsigned long *user = new unsigned long;
        RTXListBoxFriend *item = (RTXListBoxFriend *)m_members->item(i);
        if (!item->m_fixed) {
            *user = item->m_info->id;
            m_group->users.append(user);
        }
    }
    if (m_mode == 0) {
        unsigned long *user = new unsigned long;
        *user = g_selfInfo.id;
        m_group->users.append(user);
    }
    accept();
}
