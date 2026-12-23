/*
 * ebook.cpp: the state of textread.cpp and vntplay.cpp.
 */
#include <string.h>
#include <qlist.h>
#include "ctrl.h"

NM_LONG EB_Construct()
{
    T_EBookEnv *env = 0;

    env = (T_EBookEnv *)NM_GetEBookEnvPtr();
    if (!env)
        return CTRL_FAIL;
    memset(env, 0, sizeof(T_EBookEnv));
    return CTRL_SUCCESS;
}

NM_LONG EB_Destruct()
{
    T_EBookEnv *env = 0;

    env = (T_EBookEnv *)NM_GetEBookEnvPtr();
    if (!env)
        return CTRL_FAIL;
    RT_DestroyTextRead(&env->text);
    VP_DestroyVntPlay(&env->vnt);
    memset(env, 0, sizeof(T_EBookEnv));
    return CTRL_SUCCESS;
}

NM_LONG EB_OnMsg(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    RT_OnMsg(hwnd, message, wParam, lParam);
    VP_OnMsg(hwnd, message, wParam, lParam);
    return CTRL_SUCCESS;
}

T_EBookEnv *EB_GetEnvPtr()
{
    return (T_EBookEnv *)NM_GetEBookEnvPtr();
}

NM_DWORD EB_GetEnvSize()
{
    return sizeof(T_EBookEnv);
}
