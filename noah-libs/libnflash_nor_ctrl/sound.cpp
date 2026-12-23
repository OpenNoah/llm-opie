/*
 * sound.cpp: sound, video with subtitles, and recording.
 */
#include <qobject.h>
#include <qstring.h>
#include <qtextcodec.h>
#include <string.h>
#include <unistd.h>
#include "norctrl.h"

static NM_LONG PlaySound(unsigned char type, unsigned short id, unsigned char background, NM_LONG repeat,
                         NM_LONG single, FILE *fp, NM_LONG offset, NM_DWORD len);
static NM_LONG PlayMedia(NM_DWORD type, NM_DWORD id, NM_DWORD repeat, NM_DWORD left, NM_DWORD top, NM_DWORD right,
                         NM_DWORD bottom, NM_DWORD, NM_DWORD large, NM_DWORD color, NM_DWORD bkColor);
static NM_LONG PlayMIDI(NM_DWORD type, NM_DWORD id, NM_DWORD background, NM_DWORD repeat);

/* ---- video ---- */

typedef struct Subtitle {
    NM_LONG id;
    NM_DWORD start;
    NM_DWORD end;
    char *text;
    NM_LONG len;
    struct Subtitle *next;
} Subtitle;

static Subtitle *findSubtitle(Subtitle *list, NM_DWORD pos);
static Subtitle *readSubtitles(FILE *fp, NM_DWORD offset, NM_DWORD len);
static void freeSubtitles(Subtitle *list);

/* ---- the players ---- */

/* ---- subtitles ---- */

static NM_LONG copyText(char *to, const char *data, NM_DWORD pos, NM_DWORD len);

/* ---- MIDI: not made ---- */

static NM_LONG PlayMIDI(NM_DWORD type, NM_DWORD id, NM_DWORD background, NM_DWORD repeat)
{
    return NOR_SUCCESS;
}

NM_LONG NM_PlaySound(unsigned char *para)
{
    unsigned char type = 0;
    unsigned short id = 0;
    unsigned char background = 0;
    NM_LONG repeat = 0;

    if (!para)
        return NOR_FAIL;
    type = para[0];
    id = NM_GETWORD(para + 1);
    background = para[3];
    repeat = para[4];
    if (type == 2)
        type = NOR_SOUND_MP3;
    else if (type == 7)
        type = NOR_SOUND_WAV;
    else
        return NOR_BAD_DATA;
    return PlaySound(type, id, background, repeat, 0, 0, 0, 0);
}

/* Plays a sound; in the background, or till its end or the user's wish. single: not if
 * there is a sound in the background already. With fp 0 it is the resource id. */
