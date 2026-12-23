/*
 * udf.cpp: exercises that the movie puts together: a topic (text, pictures, sound) and
 * questions of one of three kinds.
 */
#include "exam.h"
#include <qcopchannel_qws.h>

#define PIC (in->themePics[env->udf.themeTop + first + i])
#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* the loop of an exercise until env->running is 0 */
#define UDF_LOOP \
    while (1) { \
        if (!env->running) \
            break; \
        EX_PeekAndGetOtherMsg(); \
        CTRL_IF_KEY(msg, CTRL_KEY_OK) \
            EX_EU_KeyOK(); \
        msg.wParam = CTRL_KEY_NO; \
        if (NM_PeekAndGetMsg(&msg) == 0) \
            EX_EU_KeyNO(); \
        if (kind == EX_UDF_CHOICE) { \
            if (env->udf.onTheme == 1) { \
                if (EX_OnMouse(&msg) == 0) { \
                    EX_EU_KeyOK(); \
                    continue; \
                } \
                if (msg.message == NM_MSG_LBUTTONUP && CTRL_X(msg.lParam) >= 271 && CTRL_Y(msg.lParam) >= 221) { \
                    EX_EU_KeyNO(); \
                    continue; \
                } \
            } else if (NM_GetMessage(&msg) == 0 && msg.message == NM_MSG_LBUTTONUP && CTRL_X(msg.lParam) < 40 && \
                       CTRL_Y(msg.lParam) >= 221) { \
                EX_EU_KeyOK(); \
                continue; \
            } \
        } \
        NM_NeplayerProcess(); \
    }

/* where the nth of the texts that follow each other begins */
NM_LONG EX_EU_PasreText(unsigned char *text, NM_LONG n, NM_LONG *start)
{
    NM_LONG pos = 0;
    NM_LONG from = 0;
    NM_LONG i = 0;
    while (1) {
        if (!text[pos]) {
            if (n == i)
                break;
            from = pos;
            from++;
            pos++;
            i++;
            continue;
        }
        pos++;
    }
    *start = from;
    return 0;
}

NM_LONG EX_CreateUdfEdit()
{
    NM_SendMessage(NM_GetWindow(), 1002, 0, 0);
    return 1;
}

NM_LONG EX_DrawExamUDF(unsigned char kind, unsigned char onTheme, NM_LONG topic)
{
    T_ExamEnv *env = 0;
    T_ExamUDFID *in = 0;
    unsigned char theme = 0;
    NM_RECT bottom = { 0 };
    NM_LONG fontH = 0;
    NM_LONG charH = 0;
    EX_ENV
    fontH = NM_GetFontHeight(env->memDC);
    charH = fontH;
    NM_SetRect(&bottom, 0, NM_SCREEN_H - fontH, 319, 240);
    fontH += 2;
    in = env->udfIn;
    EX_CLEAR
    if (!in->topicKind)
        theme = 1;
    else
        theme = onTheme;
    switch (kind) {
    case EX_UDF_CHOICE:
        if (!theme) {
            EX_EU_DrawTopic(topic);
        } else if (theme == 1) {
            EX_EU_DrawTheme(topic);
            if (env->mode != EX_MODE_ANSWER) {
                unsigned char count = env->udfIn->counts[env->udf.cur];
                NM_LONG sel = env->udf.sel;
                EX_DrawSelectText(env->memDC, count, sel);
            } else if (env->mode == EX_MODE_ANSWER) {
                char text[30] = { 0 };
                char letter[5] = { 0 };
                char prompt[30] = { 0 };
                NM_SetTextColor(env->memDC, 0xff0000);
                strcpy(letter, EX_LETTERS[env->udfIn->answers[env->udf.cur]]);
                CTRL_TR(prompt, "correct is:")
                strcpy(text, prompt);
                strcat(text, letter);
                NM_SetTextColor(env->memDC, 0xff0000);
                NM_DrawText(env->memDC, text, strlen(text), &bottom, 12);
            }
        }
        EX_SHOW
        break;
    case EX_UDF_TORF:
        if (!theme) {
            EX_EU_DrawTopic(topic);
        } else if (theme == 1) {
            EX_EU_DrawTheme(topic);
            if (env->mode != EX_MODE_ANSWER) {
                char names[2][30] = { 0 };
                NM_RECT rects[2] = { { 0 }, { 0 } };
                NM_LONG i = 0;
                NM_LONG sel = 0;
                T_UdfState *state = 0;
                state = &env->udf;
                sel = state->torFSel;
                CTRL_TR(names[0], "TRUE")
                CTRL_TR(names[1], "FALSE")
                rects[0].left = state->trueX;
                rects[0].top = state->buttonY;
                rects[0].right = rects[0].left + state->trueW;
                rects[0].bottom = 239;
                rects[1].left = state->falseX;
                rects[1].top = state->buttonY;
                rects[1].right = rects[1].left + state->falseW;
                rects[1].bottom = rects[0].bottom;
                NM_SetBrushColor(env->memDC, 0xffffff);
                NM_SetPenColor(env->memDC, 0);
                NM_SetTextColor(env->memDC, 0);
                NM_SetBkColor(env->memDC, 0xffffff);
                for (i = 0; i < 2; i++) {
                    NM_DrawText(env->memDC, names[i], -1, &rects[i], 12);
                    if (i == sel) {
                        NM_LONG rop = 0;
                        NM_LONG j = 0;
                        rop = NM_SetRasterOperation(env->memDC, 2);
                        NM_SetPenColor(env->memDC, 0xffffff);
                        for (j = rects[i].top + 1; j < rects[i].bottom; j++) {
                            NM_MoveTo(env->memDC, rects[i].left, j);
                            NM_LineTo(env->memDC, rects[i].right, j);
                        }
                        NM_SetPenColor(env->memDC, 0);
                        NM_SetRasterOperation(env->memDC, rop);
                    }
                }
                NM_SetBkColor(env->memDC, 0xffffff);
                NM_SetTextColor(env->memDC, 0);
                {
                    char text[48] = { 0 };
                    NM_LONG selectW = 0;
                    NM_RECT rc = { 0 };
                    NM_LONG fontH = 0;
                    NM_LONG charH = 0;
                    fontH = EX_ROW;
                    charH = fontH - 2;
                    selectW = state->selectW;
                    CTRL_TR(text, "please select")
                    NM_MoveTo(env->memDC, selectW + 1, NM_SCREEN_H - fontH);
                    NM_LineTo(env->memDC, selectW + 1, 240);
                    NM_SetRect(&rc, 1, NM_SCREEN_H - charH, selectW, 240);
                    NM_DrawText(env->memDC, text, -1, &rc, 12);
                }
            } else if (env->mode == EX_MODE_ANSWER) {
                char text[30] = { 0 };
                char answer[10] = { 0 };
                CTRL_TR(text, "select by key")
                if (in->answers[env->udf.cur] == 'T') {
                    CTRL_TR(answer, "answer is:")
                } else {
                    CTRL_TR(answer, "wrong")
                }
                strcat(text, answer);
                NM_SetTextColor(env->memDC, 0xff0000);
                NM_DrawText(env->memDC, text, strlen(text), &bottom, 9);
            }
        }
        EX_SHOW
        break;
    case EX_UDF_FILL:
        if (!theme) {
            EX_EU_DrawTopic(topic);
            EX_SHOW
        } else if (theme == 1) {
            NM_RECT rc = { 0 };
            QWidget *edit = 0;
            NM_LONG start = 0;
            NM_LONG len = 0;
            EX_EU_DrawTheme(topic);
            EX_EU_PasreText(in->answers, env->udf.cur, &start);
            len = strlen((char *)(in->answers + start));
            EX_FREE(in->input)
            in->input = (unsigned char *)NM_Malloc(len + 1);
            if (!in->input)
                return 1;
            memset(in->input, 0, len + 1);
            if (env->mode != EX_MODE_ANSWER) {
                char text[30] = { 0 };
                CTRL_TR(text, "input:")
                NM_GetTextWidth(env->memDC, (unsigned char *)text, strlen(text), &env->udf.promptW,
                    0);
                NM_SetRect(&rc, 0, 241 - fontH, env->udf.promptW, 240);
                NM_DrawText(env->memDC, text, strlen(text), &rc, 9);
                NM_BitBlt(env->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H - fontH, env->dc, 0, 0, 0);
                NM_BitBlt(env->memDC, 0, NM_SCREEN_H - fontH, env->udf.promptW, 240, env->dc, 0,
                    240, 0);
                edit = NM_GetDlgItem(NM_GetWindow(), EX_EDIT_UDF);
                if (edit)
                    break;
                unsigned char h = NM_GetFontHeight(env->memDC);
                unsigned short row = 0;
                unsigned short top = 0;
                NM_LONG fit = 0;
                NM_LONG pos = 0;
                NM_LONG textLen = 0;
                NM_LONG x = -1;
                NM_LONG y = -1;
                NM_LONG w = -1;
                NM_BOOL nextCustom = NM_FALSE;
                NM_BOOL custom = NM_FALSE;
                EX_EU_PasreText(in->themeText, env->udf.cur, &start);
                textLen = strlen((char *)(in->themeText + start));
                for (row = 0; pos < textLen; row++) {
                    EX_TypeSetEx(env->memDC, 320, in->themeText + start + pos, textLen - pos, &fit,
                        &x, &w, &nextCustom);
                    if (x != -1 && w != -1 && y == -1)
                        y = top;
                    custom = nextCustom;
                    pos += fit;
                    top += h;
                    if (top > NM_SCREEN_H - h)
                        break;
                }
                QCopChannel::send("QPE/IME", "imeEnableShow()");
                edit = (QWidget *)NM_CreateWindowEx("iacmedit", "", 138412032, 0, EX_EDIT_UDF, x,
                    y, w, h, NM_GetWindow(), 0);
                NM_SetCurIMEModel(64);
                NM_SetFocusChild(edit);
                NM_SendMessage(edit, 61637, len, 0);
            } else if (env->mode == EX_MODE_ANSWER) {
                char text[30] = { 0 };
                CTRL_TR(text, "answer is:")
                strcat(text, (char *)(in->answers + start));
                NM_SetTextColor(env->memDC, 0xff0000);
                NM_DrawText(env->memDC, text, strlen(text), &bottom, 9);
                EX_SHOW
            }
        }
    }
    return 0;
}

