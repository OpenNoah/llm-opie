/*
 * richtext.cpp: rich text with questions in it.
 */
#include "exam.h"

NM_LONG RTE_Init(_T_RichTextExam *exam)
{
    if (!exam)
        return 1;
    exam->count = 0;
    exam->running = 0;
    exam->src = 0;
    exam->text = 0;
    exam->state = RTE_BROWSE;
    return 0;
}

NM_LONG RTE_InitExamNode(_T_RichTextExamNode *node, T_RowInfo *row)
{
    T_RowInfo *r = 0;
    _T_RichTextExamNode *n = 0;
    if (!row)
        return 1;
    if (!node)
        return 1;
    r = row;
    n = node;
    while (r && r->next) {
        if (r->link && n->id == r->link->id) {
            n->row = r;
            if (!n->next)
                break;
            n = n->next;
        }
        r = r->next;
    }
    return 0;
}

static NM_LONG RTE_FirstId(T_RowInfo *first, T_RowInfo *last)
{
    T_RowInfo *row = 0;
    NM_LONG id = 0;
    if (!first)
        return 1;
    if (!last)
        return 1;
    row = first;
    while (row != last) {
        if (row && row->link) {
            id = row->link->id;
            break;
        }
        row = row->next;
    }
    return id;
}

NM_LONG RTE_GetCurFoucsHeight(_T_RichTextExam *exam, T_RowInfo *row)
{
    NM_LONG h = 0;
    T_RowInfo *r = 0;
    if (!exam)
        return 1;
    if (!row)
        return 1;
    r = exam->first;
    while (r != row) {
        h += r->textH;
        r = r->next;
    }
    return h;
}

NM_LONG RTE_GetCurFoucsWidth(T_RowInfo *row)
{
    NM_LONG x = 0;
    if (!row)
        return 1;
    x = row->link->x;
    return x;
}

NM_LONG RTE_OnMsg(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_ExamEnv *env = 0;
    _T_RichTextExam *exam = 0;
    EX_ENV
    exam = &env->richText;
    switch (message) {
    case NM_MSG_KEYDOWN:
        switch (wParam) {
        case CTRL_KEY_DOWN:
            RTE_OnDown(exam);
            break;
        case CTRL_KEY_UP:
            RTE_OnUp(exam);
            break;
        case CTRL_KEY_LEFT:
            RTE_OnLeft(exam);
            break;
        case CTRL_KEY_RIGHT:
            RTE_OnRight(exam);
            break;
        case CTRL_KEY_NO:
            RTE_OnNo(exam);
            break;
        case CTRL_KEY_OK:
            RTE_OnOk(exam);
        }
    }
    return 0;
}

_T_RichTextExamNode *RTE_SearchExamNode(_T_RichTextExamNode *node, NM_LONG id)
{
    while (node && node->id != id) {
        node = node->next;
    }
    return node;
}

static NM_LONG RTE_TypeSet(_T_RichTextExam *exam)
{
    NM_LONG reserved = 0;
    NM_LONG reserved2 = 0;
    NM_DWORD textLen = 0;
    NM_DWORD pos = 0;
    unsigned char ret = 0;
    T_RowInfo *row = 0;
    NM_LONG fit;
    if (!exam)
        return 1;
    textLen = exam->textLen;
    while (pos < textLen) {
        ret = NM_RichText_Typeset(exam->memDC, exam->w, exam->text + pos, textLen - pos, 1, &row,
            &fit);
        if (ret)
            break;
        pos += fit;
        if (!exam->rows) {
            exam->first = row;
            exam->rows = exam->first;
            continue;
        }
        if (row->next)
            row = row->next;
    }
    exam->start = exam->first;
    return 0;
}

NM_LONG RTE_OnOk(_T_RichTextExam *exam)
{
    if (!exam)
        return 1;
    switch (exam->state) {
    case RTE_BROWSE:
        exam->state = RTE_SELECT;
        break;
    case RTE_SELECT:
        RTE_HadDoExam(exam);
        exam->state = RTE_DONE;
        break;
    case RTE_DONE:
        exam->state = RTE_BROWSE;
    }
    return RTE_DrawPage(exam);
}

