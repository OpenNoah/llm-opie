/*
 * memory.c: memory of libOSAL (see osal.h).
 */
#include <stdlib.h>

#include "osal.h"

void *NM_Malloc(NM_U32 size)
{
    return malloc(size);
}

NM_U32 NM_Free(void *p)
{
    free(p);
    return NM_OK;
}