NM_LONG EX_DeleteUdfEdit()
{
    NM_SendMessage(NM_GetWindow(), 1003, 0, 0);
    return 1;
}

NM_LONG EX_EU_DrawTopic(NM_LONG topic)
{
    T_ExamEnv *env = 0;
    T_ExamUDFID *in = 0;
    NM_LONG shown = 0;
    char text[64] = { 0 };
    EX_ENV
    in = env->udfIn;
    if (in->topicKind == EX_UDF_TEXT || in->topicKind == EX_UDF_MARKED) {
        EX_ExamTextOutEx(env->memDC, 1, 0, 318, 240, in->topicText, topic, &env->udf.topicRows,
            &shown);
    } else if (in->topicKind == EX_UDF_PICTURE) {
        NM_LONG x = 0;
        NM_LONG y = 0;
        NM_LONG pic = 0;
        NM_RECT rc = { 0 };
#ifdef NOAH_HOST_PORT
        unsigned char number[12] = { 0 };
#else
        unsigned char number[2] = { 0 };
#endif
        NM_LONG h = 0;
        NM_LONG w = 0;
        pic = env->udf.pic;
        w = in->topicPics[pic].width();
        h = in->topicPics[pic].height();
        x = (NM_SCREEN_W - w) / 2;
        y = (NM_SCREEN_H - h) / 2;
        if (x >= 321 || y >= 241)
            return 1;
        rc.left = x - 20;
        rc.top = y;
        rc.right = x - 1;
        rc.bottom = y + 20;
        if (in->topicCount >= 2) {
            sprintf((char *)number, "%d", pic + 1);
            NM_DrawText(env->memDC, (char *)number, -1, &rc, 12);
        }
        if (NM_FillBoxWithBitmap(env->memDC, x, y, w, h, &in->topicPics[pic]) == 0)
            return 1;
    }
    NM_LineEx(env->memDC, 0, 239 - NM_GetFontHeight(env->memDC), 320,
        239 - NM_GetFontHeight(env->memDC));
    memset(text, 0, sizeof(text));
    CTRL_TR(text, "DoAnswer")
    NM_TextOut(env->memDC, 1, NM_SCREEN_H - NM_GetFontHeight(env->memDC), text);
    return 0;
}

