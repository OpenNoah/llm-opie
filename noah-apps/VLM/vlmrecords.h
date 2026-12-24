#ifndef VLMRECORDS_H
#define VLMRECORDS_H

/* VLM's simulation records: the element types of the model arrays that
 * the kernel unit (vlmkernel.cpp) defines.
 *
 * Offsets and field sizes come from VLMMainWindow::save() (0x56e050). It
 * writes the model field by field, so every saved field's offset and
 * size (1, 4 or 8 bytes) is known. 4-byte fields are written as int
 * and 8-byte fields as double until the code that uses them says
 * otherwise. The QString members also follow the kernel unit's static
 * initialiser (0x650b7c). Fields that save() skips are padNN.
 * Field names are ours (the offset), struct names are the vendor's
 * where a symbol exists (GU_DING_DIAN, DU_LIANG, ZHU_SHI_S, ZHU_SHI,
 * OPERATE) and the global's name in capitals otherwise. Sizes are the
 * vendor's 32-bit ones; the asserts at the end hold on 32-bit builds
 * only (notes 45). */

#include <qstring.h>
#include <qstringlist.h>
#include <qobject.h>
#ifdef NOAH_HOST_PORT
#include "../vlhostcheck.h"
#endif

/* s_obj[50]: the placed objects (488 B). The alignment holes (+4, +124,
 * +345, +413, +477) are left to the compiler, not named: the implicit
 * operator= (play/stop's protect copies) does not copy them. */
struct S_OBJ {
    int     i0;
    double  d8;
    double  d16;
    double  d24;
    double  d32;
    double  d40;
    double  d48;
    double  d56;
    double  d64;
    int     i72;
    int     i76;
    int     i80;
    int     i84;
    int     i88;
    int     i92;
    double  d96;
    double  d104;
    int     i112;
    int     i116;
    int     i120;
    double  d128;
    double  d136;
    double  d144;
    double  d152;
    double  d160;
    double  d168;
    double  d176;
    double  d184;
    double  d192;
    double  d200;
    double  d208;
    double  d216;
    double  d224;
    double  d232;
    double  d240;
    double  d248;
    double  d256;
    double  d264;
    double  d272;
    double  d280;
    double  d288;
    double  d296;
    double  d304;
    double  d312;
    double  d320;
    double  d328;
    double  d336;
    char    c344;
    int     i348;
    int     i352;
    int     i356;
    int     i360;
    int     i364[3];
    int     i376;
    int     i380;
    int     i384;
    int     i388;
    int     i392;
    int     i396;
    int     i400;
    int     i404;
    int     i408;
    char    c412;
    double  d416;
    double  d424;
    char    c432;
    char    c433;
    char    c434;
    char    c435;
    char    c436;
    char    c437;
    char    c438;
    char    c439;
    char    c440;
    char    c441;
    char    c442;
    char    c443;
    char    c444;
    char    c445;
    char    c446;
    char    c447;
    char    c448;
    char    c449;
    char    c450;
    char    c451;
    char    c452;
    char    c453;
    char    c454;
    char    c455;
    char    c456;
    char    c457;
    char    c458;
    char    c459;
    char    c460;
    char    c461;
    char    c462;
    char    c463;
    char    c464;
    char    c465;
    char    c466;
    char    c467;
    char    c468;
    char    c469;
    char    c470;
    char    c471;
    char    c472;
    char    c473;
    char    c474;
    char    c475;
    char    c476;
    QString s480;
    QString s484;
};

/* ding_zi[20] (32 B). */
struct DING_ZI {
    int     i0;
    double  d8;
    double  d16;
    QString s24;
};

/* hua_lun[20] (40 B). */
struct HUA_LUN {
    int     i0;
    double  d8;
    double  d16;
    int     i24;
    QString s28;
    QString s32;
};

/* du_liang[100], tmp_du_liang[100] (88 B; the hole at +28 is left to the
 * compiler: jisuan_du_liang copies the table by assignment). */
struct DU_LIANG {
    int     i0;
    int     i4;
    int     i8;
    int     i12;
    int     i16;
    int     i20;
    int     i24;
    double  d32;
    int     i40;
    int     i44;
    int     i48;
    int     i52;
    int     i56;
    int     i60;
    QString s64;
    QString s68;
    QString s72;
    QString s76;
    QString s80;
    QString s84;
};

