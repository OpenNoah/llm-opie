/*
 * wndfactory.cpp: WndFactory (see wndfactory.h).
 *
 * Reconstructed from the vendor binary.
 */
#include "wndfactory.h"
#include "nm_wnd_followlist.h"
#include "nm_wnd_mainentry.h"
#include "nm_wnd_ee_detail.h"
#include "nm_wnd_version.h"

AbstractWnd *WndFactory::CreateWnd(T_WndFlag flag)
{
    switch (flag) {
    case WND_FOLLOWLIST:
        return new NM_WND_FollowList(0, "FollowList", 0);
    case WND_DETAIL:
        return new NM_WND_EE_Detail(0, "WordDetail", Qt::WType_TopLevel | Qt::WStyle_Dialog);
    case WND_MAINENTRY:
        return new NM_WND_MainEntry(0, "Initial", 0);
    case WND_VERSION:
        return new NM_WND_Version(0, "About", 0);
    default:
        break;
    }
    return 0;
}
