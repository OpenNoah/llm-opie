/* vlmpending.cpp -- TEMPORARY placeholders for vendor functions that a new,
 * empty experiment calls but that are not reconstructed yet. Each body is
 * empty; the vendor's is not. On an empty model the vendor's loops run zero
 * times, so the canvas comes up the same, but nothing else is expected to
 * work. Every entry is removed when the real function is written in its
 * own unit (the address is the vendor's). This file is not part of the
 * vendor's layout and goes away when it is empty. */

#include "vlmdraw.h"
#include "vlmkernel.h"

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
