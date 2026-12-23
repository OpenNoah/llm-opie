/*
 * exammenu.cpp: the menu of the groups of a test, and the list of its questions.
 */
#include "exam.h"

NM_LONG EX_ExamMenu(unsigned char *para)
{
    T_ExamEnv *env = 0;
    T_ExamMenu *menu = 0;
    T_MSG msg = { 0 };
    unsigned char ret = 0;
    NM_BOOL done = NM_FALSE;
    if (!para)
        return 1;
    EX_ENV
    menu = &env->menu;
    if (!menu->inited) {
        EX_Prompt();
        ret = EX_CreateExamMenu(menu, para);
        if (ret) {
            NM_Prompt((unsigned char *)" ", 1);
            return ret;
        }
        ret = EX_InitExamMenu(menu);
        if (ret) {
            NM_Prompt((unsigned char *)" ", 1);
            return ret;
        }
        NM_Prompt((unsigned char *)" ", 1);
        menu->inited = 1;
    }
    env->redo = 1;
    EX_DrawScreen(menu);
    env->kind = EX_MENU;
    menu->running = 1;
    while (1) {
        CTRL_WAIT(menu->running)
        CTRL_IF_KEY(msg, CTRL_KEY_OK) {
            EX_OnKeyOk(menu);
            continue;
        }
        CTRL_IF_KEY(msg, CTRL_KEY_NO) {
            EX_OnKeyNo(menu);
            continue;
        }
        if (NM_PeekMessage(&msg) == 0) {
            if (msg.message == NM_MSG_LBUTTONDOWN) {
                done = NM_FALSE;
                ret = EX_OnMouseClick(menu, &done);
                if (done) {
                    NM_GetMessage(&msg);
                    continue;
                }
            }
        }
        NM_NeplayerProcess();
    }
    return 0;
}

NM_LONG EX_DrawMenu(T_ExamMenu *menu, QPainter *dc)
{
    NM_LONG i = 0;
    NM_LONG reserved = 0;
    NM_LONG first = 0;
    NM_LONG count = 0;
    NM_LONG group = 0;
    NM_LONG y = 0;
    NM_RECT rc = { 0 };
    T_ExamEnv *env = 0;
    if (!menu)
        return 1;
    EX_ENV
    EX_GetCurExamRange(&first, &count, &group);
    NM_SetBrushColor(dc, 0xffffff);
    NM_FillBox(dc, 0, 0, menu->w, menu->h);
    NM_SetPenColor(dc, 0);
    NM_SetTextColor(dc, 0);
    NM_SetBkColor(dc, 0xffffff);
    NM_FillBoxWithBitmap(dc, 0, 0, NM_SCREEN_W, NM_SCREEN_H, env->background);
    reserved = 0;
    y = 0;
    i = 0;
    while (i < menu->rows) {
        if (i >= menu->count)
            break;
        rc.left = 0;
        rc.right = 319;
        rc.top = y;
        rc.bottom = menu->rowH + y - 1;
        rc.top++;
        NM_DrawText(dc, menu->names[i], -1, &rc, 33);
        rc.top--;
        if (i == group) {
            NM_LONG rop = 0;
            NM_LONG j = 0;
            rop = NM_SetRasterOperation(dc, 2);
            NM_SetPenColor(dc, 0xffffff);
            for (j = y; j < menu->rowH + y; j++) {
                NM_MoveTo(dc, 0, j);
                NM_LineTo(dc, 319, j);
            }
            NM_SetPenColor(dc, 0);
            NM_SetRasterOperation(dc, rop);
        }
        i++;
        y += menu->rowH;
    }
    return 0;
}

NM_LONG EX_InitExamMenu(T_ExamMenu *menu)
{
    T_ExamEnv *env = 0;
    NM_LONG i = 0;
    QPainter *dc = 0;
    if (!menu)
        return 1;
    EX_ENV
    dc = env->dc;
    NM_RECT rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = 319;
    rc.bottom = 239;
    menu->w = rc.right - rc.left + 1;
    menu->h = rc.bottom - rc.top + 1;
    menu->rowH = NM_GetFontHeight(dc);
    menu->rowH += 2;
    if (!menu->h || !menu->rowH) {
        menu->rows = 1;
    } else {
        menu->rows = menu->h / menu->rowH;
    }
    menu->cols = 4;
    menu->colW = menu->w / menu->cols;
    menu->colX[0] = 0;
    for (i = 1; i < menu->cols; i++)
        menu->colX[i] = menu->colX[i - 1] + menu->colW;
    return 0;
}

