/*
 * instr.cpp: the table of a movie's instructions, and which keys go to the one
 * being executed.
 */
#include <qlist.h>
#include <string.h>

#include "engine.h"

/* The instructions; NM_Inst<name>() is in the program. Those of V and W have a
   form of their own, NM_Inst<name>100(), for the movies "V1.00". P and W have C++
   linkage. All have their length in the file. The flag 0x80 is on the background
   ones; nobody looks at it here. */
#define NM_INSTRUCTIONS(C, V, P, W) \
    C(0x0100, 0, PlayMidi) \
    C(0x0101, 0, RPCPlaySound) \
    C(0x0102, 0, StopSound) \
    V(0x0103, 0, DrawDIB) \
    V(0x0104, 0, DrawDIBEx) \
    V(0x0105, 0, BitBlit) \
    C(0x0106, 0, ClearScr) \
    V(0x0107, 0, ClearScrEx) \
    V(0x0108, 0, MoveDIB) \
    V(0x0109, 0, TrackDIB) \
    V(0x010a, 0x80, BGScroll) \
    V(0x010b, 0x80, BGCarton) \
    C(0x010c, 0x80, StopBG_DIB) \
    V(0x010d, 0, LineDraw) \
    V(0x010e, 0, SqureDraw) \
    V(0x010f, 0, CricleDraw) \
    V(0x0110, 0, BlinkBlink) \
    V(0x0111, 0, Reverse) \
    V(0x0112, 0, BackupScr) \
    C(0x0113, 0, RestoreScr) \
    V(0x0114, 0, RestoreScrEx) \
    C(0x0115, 0, SoftGray_Pic) \
    V(0x0116, 0, DrawText) \
    V(0x0117, 0, DrawTextEx) \
    V(0x0118, 0, Scroll_Text) \
    C(0x0119, 0, Delay) \
    C(0x011a, 0, Loop) \
    C(0x011b, 0, LoopEnd) \
    C(0x011c, 0, EndAll) \
    C(0x011d, 0, KeyProcess) \
    C(0x011e, 0, Goto) \
    C(0x011f, 0, StopBG) \
    C(0x0120, 0, GroupLevel) \
    C(0x0121, 0, GroupLevelEnd) \
    C(0x0122, 0, CallSub) \
    C(0x0123, 0, SubReturn) \
    C(0x0124, 0, MTReturn) \
    C(0x0125, 0, SenseKeySet) \
    C(0x0126, 0, LoopBreak) \
    C(0x0127, 0, TrackStart) \
    C(0x0128, 0, TrackEnd) \
    C(0x0129, 0, WaitBgEnd) \
    V(0x012a, 0, RPCPlayMedia) \
    V(0x012b, 0, PopMenu) \
    C(0x012c, 0, MentryReturn) \
    C(0x012d, 0, BreakBgDibClr) \
    C(0x012e, 0, RecordSound) \
    C(0x012f, 0, ReplaySound) \
    C(0x0130, 0, ListMenu) \
    V(0x0131, 0, RichText) \
    C(0x0132, 0, EvalVoice) \
    C(0x1000, 0, TEcho) \
    C(0x1001, 0, FEcho) \
    C(0x1002, 0, TExplain) \
    C(0x1003, 0, TExplainEnd) \
    P(0x1100, 0, StudyWords) \
    P(0x1101, 0, LinkWords) \
    P(0x1102, 0, ListenWords) \
    P(0x1103, 0, PokeWords) \
    P(0x1104, 0, GalxysWords) \
    P(0x1105, 0, QlookWords) \
    C(0x1201, 0, VNTPlay) \
    V(0x1202, 0, VNTPlayEx) \
    C(0x1203, 0, TextRead) \
    C(0x1300, 0, ExamStart) \
    C(0x1301, 0, ExamEnd) \
    C(0x1302, 0, ExamMenu) \
    C(0x1400, 0, ExamFillBlank) \
    C(0x1401, 0, ExamChoice) \
    C(0x1402, 0, ExamMchoice) \
    C(0x1403, 0, ExamTorF) \
    C(0x1404, 0, ExamListen) \
    C(0x1405, 0, ExamReading) \
    C(0x1406, 0, UDFExam) \
    C(0x1407, 0, ModiFalse) \
    C(0x1408, 0, RichTextExam) \
    C(0x1500, 0, RPC_Start) \
    C(0x1501, 0, RPC_End) \
    C(0x1502, 0, RPCDefine) \
    C(0x1503, 0, RPCDefine_End) \
    P(0x1600, 0, BBS_Start) \
    P(0x1601, 0, BBS_End) \
    P(0x1602, 0, BBSTag) \
    P(0x1603, 0, BBS_Num) \
    W(0x1604, 0, HandWriting) \
    P(0x1605, 0, RichTextBBS) \
    C(0x1606, 0, VedioBBS) \
    C(0x2000, 0, HanBishun) \
    C(0x1700, 0, Dms) \
    C(0x1701, 0, Cas) \
    C(0x1702, 0, StopCasDms)