/* zhu_shi_s[100] (56 B). */
struct ZHU_SHI_S {
    int     i0;
    int     i4;
    int     i8;
    int     i12;
    int     i16;
    QString s20;
    int     i24;
    int     i28;
    QString s32;
    int     i36;
    QString s40;
    QString s44;
    QStringList l48;
    QString s52;
};

/* gu_ding_dian[100] (112 B; the holes at +4, +86 and +108 are left to
 * the compiler, as in S_OBJ). */
struct GU_DING_DIAN {
    int     i0;
    double  d8;
    double  d16;
    int     i24;
    int     i28;
    double  d32;
    int     i40;
    int     i44;
    int     i48;
    int     i52;
    int     i56;
    QString s60;
    int     i64;
    int     i68;
    QString s72;
    int     i76;
    QString s80;
    char    c84;
    char    c85;
    QString s88;
    QString s92;
    QString s96;
    QString s100;
    QString s104;
};

/* s_obj_force[50] (2064 B): per object, the forces on it (runtime only;
 * not in the file). Laid out from deal_new_all's reset; the fields it
 * leaves alone are padNNNN. */
struct S_OBJ_FORCE {
    double  d0;
    double  d8;
    double  d16[20];
    double  d176[20];
    double  d336[20];
    double  d496[20];
    double  d656;              /* the step's electric force (kernel) */
    double  d664;
    double  d672;              /* the step's magnetic force */
    double  d680;
    double  d688[20];
    double  d848[20];
    double  d1008[20];
    double  d1168[20];
    double  d1328[20];
    double  d1488[20];
    double  d1648[20];
    double  d1808[20];
    double  d1968;
    double  d1976;
    double  d1984;
    int     i1992;
    int     pad1996;
    double  d2000;
    double  d2008;
    double  d2016;
    int     i2024;
    int     pad2028;
    double  d2032;
    double  d2040;
    double  d2048;
    int     i2056;
    int     pad2060;
};

/* fun_graph[10] (328 B). */
struct FUN_GRAPH {
    int     i0;
    int     i4;
    int     i8;
    int     pad12;
    double  d16;
    double  d24;
    double  d32;
    double  d40;
    int     i48;
    int     i52;
    int     i56;
    int     i60[5];
    int     i80[5];
    int     pad100;
    double  d104[5];
    double  d144[5];
    int     i184[5];
    int     pad204;
    double  d208[5];
    double  d248[5];
    QString s288[5];
    QString s308[5];
};

/* zhu_shi[100] (56 B). */
struct ZHU_SHI {
    int     i0;
    int     i4;
    int     i8;
    int     i12;
    QString s16;
    int     i20;
    int     i24;
    QString s28;
    int     i32;
    QString s36;
    int     i40;
    QString s44;
    QString s48;
    QString s52;
};

/* graph_set (72 B). */
struct GRAPH_SET {
    GRAPH_SET() {}

    QString s0;
    int     pad4;
    double  d8;
    double  d16;
    char    c24;
    char    pad25[7];
    double  d32;
    double  d40;
    char    c48;
    char    pad49[7];
    double  d56;
    double  d64;
};

/* sh_ding[20] (1864 B). */
struct SH_DING {
    int     i0[100];
    int     i400;
    int     pad404;
    double  d408;
    double  d416[20];
    double  d576[20];
    double  d736;
    double  d744[20];
    double  d904[20];
    double  d1064[100];
};

/* e_sh_hua_lun[20] (120 B). */
struct E_SH_HUA_LUN {
    int     i0[20];
    int     i80;
    int     i84;
    int     i88;
    int     i92;
    double  d96;
    double  d104;
    double  d112;
};

/* The force tables: one row of doubles per object, 20 rows each, with a
 * QString name per row (XX_name[20]) and a count (xx_no). */
typedef double ZZ_ROW[7];      /* ZZ    56 B */
typedef double MMM_ROW[3];     /* MMM   24 B */
typedef double EE_ROW[3];      /* EE    24 B */
typedef double EA_ROW[6];      /* EA    48 B */
typedef double BA_ROW[6];      /* BA    48 B */
typedef double TH_ROW[6];      /* TH    48 B */
typedef double E_TH_ROW[5];    /* E_TH  40 B */
typedef double TB_ROW[11];     /* TB    88 B */
typedef double CT_ROW[7];      /* CT    56 B */
typedef double SH_ROW[6];      /* SH    48 B */
typedef double E_SH_ROW[5];    /* E_SH  40 B */
typedef double GAN_ROW[6];     /* GAN   48 B */
typedef double E_GAN_ROW[5];   /* E_GAN 40 B */

