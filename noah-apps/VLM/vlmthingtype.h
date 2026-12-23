#ifndef VLMTHINGTYPE_H
#define VLMTHINGTYPE_H

/* THINGTYPE: the kind of a thing on the canvas, as the attribute dialogs number them. The
 * enum's name comes from the mangled constructors; the enumerators' names are ours. */
enum THINGTYPE
{
    THING_NONE      = 0,
    THING_OBJ       = 1,    /* 运动对象 */
    THING_HUAKUAI   = 2,    /* 滑块 */
    THING_PINGBAN   = 3,    /* 平板 */
    THING_XIEMIAN   = 4,    /* 斜面 */
    THING_EE        = 5,    /* 点电荷 */
    THING_MM        = 6,    /* 万有引力 */
    THING_EA        = 7,    /* 均匀电场 */
    THING_BA        = 8,    /* 均匀磁场 */
    THING_ZZ        = 9,    /* 阻尼介质 */
    THING_TH        = 10,   /* 悬挂弹簧 */
    THING_E_TH      = 11,   /* 连接弹簧 */
    THING_SH        = 12,   /* 悬挂细绳 */
    THING_E_SH      = 13,   /* 连接细绳 */
    THING_GAN       = 14,   /* 悬挂刚杆 */
    THING_E_GAN     = 15,   /* 连接刚杆 */
    THING_TB        = 16,   /* 直线轨道 */
    THING_CT        = 17,   /* 圆弧轨道 */
    THING_DINGZI    = 18,   /* 钉子 */
    THING_HUALUN    = 19,   /* 滑轮 */
    THING_FUZHUDIAN = 20,   /* 辅助点 */
    THING_DONGZHU   = 21,   /* 动态注释 */
    THING_DUOZHU    = 22,   /* 多行注释 */
    THING_CURVE     = 23    /* 变量曲线设置 */
};

#endif /* VLMTHINGTYPE_H */
