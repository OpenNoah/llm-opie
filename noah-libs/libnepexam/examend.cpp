/*
 * examend.cpp: the end of a test: menus, results, statistics, answers, explanations.
 */
#include "exam.h"

#define EE_SPACE 6              /* between the rows of the two menus */

/* a menu's rows names[] at x, y, the row cur inverted */
#define EE_DRAW_MENU(count, widths, rowTop, rowBottom) \
    NM_SetBrushColor(env->memDC, 0xffffff); \
    NM_SetPenColor(env->memDC, 0); \
    NM_SetTextColor(env->memDC, 0); \
    NM_SetBkColor(env->memDC, 0xffffff); \
    for (i = 0; i < count; i++) { \
        rc.left = x; \
        rc.top = rowTop; \
        rc.right = x + widths[i]; \
        rc.bottom = rowBottom; \
        NM_DrawText(env->memDC, names[i], strlen(names[i]), &rc, 9); \
        if (i == cur) { \
            NM_LONG j = 0; \
            NM_LONG rop = 0; \
            rop = NM_SetRasterOperation(env->memDC, 2); \
            NM_SetPenColor(env->memDC, 0xffffff); \
            for (j = rc.top; j < rc.bottom; j++) { \
                NM_MoveTo(env->memDC, rc.left, j); \
                NM_LineTo(env->memDC, rc.right, j); \
            } \
            NM_SetPenColor(env->memDC, 0); \
            NM_SetRasterOperation(env->memDC, rop); \
        } \
    }

/* the row of a menu below the pen */
#define EE_CLICK_MENU(count, menuX, menuY, widths, sel) \
    NM_LONG j = 0; \
    NM_RECT rc = { 0 }; \
    NM_LONG left = 0; \
    NM_LONG top = 0; \
    NM_LONG old = 0; \
    left = end->menuX; \
    top = end->menuY; \
    old = env->end.sel; \
    for (j = 0; j < count; j++) { \
        rc.left = left; \
        rc.top = top + j * (fontH + space); \
        rc.right = left + widths[j]; \
        rc.bottom = top + (j + 1) * fontH + j * space; \
        if (NM_PtInRect(&rc, x, y) != 0) { \
            env->end.sel = j; \
            *done = NM_TRUE; \
            break; \
        } \
    }

