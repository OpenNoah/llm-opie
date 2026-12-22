/*
 * txtviewfile.h: libTxtView's exports that no firmware app uses: open a file from disk
 * and the general bookmark list. Separate from txtview.h on purpose (see there). Same
 * conventions: modal windows over getParentWidget(), names the library's.
 */
#ifndef TXTVIEWFILE_H
#define TXTVIEWFILE_H

#ifdef __cplusplus
extern "C" {
#endif

/* Opens the file at path in the reader (the file name is the caption). Returns 0. */
int TV_OpenFile(const char *path);
/* Maps the file at path and shows it, bookmarks going to the general bookmark list
   (GeneralBookmarkName) under the file's size and time; keyword highlighted, or 0.
   Shows "read file failed" for 2 s when the file cannot be mapped. */
void NK2_TV_OpenLocalFile(const char *path, const char *keyword);
/* The general bookmark list window. */
void NK2_TV_OpenGeneralBookmark(void);

#ifdef __cplusplus
}
#endif

#endif
