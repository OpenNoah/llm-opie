/*
 * aitts.c: the AiTTS instance: a thread owns the engine instance and handles one
 * message at a time (AiTTS_SendMessage hands a message over and waits for its result);
 * while the engine runs, its callbacks poll for Pause/Resume/Cancel messages.
 */
#include <stdio.h>
#include <string.h>
#include "aitts.h"

#define AITTS_LOG "/opt/QtPalmtop/Settings/Aisound5_CBLogISNULL.log"
#define AITTS_KEY "54dcf54ac44144308c1a2443f13a89c1"   /* passed to ivTTS_CreateG */

static FILE *s_logFile;

int AiTTS_cbfLog(void *param, const void *data, unsigned int size)
{
    return 0;
}

int AiTTS_TestMessage(AiTTS *h)
{
    if (!h->msgPending)
        return 0;
    return h->cancelled == 0;
}

ivStatus AiTTS_SetResult(AiTTS *h, unsigned short result)
{
    if (!h)
        return 0xffff;
    h->result = result;
    iTTS_SemPost(h->semRet);
    iTTS_SemWait(h->semRetOk);
    return 0;
}

int AiTTS_SynthStart(AiTTS *h)
{
    unsigned int ret;

    if (!h || !iTTS_AudioOpen(h->audio, h->user, &g_tAudioFmt)) {
        AiTTS_SetResult(h, 0xffff);
        return 0xffff;
    }
    h->state = AITTS_SPEAKING;
    AiTTS_SetResult(h, 0);
    ret = h->cbParamChange ? h->cbParamChange(h->user, 0xff, AITTS_SPEAKING) : 0;
    if (!h->cancelled && !ret) {
        ivTTS_Run(h->tts);
        ret = ivTTS_Exit(h->tts);
    }
    if (!h->cancelled && !ret) {
        h->waiting = 1;
        iTTS_AudioWait(h->audio);
    }
    iTTS_AudioClose(h->audio);
    h->waiting = 0;
    h->state = AITTS_IDLE;
    if (h->cbParamChange)
        ret = h->cbParamChange(h->user, 0xff, AITTS_IDLE);
    if (h->cancelled) {
        AiTTS_SetResult(h, 0);
        h->cancelled = 0;
    }
    return ret;
}

AiTTSMsg *AiTTS_GetMessage(AiTTS *h)
{
    if (!h)
        return 0;
    iTTS_SemWait(h->semFull);
    return &h->msg;
}

ivStatus AiTTS_SendMessage(AiTTS *h, AiTTSMsg *msg)
{
    unsigned short result;

    if (!h || !msg)
        return 0xffff;
    iTTS_SemWait(h->semFree);
    memcpy(&h->msg, msg, sizeof(AiTTSMsg));
    h->msgPending = 1;
    iTTS_SemPost(h->semFull);
    iTTS_SemWait(h->semRet);
    msg->value = h->msg.value;
    h->msgPending = 0;
    result = h->result;
    iTTS_SemPost(h->semRetOk);
    iTTS_SemPost(h->semFree);
    return result;
}

int AiTTS_cbfReadRes(void *param, void *buf, unsigned int offset, unsigned int size)
{
    if (!param || !size)
        return 0;
    memcpy(buf, (char *)param + offset, size);
    return -1;
}

ivStatus ivTTS_GetAttrs(ivHTTS tts, ivAttr *attrs, unsigned int count)
{
    unsigned int i;
    ivStatus r, ret = 0;

    for (i = 0; i < count; i++) {
        r = ivTTS_GetParam(tts, attrs[i].id, &attrs[i].value);
        attrs[i].result = r;
        if (r)
            ret = 0x8003;
    }
    return ret;
}

