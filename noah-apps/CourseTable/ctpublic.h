/*
 * ctpublic.h: what the parts of CourseTable share. Every source file has its own copy of
 * the strings, as in the vendor's program.
 *
 * Reconstructed from the vendor binary; the names are ours.
 */
#ifndef CTPUBLIC_H
#define CTPUBLIC_H

#include <stdlib.h>
#include <qpixmap.h>
#include <qstring.h>
#include <qtextcodec.h>

/* The names of the parameters in the signals are the vendor's. */
#define INT32  long
#define UINT32 unsigned long

#define CT_DAYS    7
#define CT_LESSONS 8
#define CT_COURSES 24

enum E_WeekDay { WD_MONDAY, WD_TUESDAY, WD_WEDNESDAY, WD_THURSDAY, WD_FRIDAY, WD_SATURDAY, WD_SUNDAY, WD_NONE };

static const QString s_picPath = QString(getenv("OPIEDIR")) + "/pics/np1000/CourseTable/";
static const QString s_settingsPath("/mnt/Settings/");
static const QString s_i18nPath = QString(getenv("OPIEDIR")) + "/i18n/";     /* not used (vendor) */
static const QString s_fileHead = QTextCodec::codecForName("gbk")->toUnicode(
    "##说明：NP1000学习课表，一周%1天，一天%2节课，本文件为UTF8格式，每行为一天，名称间用TAB符分隔\n");
static const QString s_weekDays[CT_DAYS] = {
    "星期一", "星期二", "星期三", "星期四", "星期五", "星期六", "星期日"
};
static const QString s_lessons[CT_LESSONS] = {
    "第一节", "第二节", "第三节", "第四节", "第五节", "第六节", "第七节", "第八节"
};
static const QString s_noCourse("课程");         /* an empty lesson */
/* The last one opens the editor. */
static const QString s_courses[CT_COURSES] = {
    "语文", "数学", "外语", "几何", "物理", "化学", "生物", "地理", "政治", "经济", "体育",
    "历史", "自然", "科技", "手工", "劳动", "微机", "作文", "哲学", "美术", "音乐", "早读", "自习",
    "自定义"
};

inline QPixmap ctLoadPixmap(const QString &name)
{
    return QPixmap(s_picPath + name);
}

#endif
