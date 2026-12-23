/*
 * tool.cpp: small functions the others use.
 */
#include "ctrl.h"

NM_DWORD NM_ReadNepFile(FILE *fp, NM_DWORD offset, unsigned char *buf, NM_DWORD len)
{
    NM_DWORD n = 0;

    if (NM_FileSeek(fp, offset, SEEK_SET) != 0)
        return -1;
    n = NM_FileRead(buf, 1, len, fp);
    return n;
}

/* Is there a key among the messages that is not one of A, @, ;, < and 176? */
NM_LONG IsAnyKeyPressed()
{
    unsigned char status = 0;
    T_MSG msg;
    NM_LONG key;
    NM_DWORD cmd;

    status = NM_PeekMessage(&msg);
    if (!status && (msg.message == NM_MSG_KEYDOWN || msg.message == NM_MSG_COMMAND)) {
        key = -1;
        if (msg.message == NM_MSG_COMMAND) {
            cmd = 0;
            NM_DWORD cmdKey = 0;
            cmd = (short)msg.wParam;
            if (NM_Command2Key(cmd, &cmdKey) == 0)
                key = cmdKey;
        } else {
            if (msg.wParam != 'A' && msg.wParam != '@' && msg.wParam != ';' && msg.wParam != '<' && msg.wParam != 176)
                key = msg.wParam;
        }
        if (key != -1)
            return 1;
    }
    return 0;
}

/* A triangle as high as r */
void DrawArrow(QPainter *dc, NM_RECT *r, ARROW_TYPE type)
{
    NM_RECT rc;
    NM_LONG w = 0;
    NM_LONG h = 0;

    if (!r)
        return;
    rc = *r;
    if (rc.left > rc.right) {
        NM_LONG t = rc.left;
        rc.left = rc.right;
        rc.right = t;
    }
    if (rc.top > rc.bottom) {
        NM_LONG t = rc.top;
        rc.top = rc.bottom;
        rc.bottom = t;
    }
    w = rc.right - rc.left + 1;
    h = rc.bottom - rc.top + 1;
    NM_SetPenColor(dc, 0);
    if (type == ARROW_LEFT || type == ARROW_RIGHT) {
        NM_LONG x = 0;
        NM_LONG step = 0;
        NM_LONG top = 0;
        NM_LONG bottom = 0;
        top = rc.top + 2;
        bottom = rc.bottom - 2;
        if (type == ARROW_LEFT) {
            x = rc.left + h;
            step = -1;
        } else {
            x = rc.right - h;
            step = 1;
        }
        while (bottom >= top) {
            NM_MoveTo(dc, x, top);
            NM_LineTo(dc, x, bottom);
            x += step;
            top++;
            bottom--;
        }
    }
}

NM_LONG NM_Command2Key(NM_DWORD cmd, NM_DWORD *key)
{
    *key = -1;
    switch (cmd) {
    case 1003:
        *key = 200;
        break;
    case 1004:
        *key = 201;
        break;
    case NM_CMD_NEXT_TAG:
        *key = 205;
        break;
    case NM_CMD_PREV_TAG:
        *key = 206;
        break;
    case 1008:
        *key = 207;
        break;
    }
    if (*key == (NM_DWORD)-1)
        return CTRL_BAD_INDEX;
    return CTRL_SUCCESS;
}