/* Reads the resource and takes the answers out of the text. A mark is byte 11, a kind, its
 * data, byte 11: 16 a question (style, answer), 17 its explanation, 19 a hint, 21 the number of
 * questions, 22 and 23 skipped. Vendor bugs: an unknown mark is an endless loop with "hello
 * world" on the console; of the next node only the first 4 bytes are cleared; answers without
 * an end are read past the resource. */
NM_LONG RTE_Create(unsigned char *para, _T_RichTextExam *exam)
{
    NM_DWORD id = 0;
    FILE *fp = 0;
    NM_LONG offset = 0;
    NM_LONG size = 0;
    unsigned char *src = 0;
    unsigned char *p = 0;
    unsigned char *text = 0;
    NM_LONG i = 0;
    NM_LONG to = 0;
    NM_LONG nodeId = 0;
    NM_LONG reserved = 0;
    _T_RichTextExamNode *node = 0;
    if (!exam)
        return 1;
    RTE_Destroy(exam);
    exam->x = NM_GETHLWORD(para);
    exam->y = NM_GETHLWORD(para + 2);
    id = NM_GETWORD(para + 4);
    NM_GetResourcePtr(4, id, &fp, &offset, (NM_DWORD *)&size);
    if (NM_FileSeek(fp, offset, 0) != 0)
        return 1;
    exam->src = (unsigned char *)NM_Malloc(size + 1);
    if (!exam->src)
        return 1;
    memset(exam->src, 0, size + 1);
    exam->text = (unsigned char *)NM_Malloc(size + 1);
    if (!exam->text)
        return 1;
    memset(exam->text, 0, size + 1);
    text = exam->text;
    if (NM_FileRead(exam->src, size, 1, fp) != size) {
        RTE_Destroy(exam);
        return 1;
    }
#ifdef NOAH_HOST_PORT
    exam->src[size] = 11;       /* an end for a mark without one */
#endif
    src = exam->src;
    exam->nodes = (_T_RichTextExamNode *)NM_Malloc(sizeof(_T_RichTextExamNode));
    if (!exam->nodes)
        return 1;
    memset(exam->nodes, 0, sizeof(_T_RichTextExamNode));
    node = exam->nodes;
    exam->node = exam->nodes;
    while (i < size) {
        p = src + i;
        if (p[0] == 11) {
            if (p[1] == 16) {
                unsigned char *answer = 0;
                unsigned char *start = 0;
                NM_LONG len = 0;
                start = p;
                node->id = nodeId;
                node->style = (RTE_EXAMSTYLE)p[2];
                if (p[3] == 11) {
                    node->hasAnswer = 0;
                    i += 4;
                    continue;
                }
                node->hasAnswer = 1;
                p += 3;
                i += 3;
                nodeId++;
                answer = p;
#ifdef __mips__
                while (p[0] != 11) {
                    p++;
                    i++;
                }
                len = p - answer;
#else
                while (i < size && p[0] != 11) {
                    p++;
                    i++;
                }
                len = p - answer;
#endif
                memcpy(text + to, start, len + 4);
                to = len + to + 4;
                node->answer = (unsigned char *)NM_Malloc(len + 1);
                if (!node->answer)
                    return 1;
                memset(node->answer, 0, len + 1);
                memcpy(node->answer, answer, len);
                node->input = (unsigned char *)NM_Malloc(len + 1);
                if (!node->input)
                    return 1;
                memset(node->input, 0, len + 1);
                node->next = (_T_RichTextExamNode *)NM_Malloc(sizeof(_T_RichTextExamNode));
                if (!node->next)
                    return 1;
#ifdef __mips__
                memset(node->next, 0, 4);
#else
                memset(node->next, 0, sizeof(_T_RichTextExamNode));
#endif
                node->next->next = 0;
                exam->node = node;
                node = node->next;
                i++;
                continue;
            }
            if (p[1] == 17 && p[2] == 11) {
                unsigned char *end = 0;
                NM_LONG len = 0;
                end = p + 3;
#ifdef __mips__
                while (end[0] != 11) {
#else
                while (end < src + size && end[0] != 11) {
#endif
                    end++;
                }
                len = end - p - 3;
                exam->node->explain = (unsigned char *)NM_Malloc(len + 1);
                if (!exam->node->explain)
                    return 1;
                memset(exam->node->explain, 0, len + 1);
                memcpy(exam->node->explain, p + 3, len);
                i = len + i + 6;
                continue;
            }
            if (p[1] == 19 && p[2] == 11) {
                unsigned char *end = 0;
                NM_LONG len = 0;
                end = p + 3;
#ifdef __mips__
                while (end[0] != 11) {
#else
                while (end < src + size && end[0] != 11) {
#endif
                    end++;
                }
                len = end - p - 3;
                if (exam->node) {
                    exam->node->hint = (unsigned char *)NM_Malloc(len + 1);
                    if (!exam->node->hint)
                        return 1;
                    memset(exam->node->hint, 0, len + 1);
                    memcpy(exam->node->hint, p + 3, len);
                }
                i = len + i + 6;
                continue;
            }
            if (p[1] == 21 && p[3] == 11) {
                exam->count = p[2];
                i += 4;
                continue;
            }
            if (p[1] == 22) {
                p++;
                i++;
#ifdef __mips__
                while (p[0] != 11) {
                    p++;
                    i++;
                }
                i++;
#else
                while (i < size && p[0] != 11) {
                    p++;
                    i++;
                }
                i++;
#endif
                continue;
            }
            if (p[1] == 23 && p[2] == 11) {
                i += 3;
                continue;
            }
#ifdef NOAH_HOST_PORT
            i++;                /* passed over */
#else
            puts("hello world");
#ifndef __mips__
            i++;
#endif
#endif
            continue;           /* at the same place, for ever */
        }
        memcpy(text + to, src + i, 1);
        i++;
        to++;
    }
    exam->textLen = to;
    return 0;
}

NM_LONG RTE_InitDraw(_T_RichTextExam *exam)
{
    if (!exam)
        return 1;
    exam->dc = NM_GetDC(NM_GetWindow());
    exam->memDC = (QPainter *)NM_CreateCompatibleDCEx(exam->dc, NM_SCREEN_W, NM_SCREEN_H);
    if (!exam->memDC)
        return 1;
    exam->h = NM_SCREEN_H - exam->y;
    exam->w = NM_SCREEN_W - exam->x;
    exam->midX = exam->x + exam->w / 2;
    exam->midY = exam->y + exam->h / 2;
    exam->fontH = NM_GetFontHeight(exam->memDC);
    return 0;
}

T_RowInfo *RTE_SearchRowInfo(T_RowInfo *first, T_RowInfo *last, NM_LONG id)
{
    T_RowInfo *row = 0;
    T_LINK *link = 0;
    if (!first && !last)
        return 0;
    row = first;
    while (row && row != last) {
        link = row->link;
        if (link && link->id == id)
            break;
        row = row->next;
    }
    return row;
}

NM_LONG RTE_DrawPopScreen(_T_RichTextExam *exam)
{
    T_RowInfo *row = 0;
    NM_LONG reserved = 0;
    NM_LONG cur = 0;
    if (!exam)
        return 1;
    cur = exam->cur;
    row = RTE_SearchRowInfo(exam->first, exam->last, cur);
    if (row && row->link) {
        RTE_EXAMSTYLE style = RTE_NONE;
        RTE_STATE state = RTE_BROWSE;
        style = (RTE_EXAMSTYLE)row->link->type;
        state = (RTE_STATE)exam->state;
        switch (state) {
        case RTE_BROWSE: {
            NM_LONG id = 0;
            _T_RichTextExamNode *node = 0;
            id = row->link->id;
            node = RTE_SearchExamNode(exam->nodes, id);
            if (!node)
                return 1;
            RTE_DrawAllHadDoExam(exam);
            if (node->input[0]) {
                RTE_DrawHadDoFoucs(exam, row, style);
                break;
            }
            RTE_DrawFoucs(exam, row, style);
            break;
        }
        case RTE_SELECT:
            RTE_DrawSelPopScreen(exam, style);
            break;
        case RTE_DONE:
            RTE_DrawAllHadDoExam(exam);
        }
    }
    return 0;
}

NM_LONG RTE_DrawAllHadDoExam(_T_RichTextExam *exam)
{
    NM_LONG id = 0;
    _T_RichTextExamNode *node = 0;
    T_RowInfo *row = 0;
    if (!exam)
        return 1;
    id = RTE_FirstId(exam->first, exam->last);
    node = exam->nodes;
    row = exam->first;
    node = RTE_SearchExamNode(node, id);
    while (node && node->next && node->row != exam->last) {
        if (node->row && node->input[0])
            RTE_DrawHadDoScreen(exam, node, node->row, node->style);
        if (!node->next)
            break;
        node = node->next;
    }
    return 0;
}

NM_LONG RTE_OnNo(_T_RichTextExam *exam)
{
    if (!exam)
        return 1;
    if (exam->state == RTE_SELECT) {
        exam->state = RTE_BROWSE;
    } else if (exam->state == RTE_BROWSE)
        exam->running = 0;
    return RTE_DrawPage(exam);
}

T_RowInfo *RTE_SearchPage(T_RowInfo *row, NM_LONG id)
{
    T_RowInfo *r = 0;
    NM_LONG cur = 0;
    if (!row)
        return 0;
    r = row;
    while (r) {
        if (r->link) {
            cur = r->link->id;
            if (cur == id)
                break;
        }
        r = r->next;
    }
    return r;
}

static NM_LONG RTE_TextOut(QPainter *dc, NM_LONG x, NM_LONG y, unsigned char *text)
{
    NM_LONG w = 0;
    NM_RECT rc = { 0 };
    if (!text)
        return 1;
    NM_GetTextWidth(dc, text, strlen((char *)text), &w, 0);
    NM_SetRect(&rc, x, y, w + x, NM_GetFontHeight(dc) + y - 1);
    NM_DrawText(dc, (char *)text, strlen((char *)text), &rc, 4);
    return 0;
}

static void RTE_DrawMark(QPainter *dc, NM_LONG left, NM_LONG top, NM_LONG right, NM_LONG bottom,
                         NM_LONG yes)
{
    NM_Rectangle(dc, left, top, right, bottom);
    if (yes) {
        NM_LONG halfH = 0;
        NM_LONG halfW = 0;
        NM_LONG quarterW = 0;
        NM_LONG quarterH = 0;
        if (right > left) {
            halfW = (right - left) / 2;
            quarterW = halfW / 2;
        }
        if (bottom > top) {
            halfH = (bottom - top) / 2;
            quarterH = halfH / 2;
        }
        NM_MoveTo(dc, left + quarterW, top + halfH);
        NM_LineTo(dc, left + halfW, bottom - quarterH);
        NM_LineTo(dc, right - quarterW, top + quarterH);
    } else {
        NM_LONG d = (right - left) / 4;
        NM_MoveTo(dc, left + d, top + d);
        NM_LineTo(dc, right - d, bottom - d);
        NM_MoveTo(dc, left + d, bottom - d);
        NM_LineTo(dc, right - d, top + d);
    }
}

NM_LONG RTE_HadDoExam(_T_RichTextExam *exam)
{
    if (!exam)
        return 1;
    if (exam->state == RTE_SELECT) {
        RTE_EXAMSTYLE style = RTE_NONE;
        style = RTE_ExamStyle(exam);
        switch (style) {
        case RTE_SINGLE:
        case RTE_MULTI:
            return RTE_HadDoChoice(exam);
        case RTE_TORF:
            return RTE_HadDoTorF(exam);
        case RTE_FILL:
            return RTE_HadDoFB(exam);
        }
    }
    return 0;
}

static NM_LONG RTE_Invert(QPainter *dc, NM_LONG x, NM_LONG y, unsigned char *text)
{
    NM_LONG w = 0;
    NM_RECT rc = { 0 };
    NM_LONG rop = 0;
    NM_LONG i = 0;
    if (!text)
        return 1;
    NM_GetTextWidth(dc, text, strlen((char *)text), &w, 0);
    NM_SetRect(&rc, x, y, w + x, NM_GetFontHeight(dc) + y);
    rop = NM_SetRasterOperation(dc, 2);
    NM_SetPenColor(dc, 0xff0000);
    for (i = y; i < NM_GetFontHeight(dc) + y; i++) {
        NM_MoveTo(dc, x, i);
        NM_LineTo(dc, w + x - 1, i);
    }
    NM_SetPenColor(dc, 0);
    NM_SetRasterOperation(dc, rop);
    return 0;
}

NM_LONG RTE_Draw(_T_RichTextExam *exam)
{
    if (!exam)
        return 1;
    RTE_InitDraw(exam);
    RTE_TypeSet(exam);
    NM_SetBrushColor(exam->memDC, 0xffffff);
    NM_FillBox(exam->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
    return RTE_DrawPage(exam);
}

NM_LONG RTE_DrawFoucs(_T_RichTextExam *exam, T_RowInfo *row, RTE_EXAMSTYLE style)
{
    NM_LONG x = 0;
    NM_LONG y = 0;
    NM_LONG w = 0;
    NM_LONG h = 0;
    if (!exam)
        return 1;
    if (!row)
        return 1;
    x = RTE_GetCurFoucsWidth(row);
    x++;
    y = RTE_GetCurFoucsHeight(exam, row);
    y++;
    w = 10;
    h = row->textH - 2;
    switch (style) {
    case RTE_SINGLE:
    case RTE_MULTI:
    case RTE_FILL:
        EX_Reverse(exam->memDC, x, y, w, h);
        break;
    case RTE_TORF: {
        NM_LONG size = h - 3;
        x += 2;
        y += 2;
        NM_Rectangle(exam->memDC, x, y, x + size, y + size);
    }
    }
    return 0;
}

NM_LONG RTE_OnLeft(_T_RichTextExam *exam)
{
    if (!exam)
        return 1;
    if (exam->state == RTE_BROWSE || exam->state == RTE_DONE) {
        exam->cur--;
        if (exam->cur < 0) {
            exam->cur = 0;
            return 0;
        }
        _T_RichTextExamNode *node = 0;
        T_RowInfo *row = 0;
        NM_LONG shown = 0;
        node = RTE_SearchExamNode(exam->nodes, exam->cur);
        if (!node)
            return 1;
        row = exam->first;
        while (row && exam->last != row) {
            if (node->row == row) {
                shown = 1;
                break;
            }
            row = row->next;
        }
        if (!shown) {
            puts("find it");
            exam->first = node->row;
        }
    } else if (exam->state == RTE_SELECT) {
        exam->sel--;
        if (exam->sel < 0)
            exam->sel = 4;
    }
    return RTE_DrawPage(exam);
}

NM_LONG RTE_OnRight(_T_RichTextExam *exam)
{
    if (!exam)
        return 1;
    if (exam->state == RTE_BROWSE) {
        T_RowInfo *row = 0;
        exam->cur++;
        if (exam->cur >= exam->count) {
            exam->cur = 0;
            row = RTE_SearchPage(exam->start, exam->cur);
            if (!row)
                return 1;
            exam->first = row;
        } else {
            T_RowInfo *r = 0;
            T_RowInfo *last = 0;
            NM_LONG shown = 0;
            _T_RichTextExamNode *node = 0;
            node = RTE_SearchExamNode(exam->nodes, exam->cur);
            if (!node)
                return 1;
            row = node->row;
            r = exam->first;
            last = exam->last;
            while (r && r != last) {
                if (r == row) {
                    shown = 1;
                    break;
                }
                r = r->next;
            }
            if (!shown)
                exam->first = row;
        }
    } else if (exam->state == RTE_SELECT) {
        exam->sel++;
        if (exam->sel >= 5)
            exam->sel = 0;
    }
    return RTE_DrawPage(exam);
}

NM_LONG RTE_OnDown(_T_RichTextExam *exam)
{
    if (!exam)
        return 1;
    if (exam->state == RTE_BROWSE) {
        RTE_FrowardLine(exam);
    } else if (exam->state == RTE_SELECT) {
        RTE_EXAMSTYLE style = RTE_NONE;
        style = RTE_ExamStyle(exam);
        switch (style) {
        case RTE_SINGLE:
        case RTE_MULTI:
            EX_IGNORE(style)
            break;
        case RTE_TORF:
            exam->sel++;
            if (exam->sel >= 2)
                exam->sel = 0;
        }
    }
    return RTE_DrawPage(exam);
}

NM_LONG RTE_DrawPage(_T_RichTextExam *exam)
{
    unsigned char *text = 0;
    NM_LONG x = 0;
    NM_LONG y = 0;
    unsigned short h = 0;
    unsigned short w = 0;
    NM_RECT rc = { 0, 0, 0, 0 };
    NM_LONG reserved;
    if (!exam)
        return 1;
    text = exam->text;
    NM_SetBrushColor(exam->memDC, 0xffffff);
    NM_FillBox(exam->memDC, exam->x, exam->y, exam->w, exam->h);
    exam->last = exam->first;
    x = exam->x;
    y = exam->y;
    while (y < 240 && exam->last) {
        NM_SetRect(&rc, x, y, 319, 239);
        NM_RichText_Textout(exam->memDC, &rc, text + exam->last->offset, exam->last->len,
            exam->last, &w, &h);
        if (!h)
            break;
        y += h;
        if (!exam->last->next)
            break;
        exam->last = exam->last->next;
    }
    RTE_DrawPopScreen(exam);
    NM_BitBlt(exam->memDC, exam->x, exam->y, 0, 0, exam->dc, exam->x, exam->y, 0);
    return 0;
}

NM_LONG RTE_OnUp(_T_RichTextExam *exam)
{
    if (!exam)
        return 1;
    if (exam->state == RTE_BROWSE) {
        RTE_BackLine(exam);
    } else if (exam->state == RTE_SELECT) {
        RTE_EXAMSTYLE style = RTE_NONE;
        style = RTE_ExamStyle(exam);
        switch (style) {
        case RTE_SINGLE:
        case RTE_MULTI:
            EX_IGNORE(style)
            break;
        case RTE_TORF:
            exam->sel--;
            if (exam->sel < 0)
                exam->sel = 1;
        }
    }
    return RTE_DrawPage(exam);
}

RTE_EXAMSTYLE RTE_ExamStyle(_T_RichTextExam *exam)
{
    NM_LONG cur = 0;
    T_RowInfo *row = 0;
    RTE_EXAMSTYLE style = RTE_NONE;
    cur = exam->cur;
    row = RTE_SearchRowInfo(exam->first, exam->last, cur);
    style = (RTE_EXAMSTYLE)row->link->type;
    return style;
}

NM_LONG RTE_DrawHadDoFoucs(_T_RichTextExam *exam, T_RowInfo *row, RTE_EXAMSTYLE style)
{
    NM_LONG x = 0;
    NM_LONG y = 0;
    if (!exam)
        return 1;
    if (!row)
        return 1;
    x = RTE_GetCurFoucsWidth(row);
    y = RTE_GetCurFoucsHeight(exam, row);
    switch (style) {
    case RTE_SINGLE:
    case RTE_MULTI: {
        NM_LONG id = 0;
        _T_RichTextExamNode *node = 0;
        id = row->link->id;
        node = RTE_SearchExamNode(exam->nodes, id);
        RTE_Invert(exam->memDC, x, y, node->input);
        break;
    }
    case RTE_TORF: {
        NM_LONG size = row->textH - 5;
        NM_LONG rop = 0;
        NM_LONG i = 0;
        x += 3;
        y += 3;
        rop = NM_SetRasterOperation(exam->memDC, 2);
        NM_SetPenColor(exam->memDC, 0xff0000);
        for (i = y; i < y + size; i++) {
            NM_MoveTo(exam->memDC, x, i);
            NM_LineTo(exam->memDC, x + size - 1, i);
        }
        NM_SetPenColor(exam->memDC, 0);
        NM_SetRasterOperation(exam->memDC, rop);
    }
    }
    return 0;
}

NM_LONG RTE_DrawSelPopScreen(_T_RichTextExam *exam, RTE_EXAMSTYLE style)
{
    NM_RECT rc = { 0 };
    NM_LONG i = 0;
    switch (style) {
    case RTE_SINGLE:
    case RTE_MULTI: {
        NM_LONG charW = 0;
        NM_LONG w = 0;
        NM_LONG x = 0;
        NM_LONG y = 0;
        NM_LONG fontH = 0;
        NM_RECT reserved = { 0 };
        const char *letters[5] = { "A", "B", "C", "D", "E" };
        unsigned char *all = (unsigned char *)"ABCDE";
        fontH = exam->fontH;
        NM_GetTextWidth(exam->memDC, (unsigned char *)"A", 1, &charW, 0);
        NM_GetTextWidth(exam->memDC, all, strlen((char *)all), &w, 0);
        w = w >= exam->w ? exam->w : w;
        x = exam->x + (exam->w - w) / 2;
        y = exam->y - fontH / 2 + (exam->h - fontH) / 2;
        NM_SetBrushColor(exam->memDC, 0xffffff);
        NM_FillBox(exam->memDC, x - 2, y - 2, w + 4, fontH + 4);
        NM_SetPenColor(exam->memDC, 0);
        NM_Rectangle(exam->memDC, x - 2, y - 2, w + x + 2, y + fontH + 2);
        for (i = 0; i < 5; i++) {
            NM_SetRect(&rc, charW * i + x, y, charW * i + x + charW, y + fontH);
            if (exam->sel == i) {
                NM_SetBkColor(exam->memDC, 0);
                NM_SetTextColor(exam->memDC, 0xffffff);
                NM_DrawText(exam->memDC, (char *)letters[i], -1, &rc, 4);
            } else {
                NM_SetBkColor(exam->memDC, 0xffffff);
                NM_SetTextColor(exam->memDC, 0);
                NM_DrawText(exam->memDC, (char *)letters[i], -1, &rc, 4);
            }
        }
        break;
    }
    case RTE_TORF: {
        NM_LONG left = 0;
        NM_LONG top = 0;
        NM_LONG right = 0;
        NM_LONG bottom = 0;
        NM_LONG w = 0;
        NM_LONG rowH = 0;
        const char *names[2] = { "\325\375\310\267", "\264\355\316\363" };
        NM_GetTextWidth(exam->memDC, (unsigned char *)names[0], strlen(names[0]), &w, 0);
        left = exam->midX - w / 2;
        top = exam->midY - exam->fontH;
        right = exam->midX + w / 2;
        bottom = exam->midY + exam->fontH;
        rowH = exam->fontH + 2;
        NM_SetRect(&rc, left, top, right, bottom);
        NM_SetBrushColor(exam->memDC, 0xffffff);
        NM_FillBox(exam->memDC, left, top, w, rowH * 2);
        NM_SetPenColor(exam->memDC, 0);
        NM_Rectangle(exam->memDC, left - 2, top - 2, right + 2, bottom + 2);
        for (i = 0; i < 2; i++) {
            NM_SetRect(&rc, left, rowH * i + top, rowH * 2 + left, top + rowH + rowH * i);
            if (exam->sel == i) {
                NM_SetBkColor(exam->memDC, 0);
                NM_SetTextColor(exam->memDC, 0xffffff);
                NM_DrawText(exam->memDC, (char *)names[i], -1, &rc, 4);
            } else {
                NM_SetBkColor(exam->memDC, 0xffffff);
                NM_SetTextColor(exam->memDC, 0);
                NM_DrawText(exam->memDC, (char *)names[i], -1, &rc, 4);
            }
        }
    }
    }
    return 0;
}

NM_LONG RTE_HadDoMchoice(_T_RichTextExam *exam)
{
    return 0;
}

NM_LONG RTE_FrowardLine(_T_RichTextExam *exam)
{
    T_RowInfo *row = 0;
    if (!exam)
        return 1;
    if (!exam->first)
        return 1;
    if (!exam->last)
        return 1;
    row = forwardRow(exam->first, exam->last, (unsigned short)exam->h);
    if (!row)
        return 0;
    exam->first = row;
    return RTE_DrawPage(exam);
}

NM_LONG RTE_FreeExamNode(_T_RichTextExamNode *node)
{
    if (!node)
        return 1;
    EX_FREE(node->answer)
    EX_FREE(node->hint)
    EX_FREE(node->explain)
    EX_FREE(node->input)
    EX_FREE(node)
    return 0;
}

NM_LONG RTE_BackLine(_T_RichTextExam *exam)
{
    T_RowInfo *row = 0;
    if (!exam)
        return 1;
    if (!exam->first)
        return 1;
    if (!exam->last)
        return 1;
    row = backwardRow(exam->first, exam->last, (unsigned short)exam->h);
    if (!row)
        return 0;
    exam->first = row;
    return RTE_DrawPage(exam);
}

NM_LONG RTE_DrawHadDoScreen(_T_RichTextExam *exam, _T_RichTextExamNode *node, T_RowInfo *row,
                            RTE_EXAMSTYLE style)
{
    NM_LONG x;
    NM_LONG y = 0;
    NM_LONG id = 0;
    unsigned char reserved = 0;
    if (!exam)
        return 1;
    if (!row)
        return 1;
    if (!node)
        return 1;
    x = RTE_GetCurFoucsWidth(row);
    y = RTE_GetCurFoucsHeight(exam, row);
    id = node->id;
    switch (style) {
    case RTE_SINGLE:
    case RTE_MULTI:
        RTE_TextOut(exam->memDC, x, y, node->input);
        break;
    case RTE_TORF: {
        NM_LONG size = row->textH - 5;
        NM_LONG right = 0;
        x += 3;
        y += 3;
        right = node->right;
        RTE_DrawMark(exam->memDC, x, y, x + size, y + size, right);
    }
    }
    exam->state = RTE_BROWSE;
    return 0;
}

NM_LONG RTE_HadDoFB(_T_RichTextExam *exam)
{
    return 0;
}

NM_LONG RTE_FrowardPage(_T_RichTextExam *exam)
{
    T_RowInfo *row = 0;
    if (!exam)
        return 1;
    if (!exam->first)
        return 1;
    if (!exam->last)
        return 1;
    row = forwardPage(exam->first, exam->last, (unsigned short)exam->h);
    if (!row)
        return 0;
    exam->first = row;
    return RTE_DrawPage(exam);
}

NM_LONG RTE_Destroy(_T_RichTextExam *exam)
{
    if (!exam)
        return 1;
    EX_FREE(exam->src)
    EX_FREE(exam->text)
    if (exam->rows) {
        T_RowInfo *row = 0;
        T_RowInfo *old = 0;
        row = exam->rows;
        while (row) {
            old = row;
            row = row->next;
            freeRtRow(old);
        }
    }
    if (exam->nodes) {
        _T_RichTextExamNode *node = 0;
        _T_RichTextExamNode *oldNode = 0;
        node = exam->nodes;
        while (node) {
            oldNode = node;
            node = node->next;
            RTE_FreeExamNode(oldNode);
        }
    }
    if (exam->dc) {
        NM_ReleaseDC(exam->dc);
        exam->dc = 0;
    }
    if (exam->memDC) {
        NM_DeleteMemDC(exam->memDC);
        exam->memDC = 0;
    }
    return 0;
}

NM_LONG RTE_BackPage(_T_RichTextExam *exam)
{
    T_RowInfo *row = 0;
    if (!exam)
        return 1;
    if (!exam->first)
        return 1;
    if (!exam->last)
        return 1;
    row = backwardPage(exam->first, exam->last, (unsigned short)exam->h);
    if (!row)
        return 0;
    exam->first = row;
    return RTE_DrawPage(exam);
}

NM_LONG RichTextExam(unsigned char *para)
{
    T_ExamEnv *env = 0;
    _T_RichTextExam *exam = 0;
    EX_ENV
    exam = &env->richText;
    RTE_Init(exam);
    RTE_Create(para, exam);
    RTE_Draw(exam);
    RTE_InitExamNode(exam->nodes, exam->start);
    env->kind = EX_RICHTEXT;
    exam->running = 1;
    while (1) {
        if (!exam->running)
            break;
        NM_NeplayerProcess();
    }
    RTE_Destroy(exam);
    return 0;
}

NM_LONG RTE_HadDoChoice(_T_RichTextExam *exam)
{
    _T_RichTextExamNode *node = 0;
    const char *letters[5] = { "A", "B", "C", "D", "E" };
    if (!exam)
        return 1;
    node = RTE_SearchExamNode(exam->nodes, exam->cur);
    if (node) {
        strcpy((char *)node->input, letters[exam->sel]);
        node->right = strcasecmp((char *)node->answer, (char *)node->input) == 0 ? 1 : 0;
    }
    exam->sel = 0;
    return 0;
}

NM_LONG RTE_HadDoTorF(_T_RichTextExam *exam)
{
    _T_RichTextExamNode *node = 0;
    if (!exam)
        return 1;
    node = RTE_SearchExamNode(exam->nodes, exam->cur);
    if (node) {
        sprintf((char *)node->input, "%c", exam->sel == 0 ? 'T' : 'F');
        node->right = strcasecmp((char *)node->answer, (char *)node->input) == 0 ? 1 : 0;
    }
    exam->sel = 0;
    return 0;
}
