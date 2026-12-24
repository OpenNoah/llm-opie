/* vledraw.h: the drawing helper of the experiment canvas. */
#ifndef VLEDRAW_H
#define VLEDRAW_H

#include "nk2pub.h"
#include <qobject.h>
#include <qpixmap.h>
#include "vlpainter.h"
struct ZHU_SHI_S;        /* vlcanvasdata.h — one note record */

class VLEDraw : public QObject
{
    Q_OBJECT
public:
    VLEDraw();
    ~VLEDraw();

    void emptyHook();
    void redraw(QPixmap&);
    void redrawFunGraph(QPixmap&);

signals:
    void doing();

private:
    char m_pad36[4];
    VLPainter m_painter;
    char m_reserved[sizeof(void *) == 4 ? 264 - (int)sizeof(VLPainter) : 1];
                           /* +40+S..+303 — the
                              vendor's remaining members. sizeof(VLEDraw) is
                              held at 304 (the VLECanvasView m_timer @+520
                              lock): 36 (QObject) + 4 (pad) + S (painter) +
                              (264−S) (reserved) = 304. That padding only
                              exists for the 32-bit layout: on a 64-bit
                              build the painter alone is larger than 264,
                              nothing reads these bytes, so one byte. */

    void Draw_pic();                    /* @0x55d7d8 (416 B) */
    void Draw_xianquan_and_citie(int);  /* @0x55d510 (712 B) — the type-91 */
    void Draw_qiege_and_jinshugan(int); /* @0x5756c8 (20380 B!) — the type-92 */
    void Draw_two_obj();                /* @0x588a64 (1412 B) */
    void Draw_ddszkg();                 /* @0x5626b0 (1924 B) */
    void Draw_dcjdq();                  /* @0x573f48 (6016 B) */
    void Draw_hdbzq();                  /* @0x572978 (5584 B) */
    void Draw_3_15vbiao();              /* @0x56f5e0 (2404 B) */
    void Draw_06_3abiao();              /* @0x56ec88 (2392 B) */
    void Draw_JLFDJ(int);               /* @0x55f7a4 (12044 B) — the type-93 */
    void Draw_ZLDDJ(int);               /* @0x565dbc (7992 B) — the type-94 */
    void Draw_ZLFDJ(int);               /* @0x562e34 (12168 B) — the type-95 */
    void Draw_zhu_shi_s();              /* @0x56eabc (260 B) */
    void drawDianXian();                /* @0x56848c (7548 B) */
    void Draw_heihezi();                /* @0x55f638 (364 B) */

    /* The per-component renderers (Draw_two_obj's type switch) and their
     * helpers, in vendor address order. */
    void Draw_yinchuxian(int);                  /* @0x55d2f8 — type 83 */
    void Draw_wenduji(int);                     /* @0x55d978 — type 85 */
    void Draw_erjiguan(int);                    /* @0x55dd30 — type 82 */
    void Draw_baoxiansi_sign(int, long);        /* @0x55df58 */
    void Draw_dddzkg_sign(int, bool);           /* @0x55e2d8 */
    void Draw_dddzkg(int);                      /* @0x55e6d8 — type 7 */
    void Draw_wanyongbiao(int);                 /* @0x55e9fc — type 54 */
    void Draw_shuiweiji(int);                   /* @0x567fec — type 84 */
    void DrawWeiAnBiao(int);                    /* @0x56a208 — type 55 */
    void Draw_oumubiao(int);                    /* @0x56b92c — type 53 */
    void Draw_lmdlj(int);                       /* @0x56c138 — type 52 */
    void Draw_dianliubiao(int);                 /* @0x56c8f4 — type 5 */
    void Draw_dianyabiao(int);                  /* @0x56d098 — type 4 */
    void drawZhuShi(ZHU_SHI_S&, bool, int, int);/* @0x56d85c — one note */
    void Draw_diandeng(int);                    /* @0x570ea0 — type 6 */
    void Draw_dianyuan(int);                    /* @0x57a664 — type 2 */
    void Draw_bianzuxiang(int);                 /* @0x57b8d8 — type 14 */
    void Draw_dianzusi(int);                    /* @0x57c4d0 — type 13 */
    void Draw_dianzu(int);                      /* @0x57de50 — type 1 */
    void Draw_9vdianchi(int);                   /* @0x57e918 — type 25 */
    void Draw_xudianchizu(int);                 /* @0x57fb8c — type 24 */
    void Draw_gandianchizu(int);                /* @0x5814fc — type 23 */
    void Draw_xudianchi(int);                   /* @0x582e64 — type 22 */
    void Draw_baoxiansi(int);                   /* @0x5840d8 — type 8 */
    void Draw_dianling(int);                    /* @0x584f74 — type 62 */
    void Draw_xinhaodeng(int);                  /* @0x5862c8 — type 61 */
    void Draw_gandianchi(int);                  /* @0x5877f0 — type 21 */
};

typedef char vle_draw_sizeof_lock[(sizeof(void *) != 4 || (sizeof(VLEDraw) == 304)) ? 1 : -1];

#endif /* VLEDRAW_H */
