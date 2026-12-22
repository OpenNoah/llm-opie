/*
 * txtview.h: the C API of libTxtView, the vendor's text reader (TVViewWnd), as the apps
 * use it. The library ships without a header; the names are the library's, parameter
 * names ours. Every function opens a modal window over getParentWidget() (the active
 * window, else the focus widget, else the main widget) and returns when it is closed.
 *
 * Users in the vendor firmware: HandBookcase (TV_OpenFileInSSL, TV_SetOption),
 * ChineseSearch and WikipediaSearch (TV_SetOption).
 *
 * The library's other exports (TV_OpenFile, NK2_TV_OpenLocalFile,
 * NK2_TV_OpenGeneralBookmark) have no users and are declared in txtviewfile.h, not
 * here: gcc 4.1's code for an app function can depend on how many declarations precede
 * it, and with any of them declared here HandBookcase's hbresult.o changes (notes 21,
 * "Declaration-count effect"). Keep this header to these two declarations.
 */
#ifndef TXTVIEW_H
#define TXTVIEW_H

#ifdef __cplusplus
extern "C" {
#endif

/* Shows text (GBK, NUL-terminated) in the reader. bookmark: the bookmark list's name
   (file name of the list under $OPIEDIR/Settings); id: the item within it (the search
   apps pass "offset,size"); both are cut to 255 bytes. title: the caption; pos: the start
   position (byte offset into text); keyword: highlighted, or 0. Returns 0. */
int TV_OpenFileInSSL(const char *bookmark, const char *id, const char *title,
                     const char *text, unsigned long pos, const char *keyword);
/* The reader's options dialog (font size, colour, background). Returns 0 when the dialog
   was accepted (the options may have changed), 2 when it was cancelled. */
int TV_SetOption(void);

#ifdef __cplusplus
}
#endif

#endif