ivStatus AiTTS_DoGeneralMessage(AiTTS *h, AiTTSMsg *msg)
{
    unsigned short ret;

    if (!h || !msg)
        return 0xffff;
    switch (msg->type) {
    case AITTS_MSG_GETATTR:
        switch (msg->arg1) {
        case IVTTS_ATTR_PARAMCH_CB:
            msg->value = (unsigned int)h->cbParamChange;
            ret = 0;
            break;
        case 0xff:
            msg->value = h->state;
            ret = 0;
            break;
        case IVTTS_ATTR_TEXT_BUFFER:
        case IVTTS_ATTR_TEXT_SIZE:
            ret = 0x8006;
            break;
        case IVTTS_ATTR_INPUT_CB:
            msg->value = (unsigned int)h->cbInput;
            ret = 0;
            break;
        case IVTTS_ATTR_PROGRESS_CB:
            msg->value = (unsigned int)h->cbProgress;
            ret = 0;
            break;
        case IVTTS_ATTR_OUTPUT_CB:
            msg->value = (unsigned int)h->cbOutput;
            ret = 0;
            break;
        default:
            ret = ivTTS_GetParam(h->tts, msg->arg1, &msg->value);
            break;
        }
        break;
    case AITTS_MSG_SETATTR:
        switch (msg->arg1) {
        case IVTTS_ATTR_PARAMCH_CB:
            h->cbParamChange = (ivCBParamChange)msg->arg2;
            ret = 0;
            break;
        case 0xff:
        case IVTTS_ATTR_TEXT_BUFFER:
        case IVTTS_ATTR_TEXT_SIZE:
            ret = 0x8006;
            break;
        case IVTTS_ATTR_INPUT_CB:
            h->cbInput = (ivCBInput)msg->arg2;
            ret = 0;
            break;
        case IVTTS_ATTR_PROGRESS_CB:
            h->cbProgress = (ivCBProgress)msg->arg2;
            ret = 0;
            break;
        case IVTTS_ATTR_OUTPUT_CB:
            h->cbOutput = (ivCBOutput)msg->arg2;
            ret = 0;
            break;
        default:
            ret = ivTTS_SetParam(h->tts, msg->arg1, msg->arg2);
            break;
        }
        break;
    case AITTS_MSG_GETSTATE:
        msg->value = h->state;
        AiTTS_SetResult(h, 0);
        return 0;
    default:
        AiTTS_SetResult(h, 0x8005);
        return 0;
    }
    AiTTS_SetResult(h, ret);
    return 0;
}

ivStatus ivTTS_SetAttrs(ivHTTS tts, ivAttr *attrs, unsigned int count)
{
    unsigned int i;
    ivStatus r, ret = 0;

    for (i = 0; i < count; i++) {
        r = ivTTS_SetParam(tts, attrs[i].id, attrs[i].value);
        attrs[i].result = r;
        if (r)
            ret = 0x8003;
    }
    return ret;
}

void AiTTS_Thread(AiTTS *h)
{
    ivAttr attrs[24];
    AiTTSMsg *msg;

    if (!h)
        return;
    attrs[0].id = IVTTS_ATTR_OUTPUT_CB;
    attrs[0].value = (unsigned int)AiTTS_cbfOutput;
    attrs[1].id = IVTTS_ATTR_PROGRESS_CB;
    attrs[1].value = (unsigned int)AiTTS_cbfProgress;
    attrs[2].id = IVTTS_ATTR_PARAMCH_CB;
    attrs[2].value = (unsigned int)AiTTS_cbfAttrch;
    attrs[3].id = IVTTS_ATTR_CODEPAGE;
    attrs[3].value = 936;
    attrs[4].id = IVTTS_ATTR_LANGUAGE;
    attrs[4].value = 1;
    attrs[5].id = IVTTS_ATTR_TEXT_MARK;
    attrs[5].value = 1;
    attrs[6].id = IVTTS_ATTR_STYLE;
    attrs[6].value = 1;
    attrs[7].id = IVTTS_ATTR_VOLUME;
    attrs[7].value = 0;
    attrs[8].id = IVTTS_ATTR_EFFECT;
    attrs[8].value = 0;
    if (ivTTS_CreateG(&h->tts, h->heap, AITTS_HEAP_SIZE, h, &h->res, 1, &h->log,
                      AITTS_KEY) == 0) {
        ivTTS_SetAttrs(h->tts, attrs, 9);
        h->result = 0;
        iTTS_SemPost(h->semRet);
        iTTS_SemWait(h->semRetOk);
        iTTS_SemPost(h->semFree);
        while ((msg = AiTTS_GetMessage(h))) {
            switch (msg->type) {
            case AITTS_MSG_SYNTHBLOCK:
                attrs[0].id = IVTTS_ATTR_INPUT_MODE;
                attrs[0].value = 0;
                attrs[1].id = IVTTS_ATTR_TEXT_BUFFER;
                attrs[1].value = msg->arg1;
                attrs[2].id = IVTTS_ATTR_TEXT_SIZE;
                attrs[2].value = msg->arg2;
                if (ivTTS_SetAttrs(h->tts, attrs, 3))
                    AiTTS_SetResult(h, 0xffff);
                else
                    AiTTS_SynthStart(h);
                break;
            case AITTS_MSG_SYNTHSTREAM:
                attrs[0].id = IVTTS_ATTR_INPUT_MODE;
                attrs[0].value = 1;
                attrs[1].id = IVTTS_ATTR_INPUT_CB;
                attrs[1].value = (unsigned int)AiTTS_cbfInput;
                h->cbInput = (ivCBInput)msg->arg1;
                if (ivTTS_SetAttrs(h->tts, attrs, 2))
                    AiTTS_SetResult(h, 0xffff);
                else
                    AiTTS_SynthStart(h);
                break;
            /* Not valid while idle. Vendor quirk (layout): one call per case. */
            case AITTS_MSG_PAUSE:
                AiTTS_SetResult(h, 0x8005);
                break;
            case AITTS_MSG_RESUME:
                AiTTS_SetResult(h, 0x8005);
                break;
            case AITTS_MSG_CANCEL:
                AiTTS_SetResult(h, 0x8005);
                break;
            case AITTS_MSG_DICT:
                AiTTS_SetResult(h, 0x8005);
                break;
            case AITTS_MSG_QUIT:
                h->quit = 1;
                break;
            default:
                AiTTS_DoGeneralMessage(h, msg);
                break;
            }
            if (h->quit)
                break;
        }
        ivTTS_Destroy(h->tts);
        if (s_logFile) {
            fclose(s_logFile);
            s_logFile = 0;
        }
    }
    /* Vendor quirk: when ivTTS_CreateG fails nothing posts the result, and
       AiTTS_Create waits for it forever. */
    if (h->quit) {
        h->result = 0;
        iTTS_SemPost(h->semRet);
    }
}

