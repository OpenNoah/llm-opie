/* vledrawx.cpp — temporary out-of-line stubs for the VLEDraw renderers
 * that are not reconstructed yet (vendor: all in the VLEDraw TU,
 * 0x55D2F8..0x589280). They live in a separate file so that the callers
 * in vledraw.cpp keep their calls: GCC 4.1 deletes calls to empty
 * functions it can see. Each one moves into vledraw.cpp when it is
 * implemented; this file goes away at the end. Notes 16 §89. */
#include "vledraw.h"

void VLEDraw::Draw_wanyongbiao(int) {}   /* @0x55e9fc */
void VLEDraw::DrawWeiAnBiao(int) {}   /* @0x56a208 */
void VLEDraw::drawZhuShi(ZHU_SHI_S&, bool, int, int) {}   /* @0x56d85c */

/* The redraw() callees that are still stubs: */
void VLEDraw::Draw_qiege_and_jinshugan(int) {}   /* @0x5756c8 */
void VLEDraw::Draw_ddszkg() {}   /* @0x5626b0 */
void VLEDraw::Draw_dcjdq() {}   /* @0x573f48 */
void VLEDraw::Draw_hdbzq() {}   /* @0x572978 */
void VLEDraw::Draw_3_15vbiao() {}   /* @0x56f5e0 */
void VLEDraw::Draw_06_3abiao() {}   /* @0x56ec88 */
void VLEDraw::Draw_JLFDJ(int) {}   /* @0x55f7a4 */
void VLEDraw::Draw_ZLDDJ(int) {}   /* @0x565dbc */
void VLEDraw::Draw_ZLFDJ(int) {}   /* @0x562e34 */
void VLEDraw::drawDianXian() {}   /* @0x56848c */