NM_LONG EX_EU_DrawTheme(NM_LONG topic)
{
    T_ExamEnv *env = 0;
    T_ExamUDFID *in = 0;
    NM_LONG fontH = 0;
    char text[64] = { 0 };
    EX_ENV
    fontH = EX_ROW;
    in = env->udfIn;
    env->udf.onTheme = 1;
    if (in->themeKind == EX_UDF_TEXT) {
        NM_LONG start = 0;
        NM_LONG shown = 0;
        NM_LONG selRow = 0;
        EX_EU_PasreText(in->themeText, env->udf.cur, &start);
        if (in->kind == EX_UDF_CHOICE)
            EX_ExamTextOut(env->memDC, 1, 0, 318, 222, in->themeText + start, topic,
                &env->udf.themeRows, &shown, &selRow);
        else
            EX_ExamTextOutEx(env->memDC, 1, 0, 318, 222, in->themeText + start, topic,
                &env->udf.themeRows, &shown);
    } else if (in->themeKind == EX_UDF_PICTURE) {
        NM_LONG x = 0;
        NM_LONG y = 0;
        NM_LONG reserved = 0;
        NM_LONG cur = 0;
        NM_LONG first = 0;
        NM_LONG i = 0;
        char reserved2[2] = { 0 };
        NM_RECT reserved3 = { 0 };
        NM_LONG rows = 0;
        NM_LONG shown = 0;
        NM_LONG w = 0;
        NM_LONG n = 0;
        if (in->themeText)
            EX_ExamTextOutEx(env->memDC, 1, 0, 318, NM_SCREEN_H - fontH, in->themeText, 0, &rows,
                &shown);
        cur = env->udf.cur;
        for (i = 0; i < cur; i++)
            first += in->counts[i];
        for (i = env->udf.themeTop; i < in->choiceCount; i++) {
            if (w + in->themePics[first + i].width() < 318 - i)
                w += in->themePics[first + i].width();
            else
                break;
        }
        n = i - env->udf.themeTop;
        if (!n)
            n = 1;
        for (i = 0; i < n; i++) {
            x = 300 / n * i + 1;
            y = (240 - fontH * 2 - PIC.height()) >> 1;
            if (NM_FillBoxWithBitmapPart(env->memDC, x, y, MIN(300 / n - 2, PIC.width()),
                MIN(300 / n - 2, PIC.height()),
                                         &PIC, 0, 0, 0, 0) == 0)
                return 1;
            NM_TextOut(env->memDC, x + PIC.width() / 2, y + PIC.height(),
                EX_LETTERS[env->udf.themeTop + i]);
        }
    }
    NM_MoveTo(env->memDC, 0, 239 - fontH);
    NM_LineTo(env->memDC, 320, 239 - fontH);
    memset(text, 0, sizeof(text));
    CTRL_TR(text, "SeeSubject")
    NM_TextOut(env->memDC, 270, NM_SCREEN_H - NM_GetFontHeight(env->memDC), text);
    return 0;
}

NM_LONG EX_EU_InitTorF()
{
    char names[2][30] = { 0 };
    NM_LONG trueW = 0;
    NM_LONG falseW = 0;
    NM_LONG len = 0;
    NM_LONG w = 0;
    char text[48] = { 0 };
    T_UdfState *state = 0;
    T_ExamEnv *env = 0;
    EX_ENV
    state = &env->udf;
    CTRL_TR(text, "please select")
    len = strlen(text);
    NM_GetTextWidth(env->memDC, (unsigned char *)text, len, &w, 0);
    state->selectW = w;
    CTRL_TR(names[0], "TRUE")
    CTRL_TR(names[1], "FALSE")
    NM_GetTextWidth(env->memDC, (unsigned char *)names[0], strlen(names[0]), &trueW, 0);
    NM_GetTextWidth(env->memDC, (unsigned char *)names[1], strlen(names[1]), &falseW, 0);
    state->trueX = (w * 3 + 320) / 4 - trueW / 2;
    state->falseX = (w + 960) / 4 - falseW / 2;
    state->trueW = trueW;
    state->falseW = falseW;
    state->buttonY = NM_SCREEN_H - NM_GetFontHeight(env->memDC);
    return 0;
}