/* Handles a message that arrived while the engine runs (called from its callbacks). */
int AiTTS_DoMessage(AiTTS *h)
{
    AiTTSMsg *msg;

    if (!AiTTS_TestMessage(h) || h->cancelled)
        return 0;
    msg = AiTTS_GetMessage(h);
    if (!msg)
        return 0xffff;
    switch (msg->type) {
    case AITTS_MSG_RESUME:
        AiTTS_SetResult(h, 0);
        return 0;
    case AITTS_MSG_CANCEL:
        /* Vendor quirk (layout): the cancel code is written out at both places. */
        ivTTS_Exit(h->tts);
        if (iTTS_AudioStop(h->audio)) {
            h->cancelled = 1;
            return 0;
        }
        AiTTS_SetResult(h, 0xffff);
        return 0xffff;
    case AITTS_MSG_PAUSE:
        break;
    default:
        return AiTTS_DoGeneralMessage(h, msg);
    }
    if (!iTTS_AudioPause(h->audio, msg))
        goto fail;
    h->state = AITTS_PAUSED;
    /* Vendor quirk: passes the instance, not the user pointer as AiTTS_SynthStart. */
    if (h->cbParamChange && h->cbParamChange(h, 0xff, AITTS_PAUSED))
        goto fail;
    AiTTS_SetResult(h, 0);
    while ((msg = AiTTS_GetMessage(h))) {
        if (msg->type == AITTS_MSG_RESUME) {
            if (!iTTS_AudioResume(h->audio, msg))
                goto fail;
            h->state = AITTS_SPEAKING;
            if (h->cbParamChange && h->cbParamChange(h, 0xff, AITTS_SPEAKING))
                goto fail;
            AiTTS_SetResult(h, 0);
            return 0;
        }
        if (msg->type == AITTS_MSG_CANCEL) {
            ivTTS_Exit(h->tts);
            if (iTTS_AudioStop(h->audio)) {
                h->cancelled = 1;
                return 0;
            }
            AiTTS_SetResult(h, 0xffff);
            return 0xffff;
        }
        if (msg->type == AITTS_MSG_PAUSE)
            AiTTS_SetResult(h, 0);
        else if (AiTTS_DoGeneralMessage(h, msg))
            return 0xffff;
    }
    return 0xffff;
fail:
    AiTTS_SetResult(h, 0xffff);
    return 0xffff;
}

int AiTTS_cbfInput(AiTTS *h, void *buf, unsigned int *size)
{
    int r;

    if (!h || !h->cbInput)
        return 0xffff;
    r = AiTTS_DoMessage(h);
    if (r)
        return r;
    r = h->cbInput(h->user, buf, size);
    if (r)
        return r;
    return *size == 0;
}

