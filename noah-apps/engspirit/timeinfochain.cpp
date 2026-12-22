/*
 * timeinfochain.cpp: TimeInfoChain (vendor TU 0x59ddc0..0x59fd80).
 *
 * Vendor quirks kept:
 * - The constructor never closes the file (one FILE leaked per song shown).
 */
#include <stdio.h>
#include <qpe/noahrootfs.h>   /* NOAH_PATH_C: host builds */

#include "timeinfochain.h"

TimeInfoChain::TimeInfoChain(const char *file)
{
    FILE *fp;
    if ((fp = fopen(NOAH_PATH_C( file ), "r")) == NULL) {
        printf("Error Open File %s\n", file);
    } else {
        int h, m, s, ms, value;
        /* Vendor quirk: fp is never closed. */
        while (fscanf(fp, "%d:%d:%d.%d\t%d", &h, &m, &s, &ms, &value) != EOF) {
            TimeInfo info;
            info.time = h * 3600000 + m * 60000 + s * 1000 + ms;
            info.value = value;
            list.push_back(info);
        }
    }
}

TimeInfoChain::~TimeInfoChain()
{
}