/* The questions of an exercise with several share the explanation of the last one. */
void EX_EE_SetExplainAddr()
{
    NM_LONG start = 0;
    NM_LONG i = 0;
    NM_LONG j = 0;
    unsigned short count = 0;
    NM_LONG kind = 0;
    NM_DWORD explain = 0;
    T_ExamEnv *env = 0;
    T_ExamTest *test = 0;
    env = EX_GetExamEnvPtr();
    if (env) {
        test = &env->test;
        test->explained = 1;
        count = env->test.count;
        while (i < count) {
            kind = env->results[start]->kind;
            if (kind == EX_READING || kind == EX_MCHOICE || kind == EX_CORRECTION
                || kind == EX_UDF || kind == EX_CHOICE) {
                if (env->results[i]->explain) {
                    explain = 0;
                    explain = env->results[i]->explain;
                }
#ifdef NOAH_HOST_PORT
                if (i + 1 >= count || env->results[start]->number != env->results[i + 1]->number) {
#else
                if (!(env->results[start]->number == env->results[i + 1]->number)) {
#endif
                    if (explain) {
                        for (j = start; j < i; j++)
                            env->results[j]->explain = explain;
                    }
                    start = i + 1;
                }
            } else {
                start++;
            }
            i++;
        }
    }
}

NM_LONG EX_EE_DrawFirstScreen(NM_LONG sel)
{
    char names[4][30] = { 0 };
    NM_LONG i = 0;
    NM_LONG cur = 0;
    NM_LONG fontH = 0;
    NM_RECT rc = { 0 };
    NM_LONG space = EE_SPACE;
    NM_LONG x = 0;
    NM_LONG y = 0;
    NM_RECT reserved = { 0 };
    NM_LONG reserved2 = 0;
    NM_LONG rowH = 0;
    T_ExamEnv *env = 0;
    T_ExamEndMenus *end = 0;
    EX_ENV
    end = &env->end;
    x = end->firstX;
    y = end->firstY;
    fontH = end->fontH;
    NM_SetBrushColor(env->memDC, 0xffffff);
    NM_FillBox(env->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
    NM_FillBoxWithBitmap(env->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H, env->background);
    cur = env->end.firstSel;
    rowH = fontH + space;
    CTRL_TR(names[0], "1.status")
    CTRL_TR(names[1], "2.stat")
    CTRL_TR(names[2], "3.redo")
    CTRL_TR(names[3], "4.over")
    EE_DRAW_MENU(4, end->firstW, i * rowH + y, i * rowH + fontH + y)
    NM_SetTextColor(env->memDC, 0);
    NM_SetBkColor(env->memDC, 0xffffff);
    EX_SHOW
    return 0;
}

NM_LONG EX_EE_SeeAnswer()
{
    T_ExamEnv *env = 0;
    NM_DWORD addrs = 0;
    T_ExamResult *res = 0;
    NM_LONG index = 0;
    EX_ENV
    index = env->test.index;
    if (index < 0 || index >= 200)
        return 1;
    res = env->results[index];
    env->mode = EX_MODE_ANSWER;
    env->test.screen = EX_SCREEN_STATUS;
    if (env->redo) {
        addrs = env->menu.addrs[index];
    } else {
        addrs = res->addr;
    }
    if (addrs != 0xffffff) {
        env->test.running = 0;
        NM_ClearScreen();
        return NM_SetCurCmdAddr(addrs);
    }
    return 0;
}

NM_LONG EX_EE_OnKeyOK()
{
    T_ExamEnv *env = 0;
    T_ExamTest *test = 0;
    EX_ENV
    test = &env->test;
    switch (test->screen) {
    case EX_SCREEN_FIRST:
        switch (env->end.firstSel) {
        case 0:
            if (env->redo) {
                test->screen = EX_SCREEN_GROUPS;
                EX_EE_DrawMenuScreen();
                break;
            }
            test->screen = EX_SCREEN_STATUS;
            EX_EE_DrawTwoScreen();
            break;
        case 1:
            test->screen = EX_SCREEN_STAT;
            EX_EE_DrawStatScreen();
            break;
        case 2: {
            NM_DWORD startAddr = 0;
            startAddr = test->startAddr;
            env->mode = EX_MODE_TEST;
            EX_DestructExam();
            EX_ConstructExam();
            env->test.running = 0;
            NM_ClearScreen();
            return NM_SetCurCmdAddr(startAddr);
        }
        case 3:
            EX_EE_OVEREXAM();
            break;
        }
        break;
    case EX_SCREEN_STATUS:
        test->screen = EX_SCREEN_QUESTION;
        env->end.questionSel = 0;
        EX_EE_DrawThreeScreen(0);
        break;
    case EX_SCREEN_QUESTION: {
        NM_LONG questionSel = env->end.questionSel;
        switch (questionSel) {
        case 0:
            return EX_EE_SeeAnswer();
        case 1:
            return EX_EE_SeeExplain();
        case 2:
            return EX_EE_ChangeError();
        }
        break;
    }
    case EX_SCREEN_STAT:
        EX_IGNORE(test)
        break;
    case EX_SCREEN_GROUPS:
        test->screen = EX_SCREEN_STATUS;
        EX_EE_DrawTwoScreen();
    }
    return 0;
}

NM_LONG EX_EE_SeeExplain()
{
    T_ExamEnv *env = 0;
    T_ExamTest *test = 0;
    NM_LONG index = 0;
    NM_DWORD explain = 0;
    EX_ENV
    test = &env->test;
    env->mode = EX_MODE_ANSWER;
    index = test->index;
    explain = env->results[index]->explain;
    env->test.screen = EX_SCREEN_STATUS;
    if (explain) {
        env->test.running = 0;
        NM_ClearScreen();
        return NM_SetCurCmdAddr(explain);
    }
    EX_EE_DrawNoExplain();
    env->test.running = 0;
    NM_ClearScreen();
    return NM_SetCurCmdAddr(test->endAddr);
}

NM_LONG EX_EE_ChangeError()
{
    T_ExamEnv *env = 0;
    T_ExamResult *res = 0;
    T_ExamTest *test = 0;
    NM_LONG index = 0;
    EX_ENV
    env->mode = EX_MODE_CORRECT;
    test = &env->test;
    index = env->test.index;
    if (index < 0 || index >= 200)
        return 1;
    res = env->results[index];
    if (!res)
        return 1;
    if (res->right != EX_RIGHT) {
        NM_DWORD addr = 0;
        env->mode = EX_MODE_CORRECT;
        env->test.running = 0;
        test->screen = EX_SCREEN_STATUS;
        if (env->redo) {
            addr = env->menu.addrs[index];
        } else {
            addr = res->addr;
        }
        if (addr == EX_NO_ADDR)
            return 1;
        NM_ClearScreen();
        return NM_SetCurCmdAddr(addr);
    } else {
        NM_RECT rc = { 0 };
        NM_LONG fontH = 0;
        NM_LONG y = 0;
        NM_DWORD ms = 3000;
        fontH = NM_GetFontHeight(env->memDC);
        y = (NM_SCREEN_H - fontH) / 2;
        NM_SetRect(&rc, 0, y, 320, y + fontH);
        NM_SetBrushColor(env->memDC, 0xffffff);
        NM_FillBox(env->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
        NM_SetTextColor(env->memDC, 0);
        NM_SetBkColor(env->memDC, 0xffffff);
        char text[30] = { 0 };
        CTRL_TR(text, "do right")
        NM_DrawText(env->memDC, text, strlen(text), &rc, 12);
        EX_SHOW
        EX_Delay(ms);
        env->test.running = 0;
        test->screen = EX_SCREEN_STATUS;
        NM_ClearScreen();
        return NM_SetCurCmdAddr(test->endAddr);
    }
}

NM_LONG EX_EE_DrawMenuScreen()
{
    T_ExamEnv *env = 0;
    T_ExamMenu *menu = 0;
    QPainter *dc = 0;
    QPainter *dc2 = 0;
    NM_LONG i = 0;
    NM_LONG reserved = 0;
    NM_LONG first = 0;
    NM_LONG count = 0;
    NM_LONG group = 0;
    NM_LONG fontH = 0;
    NM_LONG rows = 0;
    NM_LONG y = 0;
    NM_RECT rc = { 0 };
    NM_LONG rop = 0;
    EX_ENV
    menu = &env->menu;
    if (!env->redo)
        return 0;
    EX_GetCurExamRange(&first, &count, &group);
    dc2 = env->dc;
    dc = env->memDC;
    fontH = NM_GetFontHeight(dc) + 2;
    rows = NM_SCREEN_H / fontH;
    NM_SetBrushColor(dc, 0xffffff);
    NM_FillBox(dc, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
    NM_FillBoxWithBitmap(env->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H, env->background);
    NM_SetPenColor(dc, 0);
    NM_SetTextColor(dc, 0);
    NM_SetBkColor(dc, 0xffffff);
    reserved = 0;
    y = 0;
    i = 0;
    while (i < rows) {
        if (i >= menu->count)
            break;
        rc.left = 0;
        rc.right = 319;
        rc.top = y;
        rc.bottom = y + fontH - 1;
        NM_DrawText(dc, menu->names[i], -1, &rc, 33);
        if (i == group) {
            NM_LONG j = 0;
            rop = NM_SetRasterOperation(dc, 2);
            NM_SetPenColor(dc, 0xffffff);
            for (j = y; j < y + fontH; j++) {
                NM_MoveTo(dc, 0, j);
                NM_LineTo(dc, 319, j);
            }
            NM_SetPenColor(dc, 0);
            NM_SetRasterOperation(dc, rop);
        }
        i++;
        y += fontH;
    }
    NM_BitBlt(dc, 0, 0, 0, 0, dc2, 0, 0, 0);
    return 0;
}

NM_LONG EX_EE_DrawThreeScreen(NM_LONG sel)
{
    char names[3][30] = { 0 };
    NM_LONG i = 0;
    NM_LONG cur = 0;
    T_ExamEnv *env = 0;
    T_ExamEndMenus *end = 0;
    NM_LONG fontH = 0;
    NM_LONG x = 0;
    NM_LONG y = 0;
    NM_LONG space = EE_SPACE;
    NM_RECT rc = { 0 };
    EX_ENV
    end = &env->end;
    fontH = end->fontH;
    NM_SetBrushColor(env->memDC, 0xffffff);
    NM_FillBox(env->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
    NM_FillBoxWithBitmap(env->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H, env->background);
    cur = env->end.questionSel;
    x = end->questionX;
    y = end->questionY;
    CTRL_TR(names[0], "1.see answer")
    CTRL_TR(names[1], "2.explain")
    CTRL_TR(names[2], "3.change error")
    EE_DRAW_MENU(3, end->questionW, y + i * (fontH + space), y + (i + 1) * fontH + i * space)
    EX_SHOW
    return 0;
}

NM_LONG EX_EE_OnMsgThree(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_ExamEnv *env = 0;
    NM_LONG questionSel = 0;
    EX_ENV
    switch (message) {
    case NM_MSG_KEYDOWN:
        switch (wParam) {
        case CTRL_KEY_DOWN:
            env->end.questionSel++;
            questionSel = env->end.questionSel;
            if (questionSel < 3) {
                EX_EE_DrawThreeScreen(questionSel);
                break;
            }
            if (questionSel < 3)
                break;
            env->end.questionSel = 0;
            EX_EE_DrawThreeScreen(1);
            break;
        case CTRL_KEY_UP:
            env->end.questionSel--;
            questionSel = env->end.questionSel;
            if (questionSel >= 0) {
                EX_EE_DrawThreeScreen(questionSel);
                break;
            }
            env->end.questionSel = 2;
            EX_EE_DrawThreeScreen(env->end.questionSel);
            break;
        case '1':
            env->end.questionSel = 0;
            return EX_EE_SeeAnswer();
        case '2':
            env->end.questionSel = 1;
            return EX_EE_SeeExplain();
        case '3':
            env->end.questionSel = 2;
            return EX_EE_ChangeError();
        }
    }
    return 0;
}

/* where the two menus go */
NM_LONG EX_InitExamEnd()
{
    T_ExamEnv *env = 0;
    T_ExamEndMenus *end = 0;
    T_ExamTest *test = 0;
    unsigned char first[4][30] = { 0 };
    unsigned char question[3][30] = { 0 };
    NM_LONG i = 0;
    NM_LONG len = 0;
    NM_LONG space = EE_SPACE;
    EX_ENV
    test = &env->test;
    test->laidOut = 1;
    end = &env->end;
    end->fontH = NM_GetFontHeight(env->memDC);
    end->firstY = (NM_SCREEN_H - (end->fontH * 4 + space * 3)) / 2;
    end->questionY = (NM_SCREEN_H - (end->fontH * 3 + space * 2)) / 2;
    CTRL_TR((char *)first[0], "1.status")
    CTRL_TR((char *)first[1], "2.stat")
    CTRL_TR((char *)first[2], "3.redo")
    CTRL_TR((char *)first[3], "4.over")
    CTRL_TR((char *)question[0], "1.see answer")
    CTRL_TR((char *)question[1], "2.explain")
    CTRL_TR((char *)question[2], "3.change error")
    for (i = 0; i < 4; i++) {
        len = strlen((char *)first[i]);
        NM_GetTextWidth(env->memDC, first[i], len, &end->firstW[i], 0);
    }
    end->firstX = (NM_SCREEN_W - end->firstW[0]) / 2;
    for (i = 0; i < 3; i++) {
        len = strlen((char *)question[i]);
        NM_GetTextWidth(env->memDC, question[i], len, &end->questionW[i], 0);
    }
    end->questionX = (NM_SCREEN_W - end->questionW[0]) / 2;
    return 0;
}

NM_LONG EX_EE_OnMsgMenu(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_ExamEnv *env = 0;
    T_ExamTest *test = 0;
    T_ExamMenu *menu = 0;
    EX_ENV
    test = &env->test;
    menu = &env->menu;
    if (!env->redo)
        return 0;
    switch (message) {
    case NM_MSG_KEYDOWN:
        switch (wParam) {
        case CTRL_KEY_UP: {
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
            EX_EE_DrawMenuScreen();
            break;
        }
        case CTRL_KEY_DOWN: {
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
            EX_EE_DrawMenuScreen();
        }
        }
    }
    return 0;
}

NM_LONG EX_EE_OnKeyNO()
{
    T_ExamEnv *env = 0;
    EX_ENV
    if (env->test.screen == EX_SCREEN_FIRST) {
        EX_EE_OVEREXAM();
        env->test.running = 0;
    } else if (env->test.screen == EX_SCREEN_STATUS) {
        if (env->redo) {
            env->test.screen = EX_SCREEN_GROUPS;
            EX_EE_DrawMenuScreen();
        } else {
            env->test.screen = EX_SCREEN_FIRST;
            EX_EE_DrawFirstScreen(0);
        }
    } else if (env->test.screen == EX_SCREEN_QUESTION) {
        env->test.screen = EX_SCREEN_STATUS;
        EX_EE_DrawTwoScreen();
    } else if (env->test.screen == EX_SCREEN_STAT) {
        env->test.screen = EX_SCREEN_FIRST;
        EX_EE_DrawFirstScreen(0);
    } else if (env->test.screen == EX_SCREEN_GROUPS) {
        env->test.screen = EX_SCREEN_FIRST;
        EX_EE_DrawFirstScreen(0);
    }
    return 0;
}

/* all questions of the group, right or wrong */
NM_LONG EX_EE_DrawTwoScreen()
{
    T_ExamEnv *env = 0;
    QPainter *dc = 0;
    QPainter *screen = 0;
    NM_LONG row = 0;
    NM_LONG col = 0;
    NM_LONG i = 0;
    NM_LONG cur = 0;
    NM_LONG first = 0;
    NM_LONG count = 0;
    NM_LONG group = 0;
    NM_LONG top = 0;
    NM_LONG start = 0;
    NM_LONG rowH = 0;
    NM_LONG rows = 0;
    NM_LONG colW = 0;
    NM_LONG cols = 0;
    NM_LONG x = 0;
    NM_LONG y = 0;
    NM_RECT title = { 0 };
    NM_RECT rc = { 0 };
    NM_RECT mark = { 0 };
    NM_DWORD oldColor = 0;
    EX_ENV
    screen = env->dc;
    dc = env->memDC;
    rowH = NM_GetFontHeight(dc) + 2;
    rows = NM_SCREEN_H / rowH;
    cols = 4;
    colW = NM_SCREEN_W / cols;
    EX_GetCurExamRange(&first, &count, &group);
    cur = env->test.index;
    NM_LONG curRow = 0;
    curRow = (cur - first) / cols;
    if (env->redo)
        top = curRow - rows + 2;
    else
        top = curRow - rows + 1;
    if (top < 0)
        top = 0;
    start = top * cols;
    NM_SetBrushColor(dc, 0xffffff);
    NM_FillBox(dc, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
    NM_FillBoxWithBitmap(env->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H, env->background);
    NM_SetPenColor(dc, 0);
    NM_SetTextColor(dc, 0);
    NM_SetBkColor(dc, 0xffffff);
    row = 0;
    y = 0;
    if (env->redo) {
        title.left = 0;
        title.right = 319;
        title.top = 1;
        title.bottom = rowH - 1;
        oldColor = NM_GetTextColor(dc);
        NM_SetTextColor(dc, 0x0000ff);
        NM_DrawText(dc, env->menu.names[group], -1, &title, 20);
        NM_SetTextColor(dc, oldColor);
        row++;
        y += rowH;
    }
    for (i = start; row < rows; row++, y += rowH) {
        x = 0;
        for (col = 0; col < cols; col++, x += colW, i++) {
            NM_LONG number = 0;
            NM_LONG sub = 0;
            unsigned char text[10] = { 0 };
            NM_LONG right = 0;
            if (i >= count)
                break;
            rc.left = x;
            rc.right = colW + x - 1;
            rc.top = y;
            rc.bottom = rowH + y - 1;
            rc.left += 2;
            mark = rc;
            mark.left = mark.right - rowH - 1;
            mark.top = mark.bottom - rowH - 1;
            mark.left += 5;
            mark.right -= 5;
            mark.top += 5;
            mark.bottom -= 5;
            number = env->results[first + i]->number;
            sub = env->results[first + i]->sub;
            if (!sub)
                sprintf((char *)text, "%d", number + 1);
            else
                sprintf((char *)text, "%d.%d", number + 1, sub);
            if (env->results[first + i]->right == EX_RIGHT)
                right = 1;
            else
                right = 0;
            if (first + i == cur) {
                NM_LONG rop = 0;
                NM_LONG j = 0;
                rop = NM_SetRasterOperation(dc, 0);
                NM_SetPenColor(dc, 0x808080);
                for (j = y; j < y + rowH; j++) {
                    NM_MoveTo(dc, x, j);
                    NM_LineTo(dc, x + colW - 1, j);
                }
                NM_SetRasterOperation(dc, rop);
                NM_SetTextColor(dc, 0xffffff);
                NM_SetBkColor(dc, 0);
            } else {
                NM_SetTextColor(dc, 0);
                NM_SetBkColor(dc, 0xffffff);
            }
            NM_TextOut(dc, rc.left, rc.top, (char *)text);
            if (right) {
                NM_LONG pen = NM_GetPenColor(dc);
                NM_SetPenColor(dc, 0x00ff00);
                NM_MoveTo(dc, mark.left, mark.top + (mark.bottom - mark.top + 1) / 2);
                NM_LineTo(dc, mark.left + (mark.right - mark.left + 1) / 2 - 1, mark.bottom);
                NM_LineTo(dc, mark.right, mark.top);
                NM_SetPenColor(dc, pen);
            } else {
                NM_LONG pen = NM_GetPenColor(dc);
                NM_SetPenColor(dc, 0xff0000);
                NM_MoveTo(dc, mark.left, mark.top);
                NM_LineTo(dc, mark.right, mark.bottom);
                NM_MoveTo(dc, mark.right, mark.top);
                NM_LineTo(dc, mark.left, mark.bottom);
                NM_SetPenColor(dc, pen);
            }
        }
    }
    NM_BitBlt(dc, 0, 0, 0, 0, screen, 0, 0, 0);
    return 0;
}

NM_LONG EX_EE_OnMsgFirst(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_ExamEnv *env = 0;
    NM_LONG firstSel = 0;
    EX_ENV
    switch (message) {
    case NM_MSG_KEYDOWN:
        switch (wParam) {
        case CTRL_KEY_DOWN:
            env->end.firstSel++;
            firstSel = env->end.firstSel;
            if (firstSel < 4) {
                EX_EE_DrawFirstScreen(firstSel);
                break;
            }
            if (firstSel < 4)
                break;
            env->end.firstSel = 0;
            EX_EE_DrawFirstScreen(1);
            break;
        case CTRL_KEY_UP:
            env->end.firstSel--;
            firstSel = env->end.firstSel;
            if (firstSel >= 0) {
                EX_EE_DrawFirstScreen(firstSel);
                break;
            }
            env->end.firstSel = 3;
            firstSel = env->end.firstSel;
            EX_EE_DrawFirstScreen(firstSel);
            break;
        case '1':
            env->end.firstSel = 0;
            env->test.screen = EX_SCREEN_STATUS;
            EX_EE_DrawTwoScreen();
            break;
        case '2':
            env->end.firstSel = 1;
            env->test.screen = EX_SCREEN_STAT;
            EX_EE_DrawStatScreen();
            break;
        case '3': {
            NM_DWORD startAddr = 0;
            env->end.firstSel = 2;
            startAddr = env->test.startAddr;
            env->mode = EX_MODE_TEST;
            EX_DestructExam();
            EX_ConstructExam();
            env->test.running = 0;
            NM_ClearScreen();
            return NM_SetCurCmdAddr(startAddr);
        }
        case '4':
            EX_EE_OVEREXAM();
        }
    }
    return 0;
}

NM_LONG EX_EE_OnMsgTwo(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_ExamEnv *env = 0;
    T_ExamTest *test = 0;
    NM_LONG first = 0;
    NM_LONG count = 0;
    NM_LONG group = 0;
    NM_LONG last = 0;
    EX_ENV
    test = &env->test;
    EX_GetCurExamRange(&first, &count, &group);
    last = first + count - 1;
    switch (message) {
    case NM_MSG_KEYDOWN:
        switch (wParam) {
        case CTRL_KEY_LEFT:
            test->index--;
            if (test->index < first)
                test->index = last;
            EX_EE_DrawTwoScreen();
            break;
        case CTRL_KEY_RIGHT:
            test->index++;
            if (last < test->index)
                test->index = first;
            EX_EE_DrawTwoScreen();
            break;
        case CTRL_KEY_UP: {
            NM_LONG min = 0;
            NM_LONG max = 0;
            NM_LONG pos = 0;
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
            EX_EE_DrawTwoScreen();
            break;
        }
        case CTRL_KEY_DOWN: {
            NM_LONG min = 0;
            NM_LONG max = 0;
            NM_LONG pos = 0;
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
            EX_EE_DrawTwoScreen();
        }
        }
    }
    return 0;
}

NM_LONG EX_EE_DrawStatScreen()
{
    NM_RECT rc = { 0 };
    unsigned short count = 0;
    unsigned short right = 0;
    unsigned short wrong = 0;
    NM_LONG space = EE_SPACE;
    unsigned char i = 0;
    NM_LONG w = 0;
    char text[48] = { 0 };
    char number[10] = { 0 };
    char number2[10] = { 0 };
    char unit[10] = { 0 };
    NM_LONG fontH = 0;
    NM_LONG len = 0;
    NM_LONG x = 0;
    NM_LONG y = 0;
    T_ExamEnv *env = 0;
    EX_ENV
    fontH = NM_GetFontHeight(env->memDC);
    EX_CLEAR
    y = (NM_SCREEN_H - (fontH * 2 + space)) / 2;
    count = env->test.count;
    for (i = 0; i < count; i++) {
        unsigned char result = EX_NOT_DONE;
        if (env->results[i]->kind != EX_EMPTY) {
            result = env->results[i]->right;
            if (result == EX_RIGHT)
                right++;
            else
                wrong++;
        }
    }
    CTRL_TR(text, "right")
    sprintf(number, "%d", right);
    strcat(text, number);
    CTRL_TR(unit, "num")
    strcat(text, unit);
    len = strlen(text);
    NM_GetTextWidth(env->memDC, (unsigned char *)text, len, &w, 0);
    x = (NM_SCREEN_W - w) / 2;
    rc.left = x;
    rc.top = y;
    rc.right = x + w;
    rc.bottom = y + fontH;
    NM_DrawText(env->memDC, text, strlen(text), &rc, 9);
    memset(text, 0, sizeof(text));
    CTRL_TR(text, "wrong")
    sprintf(number2, "%d", wrong);
    strcat(text, number2);
    strcat(text, unit);
    len = strlen(text);
    NM_GetTextWidth(env->memDC, (unsigned char *)text, len, &w, 0);
    x = (NM_SCREEN_W - w) / 2;
    rc.left = x;
    rc.top = y + space + fontH;
    rc.right = x + w;
    rc.bottom = fontH * 2 + y + space;
    NM_DrawText(env->memDC, text, strlen(text), &rc, 9);
    EX_SHOW
    return 0;
}

NM_LONG EX_EE_DrawNoExplain()
{
    NM_RECT rc = { 0 };
    T_ExamEnv *env = 0;
    T_ExamResult *res = 0;
    NM_LONG index = 0;
    NM_LONG fontH = 0;
    NM_LONG y = 0;
    EX_ENV
    fontH = NM_GetFontHeight(env->memDC);
    y = (NM_SCREEN_H - fontH) / 2;
    NM_SetRect(&rc, 0, y, 320, y + fontH);
    NM_SetBrushColor(env->memDC, 0xffffff);
    NM_FillBox(env->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
    NM_FillBoxWithBitmap(env->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H, env->background);
    index = env->test.index;
    if (index < 0 || index >= 200)
        return 1;
    res = env->results[index];
    if (!res)
        return 1;
    if (!res->explain) {
        NM_DWORD ms = 3000;
        char text[30] = { 0 };
        CTRL_TR(text, "no explain")
        NM_DrawText(env->memDC, text, strlen(text), &rc, 12);
        EX_SHOW
        EX_Delay(ms);
    }
    return 0;
}

NM_LONG EX_ExamEnd(unsigned char *para)
{
    T_MSG msg = { 0 };
    unsigned char screen = 0;
    NM_BOOL done = NM_FALSE;
    unsigned char ret = 0;
    T_ExamEnv *env = 0;
    T_ExamTest *test = 0;
    EX_ENV
    test = &env->test;
    if (test->index >= test->count) {
        test->index = 0;
    } else if (env->redo && env->mode == EX_MODE_TEST) {
        NM_SetCurCmdAddr(env->menu.addr);
        NM_ClearScreen();
        return 0;
    }
    if (!test->laidOut)
        EX_InitExamEnd();
    if (!test->explained)
        EX_EE_SetExplainAddr();
    NM_GetCurCmdAddr(&test->endAddr);
    env->kind = EX_END;
    screen = test->screen;
    if (test->timer) {
        NM_Delete_Timer(test->timer);
        test->timer = 0;
    }
    switch (screen) {
    case EX_SCREEN_FIRST:
        EX_EE_DrawFirstScreen(0);
        break;
    case EX_SCREEN_STATUS:
        EX_EE_DrawTwoScreen();
        break;
    case EX_SCREEN_QUESTION:
        EX_EE_DrawThreeScreen(1);
        break;
    case EX_SCREEN_STAT:
        EX_EE_DrawStatScreen();
        break;
    case EX_SCREEN_GROUPS:
        EX_EE_DrawMenuScreen();
    }
    env->test.running = 1;
    msg.message = NM_MSG_KEYDOWN;
    while (1) {
        CTRL_WAIT(env->test.running)
        CTRL_IF_KEY(msg, CTRL_KEY_OK)
            EX_EE_OnKeyOK();
        CTRL_IF_KEY(msg, CTRL_KEY_NO)
            EX_EE_OnKeyNO();
        if (NM_PeekMessage(&msg) == 0) {
            if (msg.message == NM_MSG_LBUTTONDOWN) {
                done = NM_FALSE;
                ret = EX_EE_OnMouseClick(&done);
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

NM_LONG EX_EE_OnMsg(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_MSG msg;
    T_ExamEnv *env = 0;
    unsigned char screen = 0;
    EX_ENV
    if (!env->test.running)
        return 0;
    screen = env->test.screen;
    switch (message) {
    case NM_MSG_COMMAND:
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
            env->test.running = 0;
        }
    }
    switch (screen) {
    case EX_SCREEN_FIRST:
        EX_EE_OnMsgFirst(hwnd, message, wParam, lParam);
        break;
    case EX_SCREEN_STATUS:
        EX_EE_OnMsgTwo(hwnd, message, wParam, lParam);
        break;
    case EX_SCREEN_QUESTION:
        EX_EE_OnMsgThree(hwnd, message, wParam, lParam);
        break;
    case EX_SCREEN_STAT:
        EX_IGNORE(screen)
        break;
    case EX_SCREEN_GROUPS:
        EX_EE_OnMsgMenu(hwnd, message, wParam, lParam);
    }
    return 0;
}

NM_LONG EX_EE_OnMouseClick(NM_BOOL *done)
{
    T_MSG msg = { 0 };
    T_ExamEnv *env = 0;
    T_ExamTest *test = 0;
    T_ExamEndMenus *end = 0;
    unsigned char ret = 0;
    NM_LONG x = 0;
    NM_LONG y = 0;
    NM_LONG i = 0;
    NM_LONG fontH = 0;
    NM_LONG space = EE_SPACE;
    *done = NM_FALSE;
    EX_ENV
    fontH = NM_GetFontHeight(env->memDC);
    test = &env->test;
    end = &env->end;
    ret = NM_PeekMessage(&msg);
    if (ret)
        return ret;
    if (msg.message != NM_MSG_LBUTTONDOWN)
        return 0;
    x = CTRL_X(msg.lParam);
    y = CTRL_Y(msg.lParam);
    switch (test->screen) {
    case EX_SCREEN_FIRST: {
        EE_CLICK_MENU(4, firstX, firstY, env->end.firstW, firstSel)
        if (*done && env->end.firstSel != old)
            EX_EE_DrawFirstScreen(env->end.firstSel);
        break;
    }
    case EX_SCREEN_STATUS: {
        NM_LONG first = 0;
        NM_LONG count = 0;
        NM_LONG group = 0;
        NM_LONG last = 0;
        NM_LONG reserved = 0;
        NM_LONG reserved2 = 0;
        NM_LONG hit = 0;
        NM_LONG row = 0;
        NM_LONG col = 0;
        NM_LONG i = 0;
        NM_RECT rc = { 0 };
        NM_LONG left = 0;
        NM_LONG top = 0;
        NM_LONG topRow = 0;
        NM_LONG cur = 0;
        NM_LONG start = 0;
        NM_LONG rows = 0;
        NM_LONG cols = 0;
        NM_LONG colW = 0;
        QPainter *dc = 0;
        NM_LONG old = 0;
        old = test->index;
        dc = env->memDC;
        fontH += 2;
        rows = NM_SCREEN_H / fontH;
        cols = 4;
        colW = NM_SCREEN_W / cols;
        EX_GetCurExamRange(&first, &count, &group);
        cur = env->test.index;
        NM_LONG curRow = 0;
        curRow = (cur - first) / cols;
        if (env->redo)
            topRow = curRow - rows + 2;
        else
            topRow = curRow - rows + 1;
        if (topRow < 0)
            topRow = 0;
        start = topRow * cols;
        last = first + count - 1;
        reserved = 0;
        reserved2 = last - first;
        hit = first + start;
        i = start;
        if (env->redo)
            top = fontH;
        for (row = 0; row < rows; row++, top += fontH) {
            left = 0;
            for (col = 0; col < cols; col++, left += colW, i++) {
                if (i >= count)
                    break;
                rc.left = left;
                rc.right = colW + left - 1;
                rc.top = top;
                rc.bottom = fontH + top - 1;
                if (NM_PtInRect(&rc, x, y) != 0) {
                    hit += row * 4 + col;
                    *done = NM_TRUE;
                    goto found;
                }
            }
        }
found:
        if (*done && old != hit) {
            test->index = hit;
            EX_EE_DrawTwoScreen();
        }
        break;
    }
    case EX_SCREEN_QUESTION: {
        EE_CLICK_MENU(3, questionX, questionY, end->questionW, questionSel)
        if (*done && env->end.questionSel != old)
            EX_EE_DrawThreeScreen(env->end.questionSel);
        break;
    }
    case EX_SCREEN_GROUPS: {
        NM_LONG first = 0;
        NM_LONG count = 0;
        NM_LONG group = 0;
        NM_LONG rowH = 0;
        T_ExamMenu *menu = 0;
        EX_GetCurExamRange(&first, &count, &group);
        menu = &env->menu;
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
                    break;
                }
            }
            if (group >= menu->count)
                group = 0;
            test->index = menu->first[group];
            if (*done)
                EX_EE_DrawMenuScreen();
        }
    }
    }
    if (*done)
        EX_EE_OnKeyOK();
    return 0;
}

NM_LONG EX_EE_OVEREXAM()
{
    T_ExamEnv *env = 0;
    EX_ENV
    env->mode = EX_MODE_PRACTICE;
    env->redo = 0;
    env->soundType = 0;
    env->kind = 0;
    env->menu.inited = 0;
    env->soundOn = 0;
    env->test.running = 0;
    EX_DestroyExamMenu(&env->menu);
    return 0;
}