int AiTTS_cbfProgress(AiTTS *h, unsigned int pos, unsigned int len)
{
    unsigned int r;

    if (!h)
        return 0xffff;
    r = AiTTS_DoMessage(h);
    if (!r && !h->cancelled) {
        if (h->cbProgress)
            return h->cbProgress(h->user, pos, len);
        return 0;
    }
    return r;
}

int AiTTS_cbfAttrch(AiTTS *h, unsigned int id, unsigned int value)
{
    unsigned int r;

    if (!h)
        return 0xffff;
    r = AiTTS_DoMessage(h);
    if (!r && !h->cancelled) {
        if (h->cbParamChange)
            return h->cbParamChange(h->user, id, value);
        return 0;
    }
    return r;
}

int AiTTS_cbfOutput(AiTTS *h, unsigned short code, const void *pcm, unsigned int size)
{
    unsigned int r;
    int n;
    const char *p;

    if (!h)
        return 0xffff;
    r = AiTTS_DoMessage(h);
    if (!r && !h->cancelled) {
        /* Vendor quirk: passes the instance, not the user pointer. */
        if (h->cbOutput)
            return h->cbOutput(h, code, pcm, size);
        p = pcm;
        while (size) {
            n = iTTS_AudioWrite(h->audio, p, size);
            if (n < 0)
                return 0xffff;
            p += n;
            size -= n;
        }
        return 0;
    }
    return r;
}

ivStatus AiTTS_GetAttr(AiTTSHandle handle, unsigned int id, unsigned int *value)
{
    AiTTS *h = (AiTTS *)handle;
    AiTTSMsg msg;
    unsigned short r;

    if (!h)
        return 0xffff;
    msg.type = AITTS_MSG_GETATTR;
    msg.arg3 = 0;
    msg.value = 0;
    msg.arg1 = id;
    msg.arg2 = (unsigned int)value;
    r = AiTTS_SendMessage(h, &msg);
    if (!r)
        *value = msg.value;
    return r;
}

ivStatus AiTTS_GetAttrs(AiTTSHandle handle, ivAttr *attrs, unsigned int count)
{
    AiTTS *h = (AiTTS *)handle;
    unsigned int i;
    ivStatus r, ret = 0;

    for (i = 0; i < count; i++) {
        r = AiTTS_GetAttr((AiTTSHandle)h, attrs[i].id, &attrs[i].value);
        attrs[i].result = r;
        if (r)
            ret = 0x8003;
    }
    return ret;
}

ivStatus AiTTS_SetAttr(AiTTSHandle handle, unsigned int id, unsigned int value)
{
    AiTTS *h = (AiTTS *)handle;
    AiTTSMsg msg;

    if (!h)
        return 0xffff;
    msg.type = AITTS_MSG_SETATTR;
    msg.arg1 = id;
    msg.arg2 = value;
    msg.arg3 = 0;
    msg.value = 0;
    return AiTTS_SendMessage(h, &msg);
}

ivStatus AiTTS_SetAttrs(AiTTSHandle handle, ivAttr *attrs, unsigned int count)
{
    AiTTS *h = (AiTTS *)handle;
    unsigned int i;
    ivStatus r, ret = 0;

    for (i = 0; i < count; i++) {
        r = AiTTS_SetAttr((AiTTSHandle)h, attrs[i].id, attrs[i].value);
        attrs[i].result = r;
        if (r)
            ret = 0x8003;
    }
    return ret;
}

ivStatus AiTTS_Cancel(AiTTSHandle handle)
{
    AiTTS *h = (AiTTS *)handle;
    AiTTSMsg msg;

    if (!h)
        return 0xffff;
    /* Vendor quirk: memset here, field stores elsewhere (the call changes gcc's
       branch prediction and so the layout). */
    memset(&msg, 0, sizeof(msg));
    msg.type = AITTS_MSG_CANCEL;
    if (h->waiting)
        iTTS_AudioStop(h->audio);
    return AiTTS_SendMessage(h, &msg);
}

#define DICT_MESSAGE(cmd, a1, a2) \
    AiTTSMsg msg; \
 \
    if (!h) \
        return 0xffff; \
    AiTTS_Cancel((AiTTSHandle)h); \
    msg.type = AITTS_MSG_DICT; \
    msg.arg1 = cmd; \
    msg.arg2 = a1; \
    msg.arg3 = a2; \
    msg.value = 0; \
    return AiTTS_SendMessage(h, &msg)

ivStatus AiTTS_UnloadPrompt(AiTTSHandle handle)
{
    AiTTS *h = (AiTTS *)handle;
    DICT_MESSAGE(0x6a, 0, 0);
}

