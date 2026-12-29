/*
 * inst.cpp: the instructions as the engine calls them.
 *
 * NM_Inst<name>100() gets the parameters of a movie "V1.00" as the instruction wants
 * them. In older movies a coordinate has one byte: NM_Inst<name>() makes the new form
 * from the old one.
 */
#include <string.h>
#include "norctrl.h"

#define NOR_INST(name, call) \
    unsigned char NM_Inst##name(unsigned char *para) \
    { \
        return call; \
    }
#define NOR_INST_VOID(name, call) \
    unsigned char NM_Inst##name(unsigned char *para) \
    { \
        call; \
        return NOR_SUCCESS; \
    }
/* convert: from para to buf, size bytes. finish: ends with return */
#define NOR_INST_OLD(name, size, convert, finish) \
    unsigned char NM_Inst##name(unsigned char *para) \
    { \
        unsigned char buf[size] = { 0 }; \
        if (!para) \
            return NOR_FAIL; \
        convert \
        finish \
    }
/* a coordinate, high byte first; the high byte of buf is 0 already */
#define NOR_WORD(to, from) buf[(to) + 1] = para[from];
#define NOR_BYTE(to, from) buf[to] = para[from];
#define NOR_BYTES(to, from, n) memcpy(buf + (to), para + (from), n);
#define NOR_RECT NOR_WORD(0, 0) NOR_WORD(2, 1) NOR_WORD(4, 2) NOR_WORD(6, 3)

/* the first byte is the number of the copy */
#define NOR_NUMBER_RECT NOR_BYTE(0, 0) NOR_WORD(1, 1) NOR_BYTE(4, 2) NOR_WORD(5, 3) NOR_BYTE(8, 4)

/* The instructions with a text at the end, from byte old of the old form and byte new_ of
 * the new one. vendor: strlen() comes before the check of para */
#ifdef __mips__
#define NOR_CHECK_PARA
#else
#define NOR_CHECK_PARA if (!para) return NOR_FAIL;
#endif
#define NOR_TEXT_BUFFER(old, new_) \
    NOR_CHECK_PARA \
    buf = (unsigned char *)NM_Malloc(strlen((char *)para + (old)) + (new_) + 2); \
    memset(buf, 0, strlen((char *)para + (old)) + (new_) + 2); \
    if (!para) \
        return NOR_FAIL; \
    NOR_RECT
#define NOR_COPY_TEXT(old, new_) strcpy((char *)buf + (new_), (char *)para + (old));

