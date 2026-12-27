// Tables and shared lists of MultiLearning. The lists are static: every unit that includes
// this header gets its own copy (as in the vendor's binary).

#ifndef MLPUBLIC_H
#define MLPUBLIC_H

#include <qstring.h>
#include <qmap.h>

#define ML_PIC_PATH  "/opt/QtPalmtop/pics/np1000/MultiLearning/"
#define ML_USR_PATH  "/mnt/UsrDisk/学习/学科学习/"
#define ML_CARD_PATH "/mnt/mmc/学习/学科学习/"
#define ML_FILTER    "*.nwc *.nwe *.nwf *.nwm *.nwo *.nwx"

// The categories (one directory each): English, the sciences, the other subjects.
static const char *const dirsEnglish[7] = {
    "词汇同步", "教辅同步", "课文同步", "名校考堂", "视频教学", "精品课件", "拓展学习"
};
static const char *const dirsScience[5] = {
    "重难点辅导", "名校考堂", "视频教学", "精品课件", "拓展学习"
};
static const char *const dirsArts[4] = {
    "重难点辅导", "名校考堂", "视频教学", "拓展学习"
};

static const char *const subjectNames[10] = {
    "  英语学习  ", "  语文学习  ", "  数学学习  ", "  物理学习  ", "  化学学习  ",
    "  政治学习  ", "  历史学习  ", "  地理学习  ", "  生物学习  ", "    其他    "
};
static const char *const subjectPics[10] = {
    "english.png", "chinese.png", "mathematics.png", "physics.png", "chemistry.png",
    "politics.png", "history.png", "geography.png", "biology.png", "othersubj.png"
};
static const char *const subjectPicsClk[10] = {
    "english_clk.png", "chinese_clk.png", "mathematics_clk.png", "physics_clk.png",
    "chemistry_clk.png", "politics_clk.png", "history_clk.png", "geography_clk.png",
    "biology_clk.png", "othersubj_clk.png"
};

static QMap<long, QString> s_paths;         // the directories ftw() found
static QMap<long, QString> s_sections;      // the parts of a configuration entry
static QMap<long, QString> s_dirs;          // the categories of the subject

#endif
