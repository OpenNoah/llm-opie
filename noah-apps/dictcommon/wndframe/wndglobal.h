/*
 * wndglobal.h: what the window sources of eedic and abbrevdic share: the
 * window ids of the window controller and the font family.
 *
 * This directory (wndframe) is the framework of the two apps. Its objects are
 * the same code in both vendor binaries, so the vendor compiled the same
 * sources; the windows themselves differ and are in each app's directory.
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