ivStatus AiTTS_LoadPrompt(AiTTSHandle handle, void *prompt, unsigned int size)
{
    AiTTS *h = (AiTTS *)handle;
    DICT_MESSAGE(0x69, (unsigned int)prompt, size);
}

ivStatus AiTTS_UnloadBinUserDict(AiTTSHandle handle)
{
    AiTTS *h = (AiTTS *)handle;
    DICT_MESSAGE(0x68, 0, 0);
}

ivStatus AiTTS_LoadBinUserDict(AiTTSHandle handle, void *dict)
{
    AiTTS *h = (AiTTS *)handle;
    DICT_MESSAGE(0x67, (unsigned int)dict, 0);
}

ivStatus AiTTS_UnloadTextUserDict(AiTTSHandle handle)
{
    AiTTS *h = (AiTTS *)handle;
    DICT_MESSAGE(0x66, 0, 0);
}

ivStatus AiTTS_LoadTextUserDict(AiTTSHandle handle, void *dict)
{
    AiTTS *h = (AiTTS *)handle;
    DICT_MESSAGE(0x65, (unsigned int)dict, 0);
}

#define SIMPLE_MESSAGE(t) \
    AiTTSMsg msg; \
 \
    if (!h) \
        return 0xffff; \
    msg.type = t; \
    msg.arg1 = 0; \
    msg.arg2 = 0; \
    msg.arg3 = 0; \
    msg.value = 0; \
    return AiTTS_SendMessage(h, &msg)

ivStatus AiTTS_Resume(AiTTSHandle handle)
{
    AiTTS *h = (AiTTS *)handle;
    SIMPLE_MESSAGE(AITTS_MSG_RESUME);
}

ivStatus AiTTS_Pause(AiTTSHandle handle)
{
    AiTTS *h = (AiTTS *)handle;
    SIMPLE_MESSAGE(AITTS_MSG_PAUSE);
}

int AiTTS_GetState(AiTTSHandle handle)
{
    AiTTS *h = (AiTTS *)handle;
    AiTTSMsg msg;

    if (h) {
        msg.type = AITTS_MSG_GETSTATE;
        msg.arg1 = 0;
        msg.arg2 = 0;
        msg.arg3 = 0;
        msg.value = 0;
        if (AiTTS_SendMessage(h, &msg) == 0)
            return msg.value;
    }
    return 0xffff;
}

ivStatus AiTTS_SynthStream(AiTTSHandle handle, ivCBInput input)
{
    AiTTS *h = (AiTTS *)handle;
    AiTTSMsg msg;

    if (!h || !input)
        return 0xffff;
    AiTTS_Cancel((AiTTSHandle)h);
    msg.type = AITTS_MSG_SYNTHSTREAM;
    msg.arg1 = (unsigned int)input;
    msg.arg2 = 0;
    msg.arg3 = 0;
    msg.value = 0;
    return AiTTS_SendMessage(h, &msg);
}

/* Sets the parameter-change callback (attribute 0). */
ivStatus AiTTS_SetUserParam(AiTTSHandle handle, unsigned int value)
{
    AiTTS *h = (AiTTS *)handle;
    AiTTSMsg msg;

    if (!h)
        return 0xffff;
    msg.type = AITTS_MSG_SETATTR;
    msg.arg3 = 0;
    msg.value = 0;
    msg.arg1 = 0;
    msg.arg2 = value;
    return AiTTS_SendMessage(h, &msg);
}

/* Speaks text. Up to 4096 bytes are tagged first (tagMode 1: InsertTag, else
   InsertTagAdd) with the engine's current role, volume, speed and pitch. */