NM_LONG EX_GetUDFRes(unsigned char kind, unsigned char topicKind, unsigned char themeKind,
                     NM_DWORD id, T_ExamUDFID *in)
{
    unsigned char ret = 0;
    FILE *fp = 0;
    NM_LONG offset = 0;
    NM_LONG size = 0;
    unsigned char *buf = 0;
    unsigned char *p = 0;
    NM_LONG i = 0;
    NM_LONG choices = 0;
    T_ExamEnv *env = 0;
    NM_LONG topics;
    NM_LONG themes;
    EX_ENV
    if (!in)
        return 1;
    in->kind = kind;
    in->topicKind = topicKind;
    in->themeKind = themeKind;
    ret = NM_GetResourcePtr(4, id, &fp, &offset, (NM_DWORD *)&size);
    if (ret)
        return ret;
    if (size <= 0)
        return 0;
    env->fp = fp;
    if (NM_FileSeek(fp, offset, 0) != 0)
        return 1;
    buf = (unsigned char *)NM_Malloc(size);
    if (!buf)
        return 1;
    memset(buf, 0, size);
    if (NM_FileRead(buf, 1, size, fp) != size) {
        EX_FREE(buf)
        return 1;
    }
    p = buf;
    in->count = *p;
    p++;
    in->topicCount = *p;
    p++;
    in->answers = (unsigned char *)NM_Malloc(in->count);
    if (!in->answers)
        goto fail;
    memcpy(in->answers, p, in->count);
    p += in->count;
    in->counts = (unsigned char *)NM_Malloc(in->count);
    if (!in->counts)
        goto fail;
    memcpy(in->counts, p, in->count);
    p += in->count;
    in->soundType = *p;
    p++;
    topics = in->topicCount;
    if (topics <= 0)
        topics = 1;
    in->topicPos = (NM_DWORD *)NM_Malloc(topics * sizeof(NM_DWORD));
    if (!in->topicPos)
        goto fail;
    for (i = 0; i < topics; i++) {
        in->topicPos[i] = NM_Get3ByteToDWord(p);
        p += 3;
    }
    themes = in->count;
    if (themes <= 0)
        themes = 1;
    in->themePos = (NM_DWORD *)NM_Malloc(themes * sizeof(NM_DWORD));
    if (!in->themePos)
        goto fail;
    for (i = 0; i < themes; i++) {
        in->themePos[i] = NM_Get3ByteToDWord(p);
        p += 3;
    }
    choices = 0;
    for (i = 0; i < in->count; i++)
        choices += in->counts[i];
    in->choiceCount = choices;
    if (in->themeKind == EX_UDF_PICTURE) {
        in->picPos = (NM_DWORD *)NM_Malloc(choices * sizeof(NM_DWORD));
        if (!in->picPos)
            goto fail;
        for (i = 0; i < choices; i++) {
            in->picPos[i] = NM_Get3ByteToDWord(p);
            p += 3;
        }
    }
    p = buf + in->topicPos[0];
    if (in->topicKind == EX_UDF_TEXT || in->topicKind == EX_UDF_MARKED) {
        NM_LONG room = 0;
        NM_LONG len = 0;
        unsigned char *text = 0;
        len = in->themePos[0] - in->topicPos[0];
        room = len + EX_TITLE;
        in->topicText = (unsigned char *)NM_Malloc(room);
        if (!in->topicText)
            return 1;
        memset(in->topicText, 0, room);
        text = in->topicText;
        EX_PUT_NUMBER(text, unsigned char, , "(%d)  ")
        memcpy(text, p, len);
        if (in->topicKind == EX_UDF_MARKED) {
            unsigned char *text = in->topicText;
            while (text[0] && text[1]) {
                if (text[0] == 254) {
                    text[0] = '[';
                    text[1] = ']';
                    text += 2;
                    continue;
                }
                text++;
            }
        }
    } else if (in->topicKind == EX_UDF_PICTURE) {
        in->topicPics = new QPixmap[in->topicCount];
        if (!in->topicPics)
            goto fail;
        for (i = 0; i < in->topicCount; i++) {
            NM_DWORD start = 0;
            NM_LONG end = 0;
            NM_DWORD len = 0;
            unsigned char *pic = 0;
            char ext[10] = { 0 };
            start = in->topicPos[i];
            if (in->topicCount - 1 == i)
                end = in->themePos[0];
            else
                end = in->topicPos[i + 1];
            len = end - start;
            pic = buf + start;
            if (NM_GetBitmapExt(*pic, ext) != 0)
                NM_LoadBitmapFromMem(0, &in->topicPics[i], pic + 6, len - 6, ext);
        }
    } else if (in->topicKind == EX_UDF_SOUND) {
        NM_DWORD start = 0;
        NM_LONG end = 0;
        NM_DWORD len = 0;
        start = in->topicPos[0];
        end = in->themePos[0];
        len = end - start;
        in->fp = fp;
        in->soundOffset = offset + start;
        in->soundLen = len;
    }
    if (in->themePos[0]) {
        unsigned char *from = 0;
        NM_LONG len = 0;
        p = buf + in->themePos[0];
        for (i = 0; i < in->count; i++) {
            from = p + len;
            len += strlen((char *)from) + 1;
        }
        if (in->kind == EX_UDF_CHOICE) {
            unsigned char *to = 0;
            len += choices * 28;
            in->themeText = (unsigned char *)NM_Malloc(len);
            if (!in->themeText)
                goto fail;
            memset(in->themeText, 0, len);
            from = p;
            to = in->themeText;
            for (i = 0; i < in->count; i++) {
                unsigned char letter = 'A';
                unsigned char mark[5] = { 0 };
                unsigned char *end = 0;
                if ((end = (unsigned char *)strchr((char *)from, '\r')) != 0) {
                    NM_LONG n = end - from;
                    EX_PUT_NUMBER(to, unsigned char, , "(%d.%d)  ", i + 1)
                    memcpy(to, from, n);
                    from += n;
                    to += n;
                }
                if (in->themeKind == EX_UDF_PICTURE) {
                    while (*from)
                        from++;
                } else {
                    if (*from != '\r') {
                        *to = *from;
                        sprintf((char *)mark, "[%c] ", letter);
                        letter++;
                        memcpy(to, mark, strlen((char *)mark));
                        to += strlen((char *)mark);
                    }
                    while (*from) {
                        *to = *from;
                        from++;
                        to++;
                        if (from[-1] == '\r' || from[-1] == '\n') {
                            sprintf((char *)mark, "[%c] ", letter);
                            letter++;
                            memcpy(to, mark, strlen((char *)mark));
                            to += strlen((char *)mark);
                        }
                    }
                }
                *to = *from;
                from++;
                to++;
            }
        } else if (in->kind == EX_UDF_TORF) {
            NM_LONG room = 0;
            unsigned char *to = 0;
            room = len + EX_TITLE;
            in->themeText = (unsigned char *)NM_Malloc(room);
            if (!in->themeText)
                goto fail;
            memset(in->themeText, 0, room);
            from = p;
            if (in->themeKind == EX_UDF_PICTURE) {
                unsigned char *end = 0;
                to = in->themeText;
                if ((end = (unsigned char *)strchr((char *)from, '\r')) != 0) {
                    NM_LONG n = end - from;
                    EX_PUT_NUMBER(to, unsigned char, NM_LONG sub = 0;, "(%d.1)  ")
                    memcpy(to, from, n);
                    from += n;
                    to += n;
                }
                while (*from)
                    from++;
                *to = *from;
                from++;
                to++;
            } else {
                to = in->themeText;
                EX_PUT_NUMBER(to, unsigned char, NM_LONG sub = 0;, "(%d.1)  ")
                memcpy(to, from, len);
            }
        } else if (in->kind == EX_UDF_FILL) {
            unsigned char *to = 0;
            unsigned char *answer = 0;
            NM_LONG answers = 0;
            NM_LONG room = 0;
            from = p;
            for (i = 0; i < in->count; i++) {
                char *start = 0;
                char *end = 0;
                if ((start = strchr((char *)from, 0xff)) != 0) {
                    if ((end = strchr(start + 1, 0xff)) != 0)
                        answers += end - start;
                }
                from += strlen((char *)from) + 1;
            }
            room = len + EX_TITLE;
            in->themeText = (unsigned char *)NM_Malloc(room);
            if (!in->themeText)
                goto fail;
            EX_FREE(in->answers)
            in->answers = (unsigned char *)NM_Malloc(answers);
            if (!in->answers)
                goto fail;
            from = p;
            to = in->themeText;
            answer = in->answers;
            EX_PUT_NUMBER(to, unsigned char, NM_LONG sub = 0;, "(%d)  ")
            for (i = 0; i < in->count; i++) {
                NM_LONG inGap = 0;
                while (*from) {
                    if (*from == 0xff) {
                        if (!inGap) {
                            inGap = 1;
                            from++;
                            continue;
                        }
                        inGap = 0;
                        from++;
                        *answer = 0;
                        answer++;
                        continue;
                    }
                    if (!inGap) {
                        *to = *from;
                        from++;
                        to++;
                        continue;
                    }
                    *answer = *from;
                    from++;
                    answer++;
                    *to = '_';
                    to++;
                }
                *to = *from;
                from++;
                to++;
            }
        }
    }
    if (in->themeKind == EX_UDF_PICTURE) {
        in->themePics = new QPixmap[choices];
        if (!in->themePics)
            goto fail;
        for (i = 0; i < choices; i++) {
            NM_DWORD start = 0;
            NM_LONG end = 0;
            NM_DWORD len = 0;
            unsigned char *pic = 0;
            char ext[10] = { 0 };
            start = in->picPos[i];
            if (choices - 1 == i)
                end = size;
            else
                end = in->picPos[i + 1];
            len = end - start;
            pic = buf + start;
            if (NM_GetBitmapExt(*pic, ext) != 0) {
                NM_LONG ret = 0;
                ret = NM_LoadBitmapFromMem(0, &in->themePics[i], pic + 6, len - 6, ext);
            }
        }
    }
    EX_FREE(buf)
    return 0;
fail:
    EX_FREE(buf)
    return 2;
}