/* Returns the bytes read, or 1. */
NM_LONG EX_ReadNepFile(FILE *fp, NM_DWORD offset, unsigned char *buf, NM_DWORD len)
{
    NM_LONG done = 0;
    if (NM_FileSeek(fp, offset, 0) != 0)
        return 1;
    done = NM_FileRead(buf, 1, len, fp);
    return done;
}

NM_LONG EX_OnMsgMenu(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_MSG msg;
    T_ExamEnv *env = 0;
    T_ExamMenu *menu = 0;
    EX_ENV
    menu = &env->menu;
    if (!menu->running)
        return 0;
    if (!menu->inited)
        return 0;
    switch (message) {
    case NM_MSG_KEYDOWN: {
        NM_LONG key = wParam;
        switch (key) {
        case CTRL_KEY_LEFT:
            EX_OnKeyLeft(menu);
            break;
        case CTRL_KEY_RIGHT:
            EX_OnKeyRight(menu);
            break;
        case CTRL_KEY_UP:
            EX_OnKeyUp(menu);
            break;
        case CTRL_KEY_DOWN:
            EX_OnKeyDown(menu);
            break;
        }
        break;
    }
    case NM_MSG_COMMAND: {
        NM_LONG cmd = (short)wParam;
        switch (cmd) {
        case NM_CMD_REPLAY_TAG:
        case NM_CMD_PREV_TAG:
        case NM_CMD_NEXT_TAG:
        case EX_CMD_1008:
            msg.hwnd = hwnd;
            msg.message = message;
            msg.wParam = wParam;
            msg.lParam = lParam;
            NM_PeekAndGetMsg(&msg);
            break;
        case NM_CMD_STOP:
            menu->running = 0;
        }
    }
    }
    return 0;
}

NM_LONG EX_OnKeyUp(T_ExamMenu *menu)
{
    T_ExamEnv *env = 0;
    T_ExamTest *test = 0;
    if (!menu)
        return 1;
    EX_ENV
    test = &env->test;
    if (!env->redo)
        return 0;
    if (!menu->inGroup) {
        NM_LONG first = 0;
        NM_LONG count = 0;
        NM_LONG group = 0;
        EX_GetCurExamRange(&first, &count, &group);
        if (menu->count > 0) {
            group--;
            if (group < 0)
                group = menu->count - 1;
            test->index = menu->first[group];
        }
    } else {
        NM_LONG first = 0;
        NM_LONG count = 0;
        NM_LONG group = 0;
        NM_LONG last = 0;
        NM_LONG min = 0;
        NM_LONG max = 0;
        NM_LONG pos = 0;
        EX_GetCurExamRange(&first, &count, &group);
        last = first + count - 1;
        min = 0;
        max = last - first;
        pos = test->index - first;
        pos -= 4;
        if (pos < min) {
            while (pos <= max) {
                pos += 4;
            }
            pos -= 4;
        }
        test->index = first + pos;
    }
    EX_DrawScreen(menu);
    return 0;
}

NM_LONG EX_OnKeyDown(T_ExamMenu *menu)
{
    T_ExamEnv *env = 0;
    T_ExamTest *test = 0;
    if (!menu)
        return 1;
    EX_ENV
    test = &env->test;
    if (!env->redo)
        return 0;
    if (!menu->inGroup) {
        NM_LONG first = 0;
        NM_LONG count = 0;
        NM_LONG group = 0;
        EX_GetCurExamRange(&first, &count, &group);
        if (menu->count > 0) {
            group++;
            if (group >= menu->count)
                group = 0;
            test->index = menu->first[group];
        }
    } else {
        NM_LONG first = 0;
        NM_LONG count = 0;
        NM_LONG group = 0;
        NM_LONG last = 0;
        NM_LONG min = 0;
        NM_LONG max = 0;
        NM_LONG pos = 0;
        EX_GetCurExamRange(&first, &count, &group);
        last = first + count - 1;
        min = 0;
        max = last - first;
        pos = test->index - first;
        pos += 4;
        if (pos > max) {
            while (pos >= min) {
                pos -= 4;
            }
            pos += 4;
        }
        test->index = first + pos;
    }
    EX_DrawScreen(menu);
    return 0;
}

