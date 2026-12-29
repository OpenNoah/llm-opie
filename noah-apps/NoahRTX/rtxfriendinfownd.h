// The card of a friend
#ifndef RTXFRIENDINFOWND_H
#define RTXFRIENDINFOWND_H

#include "nk2dialog.h"
#include "noahrtx.h"

class RTXFriendInfoWnd : public NK2Dialog
{
    Q_OBJECT
public:
    RTXFriendInfoWnd(UI_UserInfo *info, QWidget *parent = 0, const char *name = 0);
};

#endif
