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
void s_obj_TB_CT_position(int) {}  /* @0x5ca554 (needs VLMPositionSetWnd) */
void Draw_obj_v(int) {}             /* @0x5c38dc 27768 B */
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
void Draw_du_lianxian(int) {}       /* @0x5e4e98 */
void jisuan_du_liang() {}           /* @0x5e6450 44012 B */
void Draw_gu_ding_dian() {}         /* @0x5f65f8 */
void Draw_du_liang(int) {}          /* @0x5f7d0c */
double text_obj_bl(QString) { return 0; }  /* @0x5f475c 4684 B */
void write_bl_back() {}             /* @0x5f8a8c 21392 B */
void draw_flash(VLMPainter*) {}     /* @0x5ffac8 37432 B: the strobe images and vectors */

/* the program window (vendor unit 0x4720b0) */
#include "vlmprogramwnd.h"
int VLMProgramWnd::error(int, int, QWidget*) { return 0; }  /* @0x473eb8 */

/* the VLMFlashData unit (@0x503954 initUI) */
QString g_strFlashData;             /* 0x6de690 */
/* vlmrealtimedata.cpp: the window is not shown yet */
#include "vlmrealtimedata.h"
void VLMRealTimeData::showWindow(QWidget*) {}               /* @0x614a20 */

/* vlmcanvasview.cpp: the slots the moc table and the vtable name */
#include "vlmcanvasview.h"
void VLMCanvasView::procObjectAttribute() {}                /* @0x592640 */