NM_LONG EX_OnKeyLeft(T_ExamMenu *menu)
{
    T_ExamEnv *env = 0;
    T_ExamTest *test = 0;
    if (!menu)
        return 1;
    EX_ENV
    test = &env->test;
    if (!env->redo)
        return 0;
    if (menu->inGroup) {
        NM_LONG first = 0;
        NM_LONG count = 0;
        NM_LONG group = 0;
        NM_LONG last = 0;
        EX_GetCurExamRange(&first, &count, &group);
        last = first + count - 1;
        test->index--;
        if (test->index < first)
            test->index = last;
    }
    EX_DrawScreen(menu);
    return 0;
}

/* EX_MODE_SCAN: one entry in the results for an exercise with one question. */
static NM_LONG EX_ScanOne(NM_LONG kind)
{
    T_ExamEnv *env = 0;
    T_ExamResult *res = 0;
    NM_LONG index = 0;
    EX_ENV
    index = env->test.index;
    res = env->results[index];
    if (!res)
        return 1;
    memset(res, 0, sizeof(*res));
    res->number = env->test.number;
    res->sub = 0;
    res->addr = env->test.curAddr;
    res->kind = kind;
    env->test.index++;
    env->test.number++;
    return 0;
}

static void EX_ScanFillBlank(unsigned char *para)
{
    EX_ScanOne(EX_FILLBLANK);
}

static void EX_ScanChoice(unsigned char *para)
{
    EX_ScanOne(EX_CHOICE);
}

static void EX_ScanTorF(unsigned char *para)
{
    EX_ScanOne(EX_TORF);
}

static void EX_ScanListen(unsigned char *para)
{
    EX_ScanOne(EX_LISTEN);
}

/* The same for an exercise with several: their number is the first byte of the resource. */
static NM_LONG EX_ScanMany(NM_DWORD id, NM_LONG kind)
{
    FILE *fp = 0;
    unsigned char ret = 0;
    NM_LONG offset = 0;
    NM_LONG size = 0;
    unsigned char count[2] = { 0 };
    NM_LONG index = 0;
    NM_LONG i = 0;
    T_ExamEnv *env = 0;
    T_ExamResult *res = 0;
    EX_ENV
    ret = NM_GetResourcePtr(4, id, &fp, &offset, (NM_DWORD *)&size);
    if (ret)
        return ret;
    if (size <= 0)
        return 1;
    env->fp = fp;
    if (NM_FileSeek(fp, offset, 0) != 0)
        return 1;
    if (NM_FileRead(count, 1, 1, fp) != 1)
        return 1;
    index = env->test.index;
    for (i = 0; i < count[0]; i++) {
        res = env->results[index];
        if (!res)
            return 1;
        memset(res, 0, sizeof(*res));
        res->number = env->test.number;
        res->sub = i + 1;
        res->kind = kind;
        res->addr = env->test.curAddr;
        index++;
    }
    env->test.index += count[0];
    env->test.number++;
    return 0;
}

static NM_LONG EX_ScanMchoice(unsigned char *para)
{
    NM_DWORD id = 0;
    if (!para)
        return 1;
    id = NM_GETWORD(para);
    return EX_ScanMany(id, EX_MCHOICE);
}

static NM_LONG EX_ScanReading(unsigned char *para)
{
    NM_DWORD id = 0;
    if (!para)
        return 1;
    id = NM_GETWORD(para);
    return EX_ScanMany(id, EX_READING);
}

static NM_LONG EX_ScanUDF(unsigned char *para)
{
    NM_DWORD id = 0;
    if (!para)
        return 1;
    id = NM_GETWORD(para + 3);
    return EX_ScanMany(id, EX_UDF);
}

NM_LONG EX_InstModiFalse(unsigned char *para)
{
    NM_DWORD id = 0;
    if (!para)
        return 1;
    id = NM_GETWORD(para);
    return EX_ScanMany(id, EX_CORRECTION);
}

