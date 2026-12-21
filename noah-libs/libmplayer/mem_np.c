/*
 * Noah NP1501 vendor layer of libmplayer.so (reconstruction): memory helpers.
 *
 * RE: in the vendor binary these sit in their own object, linked before
 * mplayer.o: the code right after the crt code, reclaim_mem_hight alone at the
 * start of .data, the /proc/meminfo strings at the start of .rodata, and one
 * more "GCC: (GNU) 4.1.2" in .comment (453 objects).  The file name is not
 * known.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int reclaim_mem_hight = 16384;

/* free memory in KB from the second line of /proc/meminfo (2.4 format) */
unsigned int get_free_mem(void)
{
    FILE *fp;
    unsigned long total, used, mfree, shared, buffers, cached;
    char line[80];
    unsigned int ret = 0;
    fp = fopen("/proc/meminfo", "r");
    if (fp) {
        fgets(line, sizeof(line), fp);
        fscanf(fp, "Mem: %lu %lu %lu %lu %lu %lu", &total, &used, &mfree,
               &shared, &buffers, &cached);
        fclose(fp);
        ret = mfree >> 10;
    }
    return ret;
}

/* RE: defined after get_free_mem: gcc 4.1 then emits it first, as in the vendor binary */
/* touch up to reclaim_mem_hight KB of heap so the kernel reclaims page cache */
int reclaim_mem(int kb)
{
    int n = reclaim_mem_hight;
    void *p;
    if (kb < reclaim_mem_hight)
        n = kb;
    p = malloc(n << 10);
    if (!p)
        return 0;
    memset(p, 1, n << 10);
    free(p);
    return n;
}