extern "C" {
NOR_INST(PlayMidi, NM_PlayMIDI(para))
NOR_INST(PlaySound, NM_PlaySound(para))
NOR_INST_VOID(ClearScr, NM_ClearScr())

/* 7 bytes and the places of the track; the new form has 4 bytes for each. The length of the
 * instruction, which the engine keeps before para, is changed for the time of the call. */
unsigned char NM_InstTrackDIB(unsigned char *para)
{
    unsigned char *buf = 0;
    NM_DWORD i = 0;
    NM_DWORD n = 0;
    unsigned short len = 0;
    unsigned char status = 0;

    if (!para)
        return NOR_FAIL;
    n = NM_GetCurCmdBufLen() - 11;
    buf = (unsigned char *)NM_Malloc(n * 4 + 7);
    memset(buf, 0, n * 4 + 7);
    len = NM_GetCurCmdBufLen() + n;
    *((unsigned short *)para - 1) = len;
    memcpy(buf, para, 7);
    for (i = 0; i < n; i++)
        buf[i * 4 + 7] = para[i + 7];
    status = NM_Track_DIB(buf);
    len -= n;
    *((unsigned short *)para - 1) = len;
    NM_Free(buf);
    return status;
}

NOR_INST_VOID(StopBG_DIB, NM_Stop_BG_DIB(para))
NOR_INST(RestoreScr, NM_Restore_Src(para))
NOR_INST(SoftGray_Pic, NM_SoftGray_DIB(para))

/* 3 bytes and 9 for each picture, of which 2 are coordinates: 11 in the new form */
unsigned char NM_InstBGCarton(unsigned char *para)
{
    unsigned char *buf = 0;
    unsigned char count = 0;
    unsigned char status = 0;
    NM_LONG i = 0;

    if (!para)
        return NOR_FAIL;
    count = para[1];
    buf = (unsigned char *)NM_Malloc(count * 11 + 3);
    memset(buf, 0, count * 11 + 3);
    memcpy(buf, para, 3);
    for (i = 0; i < count; i++) {
        NOR_BYTES(i * 11 + 3, i * 9 + 3, 2)
        NOR_WORD(i * 11 + 5, i * 9 + 5)
        NOR_WORD(i * 11 + 7, i * 9 + 6)
        NOR_BYTES(i * 11 + 9, i * 9 + 7, 5)
    }
    status = NM_BG_Carton(buf);
    NM_Free(buf);
    return status;
}

unsigned char NM_InstDrawText(unsigned char *para)
{
    unsigned char *buf = 0;

    NOR_TEXT_BUFFER(4, 8)
    NOR_COPY_TEXT(4, 8)
    NM_PDrawText(buf);
    NM_Free(buf);
    return NOR_SUCCESS;
}

unsigned char NM_InstDrawTextEx(unsigned char *para)
{
    unsigned char status = 0;
    unsigned char *buf = 0;

    NOR_TEXT_BUFFER(9, 13)
    NOR_BYTES(8, 4, 5)
    NOR_COPY_TEXT(9, 13)
    status = NM_PDrawTextEX(buf);
    NM_Free(buf);
    return status;
}

unsigned char NM_InstScroll_Text(unsigned char *para)
{
    unsigned char status = 0;
    unsigned char *buf = 0;

    NOR_TEXT_BUFFER(10, 15)
    NOR_BYTES(8, 4, 2)
    NOR_WORD(10, 6)
    NOR_BYTES(12, 7, 3)
    NOR_COPY_TEXT(10, 15)
    status = NM_Scroll_Text(buf);
    NM_Free(buf);
    return status;
}

NOR_INST(StopSound, NM_StopBgSound())
NOR_INST_VOID(StopBG, NM_StopBgSound(); NM_Break_BG_DIB(para))
NOR_INST(WaitBgEnd, NM_WaitBgFinish(para[0]))
NOR_INST(PlayMedia, NM_PlayMedia(para))
NOR_INST_VOID(BreakBgDibClr, NM_Break_BG_DIB(para))
NOR_INST(RecordSound, NM_RecordSound(para))
NOR_INST(ReplaySound, NM_ReplayRecord(para))
NOR_INST_OLD(DrawDIB, 6, NOR_BYTES(0, 0, 2) NOR_WORD(2, 2) NOR_WORD(4, 3), return NM_DrawDIB(buf);)
NOR_INST(DrawDIB100, NM_DrawDIB(para))
NOR_INST_OLD(DrawDIBEx, 14,
             NOR_BYTES(0, 0, 2) NOR_WORD(2, 2) NOR_WORD(4, 3) NOR_WORD(6, 4) NOR_WORD(8, 5) NOR_BYTES(10, 6, 4),
             return NM_DrawDIBEx(buf);)
NOR_INST(DrawDIBEx100, NM_DrawDIBEx(para))
NOR_INST_OLD(BitBlit, 10, NOR_BYTES(0, 0, 2) NOR_WORD(2, 2) NOR_WORD(4, 3) NOR_BYTES(6, 4, 4),
             return NM_PBitBlt(buf);)
NOR_INST(BitBlit100, NM_PBitBlt(para))
NOR_INST_OLD(ClearScrEx, 13, NOR_RECT NOR_BYTE(9, 4) NOR_BYTES(10, 5, 3),
             NM_ClearScrExt(buf); return NOR_SUCCESS;)
NOR_INST_VOID(ClearScrEx100, NM_ClearScrExt(para))
NOR_INST_OLD(MoveDIB, 20,
             NOR_BYTES(0, 0, 2) NOR_WORD(2, 2) NOR_WORD(4, 3) NOR_WORD(6, 4) NOR_WORD(8, 5) NOR_BYTE(10, 6)
             NOR_BYTE(12, 7) NOR_WORD(12, 8) NOR_WORD(14, 9) NOR_BYTES(16, 10, 4),
             return NM_Move_DIB(buf);)
NOR_INST(MoveDIB100, NM_Move_DIB(para))
NOR_INST(TrackDIB100, NM_Track_DIB(para))
NOR_INST_OLD(BGScroll, 12,
             NOR_BYTES(0, 0, 3) NOR_BYTE(3, 3) NOR_WORD(4, 4) NOR_WORD(6, 5) NOR_BYTE(8, 6) NOR_BYTES(10, 7, 2),
             return NM_BG_Scroll(buf);)
NOR_INST(BGScroll100, NM_BG_Scroll(para))
NOR_INST(BGCarton100, NM_BG_Carton(para))
NOR_INST_OLD(LineDraw, 11, NOR_RECT NOR_BYTES(8, 4, 3), NM_LineDraw(buf); return NOR_SUCCESS;)
NOR_INST_VOID(LineDraw100, NM_LineDraw(para))
NOR_INST_OLD(SqureDraw, 10, NOR_RECT NOR_BYTES(8, 4, 2), NM_SqureDraw(buf); return NOR_SUCCESS;)
NOR_INST_VOID(SqureDraw100, NM_SqureDraw(para))
NOR_INST_OLD(CricleDraw, 8, NOR_WORD(0, 0) NOR_WORD(2, 1) NOR_WORD(4, 2) NOR_BYTES(6, 3, 2),
             NM_CircleDraw(buf); return NOR_SUCCESS;)
NOR_INST_VOID(CricleDraw100, NM_CircleDraw(para))
NOR_INST_OLD(BlinkBlink, 10, NOR_NUMBER_RECT NOR_BYTE(9, 5), NM_BlinkBlink(buf); return NOR_SUCCESS;)
NOR_INST_VOID(BlinkBlink100, NM_BlinkBlink(para))
NOR_INST_OLD(Reverse, 10, NOR_RECT, NM_Reverse(buf); return NOR_SUCCESS;)
NOR_INST_VOID(Reverse100, NM_Reverse(para))
NOR_INST_OLD(BackupScr, 9, NOR_NUMBER_RECT, return NM_Backup_Src(buf);)
NOR_INST(BackupScr100, NM_Backup_Src(para))
NOR_INST_OLD(RestoreScrEx, 9, NOR_NUMBER_RECT, return NM_Restore_SrcEx(buf);)
NOR_INST(RestoreScrEx100, NM_Restore_SrcEx(para))
NOR_INST_VOID(DrawText100, NM_PDrawText(para))
NOR_INST(DrawTextEx100, NM_PDrawTextEX(para))
NOR_INST(Scroll_Text100, NM_Scroll_Text(para))
NOR_INST_OLD(RichText, 6, NOR_WORD(0, 0) NOR_WORD(2, 1) memcpy(&buf[4], &para[2], 2);, return NM_RichText(buf);)
NOR_INST(RichText100, NM_RichText(para))
NOR_INST_VOID(VedioBBS, NM_VedioBBS(para))
NOR_INST(Dms, NM_PlayDms(para))
NOR_INST(Cas, NM_PlayCas(para))
NOR_INST(StopCasDms, NM_Stop_CasDms(para))

unsigned char NM_InstEvalVoice(unsigned char *)
{
    return NOR_SUCCESS;
}
}