/* Fills the results: goes through the instructions from each address of the menu to the next
 * one. */
NM_LONG EX_InitExamList(T_ExamMenu *menu)
{
    NM_DWORD len;
    T_ExamEnv *env = 0;
    T_ExamTest *test = 0;
    unsigned char *para = 0;
    char *cmdBuf = 0;
    NM_DWORD kind;
    NM_LONG counts = 0;
    NM_LONG i = 0;
    unsigned char ret = 0;
    if (!menu)
        return 1;
    EX_ENV
    test = &env->test;
    if (!menu->addrs)
        return 1;
    counts = 0;
    for (i = 0; i < menu->count; i++)
        counts += menu->counts[i];
    ret = NM_GetCmdBuf((char **)&cmdBuf);
    if (ret)
        return ret;
    test->index = 0;
    test->number = 0;
    env->mode = EX_MODE_SCAN;
    i = 0;
    while (i < counts) {
        NM_DWORD startAddr = 0;
        NM_DWORD endAddr = 0;
        NM_DWORD addr = 0;
        NM_LONG any = 0;
        if (i <= 0 || menu->addrs[i] != menu->addrs[i - 1]) {
            startAddr = menu->addrs[i];
            endAddr = menu->endAddr;
            NM_LONG j = 0;
            for (j = i + 1; j < counts; j++) {
                if (menu->addrs[i] != menu->addrs[j]) {
                    endAddr = menu->addrs[j];
                    break;
                }
            }
            addr = startAddr;
            any = 0;
            while (1) {
                if (addr >= endAddr) {
                    if (any)
                        break;
                    EX_ScanOne(EX_EMPTY);
                } else {
                    ret = NM_ScanNepExamInst(addr, &len, &kind);
                    if (ret)
                        return ret;
                    para = (unsigned char *)(cmdBuf + addr + 4);
                    test->curAddr = addr;
                    switch ((NM_LONG)kind) {
                    case 1:
                        EX_ScanFillBlank(para);
                        any = 1;
                        break;
                    case 2:
                        EX_ScanChoice(para);
                        any = 1;
                        break;
                    case 3:
                        EX_ScanMchoice(para);
                        any = 1;
                        break;
                    case 4:
                        EX_ScanTorF(para);
                        any = 1;
                        break;
                    case 5:
                        EX_ScanListen(para);
                        any = 1;
                        break;
                    case 6:
                        EX_ScanReading(para);
                        any = 1;
                        break;
                    case 7:
                        EX_ScanUDF(para);
                        any = 1;
                        break;
                    case 8:
                        EX_InstModiFalse(para);
                        any = 1;
                    }
                    addr += len;
                    continue;
                }
                break;
            }
        }
        i++;
    }
    if (test->index != counts)
        return 3;
    test->count = (unsigned short)counts;
    test->index = 0;
    test->number = 0;
    env->mode = EX_MODE_TEST;
    return 0;
}

NM_LONG EX_OnKeyRight(T_ExamMenu *menu)
{
    T_ExamEnv *env = 0;
    T_ExamTest *test = 0;
    if (!menu)
        return 1;
    EX_ENV
    test = &env->test;
    if (!env->redo)
        return 0;
    if (menu->inGroup) {
        NM_LONG first = 0;
        NM_LONG count = 0;
        NM_LONG group = 0;
        NM_LONG last = 0;
        EX_GetCurExamRange(&first, &count, &group);
        last = first + count - 1;
        test->index++;
        if (last < test->index)
            test->index = first;
    }
    EX_DrawScreen(menu);
    return 0;
}

/* The resource: the number of groups; for each one its name and its addresses (offsets in the
 * resource, 2 bytes each) and how many addresses, 1 byte. An address has 3 bytes, 2 more are
 * skipped. */
