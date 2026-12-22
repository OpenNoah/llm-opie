/* vlmrealtimedata.cpp -- VLMRealTimeData (vendor unit @0x60eb10..0x615000;
 * static initialiser @0x60fd2c). Partial: the window pointer and the two
 * static functions the canvas uses. The unit's other statics (the NK2
 * picture directory at 0x6deb34, the unit names 米/秒, 度 ... from
 * 0x6deb38) come with the rest of the unit. */

#include "vlmrealtimedata.h"
#include "vlmkernel.h"     /* DATA_OUT */

VLMRealTimeData* VLMRealTimeData::s_pWindow;

void VLMRealTimeData::hideWindow()
{
    if (s_pWindow)
        s_pWindow->hide();
}

void VLMRealTimeData::destroyWindow()
{
    if (s_pWindow) {
        delete s_pWindow;
        s_pWindow = 0;
    }
}

/* (@0x60fce0) Refreshes the window's values, when an object is selected
 * for output and the window exists. */
void VLMRealTimeData::updateWindow()
{
    if (DATA_OUT >= 0 && s_pWindow)
        s_pWindow->updateData();
}