void EX_EU_DestroyWindow()
{
    QWidget *edit = 0;
    edit = NM_GetDlgItem(NM_GetWindow(), EX_EDIT_UDF);
    if (edit) {
        QCopChannel::send("QPE/IME", "imeUnableShow()");
        NM_SendMessage(NM_GetWindow(), 1013, 0, 0);
        NM_DestroyWindow(edit);
    }
}

NM_LONG EX_EU_DrawScreen(unsigned char kind)
{
    T_ExamEnv *env = 0;
    EX_ENV
    env->udf.onTheme = 0;
    if (env->udfIn->topicKind == EX_UDF_SOUND) {
        unsigned char ret = 0;
        ret = EX_PlaySound((unsigned char)env->udfIn->soundType, env->udfIn->soundOffset,
            env->udfIn->soundLen);
        if (!ret) {
            env->soundOn = 1;
            env->udf.onTheme = 1;
            EX_DrawExamUDF(kind, env->udf.onTheme, 0);
        } else {
            return 1;
        }
    } else {
        EX_DrawExamUDF(kind, env->udf.onTheme, 0);
    }
    return 0;
}

NM_LONG EX_DestoryUDF()
{
    T_ExamEnv *env = 0;
    NM_LONG i = 0;
    EX_ENV
    if (!env->udfIn)
        return 1;
    if (env->udfIn->kind == EX_UDF_FILL)
        EX_EU_DestroyWindow();
    if (env->udfIn->topicKind == EX_UDF_SOUND && env->soundOn)
        EX_DestroySound();
    if (!env->udfIn)
        return 0;
    EX_FREE(env->udfIn->answers)
    EX_FREE(env->udfIn->counts)
    EX_FREE(env->udfIn->topicPos)
    EX_FREE(env->udfIn->themePos)
    EX_FREE(env->udfIn->picPos)
    if (env->udfIn->topicPics) {
        for (i = 0; i < env->udfIn->topicCount; i++)
            NM_UnloadBitmap(&env->udfIn->topicPics[i]);
        delete[] env->udfIn->topicPics;
    }
    if (env->udfIn->themePics) {
        for (i = 0; i < env->udfIn->choiceCount; i++)
            NM_UnloadBitmap(&env->udfIn->themePics[i]);
        delete[] env->udfIn->themePics;
    }
    EX_FREE(env->udfIn->themeText)
    EX_FREE(env->udfIn->topicText)
    EX_FREE(env->udfIn->input)
    EX_FREE(env->udfIn)
    return 0;
}

NM_LONG EX_EU_OnKeyDown()
{
    T_ExamEnv *env = 0;
    EX_ENV
    if (!env->udf.onTheme) {
        if (env->udfIn->topicKind == EX_UDF_TEXT) {
            env->udf.topicTop = env->udf.topicTop + EX_ROWS;
            if (env->udf.topicTop <= env->udf.topicRows) {
                EX_DrawExamUDF(env->udfIn->kind, 0, env->udf.topicTop);
            } else {
                env->udf.topicTop = env->udf.topicTop - EX_ROWS;
            }
        } else if (env->udfIn->topicKind == EX_UDF_PICTURE) {
            env->udf.pic++;
            if (env->udf.pic >= env->udfIn->topicCount) {
                env->udf.pic--;
            } else {
                EX_DrawExamUDF(env->udfIn->kind, 0, 0);
            }
        }
    } else if (env->udfIn->themeKind == EX_UDF_TEXT) {
        env->udf.themeTop = env->udf.themeTop + EX_ROWS - 1;
        if (env->udf.themeTop <= env->udf.themeRows) {
            EX_DrawExamUDF(env->udfIn->kind, 1, env->udf.themeTop);
        } else {
            env->udf.themeTop = env->udf.themeTop - EX_ROWS + 1;
        }
    } else if (env->udfIn->themeKind == EX_UDF_PICTURE) {
        NM_LONG w = 0;
        NM_LONG cur = 0;
        NM_LONG first = 0;
        NM_LONG i = 0;
        NM_LONG n = 0;
        T_ExamUDFID *in = env->udfIn;
        cur = env->udf.cur;
        for (i = 0; i < cur; i++)
            first += in->counts[i];
        for (i = env->udf.themeTop; i < in->choiceCount; i++) {
            if (in->themePics[first + i].width() + w < 318 - i)
                w = w + in->themePics[first + i].width();
            else
                break;
        }
        n = i - env->udf.themeTop;
        if (!n)
            n = 1;
        if (env->udf.themeTop + n > in->choiceCount - 1) {
            env->udf.themeTop = 0;
            env->udf.sel = 0;
        } else {
            env->udf.themeTop += n;
            env->udf.sel = env->udf.themeTop;
        }
        EX_DrawExamUDF(env->udfIn->kind, 1, env->udf.themeTop);
    }
    return 0;
}