/* *sub_struct[1000]: heap records (operator new(144), e.g. in
 * VLMCanvasView::createYinLi). delSubStructData clears i0 and s124.
 * protect keeps i4 and i8 of each. */
struct SUB_STRUCT {
    SUB_STRUCT() {}            /* inline in every create function */

    int     i0;
    int     i4;
    int     i8;
    int     i12;               /* +12..+52 (VLMMainWindow::load) */
    int     i16;
    int     i20;
    int     i24;
    int     i28;
    int     i32;
    int     i36;
    int     i40;
    int     i44;
    int     i48;
    int     i52;
    double  d56;
    double  d64;
    double  d72;
    int     i80;
    int     i84;
    int     i88;
    int     i92;
    QString s96;               /* +96..+120 the font (setSubStructFont) */
    int     i100;
    int     i104;
    QString s108;
    int     i112;
    QString s116;
    QString s120;
    QString s124;
    QString s128;
    QString s132;
    QString s136;
    int     pad140;
};

/* operate: the record being edited, one of each kind (OPERATE::OPERATE
 * @0x653c34 constructs the QString members in this order). */
struct OPERATE {
    int          i0;
    int          i4;           /* zeroed by deal_new_all */
    S_OBJ        obj;          /* +8 */
    int          pad496[2];
    GU_DING_DIAN gu_ding_dian; /* +504 */
    DU_LIANG     du_liang;     /* +616 */
    ZHU_SHI      zhu_shi;      /* +704 */
    ZHU_SHI_S    zhu_shi_s;    /* +760 */
    ZZ_ROW       zz;           /* +816 */
    QString      zz_name;      /* +872 */
    MMM_ROW      mmm;          /* +880 */
    QString      mmm_name;     /* +904 */
    EE_ROW       ee;           /* +912 */
    QString      ee_name;      /* +936 */
    EA_ROW       ea;           /* +944 */
    QString      ea_name;      /* +992 */
    BA_ROW       ba;           /* +1000 */
    QString      ba_name;      /* +1048 */
    TH_ROW       th;           /* +1056 */
    QString      th_name;      /* +1104 */
    E_TH_ROW     e_th;         /* +1112 */
    QString      e_th_name;    /* +1152 */
    TB_ROW       tb;           /* +1160 */
    QString      tb_name;      /* +1248 */
    CT_ROW       ct;           /* +1256 */
    QString      ct_name;      /* +1312 */
    SH_ROW       sh;           /* +1320 */
    QString      sh_name;      /* +1368 */
    E_SH_ROW     e_sh;         /* +1376 */
    QString      e_sh_name;    /* +1416 */
    GAN_ROW      gan;          /* +1424 */
    QString      gan_name;     /* +1472 */
    E_GAN_ROW    e_gan;        /* +1480 */
    QString      e_gan_name;   /* +1520 */
    SUB_STRUCT   sub;          /* +1528 */
    DING_ZI      ding_zi;      /* +1672 */
    HUA_LUN      hua_lun;      /* +1704 */
};

/* protect: the snapshot that VLMCanvasView::play takes and stop restores
 * (the objects, the fixed points, the force tables with their names, and
 * fields i4/i8 of every sub_struct record). */
struct PROTECT {
    S_OBJ        s_obj[50];          /* +0 */
    GU_DING_DIAN gu_ding_dian[100];  /* +24400 */
    ZZ_ROW       ZZ[20];             /* +35600 */
    QString      ZZ_name[20];
    MMM_ROW      MMM[20];            /* +36800 */
    QString      MMM_name[20];
    EE_ROW       EE[20];             /* +37360 */
    QString      EE_name[20];
    EA_ROW       EA[20];             /* +37920 */
    QString      EA_name[20];
    BA_ROW       BA[20];             /* +38960 */
    QString      BA_name[20];
    TH_ROW       TH[20];             /* +40000 */
    QString      TH_name[20];
    E_TH_ROW     E_TH[20];           /* +41040 */
    QString      E_TH_name[20];
    TB_ROW       TB[20];             /* +41920 */
    QString      TB_name[20];
    CT_ROW       CT[20];             /* +43760 */
    QString      CT_name[20];
    SH_ROW       SH[20];             /* +44960 */
    QString      SH_name[20];
    E_SH_ROW     E_SH[20];           /* +46000 */
    QString      E_SH_name[20];
    GAN_ROW      GAN[20];            /* +46880 */
    QString      GAN_name[20];
    E_GAN_ROW    E_GAN[20];          /* +47920 */
    QString      E_GAN_name[20];
    int          sub_i4[1000];       /* +48800 */
    int          sub_i8[1000];       /* +52800 */
};