NM_LONG EX_CreateExamMenu(T_ExamMenu *menu, unsigned char *para)
{
    T_ExamEnv *env = 0;
    T_ExamTest *test = 0;
    NM_LONG id = 0;
    FILE *fp = 0;
    NM_LONG offset = 0;
    NM_LONG size = 0;
    unsigned char *buf = 0;
    unsigned char *p = buf;
    NM_LONG i = 0;
    NM_LONG j = 0;
    NM_LONG counts = 0;
    NM_LONG n = 0;
    char *cmdBuf = 0;
    unsigned char ret = 0;
    if (!menu)
        return 1;
    if (!para)
        return 1;
    EX_ENV
    test = &env->test;
    EX_DestroyExamMenu(menu);
    ret = NM_GetCurCmdAddr(&menu->addr);
    if (ret)
        return ret;
    ret = NM_FindExamEndAddr(&menu->endAddr);
    if (ret)
        return ret;
    ret = NM_GetCmdBuf((char **)&cmdBuf);
    if (ret)
        return ret;
    id = NM_GETWORD(para);
    ret = NM_GetResourcePtr(4, id, &fp, &offset, (NM_DWORD *)&size);
    if (ret)
        return ret;
    if (size <= 0)
        return 0;
    env->fp = fp;
    buf = (unsigned char *)NM_Malloc(size);
    if (!buf)
        return 1;
    memset(buf, 0, size);
    if (EX_ReadNepFile(fp, offset, buf, size) != size) {
        EX_FREE(buf)
        return 5;
    }
    p = buf;
    menu->count = NM_GETWORD(p);
    p += 2;
    if (menu->count > 0) {
        counts = 0;
        for (i = 0; i < menu->count; i++) {
            p += 2;
            p += 2;
            menu->first[i] = (unsigned short)counts;
            menu->counts[i] = p[0];
            counts += menu->counts[i];
            p++;
        }
        if (counts > 0) {
            menu->addrs = (NM_DWORD *)NM_Malloc(counts * 4);
            if (menu->addrs) {
                memset(menu->addrs, 0, counts * 4);
                p = buf;
                p += 2;
                n = 0;
                for (i = 0; i < menu->count; i++) {
                    unsigned char *name = 0;
                    unsigned char *q = 0;
                    NM_LONG id = 0;
                    id = NM_GETWORD(p);
                    name = buf + id;
                    p += 2;
                    if (*(char *)name) {
                        menu->names[i] = (char *)NM_Malloc(strlen((char *)name) + 1);
                        if (!!menu->names[i])
                            strcpy(menu->names[i], (char *)name);
                    } else {
                        menu->names[i] = (char *)NM_Malloc(1);
                        menu->names[i][0] = 0;
                    }
                    id = NM_GETWORD(p);
                    q = buf + id;
                    p += 2;
                    j = 0;
                    while (j < menu->counts[i]) {
                        menu->addrs[n] = NM_Get3ByteToDWord(q);
                        q += 3;
                        q += 2;
                        j++;
                        n++;
                    }
                    p++;
                }
                EX_InitExamList(menu);
            }
        }
    }
    EX_FREE(buf)
    return 0;
}

NM_LONG EX_DestroyExamMenu(T_ExamMenu *menu)
{
    if (!menu)
        return 1;
    NM_LONG i = 0;
    for (i = 0; i < menu->count; i++)
        EX_FREE(menu->names[i])
    EX_FREE(menu->addrs)
    memset(menu, 0, sizeof(*menu));
    return 0;
}

NM_LONG EX_DrawScreen(T_ExamMenu *menu)
{
    T_ExamEnv *env = 0;
    QPainter *dc = 0;
    QPainter *dc2 = 0;
    if (!menu)
        return 1;
    EX_ENV
    dc2 = env->dc;
    if (env->dc) {
        dc = env->memDC;
    } else {
        dc = dc2;
    }
    NM_SetBrushColor(dc, 0xffffff);
    NM_FillBox(dc, 0, 0, menu->w, menu->h);
    if (!menu->inGroup) {
        EX_DrawMenu(menu, dc);
        if (menu->count == 1) {
            char text[20] = { 0 };
            NM_RECT rc = { 0 };
            NM_LONG fontH = 0;
            NM_LONG y = 0;
            fontH = NM_GetFontHeight(env->memDC);
            y = (NM_SCREEN_H - fontH) / 2;
            NM_SetRect(&rc, 0, y, 320, y + fontH);
            CTRL_TR(text, "start by enter key")
            NM_DrawText(dc, text, strlen(text), &rc, 12);
        }
    } else {
        EX_DrawExam(menu, dc);
    }
    if (dc != dc2)
        NM_BitBlt(dc, 0, 0, menu->w, menu->h, dc2, 0, 0, 0);
    return 0;
}

