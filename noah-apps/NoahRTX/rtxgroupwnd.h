// Creates a group or adds members to it
#ifndef RTXGROUPWND_H
#define RTXGROUPWND_H

#include <qlistbox.h>

#include "nk2dialog.h"
#include "nk2lineedit.h"
#include "noahrtx.h"

class RTXFriendItem;

class RTXListBoxFriend : public QListBoxText
{
public:
    RTXListBoxFriend(UI_UserInfo *info, QListBox *listbox = 0);

    UI_UserInfo *m_info;
    bool m_fixed;               // is already a member, cannot be removed

    friend class RTXGroupWnd;
};

class RTXGroupWnd : public NK2Dialog
{
    Q_OBJECT
public:
    // mode: 0 creates a group, 1 edits it
    RTXGroupWnd(RTXGroup *group, QList<RTXFriendItem> *friends, int mode, QWidget *parent = 0,
                const char *name = 0);

private slots:
    void procOkClicked();
    void procMoveLeftClicked();
    void procMoveRightClicked();

private:
    int m_mode;
    RTXGroup *m_group;
    NK2LineEdit *m_name;
    QListBox *m_others;
    QListBox *m_members;
    QList<RTXFriendItem> *m_friends;
};

#endif
