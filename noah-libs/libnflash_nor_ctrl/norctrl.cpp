/*
 * norctrl.cpp: the library's state, made when a movie starts.
 */
#include <dlfcn.h>
#include <string.h>
#include "norctrl.h"

extern "C" NM_LONG ConstructNorCtrl()
{
    NM_LONG i = 0;
    NorCtrlData_info_Tag *env;
    char file[128] = { 0 };

    env = NM_NOR_ENV();
    if (!env)
        return NOR_NO_MEMORY;
    memset(env, 0, sizeof(NorCtrlData_info_Tag));
    env->font16 = 0;
    env->font20 = 0;
    env->sound = (Sound_Info_Tag *)NM_Malloc(sizeof(Sound_Info_Tag));
    if (!env->sound)
        return NOR_NO_MEMORY;
    memset(env->sound, 0, sizeof(Sound_Info_Tag));
    env->bgSound = (Sound_Info_Tag *)NM_Malloc(sizeof(Sound_Info_Tag));
    if (!env->bgSound)
        return NOR_NO_MEMORY;
    memset(env->bgSound, 0, sizeof(Sound_Info_Tag));
    env->recording = 0;
    for (i = 0; i < 5; i++) {
        memset(file, 0, sizeof(file));
        sprintf(file, "/tmp/record_%d.wav", i);
        NM_DeleteFile(file);
    }
    env->dc = NM_GetDC(NM_GetWindow());
    if (!env->dc)
        return NOR_NO_DC;
    env->scroll = 0;
    env->carton = 0;
    env->cacheCount = NOR_CACHE;
    env->draw.on = 0;
    env->bg.on = 0;
    NM_SetRect(&env->paint, 0, 0, 0, 0);
    NM_SetRect(&env->draw.rc, 0, 0, 0, 0);
    env->clearColor = 0xffffff;
    NM_SetRect(&env->bg.rc, 0, 0, 0, 0);
    env->memDC = NM_CreateCompatibleDCEx(env->dc, NM_SCREEN_W, NM_SCREEN_H);
    if (!env->memDC)
        return NOR_NO_DC;
    env->bkColor = 0xffffff;
    NM_SetBrushColor(env->memDC, env->bkColor);
    NM_FillBox(env->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
    env->paintDC = NM_CreateCompatibleDCEx(env->dc, NM_SCREEN_W, NM_SCREEN_H);
    if (!env->paintDC)
        return NOR_NO_DC;
    NM_SetBrushColor(env->paintDC, 0xffffff);
    NM_FillBox(env->paintDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
    env->bgType = 0;
    env->bgType2 = 0;
    env->clipCount = 0;
    env->ctrl = NOR_CTRL_RUN;
    env->busy = 0;
    env->paintAlways = 0;
    env->backup = (BGBackup_Info_Tag *)NM_Malloc(NOR_BACKUPS * sizeof(BGBackup_Info_Tag));
    if (!env->backup)
        return NOR_NO_DC;
    for (i = 0; i < NOR_BACKUPS; i++)
        env->backup[i].dc = 0;
    {
        QFont font = NM_GetCurFont(env->memDC);
        env->font16 = NM_CreateLogFont(0, font.family().ascii(), font.charSet(), 'r', 'r', 'n', 'c', 'n', 'n', 16, 0);
        NM_SelectFont(env->memDC, env->font16);
        env->font20 = NM_CreateLogFont(0, font.family().ascii(), font.charSet(), 'r', 'r', 'n', 'c', 'n', 'n', 20, 0);
    }
    env->bgImage = new QPixmap;
    return NOR_SUCCESS;
}

extern "C" NM_LONG DestructNorCtrl()
{
    NM_LONG i = 0;
    NorCtrlData_info_Tag *env;
    char file[128] = { 0 };

    env = NM_NOR_ENV();
    if (!env)
        return NOR_NO_MEMORY;
    NM_StopBgSound();
    if (env->sound)
        NM_SAFE_FREE(env->sound);
    if (env->bgSound)
        NM_SAFE_FREE(env->bgSound);
    for (i = 0; i < 5; i++) {
        memset(file, 0, sizeof(file));
        sprintf(file, "/tmp/record_%d.wav", i);
        NM_DeleteFile(file);
    }
    env->draw.on = 0;
    env->bg.on = 0;
    NM_SetRect(&env->paint, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
    NM_SetRect(&env->draw.rc, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
    NM_SetRect(&env->bg.rc, 0, 0, 0, 0);
    env->bgType = 0;
    env->bgType2 = 0;
    env->ctrl = NOR_CTRL_RUN;
    env->busy = 0;
    env->paintAlways = 0;
    DeleteBGScrollInfo(env);
    /* vendor: as env->cacheCount only becomes 0 afterwards, this does free the pictures */
    DeleteBGCartonInfo(env);
    env->cacheCount = 0;
    if (env->dc) {
        NM_ReleaseDC(env->dc);
        env->dc = 0;
    }
    if (env->memDC) {
        NM_DeleteCompatibleDC(env->memDC);
        env->memDC = 0;
    }
    if (env->paintDC) {
        NM_DeleteCompatibleDC(env->paintDC);
        env->paintDC = 0;
    }
    if (env->backup) {
        for (i = 0; i < NOR_BACKUPS; i++) {
            if (env->backup[i].dc) {
                NM_DeleteMemDC(env->backup[i].dc);
                env->backup[i].dc = 0;
            }
        }
        NM_SAFE_FREE(env->backup);
    }
    if (env->font16) {
        NM_DestroyLogFont(env->font16);
        env->font16 = 0;
    }
    if (env->font20) {
        NM_DestroyLogFont(env->font20);
        env->font20 = 0;
    }
    delete env->bgImage;
    env->bgImage = 0;
    Destroy3GPMedia();
    if (libImportCasDms) {
        dlclose(libImportCasDms);
        libImportCasDms = 0;
        m_newDMS = 0;
        m_dmsPlay = 0;
        m_newCas = 0;
        m_casPlay = 0;
        m_deleteMath = 0;
    }
    return NOR_SUCCESS;
}

void DeleteBGScrollInfo(NorCtrlData_info_Tag *env)
{
    if (env->scroll) {
        env->bg.on = 0;
        if (env->scroll->dc) {
            NM_DeletePrivateDC(env->scroll->dc);
            env->scroll->dc = 0;
            NM_UnloadBitmap(&env->scroll->bitmap);
        }
        delete env->scroll;
        env->scroll = 0;
    }
}

void DeleteBGCartonInfo(NorCtrlData_info_Tag *env)
{
    if (env->carton) {
        env->bg.on = 0;
        if (env->carton->mem) {
            NM_LONG i = 0;
            for (i = 0; i < env->cacheCount; i++) {
                if (env->carton->mem[i].dc) {
                    NM_DeletePrivateDC(env->carton->mem[i].dc);
                    env->carton->mem[i].dc = 0;
                    NM_UnloadBitmap(&env->carton->mem[i].bitmap);
                }
            }
            delete[] env->carton->mem;
            env->carton->mem = 0;
        }
        if (env->carton->ids) {
            NM_SAFE_FREE(env->carton->ids);
            env->carton->ids = 0;
        }
        NM_SAFE_FREE(env->carton->frames);
        env->carton->frames = 0;
        NM_SAFE_FREE(env->carton);
        env->carton = 0;
    }
}

NM_DWORD NM_time(NM_DWORD *)
{
    return NM_GetTickCount() * 10;
}

extern "C" NM_DWORD NM_GetNorNflashControlEnvSize()
{
    return sizeof(NorCtrlData_info_Tag);
}