NM_LONG EX_OnMouseClick(T_ExamMenu *menu, NM_BOOL *done)
{
    T_MSG msg = { 0 };
    T_ExamEnv *env = 0;
    T_ExamTest *test = 0;
    unsigned char ret = 0;
    NM_LONG x = 0;
    NM_LONG y = 0;
    NM_LONG i = 0;
    NM_LONG hit = 0;
    *done = NM_FALSE;
    if (!menu)
        return 1;
    EX_ENV
    test = &env->test;
    if (!env->redo)
        return 0;
    ret = NM_PeekMessage(&msg);
    if (ret)
        return ret;
    if (msg.message != NM_MSG_LBUTTONDOWN)
        return 0;
    x = CTRL_X(msg.lParam);
    y = CTRL_Y(msg.lParam);
    if (!menu->inGroup) {
        NM_LONG first = 0;
        NM_LONG count = 0;
        NM_LONG group = 0;
        NM_LONG rowH = 0;
        EX_GetCurExamRange(&first, &count, &group);
        if (menu->count > 0) {
            rowH = menu->rowH - 1;
            for (i = 0; i < menu->count; i++) {
                NM_RECT rc;
                rc.left = 0;
                rc.right = 319;
                rc.top = i * rowH;
                rc.bottom = i * rowH + menu->rowH - 1;
                if (NM_PtInRect(&rc, x, y) != 0) {
                    group = i;
                    *done = NM_TRUE;
                    hit = 1;
                }
            }
            if (group >= menu->count)
                group = 0;
            test->index = menu->first[group];
        }
    } else {
        NM_LONG first = 0;
        NM_LONG count = 0;
        NM_LONG group = 0;
        NM_LONG last = 0;
        NM_LONG reserved = 0;
        NM_LONG reserved2 = 0;
        NM_LONG index = 0;
        NM_LONG row = 0;
        NM_LONG col = 0;
        NM_LONG i = 0;
        NM_RECT rc = { 0 };
        NM_LONG left = 0;
        NM_LONG top = 0;
        NM_LONG topRow = 0;
        NM_LONG cur = 0;
        NM_LONG start = 0;
        EX_GetCurExamRange(&first, &count, &group);
        cur = env->test.index;
        NM_LONG curRow = 0;
        curRow = (cur - first) / menu->cols;
        topRow = curRow - menu->rows + 2;
        if (topRow < 0)
            topRow = 0;
        start = menu->cols * topRow;
        last = first + count - 1;
        reserved = 0;
        reserved2 = last - first;
        index = first + start;
        i = start;
        top = menu->rowH;
        for (row = 0; row < menu->rows; row++, top += menu->rowH) {
            left = 0;
            for (col = 0; col < menu->cols; col++, left += menu->colW, i++) {
                if (i >= count)
                    break;
                rc.left = left;
                rc.right = left + menu->colW - 1;
                rc.top = top;
                rc.bottom = top + menu->rowH - 1;
                if (NM_PtInRect(&rc, x, y) != 0) {
                    index += row * 4 + col;
                    hit = 1;
                    goto found;
                }
            }
        }
found:
        if (hit)
            test->index = index;
    }
    if (hit) {
        EX_DrawScreen(menu);
        EX_OnKeyOk(menu);
    }
    return 0;
}

