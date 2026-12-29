// The members of a group
#ifndef RTXGROUPINFOWND_H
#define RTXGROUPINFOWND_H

#include "nk2dialog.h"
#include "noahrtx.h"

class RTXFriendItem;

class RTXGroupInfoWnd : public NK2Dialog
{
    Q_OBJECT
public:
    RTXGroupInfoWnd(RTXGroup *group, QList<RTXFriendItem> *friends, QWidget *parent = 0,
                    const char *name = 0);
};

#endif