#define DECLARE_C(id, flags, name) extern "C" unsigned char NM_Inst##name(unsigned char *para);
#define DECLARE_V(id, flags, name) DECLARE_C(id, flags, name) DECLARE_C(id, flags, name##100)
#define DECLARE_P(id, flags, name) unsigned char NM_Inst##name(unsigned char *para);
#define DECLARE_W(id, flags, name) DECLARE_P(id, flags, name) DECLARE_P(id, flags, name##100)
NM_INSTRUCTIONS(DECLARE_C, DECLARE_V, DECLARE_P, DECLARE_W)

#define ENTRY(id, flags, name) { id, 0xff, flags, NM_Inst##name },
#define ENTRY100(id, flags, name) { id, 0xff, flags, NM_Inst##name##100 },
static const T_INST aInst100[] = { NM_INSTRUCTIONS(ENTRY, ENTRY100, ENTRY, ENTRY100) };
static const T_INST aInst[] = { NM_INSTRUCTIONS(ENTRY, ENTRY, ENTRY, ENTRY) };

NM_LONG NM_InstFunc(unsigned short wCmd, T_INST *inst)
{
    unsigned short low, high, mid;
    const T_INST *table = 0;
    T_INST found;
    low = 0;
    if (NM_IS_V1()) {
        high = sizeof(aInst100) / sizeof(aInst100[0]);
        table = aInst100;
    } else {
        high = sizeof(aInst) / sizeof(aInst[0]);
        table = aInst;
    }
    mid = 0;
    for (;;) {
        if (low >= high)
            return 1;
        mid = (low + high) / 2;
        found = table[mid];
        if (wCmd == found.wCmd)
            break;
        if (wCmd < found.wCmd)
            high = mid;
        else
            low = mid + 1;
    }
    *inst = found;
    return 0;
}

NM_LONG NM_CurCmdResKey(NM_LONG key)
{
    /* instructions, 0 at the end */
    static const unsigned short aEnter[] = {
        0x011d, 0x1100, 0x1101, 0x1102, 0x1103, 0x1104, 0x1105, 0x1201, 0x1202, 0x1203, 0x1302, 0x1400,
        0x1401, 0x1402, 0x1403, 0x1404, 0x1405, 0x1406, 0x1407, 0x0119, 0x1301, 0x1300, 0x1003, 0x0106,
        0x1002, 0x011e, 0x012a, 0
    };
    static const unsigned short aMove[] = {
        0x011d, 0x012b, 0x1100, 0x1101, 0x1102, 0x1103, 0x1104, 0x1105, 0x1201, 0x1202, 0x1203, 0x1302,
        0x1400, 0x1401, 0x1402, 0x1403, 0x1404, 0x1405, 0x1406, 0x1407, 0x1301, 0x1300, 0
    };
    static const unsigned short aOther[] = {
        0x011d, 0x012b, 0x1100, 0x1101, 0x1102, 0x1103, 0x1104, 0x1105, 0x1201, 0x1202, 0x1203, 0x1302,
        0x1400, 0x1401, 0x1402, 0x1403, 0x1404, 0x1405, 0x1406, 0x1407, 0x1301, 0x1300, 0
    };
    const unsigned short *p = 0;
    unsigned short wCmdID = 0;
    int unused;
    switch (key) {
    default:
        return 1;
    case 0x86:
        p = aEnter;
        break;
    case 0x80:
    case 0x82:
        p = aMove;
        break;
    case 0x81:
    case 0x83:
        p = aOther;
        break;
    }
#ifdef NOAH_HOST_PORT
    /* a key while the next part is loaded, or at the end */
    if (!g_tNeplayerEngine.ptEngine || !g_tNeplayerEngine.ptEngine->pInstBuf)
        return 1;
#endif
    wCmdID = NM_GETWORD(g_tNeplayerEngine.ptEngine->pInstBuf + g_tNeplayerEngine.ptEngine->dwCmdAddr);
    printf("----------wCmdID=%d--------------\n", wCmdID);
    while (*p && *p != wCmdID)
        p++;
    return *p ? 1 : 0;
}