NM_LONG EX_DrawExam(T_ExamMenu *menu, QPainter *dc)
{
    T_ExamEnv *env = 0;
    NM_LONG i = 0;
    NM_LONG j = 0;
    NM_LONG n = 0;
    NM_LONG index = 0;
    NM_LONG first = 0;
    NM_LONG count = 0;
    NM_LONG group = 0;
    NM_LONG top = 0;
    NM_LONG start = 0;
    NM_LONG x = 0;
    NM_LONG y = 0;
    NM_RECT rc2 = { 0 };
    NM_RECT rc = { 0 };
    NM_DWORD oldColor = 0;
    if (!menu)
        return 1;
    EX_ENV
    EX_GetCurExamRange(&first, &count, &group);
    index = env->test.index;
    NM_LONG curRow = 0;
    curRow = (index - first) / menu->cols;
    top = curRow - menu->rows + 2;
    if (top < 0)
        top = 0;
    start = menu->cols * top;
    NM_SetBrushColor(dc, 0xffffff);
    NM_FillBox(dc, 0, 0, menu->w, menu->h);
    NM_SetPenColor(dc, 0);
    NM_SetTextColor(dc, 0);
    NM_SetBkColor(dc, 0xffffff);
    NM_FillBoxWithBitmap(dc, 0, 0, NM_SCREEN_W, NM_SCREEN_H, env->background);
    rc2.left = 0;
    rc2.right = menu->w - 1;
    rc2.top = 1;
    rc2.bottom = menu->rowH - 1;
    oldColor = NM_GetTextColor(dc);
    NM_SetTextColor(dc, 0x0000ff);
    NM_DrawText(dc, menu->names[group], -1, &rc2, 20);
    NM_SetTextColor(dc, oldColor);
    n = start;
    y = menu->rowH;
    i = 0;
    while (i < menu->rows) {
        x = 0;
        j = 0;
        while (j < menu->cols) {
            NM_LONG number = 0;
            NM_LONG sub = 0;
            unsigned char text[10] = { 0 };
            if (n >= count)
                break;
            rc.left = x;
            rc.right = menu->colW + x - 1;
            rc.top = y;
            rc.bottom = menu->rowH + y - 1;
            number = env->results[first + n]->number;
            sub = env->results[first + n]->sub;
            if (!sub) {
                sprintf((char *)text, "%d", number + 1);
            } else {
                sprintf((char *)text, "%d.%d", number + 1, sub);
            }
            NM_DrawText(dc, (char *)text, -1, &rc, 20);
            if (first + n == index) {
                NM_LONG rop = 0;
                NM_LONG k = 0;
                rop = NM_SetRasterOperation(dc, 2);
                NM_SetPenColor(dc, 0xffffff);
                for (k = y; k < menu->rowH + y; k++) {
                    NM_MoveTo(dc, x, k);
                    NM_LineTo(dc, menu->colW + x - 1, k);
                }
                NM_SetPenColor(dc, 0);
                NM_SetRasterOperation(dc, rop);
            }
            j++;
            x += menu->colW;
            n++;
        }
        i++;
        y += menu->rowH;
    }
    return 0;
}

NM_LONG EX_OnKeyOk(T_ExamMenu *menu)
{
    T_ExamEnv *env = 0;
    T_ExamTest *test = 0;
    if (!menu)
        return 1;
    EX_ENV
    test = &env->test;
    if (!env->redo)
        return 0;
    if (!menu->inGroup) {
        menu->inGroup = 1;
        EX_DrawScreen(menu);
    } else {
        NM_LONG index = 0;
        NM_LONG first = 0;
        NM_LONG count = 0;
        NM_LONG group = 0;
        NM_LONG last = 0;
        NM_LONG reserved = 0;
        if (!menu->addrs)
            return 1;
        EX_GetCurExamRange(&first, &count, &group);
        last = first + count - 1;
        index = test->index;
        if (index < first || index > last)
            return 0;
        menu->running = 0;
        test->index = index;
        test->number = env->results[index]->number;
        menu->sub = env->results[index]->sub - 1;
        if (menu->sub < 0)
            menu->sub = 0;
        menu->group = group;
        NM_ClearScreen();
        NM_SetCurCmdAddr(menu->addrs[index]);
        if (env->results[index]->kind == EX_EMPTY)
            test->index++;
    }
    return 0;
}

NM_LONG EX_OnKeyNo(T_ExamMenu *menu)
{
    T_ExamEnv *env = 0;
    T_ExamTest *test = 0;
    if (!menu)
        return 1;
    EX_ENV
    test = &env->test;
    if (!env->redo)
        return 0;
    if (!menu->inGroup) {
        menu->running = 0;
        env->test.index = env->test.count;
        NM_ClearScreen();
        NM_SetCurCmdAddr(menu->endAddr);
        return 0;
    }
    menu->inGroup = 0;
    EX_DrawScreen(menu);
    return 0;
}
