/*
 * adapter.c: start and end of libOSAL. neplayer passes nothing in the argument.
 */
#include <stdio.h>

#include "osal.h"

NM_U32 NM_OS_Adapter_Init(void *arg)
{
#ifdef NOAH_HOST_PORT
    noahGuiInit();
#endif
    if (NM_TimerMNG_Init() != NM_OK)
        return NM_ERR_ADAPTER_INIT;
    printf("------------Into NM_OS_Adapter_Init Success!-------------\n");
    return NM_OK;
}

NM_U32 NM_OS_Adapter_Terminate(void *arg)
{
    if (NM_TimerMNG_Terminate() != NM_OK)
        return NM_ERR_ADAPTER_TERMINATE;
#ifdef NOAH_HOST_PORT
    noahGuiEnd();
#endif
    return NM_OK;
}
