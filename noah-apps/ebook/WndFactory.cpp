/*
 * WndFactory.cpp: WndFactory (see WndFactory.h).
 *
 * Reconstructed from the vendor binary.
 */
#include "WndFactory.h"
#include "BookmarkManageWnd.h"
#include "FileSelectWnd.h"
#include "FontSettingWnd.h"
#include "InputBookmarkNameWnd.h"
#include "ReadModeSettingWnd.h"
#include "ReadOperationWnd.h"
#include "SpeedSettingWnd.h"

/* All are hidden, but the first one */
AbstractWnd *WndFactory::CreateWnd(E_WndFlag flag)
{
    AbstractWnd *w = 0;

    switch (flag) {
    case WND_FILESELECT:
        w = new FileSelectWnd(0);
        return w;
    case WND_READ:
        w = new ReadOperationWnd(0);
        break;
    case WND_BOOKMARKNAME:
        w = new InputBookmarkNameWnd(0, TRUE);
        break;
    case WND_BOOKMARK:
        w = new BookmarkManageWnd(0);
        break;
    case WND_FONT:
        w = new FontSettingWnd(0);
        break;
    case WND_SPEED:
        w = new SpeedSettingWnd(0);
        break;
    case WND_READMODE:
        w = new ReadModeSettingWnd(0);
        break;
    default:
        return w;
    }
    w->hide();
    return w;
}