/* myallbl / myallcx: the program variables and programs (VLE's allbl and
 * allcx, notes 16, with the same layouts). In VLM they are plain structs:
 * the kernel unit's static initialiser constructs the QString members
 * inline, with no allbl/allcx constructor. */
struct bl {                    /* 68 B */
    int     i0;
    int     i4;
    int     i8;
    int     i12;
    int     i16;
    int     i20;
    int     i24;
    int     i28;
    int     i32;
    int     i36;
    QString s40;
    QString s44;
    QString s48;
    QString name;              /* +52 */
    QString text;              /* +56 */
    QString value;             /* +60 */
    QString s64;
};
struct allbl {
    /* VLE's allbl::clear; in VLM it is inline (VLMCanvasView::initGlobalVar
     * has the loop in its body and no call). */
    void clear()
    {
        for (int i = 0; i < 10000; i++) {
            b[i].name = "";
            b[i].value = "0";
            b[i].s64 = "0";
            b[i].text = "";
            b[i].i16 = 0;
            b[i].i20 = 0;
            b[i].i24 = 0;
            b[i].i28 = 0;
            b[i].i32 = 0;
            b[i].i36 = 0;
            b[i].s40 = "";
            b[i].s44 = "";
            b[i].s48 = "";
        }
        b[0].name = "t";
        b[0].text = QObject::tr("\xca\xb1\xbc\xe4\xb1\xe4\xc1\xbf");  /* GBK "时间变量" */
        num = 1;
    }
    /* VLE's allbl::nametoindex, inline in VLM (the callers copy the name
     * and have the loop in their bodies): the variable's index, or -1. */
    int nametoindex(QString name)
    {
        for (int i = 0; i < num; i++) {
            if (b[i].name == "")
                return -1;
            if (b[i].name == name)
                return i;
        }
        return -1;
    }

    /* VLE's allbl::deletebl, inline in VLM (VLMVariantWnd::procDelClicked). */
    void deletebl(int i)
    {
        if (i != -1) {
            for (int j = i; j < 9999; j++)
                b[j] = b[j + 1];
            num--;
        }
    }

    int num;
#ifdef NOAH_HOST_PORT
    VlSafeArray<bl, 10000> b;
#else
    bl  b[10000];
#endif
};
struct cx {                    /* 2016 B */
    int     n;
    int     i4;
    int     i8;
    int     i12;
    QString line[500];
};
struct allcx {
    /* VLE's allcx::deletecx, inline in VLM (VLMCanvasView::deleteObject) */
    void deletecx(int i)
    {
        for (int j = i; j < num - 1; j++)
            c[j] = c[j + 1];
        num--;
    }
    int num;
    cx  c[110];
};

#if defined(__mips__)
typedef char vlm_rec_size_check[
    (sizeof(S_OBJ) == 488 && sizeof(DING_ZI) == 32 && sizeof(HUA_LUN) == 40 &&
     sizeof(DU_LIANG) == 88 && sizeof(ZHU_SHI_S) == 56 && sizeof(GU_DING_DIAN) == 112 &&
     sizeof(FUN_GRAPH) == 328 && sizeof(S_OBJ_FORCE) == 2064 && sizeof(ZHU_SHI) == 56 && sizeof(GRAPH_SET) == 72 &&
     sizeof(SH_DING) == 1864 && sizeof(E_SH_HUA_LUN) == 120 && sizeof(SUB_STRUCT) == 144 &&
     sizeof(OPERATE) == 1744 && sizeof(PROTECT) == 56800 && sizeof(bl) == 68 &&
     sizeof(allbl) == 0xa6044 && sizeof(cx) == 2016 && sizeof(allcx) == 0x36244) ? 1 : -1];
#endif

#endif /* VLMRECORDS_H */
