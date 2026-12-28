#ifndef NK2BKDEFINE_H
#define NK2BKDEFINE_H

#include <qstring.h>
#include <sqlite3.h>

class QImage;

#define BOKE_DIR        "/mnt/UsrDisk/娱乐/诺亚博客/"
#define BOKE_DB         "/mnt/UsrDisk/娱乐/诺亚博客/诺亚博客.db"
#define BOKE_TABLE      "boke"
#define BKAM_TABLE      "bkam"
#define BOKE_HEAD       "/mnt/Settings/NK2BKHead.pic"
#define BOKE_PIC        QString(getenv("OPIEDIR")) + "/pics/np1000/bokepic/"
#define BOKE_PIC2       QString(getenv("OPIEDIR")) + "/pics/np1000/bokepic/bokepic/"

extern sqlite3 *ptDBHandle;
extern QImage m_ImageFP;                // the picture on the first page
extern QImage m_ImageAM;                // the one on 关于我, not yet saved
extern int BKDirayField[5];             // kinds of the fields of a diary page

// The levels of the writer, by the number of pages.
static const int BKLevelCount[10] = { 0, 11, 51, 101, 201, 301, 401, 501, 701, 1001 };
static const QString BKLevel[10] = {
    "小宝宝", "小学生", "初中生", "高中生", "专科生", "本科生", "硕士", "博士", "院士", "科学家"
};

static const QString BKDirayName[5] = { "日期:", "天气:", "标题:", "内容:", "个人\n心语:" };
static const QString BKAMName[7] = { "头像:", "昵称:", "性别:", "生日:", "属相:", "星座:", "个性\n签名:" };
static const QString BKAttrib[12] = {
    "子鼠", "丑牛", "寅虎", "卯兔", "辰龙", "巳蛇", "午马", "未羊", "申猴", "酉鸡", "戌狗", "亥猪"
};
static const QString BKStar[12] = {
    "白羊座", "金牛座", "双子座", "巨蟹座", "狮子座", "处女座",
    "天秤座", "天蝎座", "射手座", "山羊座", "水瓶座", "双鱼座"
};

#endif
