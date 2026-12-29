#include "nk2pub.h"
#include "noahrtx.h"

#include <string.h>

// The card of a user who has not entered one
void initUserInfo(UI_UserInfo &info)
{
    info.id = 0;
    info.state = UI_OffLine;
    info.sex = 0;
    info.head = 0;
    info.year = 2009;
    info.month = 1;
    info.day = 1;
    memset(info.name, 0, sizeof(info.name));
    memset(info.university, 0, sizeof(info.university));
    memset(info.interest, 0, sizeof(info.interest));
    memset(info.remark, 0, sizeof(info.remark));
    strcpy(info.name, GBK_CSTRING(GBK_QSTRING("诺诺")));
    strcpy(info.university, GBK_CSTRING(GBK_QSTRING("诺亚学校")));
    strcpy(info.interest, GBK_CSTRING(GBK_QSTRING("打球、爬山")));
    strcpy(info.remark, GBK_CSTRING(GBK_QSTRING("测试数据。。。")));
}
