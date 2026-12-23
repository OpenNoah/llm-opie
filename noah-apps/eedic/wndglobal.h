/*
 * wndglobal.h: what every window source of eedic shares: the window ids of
 * the window controller and the font family.
 *
 * Reconstructed from the vendor binary; names are ours except T_WndFlag.
 */
#ifndef WNDGLOBAL_H
#define WNDGLOBAL_H

#include <qstring.h>

enum T_WndFlag {
    WND_FOLLOWLIST = 0,         /* NM_WND_FollowList: the word list */
    WND_DETAIL = 1,             /* NM_WND_EE_Detail: an entry */
    WND_MAINENTRY = 2,          /* NM_WND_MainEntry: the start window */
    WND_VERSION = 3,            /* NM_WND_Version: the introduction */
    WND_NUM = 4                 /* also: no active window yet */
};

/* One copy per object (vendor); only the entry window uses it. */
static QString g_fontFamily("noah");

#endif
