#ifndef DMSHOSTINT_H
#define DMSHOSTINT_H

/* dmsInt(d): the cast (int)d for numbers that need not fit into an int or can be NaN. MIPS gives 0x7fffffff for all
 * of them, x86 0x80000000. For positions, steps and numbers from formulas, files or the user.
 * dmsPix(d): the same for places and sizes that are drawn. Qt needs minutes for places next to the end of int, so off
 * MIPS it ends at 4 million pixels. */

#ifdef __mips__
#define dmsInt(d) ((int)(d))
#define dmsPix(d) ((int)(d))
#else
#define DMS_PIX_MAX 4000000

static __inline__ int dmsInt(double d)
{
    return d > -2147483649.0 && d < 2147483648.0 ? (int)d : 0x7fffffff;
}

static __inline__ int dmsPix(double d)
{
    int n = dmsInt(d);
    return n > DMS_PIX_MAX ? DMS_PIX_MAX : n < -DMS_PIX_MAX ? -DMS_PIX_MAX : n;
}
#endif

#endif
