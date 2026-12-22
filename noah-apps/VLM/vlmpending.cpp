/* vlmpending.cpp -- TEMPORARY placeholders for vendor functions that a new,
 * empty experiment calls but that are not reconstructed yet. Each body is
 * empty; the vendor's is not. On an empty model the vendor's loops run zero
 * times, so the canvas comes up the same, but nothing else is expected to
 * work. Every entry is removed when the real function is written in its
 * own unit (the address is the vendor's). This file is not part of the
 * vendor's layout and goes away when it is empty. */

#include "vlmdraw.h"
#include "vlmkernel.h"

/* vlmdraw.cpp */
void Draw_obj_v(int) {}             /* @0x5c38dc 27768 B */
void Draw_objs() {}                 /* @0x5cba48 */
void Draw_obj() {}                  /* @0x5d0d4c 10464 B */
void Draw_CT() {}                   /* @0x5d5e1c */
void Draw_TB() {}                   /* @0x5d67dc */
void Draw_E_GAN(int) {}             /* @0x5d72e4 */
void Draw_GAN(int) {}               /* @0x5d78ec */
void Draw_E_SH(int) {}              /* @0x5d85a8 */
void Draw_SH(int) {}                /* @0x5d8d14 */
void Draw_E_TH(int) {}              /* @0x5d9c6c */
void Draw_TH(int) {}                /* @0x5da7a8 */
void Draw_BA() {}                   /* @0x5db958 */
void Draw_EA() {}                   /* @0x5ddf54 */
void Draw_E() {}                    /* @0x5df010 */
void Draw_M() {}                    /* @0x5dfc8c */
void Draw_Z() {}                    /* @0x5e0a34 */
void Draw_hua_lun() {}              /* @0x5e1d24 */
void Draw_ding_zi() {}              /* @0x5e26b8 */
void Draw_gdd_v(int) {}             /* @0x5e3394 */
void Draw_zhu_shi_s() {}            /* @0x5e4618 */
void Draw_du_lianxian(int) {}       /* @0x5e4e98 */
void jisuan_du_liang() {}           /* @0x5e6450 44012 B */
void Draw_gu_ding_dian() {}         /* @0x5f65f8 */
void Draw_zhu_shi(int) {}           /* @0x5f728c */
void Draw_du_liang(int) {}          /* @0x5f7d0c */
void write_bl_back() {}             /* @0x5f8a8c 21392 B */

/* the program interpreter */
int runcx(int) { return 0; }        /* @0x618900 */

/* vlmkernel.cpp */
void jisuan_sheng_ding_c(int, int) {}   /* @0x6360ac */
void deal_mukuai_positoin(int, int) {}  /* @0x636784 */
void deal_mukuai_sudu(int, int) {}      /* @0x6375e4 */
void kernel() {}                        /* @0x64e628 */

/* vlmcanvasview.cpp: the slots the moc table and the vtable name */
#include "vlmcanvasview.h"
void VLMCanvasView::procLongPress() {}                      /* @0x5a57d0 */
void VLMCanvasView::procObjectAttribute() {}                /* @0x592640 */
void VLMCanvasView::procTiming() {}                         /* @0x5974e0 */
void VLMCanvasView::mouseDoubleClickEvent(QMouseEvent*) {}  /* @0x5830d8 */
void VLMCanvasView::mouseMoveEvent(QMouseEvent*) {}         /* @0x595888 */
void VLMCanvasView::mouseReleaseEvent(QMouseEvent*) {}      /* @0x5bda7c */
void VLMCanvasView::mousePressEvent(QMouseEvent*) {}        /* @0x5bddb0 */