NM_LONG EX_EU_OnKeyUp()
{
    T_ExamEnv *env = 0;
    EX_ENV
    if (!env->udf.onTheme) {
        if (env->udfIn->topicKind == EX_UDF_TEXT) {
            env->udf.topicTop = env->udf.topicTop - EX_ROWS;
            if (env->udf.topicTop >= 0) {
                EX_DrawExamUDF(env->udfIn->kind, env->udf.onTheme, env->udf.topicTop);
            } else {
                env->udf.topicTop = 0;
            }
        } else if (env->udfIn->topicKind == EX_UDF_PICTURE) {
            env->udf.pic--;
            if (env->udf.pic < 0) {
                env->udf.pic = 0;
            } else {
                EX_DrawExamUDF(env->udfIn->kind, env->udf.onTheme, 0);
            }
        }
    } else if (env->udfIn->themeKind == EX_UDF_TEXT) {
        if (env->udf.themeTop > 0 && env->udf.themeTop - EX_ROWS >= -1) {
            env->udf.themeTop = env->udf.themeTop - EX_ROWS + 1;
            EX_DrawExamUDF(env->udfIn->kind, 1, env->udf.themeTop);
        } else {
            env->udf.themeTop = 0;
        }
    } else if (env->udfIn->themeKind == EX_UDF_PICTURE) {
        NM_LONG w = 0;
        NM_LONG cur = 0;
        NM_LONG first = 0;
        NM_LONG i = 0;
        NM_LONG reserved = 0;
        T_ExamUDFID *in = env->udfIn;
        cur = env->udf.cur;
        for (i = 0; i < cur; i++)
            first += in->counts[i];
        if (!env->udf.themeTop)
            env->udf.themeTop = in->choiceCount;
        for (i = env->udf.themeTop - 1; i >= 0; i--) {
            if (in->themePics[first + i].width() + w < 318 - i)
                w = w + in->themePics[first + i].width();
            else
                break;
        }
        if (env->udf.themeTop - 1 != i)
            i++;
        env->udf.themeTop = i;
        env->udf.sel = env->udf.themeTop;
        EX_DrawExamUDF(env->udfIn->kind, 1, env->udf.themeTop);
    }
    return 0;
}

NM_LONG EX_EU_OnKeyRight()
{
    T_ExamEnv *env = 0;
    unsigned char counts = 0;
    EX_ENV
    if (env->udfIn->kind == EX_UDF_TORF && env->udf.onTheme == 1) {
        counts = 2;
        env->udf.torFSel++;
        if (env->udf.torFSel > counts - 1)
            env->udf.torFSel = 0;
        EX_DrawExamUDF(1, 1, 0);
    } else if (!env->udfIn->kind && env->udf.onTheme == 1) {
        counts = env->udfIn->counts[env->udf.cur];
        env->udf.sel++;
        if (env->udf.sel > counts - 1)
            env->udf.sel = 0;
        if (env->udfIn->themeKind == EX_UDF_PICTURE)
            env->udf.themeTop = env->udf.sel;
        EX_DrawExamUDF(env->udfIn->kind, 1, 0);
    }
    return 0;
}

NM_LONG EX_EU_OnKeyLeft()
{
    T_ExamEnv *env = 0;
    unsigned char counts = 0;
    EX_ENV
    if (env->udfIn->kind == EX_UDF_TORF && env->udf.onTheme == 1) {
        counts = 2;
        env->udf.torFSel--;
        if (env->udf.torFSel < 0)
            env->udf.torFSel = counts - 1;
        EX_DrawExamUDF(1, 1, 0);
    } else if (!env->udfIn->kind) {
        counts = env->udfIn->counts[env->udf.cur];
        env->udf.sel--;
        if (env->udf.sel < 0)
            env->udf.sel = counts - 1;
        if (env->udfIn->themeKind == EX_UDF_PICTURE)
            env->udf.themeTop = env->udf.sel;
        EX_DrawExamUDF(env->udfIn->kind, 1, 0);
    }
    return 0;
}

NM_LONG EX_EU_KeyOK()
{
    T_ExamEnv *env = 0;
    EX_ENV
    switch (env->udfIn->kind) {
    case EX_UDF_CHOICE:
        if (!env->udf.onTheme) {
            env->udf.onTheme = 1;
            EX_DrawExamUDF(env->udfIn->kind, 1, 0);
            break;
        }
        if (env->udf.onTheme != 1)
            break;
        EX_EU_DoHadExam();
        break;
    case EX_UDF_TORF: {
        if (env->mode != EX_MODE_CORRECT) {
            if (!env->udf.onTheme) {
                env->udf.onTheme = 1;
                EX_DrawExamUDF(env->udfIn->kind, 1, 0);
                break;
            }
            NM_LONG answer = -1;
            answer = env->udfIn->answers[env->udf.cur] != 'T';
            env->right = 1;
            if (env->udfIn->count >= 2) {
                env->right = env->right & (env->udf.torFSel == answer ? 1 : 0);
            } else {
                env->right = env->udf.torFSel == answer ? 1 : 0;
            }
            if (env->mode == EX_MODE_TEST) {
                NM_LONG cur = 0;
                cur = env->test.index + env->udf.cur;
                env->results[cur]->right = env->udf.torFSel == answer ? 1 : 0;
            }
            env->udf.cur++;
            if (env->udf.cur <= env->udfIn->count - 1) {
                EX_DrawExamUDF(env->udfIn->kind, 1, 0);
                break;
            }
            if (env->redo)
                env->test.index += env->udfIn->count;
            env->running = 0;
            break;
        }
        if (env->mode != EX_MODE_CORRECT)
            break;
        if (!env->udf.onTheme) {
            env->udf.onTheme = 1;
            EX_DrawExamUDF(env->udfIn->kind, 1, 0);
            break;
        }
        {
            NM_LONG index = 0;
            NM_LONG answer = -1;
            NM_LONG cur = 0;
            cur = env->udf.cur;
            answer = env->udfIn->answers[cur] != 'T';
            index = env->test.index;
            env->results[index]->right = env->udf.torFSel == answer ? 1 : 0;
            env->results[index]->done = 1;
            env->running = 0;
        }
        break;
    }
    case EX_UDF_FILL:
        if (env->udf.onTheme == 1) {
            QWidget *edit = 0;
            NM_LONG start = 0;
            NM_LONG cur = 0;
            NM_LONG diff = 0;
            edit = NM_GetDlgItem(NM_GetWindow(), EX_EDIT_UDF);
            if (edit) {
                NM_GetWindowText(edit, (char *)env->udfIn->input, NM_GetWindowTextLength(edit));
                NM_SendMessage(NM_GetWindow(), 1013, 0, 0);
                NM_DestroyWindow(edit);
            }
            EX_EU_PasreText(env->udfIn->answers, env->udf.cur, &start);
            diff = strcasecmp((char *)env->udfIn->input, (char *)(env->udfIn->answers + start));
            env->right = 1;
            if (env->udfIn->count >= 2) {
                env->right = env->right & (diff == 0 ? 1 : 0);
            } else {
                env->right = diff == 0 ? 1 : 0;
            }
            if (env->mode == EX_MODE_PRACTICE) {
                env->udf.cur++;
            } else if (env->mode == EX_MODE_TEST) {
                cur = env->test.index + env->udf.cur;
                env->results[cur]->right = diff == 0 ? 1 : 0;
                env->udf.cur++;
            } else if (env->mode == EX_MODE_CORRECT) {
                cur = env->test.index;
                env->results[cur]->right = diff == 0 ? 1 : 0;
                env->running = 0;
                break;
            }
            if (!env->udfIn->count || env->udf.cur >= env->udfIn->count) {
                env->running = 0;
                if (!env->redo)
                    break;
                env->test.index += env->udfIn->count;
                break;
            }
            EX_DrawExamUDF(env->udfIn->kind, 1, 0);
            break;
        }
        if (!env->udf.onTheme) {
            env->udf.onTheme = 1;
            EX_DrawExamUDF(env->udfIn->kind, 1, 0);
        }
    }
    return 0;
}

