/* libprecise.so: search of single questions in the question packs. The vendor's header is not known. */
#ifndef PRECISE_H
#define PRECISE_H

long GetDiskFreeSize(const char *path);

/* type 2: body is the text of the question; 3: "isbn page number". Fills offsets (in the file) and sizes with at most
 * max questions, encrypted (tqcrypt.h); returns their number. *error is set only for an error, 10001: no pack,
 * 10002: no index, 10006: wrong type. */
long EASKSearchFirstQuestion(char *file, const char *body, long type, long *offsets, long *sizes, long max,
    long *error);

#endif