ivStatus AiTTS_SynthBlock(AiTTSHandle handle, const char *text, unsigned int size, int tagMode)
{
    AiTTS *h = (AiTTS *)handle;
    AiTTSMsg msg;
    unsigned int volume, speed, pitch, role;
    int (*tag)(const char *, char *, int, int, int, int, int);

    if (!h)
        return 0xffff;
    if (!text)
        return 0xffff;
    if (!size)
        return 0xffff;
    AiTTS_Cancel((AiTTSHandle)h);
    msg.arg1 = 0;
    msg.arg2 = 0;
    msg.arg3 = 0;
    msg.value = 0;
    msg.type = AITTS_MSG_SYNTHBLOCK;
    if (size <= AITTS_TEXT_SIZE) {
        volume = 0;
        speed = 0;
        pitch = 0;
        role = 0;
        ivTTS_GetParam(h->tts, IVTTS_ATTR_ROLE, &role);
        ivTTS_GetParam(h->tts, IVTTS_ATTR_VOLUME, &volume);
        ivTTS_GetParam(h->tts, IVTTS_ATTR_SPEED, &speed);
        ivTTS_GetParam(h->tts, IVTTS_ATTR_PITCH, &pitch);
        /* Vendor quirk: the values are cut to short in place. */
        volume = (short)volume;
        pitch = (short)pitch;
        speed = (short)speed;
        memset(h->text + size, 0, AITTS_TEXT_SIZE - size);
        tag = tagMode == 1 ? InsertTag : InsertTagAdd;
        size = tag(text, h->text, AITTS_TEXT_SIZE, volume, speed, pitch, role);
        memset(h->text + size, 0, AITTS_TEXT_SIZE - size);
        msg.arg1 = (unsigned int)h->text;
    } else {
        msg.arg1 = (unsigned int)text;
    }
    msg.arg2 = size;
    return AiTTS_SendMessage(h, &msg);
}

ivStatus AiTTS_Release(AiTTSHandle handle)
{
    AiTTS *h = (AiTTS *)handle;
    AiTTSMsg msg;

    if (!h)
        return 0xffff;
    AiTTS_Cancel((AiTTSHandle)h);
    if (s_logFile) {
        fclose(s_logFile);
        s_logFile = 0;
    }
    /* Vendor quirk: only the type is set. */
    msg.type = AITTS_MSG_QUIT;
    AiTTS_SendMessage(h, &msg);
    if (h->thread)
        iTTS_ThreadRelease(h->thread);
    if (h->semFree)
        iTTS_SemRelease(h->semFree);
    if (h->semFull)
        iTTS_SemRelease(h->semFull);
    if (h->semRet)
        iTTS_SemRelease(h->semRet);
    if (h->semRetOk)
        iTTS_SemRelease(h->semRetOk);
    if (h->audio)
        iTTS_AudioRelease(h->audio);
    memset(h, 0, sizeof(AiTTS));
    iTTS_free(h, sizeof(AiTTS));
    return 0;
}

AiTTSHandle AiTTS_Create(void *user, void *res, unsigned int resSize)
{
    AiTTS *h = iTTS_malloc("AiTTS Heap", sizeof(AiTTS));
    AiTTSMsg msg;

    if (s_logFile)
        fclose(s_logFile);
    s_logFile = fopen(AITTS_LOG, "wb+");
    /* Vendor quirk: h leaks when the log file cannot be opened. */
    if (!h || !s_logFile)
        return 0;
    memset(h, 0, sizeof(AiTTS));
    h->res.read = AiTTS_cbfReadRes;
    h->log.param = s_logFile;
    h->user = user;
    h->resData = res;
    h->res.param = res;
    h->res.size = resSize;
    h->log.write = AiTTS_cbfLog;
    h->semFree = iTTS_SemCreate("AiTTS Msg Empty!", 0);
    h->semFull = iTTS_SemCreate("AiTTS Msg Full!", 0);
    h->semRet = iTTS_SemCreate("AiTTS Msg Ret!", 0);
    h->semRetOk = iTTS_SemCreate("AiTTS Msg RetOk!", 0);
    if (h->semFree && h->semFull && h->semRet && h->semRetOk) {
        h->thread = iTTS_ThreadCreate("AiTTS Thread!", (void *(*)(void *))AiTTS_Thread,
                                      0x1000, 0, h, &h->threadId);
        if (h->thread) {
            iTTS_SemWait(h->semRet);
            iTTS_SemPost(h->semRetOk);
            if (h->result == 0) {
                h->audio = iTTS_AudioCreate(user);
                if (h->audio)
                    return (AiTTSHandle)h;
            }
            msg.type = AITTS_MSG_QUIT;
            AiTTS_SendMessage(h, &msg);
            iTTS_ThreadRelease(h->thread);
        }
    }
    if (h->semFree)
        iTTS_SemRelease(h->semFree);
    if (h->semFull)
        iTTS_SemRelease(h->semFull);
    if (h->semRet)
        iTTS_SemRelease(h->semRet);
    if (h->semRetOk)
        iTTS_SemRelease(h->semRetOk);
    iTTS_free(h, sizeof(AiTTS));
    return 0;
}

const iTTSAudioFmt g_tAudioFmt = { 1, 16, 16000 };
