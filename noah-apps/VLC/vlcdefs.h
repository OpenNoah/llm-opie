/* vlcdefs.h: the editing state shared by the toolbox, the canvas and the main window. */
#ifndef VLCDEFS_H
#define VLCDEFS_H

/* What the next click on the canvas creates (creat_key). It is also the type number of the
 * object: RONGQI::type, adjust_key. The enumerators are ours. */
enum E_CREATE_KEY {
    E_CREATE_NONE           = 0,
    E_CREATE_SHIGUAN        = 101,   /* 试管 */
    E_CREATE_SHAOBEI        = 102,   /* 烧杯 */
    E_CREATE_ZHUIXINGPING   = 103,   /* 锥形瓶 */
    E_CREATE_YUANDISHAOPING = 104,   /* 圆底烧瓶 */
    E_CREATE_PINGDISHAOPING = 105,   /* 平底烧瓶 */
    E_CREATE_YINGZHIBOLIGUAN = 106,  /* 硬质玻璃管 */
    E_CREATE_JIQIPING       = 107,   /* 集气瓶 */
    E_CREATE_UXINGGANZAOGUAN = 108,  /* U型干燥管 */
    E_CREATE_ZHENGFAMING    = 121,   /* 蒸发皿 */
    E_CREATE_GUANGKOUPING   = 201,   /* 广口瓶 */
    E_CREATE_XIKOUPING      = 202,   /* 细口瓶 */
    E_CREATE_JIAOTOUDIGUAN  = 204,   /* 胶头滴管 */
    E_CREATE_SUANSHIDIDINGGUAN = 207, /* 酸式滴定管 */
    E_CREATE_JIANSHIDIDINGGUAN = 208, /* 碱式滴定管 */
    E_CREATE_LOUDOU         = 209,   /* 漏斗 */
    E_CREATE_CHANGJINGLOUDOU = 210,  /* 长颈漏斗 */
    E_CREATE_FENYILOUDOU    = 211,   /* 分液漏斗 */
    E_CREATE_SHUICAO        = 212,   /* 水槽 */
    E_CREATE_TIEJIATAI      = 301,   /* 铁架台 */
    E_CREATE_JIUJINGDENG    = 302,   /* 酒精灯 */
    E_CREATE_WENDUJI        = 303,   /* 温度计 */
    E_CREATE_BOLIBANG       = 311,   /* 玻璃棒 */
    E_CREATE_MUKUAI         = 316,   /* 木块 */
    E_CREATE_TUPIAN         = 318,   /* a picture */
    E_CREATE_ZHUSHI         = 1000,  /* 注释编辑 */
    E_CREATE_DAOGUAN        = 1001,  /* 导管 */
    E_CREATE_BUTTON         = 2000,  /* 按钮对象 */
    E_CREATE_QUXIAN         = 3000   /* 曲线对象 */
};

/* The size or variant of the object (creat_model): a volume in ml, an angle, a shape number. */
enum OBJECT_MODEL_NO {
    OBJECT_MODEL_NONE = 0
};

extern int doing_key;      /* 0 stopped, 1 running, 2 paused */
extern int creat_key, creat_model, creat_station;
extern int adjust_key;     /* the selected object's type, 0: none */
extern int adjust_no;      /* its index */
extern int adjust_in;      /* the part of it */

#endif /* VLCDEFS_H */