NM_LONG EX_EU_DoHadExam()
{
    NM_LONG sel = 0;
    T_ExamEnv *env = 0;
    EX_ENV
    if (env->mode != EX_MODE_ANSWER) {
        NM_LONG cur = 0;
        T_ExamUDFID *in = 0;
        cur = env->udf.cur;
        in = env->udfIn;
        if (!in)
            return 1;
        sel = env->udf.sel + 1;
        if (sel > 0 && in->counts[cur] >= sel) {
            env->right = 1;
            if (env->udfIn->count >= 2) {
                env->right = env->right & (in->answers[cur] + 1 == sel ? 1 : 0);
            } else {
                env->right = in->answers[cur] + 1 == sel ? 1 : 0;
            }
            if (env->mode == EX_MODE_PRACTICE) {
                env->udf.cur++;
                if (env->udf.cur >= in->count) {
                    env->running = 0;
                } else {
                    EX_DrawExamUDF(0, 1, 0);
                }
            } else if (env->mode == EX_MODE_TEST) {
                if (env->redo) {
                    NM_LONG index = 0;
                    NM_LONG sub = 0;
                    NM_LONG cur2 = 0;
                    NM_LONG n = 0;
                    index = env->test.index;
                    sub = index - env->results[index]->sub + 1;
                    cur2 = env->udf.cur;
                    n = sub + cur2;
                    env->results[n]->right = in->answers[cur2] + 1 == sel ? 1 : 0;
                    env->results[n]->done = 1;
                } else {
                    NM_LONG cur2 = 0;
                    cur2 = env->test.index + env->udf.cur;
                    env->results[cur2]->right = in->answers[cur] + 1 == sel ? 1 : 0;
                    env->results[cur2]->done = 1;
                }
                env->udf.cur++;
                if (env->udf.cur >= in->count) {
                    if (env->redo)
                        env->test.index += in->count;
                    env->running = 0;
                } else {
                    EX_DrawExamUDF(0, 1, 0);
                }
            } else if (env->mode == EX_MODE_CORRECT) {
                NM_LONG index = env->test.index;
                NM_LONG cur = env->udf.cur;
                env->results[index]->right = in->answers[cur] + 1 == sel ? 1 : 0;
                env->results[index]->done = 1;
                env->running = 0;
            }
            if (env->udfIn->topicKind == EX_UDF_SOUND && env->soundOn)
                EX_DestroySound();
        }
    }
    return 0;
}

NM_LONG EX_OnMsgExamUDF(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_ExamEnv *env = 0;
    EX_ENV
    if (!env->running)
        return 0;
    switch (message) {
    case 177:
        if (env->udfIn)
            EX_DrawExamUDF(env->udfIn->kind, env->udf.onTheme, 0);
        break;
    case NM_MSG_COMMAND: {
        NM_LONG cmd = (short)wParam;
        switch (cmd) {
        case NM_CMD_STOP:
            env->running = 0;
            break;
        case NM_CMD_CONTINUE:
            if (env->mode != EX_MODE_ANSWER && env->udfIn->topicKind == EX_UDF_SOUND
                && env->soundOn) {
                if (env->soundType == EX_SOUND_MP3) {
                    ContinueMp3Play();
                    break;
                }
                if (env->soundType != EX_SOUND_WAV)
                    break;
                ContinuePlayWAV();
            }
            break;
        case NM_CMD_PAUSE:
            if (env->mode != EX_MODE_ANSWER && env->udfIn->topicKind == EX_UDF_SOUND
                && env->soundOn) {
                if (env->soundType == EX_SOUND_MP3) {
                    PauseMp3Play();
                    break;
                }
                if (env->soundType != EX_SOUND_WAV)
                    break;
                PausePlayWAV();
            }
            break;
        }
        break;
    }
    case NM_MSG_KEYDOWN:
        switch (wParam) {
        case CTRL_KEY_DOWN:
            EX_EU_OnKeyDown();
            break;
        case CTRL_KEY_UP:
            EX_EU_OnKeyUp();
            break;
        case CTRL_KEY_LEFT:
            EX_EU_OnKeyLeft();
            break;
        case CTRL_KEY_RIGHT:
            EX_EU_OnKeyRight();
            break;
        case 'A':
            if (!env->udfIn->kind && env->udf.onTheme == 1 && env->udfIn->counts[env->udf.cur]) {
                env->udf.sel = 0;
                if (env->udfIn->themeKind == EX_UDF_PICTURE)
                    env->udf.themeTop = env->udf.sel;
                EX_DrawExamUDF(env->udfIn->kind, 1, 0);
                EX_EU_KeyOK();
            }
            break;
        case 'B':
            if (!env->udfIn->kind && env->udf.onTheme == 1
                && env->udfIn->counts[env->udf.cur] >= 2) {
                env->udf.sel = 1;
                if (env->udfIn->themeKind == EX_UDF_PICTURE)
                    env->udf.themeTop = env->udf.sel;
                EX_DrawExamUDF(env->udfIn->kind, 1, 0);
                EX_EU_KeyOK();
            }
            break;
        case 'C':
            if (!env->udfIn->kind && env->udf.onTheme == 1
                && env->udfIn->counts[env->udf.cur] >= 3) {
                env->udf.sel = 2;
                if (env->udfIn->themeKind == EX_UDF_PICTURE)
                    env->udf.themeTop = env->udf.sel;
                EX_DrawExamUDF(env->udfIn->kind, 1, 0);
                EX_EU_KeyOK();
            }
            break;
        case 'D':
            if (!env->udfIn->kind && env->udf.onTheme == 1
                && env->udfIn->counts[env->udf.cur] >= 4) {
                env->udf.sel = 3;
                if (env->udfIn->themeKind == EX_UDF_PICTURE)
                    env->udf.themeTop = env->udf.sel;
                EX_DrawExamUDF(env->udfIn->kind, 1, 0);
                EX_EU_KeyOK();
            }
            break;
        case 'E':
            if (!env->udfIn->kind && env->udf.onTheme == 1
                && env->udfIn->counts[env->udf.cur] >= 5) {
                env->udf.sel = 4;
                if (env->udfIn->themeKind == EX_UDF_PICTURE)
                    env->udf.themeTop = env->udf.sel;
                EX_DrawExamUDF(env->udfIn->kind, 1, 0);
                EX_EU_KeyOK();
            }
            break;
        case 'F':
            if (!env->udfIn->kind && env->udf.onTheme == 1
                && env->udfIn->counts[env->udf.cur] >= 6) {
                env->udf.sel = 5;
                if (env->udfIn->themeKind == EX_UDF_PICTURE)
                    env->udf.themeTop = env->udf.sel;
                EX_DrawExamUDF(env->udfIn->kind, 1, 0);
                EX_EU_KeyOK();
            }
        }
    }
    return 0;
}

