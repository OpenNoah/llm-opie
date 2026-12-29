/* Ours, for host builds: letters written with the pen or the mouse, in place of the bought-in libchshw.so. */
#ifndef HWRLETTERS_H
#define HWRLETTERS_H

/* points: pairs of two shorts; (-1, 0) ends a stroke, (-1, -1) the letter. The most likely letters, all small, the
   best first, into result (max + 1 bytes); returns their number. Small and capital letters are not told apart. */
int noahRecognizeLetter(const short *points, int count, char *result, int max);

#endif