static NM_LONG PlaySound(unsigned char type, unsigned short id, unsigned char background, NM_LONG repeat,
                         NM_LONG single, FILE *fp, NM_LONG offset, NM_DWORD len)
{
    NM_LONG status = 0, resume = 0;
    FILE *soundFile = 0;
    NM_DWORD soundOffset = 0;
    NM_DWORD soundLen = 0;
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    if (!env)
        return NOR_FAIL;
    if (fp) {
        soundFile = fp;
        soundOffset = offset;
        soundLen = len;
    } else {
        status = NM_GetResourcePtr(NM_RES_5, id, &soundFile, (NM_LONG *)&soundOffset, &soundLen);
        if (!soundLen)
            return NOR_BAD_DATA;
    }
    if (env->bgSound->playing == 1) {
        if (background == 1 && single == 1)
            return NOR_BAD_DATA;
        PrivateStopSound(env->bgSound);
        resume = 1;
    }
    if (!background) {
        T_MSG msg;

        memset(env->sound, 0, sizeof(Sound_Info_Tag));
        env->sound->type = type;
        env->sound->repeat = repeat;
        env->sound->played = 0;
        env->sound->fp = soundFile;
        env->sound->mp3 = NM_GetMp3IntHandle();
        env->sound->offset = soundOffset;
        env->sound->len = soundLen;
        env->sound->playing = 1;
        env->sound->reserved = 0;
        env->sound->start = NM_time(0);
        status = PrivatePlaySound(env->sound);
        if (status) {
            if (resume)
                PrivatePlaySound(env->bgSound);
            return NOR_BAD_DATA;
        }
        env->busy = 1;
        env->paintAlways = 1;
        while (1) {
            if (PrivateIsSoundOver(env->sound) != 0) {
                PrivateStopSound(env->sound);
                if (env->sound->repeat) {
                    env->sound->played++;
                    if (env->sound->played < env->sound->repeat)
                        PrivatePlaySound(env->sound);
                    else
                        break;
                } else {
                    PrivatePlaySound(env->sound);
                }
            }
            NM_OnMsg_GDICtrl(0, 0, 0, 0);
            if (NM_GetMessage(&msg) == 0) {
                NM_OnMsg_SoundCtrl(msg.hwnd, msg.message, msg.wParam, msg.lParam);
                if (msg.message == NM_MSG_COMMAND && (short)msg.wParam == NM_CMD_PREV_TAG) {
                    NM_DWORD addr = NM_GetPreTag();
                    if (addr != (NM_DWORD)-1) {
                        NM_SetCurCmdAddr(addr);
                        break;
                    }
                } else if (msg.message == NM_MSG_COMMAND && (short)msg.wParam == NM_CMD_NEXT_TAG) {
                    NM_DWORD addr = NM_GetNextTag();
                    if (addr != (NM_DWORD)-1) {
                        NM_SetCurCmdAddr(addr);
                        break;
                    }
                } else if (msg.message == NM_MSG_COMMAND &&
                           ((short)msg.wParam == 1008 || (short)msg.wParam == NM_CMD_STOP)) {
                    break;
                } else if (msg.message == NM_MSG_KEYDOWN && msg.wParam == 142) {
                    break;
                }
            } else {
                usleep(150);
            }
        }
        env->paintAlways = 0;
        env->busy = 0;
        PrivateStopSound(env->sound);
        memset(env->sound, 0, sizeof(Sound_Info_Tag));
        if (resume)
            PrivatePlaySound(env->bgSound);
    } else {
        memset(env->bgSound, 0, sizeof(Sound_Info_Tag));
        env->bgSound->type = type;
        env->bgSound->repeat = repeat;
        env->sound->played = 0;             /* vendor: meant bgSound, which is 0 already */
        env->bgSound->fp = soundFile;
        env->bgSound->mp3 = NM_GetMp3IntHandle();
        env->bgSound->offset = soundOffset;
        env->bgSound->len = soundLen;
        env->bgSound->playing = 1;
        env->bgSound->reserved = 0;
        env->bgSound->start = NM_time(0);
        status = PrivatePlaySound(env->bgSound);
        if (status) {
            if (resume)
                PrivatePlaySound(env->bgSound);
            return NOR_BAD_DATA;
        }
        env->ctrl = NOR_CTRL_RUN;
    }
    return NOR_SUCCESS;
}