NM_LONG EX_EU_KeyNO()
{
    T_ExamEnv *env = 0;
    EX_ENV
    if (env->mode != EX_MODE_CORRECT) {
        if (!env->udf.onTheme) {
            env->running = 0;
            if (env->redo) {
                T_ExamResult *res = 0;
                NM_LONG cur = 0;
                cur = env->udf.cur;
                env->test.index += cur;
                res = env->results[env->test.index];
                if (!res)
                    return 1;
                NM_ClearScreen();
                NM_SetCurCmdAddr(env->menu.addr);
            }
        } else if (env->udf.onTheme == 1) {
            env->udf.onTheme = 0;
            if (env->udfIn->kind == EX_UDF_FILL)
                EX_EU_DestroyWindow();
            if (!env->udfIn->topicKind || env->udfIn->topicKind == EX_UDF_SOUND) {
                if (env->soundOn)
                    EX_DestroySound();
                env->running = 0;
                if (env->redo) {
                    T_ExamResult *res = 0;
                    NM_LONG cur = 0;
                    cur = env->udf.cur;
                    env->test.index += cur;
                    res = env->results[env->test.index];
                    if (!res)
                        return 1;
                    NM_ClearScreen();
                    NM_SetCurCmdAddr(env->menu.addr);
                }
            } else {
                EX_DrawExamUDF(env->udfIn->kind, env->udf.onTheme, 0);
            }
        }
    } else if (env->mode == EX_MODE_CORRECT) {
        if (env->udfIn->kind == EX_UDF_FILL)
            EX_EU_DestroyWindow();
        env->running = 0;
    }
    return 0;
}

NM_LONG EX_ExamUDF(unsigned char kind, unsigned char topicKind, unsigned char themeKind,
                   NM_DWORD id)
{
    T_MSG msg = { 0 };
    unsigned char count = 0;
    unsigned char mode = EX_MODE_PRACTICE;
    NM_LONG i = 0;
    unsigned char ret = 0;
    T_ExamEnv *env = 0;
    EX_ENV
    env->kind = EX_UDF;
    env->soundOn = 0;
    env->soundType = 0;
    EX_DestoryUDF();
    env->udfIn = (T_ExamUDFID *)NM_Malloc(sizeof(T_ExamUDFID));
    if (!env->udfIn)
        return 1;
    memset(env->udfIn, 0, sizeof(*env->udfIn));
    EX_Prompt();
    ret = EX_GetUDFRes(kind, topicKind, themeKind, id, env->udfIn);
    if (ret)
        return 1;
    count = env->udfIn->count;
    mode = env->mode;
    msg.message = NM_MSG_KEYDOWN;
    EX_EU_InitTorF();
    switch (mode) {
    case EX_MODE_PRACTICE:
        EX_EU_DrawScreen(kind);
        env->running = 1;
        UDF_LOOP
        break;
    case EX_MODE_TEST: {
        T_ExamResult *res = 0;
        NM_LONG index = 0;
        if (env->redo) {
            env->udf.cur = env->menu.sub;
            env->menu.sub = 0;
        }
        index = env->test.index;
        for (i = 0; i < count; i++) {
            res = env->results[index];
            if (!res)
                return 1;
            if (!env->redo) {
                res->number = env->test.number;
                res->sub = i + 1;
                NM_GetCurCmdAddr(&res->addr);
                res->kind = EX_UDF;
            }
            res->id = id;
            res->right = EX_NOT_DONE;
            index++;
        }
        EX_EU_DrawScreen(kind);
        env->running = 1;
        UDF_LOOP
        if (env->redo)
            break;
        env->test.index += count;
        env->test.number++;
        break;
    }
    case EX_MODE_ANSWER: {
        NM_DWORD ms = 5000;
        unsigned char ret = 0;
        NM_LONG index = 0;
        NM_LONG sub = 0;
        index = env->test.index;
        sub = env->results[index]->sub;
        env->udf.cur = sub - 1;
        if (env->udfIn->topicKind == EX_UDF_SOUND) {
            unsigned char ret = 0;
            ret = EX_PlaySound(env->udfIn->soundType, env->udfIn->soundOffset,
                env->udfIn->soundLen);
            if (!ret) {
                env->soundOn = 1;
            } else {
                return 1;
            }
        }
        EX_DrawExamUDF(kind, 1, 0);
        env->running = 1;
        if (env->udfIn->topicKind == EX_UDF_SOUND && env->soundOn) {
            while (IsMp3OnIdle() == 0) {
                ret = EX_Delay(500);
            }
        } else {
            ret = EX_Delay(ms);
        }
        if (!ret) {
            env->running = 0;
            break;
        }
        return ret;
    }
    case EX_MODE_CORRECT: {
        NM_LONG index = 0;
        NM_LONG sub = 0;
        index = env->test.index;
        sub = env->results[index]->sub;
        env->udf.cur = sub - 1;
        EX_EU_DrawScreen(kind);
        env->running = 1;
        UDF_LOOP
    }
    }
    memset(&env->udf, 0, sizeof(env->udf));
    EX_DestoryUDF();
    EX_SetLeapEnd();
    return 0;
}