NM_LONG NM_RecordSound(unsigned char *para)
{
    NM_DWORD n = 0;
    NorCtrlData_info_Tag *env = 0;

    if (!para)
        return NOR_FAIL;
    n = NM_GETWORD(para);
    if (n > 5)
        return NOR_BAD_DATA;
    env = NM_NOR_ENV();
    if (!env)
        return NOR_FAIL;
    memset(env->sound, 0, sizeof(Sound_Info_Tag));
    env->sound->type = NOR_SOUND_RECORD;
    sprintf(env->sound->file, "/tmp/record_%d.wav", n);
    NM_DeleteFile(env->sound->file);
    if (PrivatePlaySound(env->sound) == 0) {
        T_MSG msg = { 0, 0, 0, 0 };
        char text[64] = { 0 };
        NM_LONG width = 0;

        memset(text, 0, sizeof(text));
        qstrcpy(text, QTextCodec::codecForName("gbk")->fromUnicode(QObject::tr("recording,stop by NO key")));
        NM_GetTextWidth(env->memDC, (unsigned char *)text, strlen(text), &width, 0);
        env->busy = 1;
        env->paintAlways = 1;
        memset(&msg, 0, sizeof(msg));
        msg.message = NM_MSG_KEYDOWN;       /* vendor: what for? it is overwritten */
        msg.wParam = 142;
        env->recording = 1;
        env->draw.on = 1;
        NM_SetRect(&env->draw.rc, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
        while (env->recording) {
            PrivateClearHDC(env, env->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H, env->bkColor, env->bkColor);
            NM_TextOut(env->memDC, (NM_DWORD)(NM_SCREEN_W - width) / 2, 100, text);
            RealizePaint(env);
            if (NM_PeekAndGetMsg(&msg) == 0) {
                PrivateStopSound(env->sound);
                env->recording = 0;
                break;
            }
            NM_NeplayerProcess();
            NM_CTRL_PROCESS(env, break)
        }
        env->draw.on = 0;
        env->busy = 0;
        env->paintAlways = 0;
        memset(env->sound, 0, sizeof(Sound_Info_Tag));
    }
    return NOR_SUCCESS;
}

NM_LONG NM_ReplayRecord(unsigned char *para)
{
    NM_DWORD n = 0;
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    if (!env)
        return NOR_FAIL;
    if (!para)
        return NOR_FAIL;
    n = NM_GETWORD(para);
    if (n > 5)
        return NOR_BAD_DATA;
    memset(env->bgSound, 0, sizeof(Sound_Info_Tag));
    env->bgSound->type = NOR_SOUND_REPLAY;
    sprintf(env->bgSound->file, "/tmp/record_%d.wav", n);
    env->bgSound->repeat = 1;
    env->sound->played = 0;                 /* vendor: as in PlaySound() */
    env->bgSound->mp3 = NM_GetMp3IntHandle();
    env->bgSound->offset = 0;
    env->bgSound->playing = 1;
    env->bgSound->reserved = 0;
    env->bgSound->start = NM_time(0);
    if (PrivatePlaySound(env->bgSound) != 0)
        return NOR_BAD_DATA;
    env->ctrl = NOR_CTRL_RUN;
    return NOR_SUCCESS;
}

/* A video is followed by its subtitles: 4 bytes length of the video, low byte first, the
 * video, the subtitles. bkColor 0: white. */
static NM_LONG PlayMedia(NM_DWORD type, NM_DWORD id, NM_DWORD repeat, NM_DWORD left, NM_DWORD top, NM_DWORD right,
                         NM_DWORD bottom, NM_DWORD, NM_DWORD large, NM_DWORD color, NM_DWORD bkColor)
{
    NM_LONG status = 0;
    FILE *fp = 0;
    NM_DWORD offset = 0;
    NM_DWORD videoLen = 0, textOffset = 0, len = 0;
    Subtitle *list = 0, *cur = 0;
    NM_RECT rc = { 0 };
    rc.left = left;
    rc.top = top;
    rc.right = right;
    rc.bottom = bottom;
    NM_RECT textRect = { 0 };
    textRect.right = NM_SCREEN_W;
    textRect.bottom = NM_SCREEN_H;
    textRect.top = bottom;
    NM_LONG subtitles = type == 3 ? 1 : 0;
    QRgb textColor = 0, bk = 0;
    NorCtrlData_info_Tag *env = NM_NOR_ENV();
    QPainter *dc = 0;
    unsigned char symbols = 0;
    unsigned short row = 0;
    NM_DWORD fit = 0;
    unsigned short done = 0, y = 0;
    NM_LONG used = 0, count = 0;
    NM_LONG *widths = 0;
    unsigned char rowH = 0;
    T_MSG msg;

    if (NM_IsBgSoundIdle() == 0)
        PrivateStopSound(env->bgSound);
    status = NM_GetResourcePtr(NM_RES_5, id, &fp, (NM_LONG *)&offset, &len);
    if (!fp)
        return NOR_BAD_DATA;
    if ((!large ? 16 : 20) + bottom > NM_SCREEN_H)
        subtitles = 0;
    if (subtitles) {
        unsigned char b[8] = { 0 };

        NM_FileSeek(fp, offset, SEEK_SET);
        if (NM_FileRead(b, 1, 4, fp) != 4)
            return NOR_BAD_DATA;
        videoLen = b[3];
        videoLen = videoLen << 8 | b[2];
        videoLen = videoLen << 8 | b[1];
        videoLen = videoLen << 8 | b[0];
        offset += 4;
        len -= 4;
        len -= videoLen;
        textOffset = offset + videoLen;
        list = readSubtitles(fp, textOffset, len);
        cur = list;
        if (!list)
            subtitles = 0;
        dc = NM_CreateCompatibleDCEx(env->dc, textRect.right - textRect.left, textRect.bottom - textRect.top);
        if (!dc)
            return NOR_NO_DC;
        widths = (NM_LONG *)NM_Malloc(1024);
        if (!widths) {
            NM_DeleteCompatibleDC(dc);
            return NOR_NO_MEMORY;
        }
        NM_SelectFont(dc, !large ? env->font16 : env->font20);
        rowH = !large ? 16 : 20;
        if (!bkColor) {
            NM_SetBrushColor(dc, 0xffffff);
        } else {
            NM_LONG index = bkColor - 1;
            bk = NM_GetColorByIndex(index);
            NM_SetBrushColor(dc, NM_RGB(dc, bk));
        }
        textColor = NM_GetColorByIndex(color);
        NM_SetTextColor(dc, NM_RGB(dc, textColor));
    } else {
        videoLen = len;
    }
    memset(env->sound, 0, sizeof(Sound_Info_Tag));
    env->sound->type = NOR_SOUND_3GP;
    env->sound->repeat = repeat;
    env->sound->played = 0;
    env->sound->rect = &rc;
    env->sound->fp = fp;
    env->sound->offset = offset;
    env->sound->len = videoLen;
    env->sound->playing = 1;
    env->sound->start = 0;
    if (PrivatePlaySound(env->sound) == 0) {
        NM_LONG shown = 0;
        NM_DWORD pos = 0;
        NM_LONG clear = 1;

        env->busy = 1;
        while (1) {
            if (PrivateIsSoundOver(env->sound) != 0) {
                PrivateStopSound(env->sound);
                env->sound->played++;
                if (env->sound->played >= env->sound->repeat)
                    break;
                if (PrivatePlaySound(env->sound))
                    break;
                shown = 0;
            }
            if (subtitles) {
                pos = Get3GPPosition();
                if (cur) {
                    if (pos >= cur->start && pos < cur->end)
                        ;
                    else
                        cur = findSubtitle(list, pos);
                } else {
                    cur = findSubtitle(list, pos);
                }
                if (cur) {
                    if (cur->id != shown) {
                        clear = 1;
                        shown = cur->id;
                        NM_FillBox(dc, 0, 0, textRect.right - textRect.left, textRect.bottom - textRect.top);
                        y = 0;
                        done = 0;
                        for (row = 0; done < cur->len; row++) {
                            count = 0;
                            TX_TypeSet(dc, textRect.right - textRect.left, (unsigned char *)cur->text + done,
                                       cur->len - done, (NM_LONG *)&fit, &used, &count, widths, &symbols);
                            NM_RowTextOut(dc, (textRect.right - textRect.left - used + 1) >> 1, y + 1,
                                          (unsigned char *)cur->text + done, fit, (NM_BOOL)symbols);
                            done += fit;
                            y += rowH;
                            if (y > textRect.bottom - textRect.top)
                                break;
                        }
                        NM_StretchBlt(dc, 0, 0, 0, 0, env->dc, textRect.left, textRect.top, 0, 0, 0);
                    }
                } else if (clear) {
                    clear = 0;
                    NM_FillBox(dc, 0, 0, textRect.right - textRect.left, textRect.bottom - textRect.top);
                    NM_StretchBlt(dc, 0, 0, 0, 0, env->dc, textRect.left, textRect.top, 0, 0, 0);
                }
            }
            if (NM_GetMessage(&msg) == 0)
                NM_OnMsg_SoundCtrl(msg.hwnd, msg.message, msg.wParam, msg.lParam);
            else
                usleep(1500);
            NM_OnMsg_GDICtrl(0, 0, 0, 0);
        }
        env->busy = 0;
    }
    memset(env->sound, 0, sizeof(Sound_Info_Tag));
    if (subtitles) {
        if (list)
            freeSubtitles(list);
        if (widths)
            NM_Free(widths);
        if (dc)
            NM_DeleteCompatibleDC(dc);
    }
    return NOR_SUCCESS;
}

NM_LONG PrivatePlaySound(Sound_Info_Tag *s)
{
    NM_LONG status = NOR_BAD_DATA;
    unsigned char key = 0;

    if (!s)
        return NOR_FAIL;
    key = s->offset ? NM_GetXORCode() : 0;
    switch (s->type) {
    case NOR_SOUND_MP3:
        if (InitMp3() != 0) {
            if (PlayMp3File(NM_GetFileName(), s->offset, s->len, key) == 0)
                status = NOR_SUCCESS;
            else
                DestroyMp3();
        }
        break;
    case NOR_SOUND_WAV:
        if (InitPlayWAV() == 0) {
            if (PlayMp3File(NM_GetFileName(), s->offset, s->len, key) == 0)     /* vendor: the MP3 player */
                status = NOR_SUCCESS;
            else
                DestroyPlayWAV();
        }
        break;
    case NOR_SOUND_3GP:
        if (Init3GPMedia((void (*)(int, int, char *))NM_GetWindow()) != 0) {
            if (Play3GPMediaFile(NM_GetFileName(), s->offset, s->len, s->rect, key) == 0) {
                NM_SendMessage(NM_GetWindow(), 1017, 1, 0);
                status = NOR_SUCCESS;
            }
        }
#ifdef NOAH_HOST_PORT
        else
            noahUnsupported();          /* built without FFmpeg */
#endif
        break;
    case NOR_SOUND_RECORD:
        if (InitRecordWAV() == 0) {
            if (RecordWAVFile(s->file) == 0)
                status = NOR_SUCCESS;
            else
                DestroyRecordWAV();
        }
        break;
    case NOR_SOUND_REPLAY:
#ifdef NOAH_HOST_PORT
        if (InitPlayWAV() == 0 && PlayWAVFile(s->file) == 0)
            status = NOR_SUCCESS;
#else
        if (InitPlayWAV() == 0)
            PlayWAVFile(s->file);           /* vendor: and the result is a failure */
#endif
        break;
    default:
        status = NOR_BAD_DATA;
        break;
    }
    NM_InitVolume(s->type);
    return status;
}

extern "C" NM_LONG NM_OnMsg_SoundCtrl(QWidget *, NM_LONG message, NM_WPARAM wParam, NM_LPARAM)
{
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    if (!env)
        return NOR_FAIL;
    switch (message) {
    case NM_MSG_KEYDOWN: {
        NM_LONG key = wParam;
        if (key == 142)
            PrivateStopSound(env->sound);
        break;
    }
    case NM_MSG_COMMAND: {
        NM_LONG cmd = (short)wParam;
        switch (cmd) {
        case NM_CMD_CONTINUE:
            PrivateContinueSound(env->sound);
            NM_SetEngineStatus(NM_ENGINE_PLAYING);
            break;
        case NM_CMD_PAUSE:
            PrivatePauseSound(env->sound);
            NM_SetEngineStatus(NM_ENGINE_PAUSED);
            break;
        case NM_CMD_REPLAY_TAG:
            break;
        case NM_CMD_PREV_TAG:
            PrivateQuickBackword(env->sound);
            break;
        case NM_CMD_NEXT_TAG:
            PrivateQuickForword(env->sound);
            break;
        case 1008:
        case NM_CMD_STOP:
            PrivateStopSound(env->sound);
            break;
        }
        break;
    }
    }
    return NOR_SUCCESS;
}

NM_LONG PrivateQuickForword(Sound_Info_Tag *s)
{
    NM_LONG status = 0;

    if (!s)
        return NOR_FAIL;
    switch (s->type) {
    case NOR_SOUND_3GP:
        QuickForword3GP();
        break;
    default:
        return PrivateStopSound(s);
    }
    return status;
}

NM_LONG PrivateQuickBackword(Sound_Info_Tag *s)
{
    NM_LONG status = 0;

    if (!s)
        return NOR_FAIL;
    switch (s->type) {
    case NOR_SOUND_3GP:
        QuickBackword3GP();
        break;
    default:
        return PrivateStopSound(s);
    }
    return status;
}

NM_LONG NM_StopBgSound()
{
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    if (!env)
        return NOR_FAIL;
    if (env->bgSound) {
        env->bgSound->playing = 0;
        PrivateStopSound(env->bgSound);
        memset(env->bgSound, 0, sizeof(Sound_Info_Tag));
    }
    return NOR_SUCCESS;
}

NM_LONG PrivateStopSound(Sound_Info_Tag *s)
{
    NM_LONG status = 0;

    if (!s)
        return NOR_FAIL;
    NM_TerminataVolume();
    switch (s->type) {
    case NOR_SOUND_MP3:
        StopMp3();
        DestroyMp3();
        break;
    case NOR_SOUND_WAV:
        StopPlayWAV();
        DestroyPlayWAV();
        break;
    case NOR_SOUND_3GP:
        status = Stop3GPMedia();
        NM_SendMessage(NM_GetWindow(), 1018, 0, 0);
        break;
    case NOR_SOUND_RECORD:
        DestroyRecordWAV();
        break;
    case NOR_SOUND_REPLAY:
        DestroyPlayWAV();
        break;
    default:
        status = NOR_BAD_DATA;
        break;
    }
    return status;
}

NM_LONG PrivatePauseSound(Sound_Info_Tag *s)
{
    NM_LONG status = 0;

    if (!s)
        return NOR_FAIL;
    switch (s->type) {
    case NOR_SOUND_MP3:
        PauseMp3Play();
        break;
    case NOR_SOUND_WAV:
        PausePlayWAV();
        break;
    case NOR_SOUND_3GP:
        Pause3GPMedia();
        break;
    case NOR_SOUND_RECORD:
        PauseRecordWAV();
        break;
    default:
        status = NOR_BAD_DATA;
        break;
    }
    return status;
}

NM_LONG PrivateContinueSound(Sound_Info_Tag *s)
{
    NM_LONG status = 0;

    if (!s)
        return NOR_FAIL;
    switch (s->type) {
    case NOR_SOUND_MP3:
        ContinueMp3Play();
        break;
    case NOR_SOUND_WAV:
        ContinuePlayWAV();
        break;
    case NOR_SOUND_3GP:
        Continue3GPMediaPlay();
        break;
    case NOR_SOUND_RECORD:
        ContinueRecordWAV();
        break;
    default:
        status = NOR_BAD_DATA;
        break;
    }
    return status;
}

NM_DWORD PrivateIsSoundOver(Sound_Info_Tag *s)
{
    if (!s)
        return 1;
    switch (s->type) {
    case NOR_SOUND_MP3:
        return IsMp3OnIdle();
    case NOR_SOUND_WAV:
        return IsPlayWAVOnIdle();
    case NOR_SOUND_3GP:
        return Is3GPOnIdle();
    case NOR_SOUND_RECORD:
        return 1;
    case NOR_SOUND_REPLAY:
        return IsPlayWAVOnIdle();
    }
    return 1;
}

/* type 3 a video, 4 a Flash movie */
NM_LONG NM_PlayMedia(unsigned char *para)
{
    unsigned char type = 0;
    unsigned short id = 0;
    unsigned char repeat = 0;
    unsigned short left = 0, top = 0, right = 0, bottom = 0;
    unsigned char reserved = 0;
    NM_DWORD large = 0, color = 0, bkColor = 0;

    if (!para)
        return NOR_FAIL;
    type = para[0];
    id = NM_GETWORD(para + 1);
    repeat = para[3];
    left = NM_GETHLWORD(para + 4);
    top = NM_GETHLWORD(para + 6);
    right = NM_GETHLWORD(para + 8);
    bottom = NM_GETHLWORD(para + 10);
    reserved = para[12];
    large = para[13];
    color = para[14];
    bkColor = para[15];
    if (type == 4)
        return playFlash(type, id, repeat, left, top, right, bottom, reserved, large, color, bkColor);
    return PlayMedia(type, id, repeat, left, top, right, bottom, reserved, large, color, bkColor);
}

/* Each: start and end, 4 bytes, and a text with 0 at its end; the list ends with 8 bytes ff. */
static Subtitle *readSubtitles(FILE *fp, NM_DWORD offset, NM_DWORD len)
{
    NM_LONG i = 0, count = 0;
    NM_DWORD pos = 0;
    NM_LONG end = 0;
    char buf[384] = { 0 };
    Subtitle *head = 0, *tail = 0, *p = 0;
    char *data = (char *)NM_Malloc(len);

    if (!data)
        return 0;
    NM_FileSeek(fp, offset, SEEK_SET);
    memset(data, 0, len);
    if (NM_FileRead(data, len, 1, fp) != len) {
        NM_Free(data);
        return 0;
    }
    while (pos < len) {
        memset(buf, 0, sizeof(buf));
        end = 1;
        for (i = 0; i < 8; i++) {
            buf[i] = data[pos];
            if (buf[i] != -1)
                end = 0;
            pos++;
        }
        if (end)
            break;
        p = (Subtitle *)NM_Malloc(sizeof(Subtitle));
        if (!p) {
            NM_Free(data);
            return head;
        }
        memset(p, 0, sizeof(Subtitle));
        p->next = 0;
        if (!head) {
            head = p;
            tail = p;
        } else {
            tail->next = p;
            tail = p;
        }
        count++;
        tail->id = count;
        tail->start = NM_Get4ByteToDWord((unsigned char *)buf);
        tail->end = NM_Get4ByteToDWord((unsigned char *)buf + 4);
        memset(buf, 0, sizeof(buf));
        if ((i = copyText(buf, data, pos, len)) == 0)
            break;
        pos = i + pos + 1;
        tail->len = i;
        tail->text = (char *)NM_Malloc(i + 1);
        if (!tail->text) {
            NM_Free(data);
            return head;
        }
        memset(tail->text, 0, i + 1);
        strcpy(tail->text, buf);
    }
    NM_Free(data);
    return head;
}

static void freeSubtitles(Subtitle *list)
{
    Subtitle *p = list, *next = list;

    while (next) {
        next = p->next;
        NM_SAFE_FREE(p->text);
        NM_SAFE_FREE(p);
        p = next;
    }
}

NM_LONG NM_PlayMIDI(unsigned char *para)
{
    NM_DWORD type = 0, id = 0, background = 0, repeat = 0;

    if (!para)
        return NOR_FAIL;
    type = para[0];
    id = NM_GETWORD(para + 1);
    background = para[3];
    repeat = para[4];
    return PlayMIDI(type, id, background, repeat);
}

/* The text at pos and its length, 0 at the end of the data. vendor: to has 384 bytes, unchecked */
static NM_LONG copyText(char *to, const char *data, NM_DWORD pos, NM_DWORD len)
{
    char c = 0;
    NM_DWORD n = 0;

    while (1) {
        c = data[pos];
        pos++;
        if (!c)
            break;
        if (pos > len - 1) {
            n = 0;
            break;
        }
#ifndef __mips__
        if (n >= 383) {         /* too long: the end of the texts */
            n = 0;
            break;
        }
#endif
        to[n] = c;
        n++;
    }
    return n;
}

static Subtitle *findSubtitle(Subtitle *list, NM_DWORD pos)
{
    Subtitle *p = list;

    while (p) {
        if (pos >= p->start && pos < p->end)
            break;
        p = p->next;
    }
    return p;
}
