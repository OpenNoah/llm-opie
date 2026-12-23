/*
 * inst.cpp: the instructions as the engine calls them.
 */
#include "exam.h"

/* an instruction that is nothing but a call */
#define EX_INST(name, call) \
    NM_LONG NM_Inst##name(unsigned char *para) \
    { \
        return call; \
    }
/* one that checks its parameters */
#define EX_INST_CHECK(name, call) \
    NM_LONG NM_Inst##name(unsigned char *para) \
    { \
        if (!para) \
            return CTRL_FAIL; \
        return call; \
    }
/* one with a number in front: value is an expression */
#define EX_INST_NUMBER(name, value, func) \
    NM_LONG NM_Inst##name(unsigned char *para) \
    { \
        NM_DWORD n = 0; \
        if (!para) \
            return CTRL_FAIL; \
        n = value; \
        return func(n); \
    }

extern "C" {
NM_LONG NM_ConstructExam()
{
    return EX_ConstructExam();
}

NM_LONG NM_DestructExam()
{
    return EX_DestructExam();
}

/* the address of an echo or an explanation */
EX_INST_NUMBER(TEcho, NM_Get3ByteToDWord(para), EX_TrueEcho)
EX_INST_NUMBER(FEcho, NM_Get3ByteToDWord(para), EX_FalseEcho)
EX_INST_NUMBER(TExplain, NM_Get3ByteToDWord(para), EX_TrueExplainStart)
EX_INST(TExplainEnd, EX_TrueExplainEnd())
EX_INST_CHECK(ExamStart, EX_ExamStart(para))
EX_INST_CHECK(ExamEnd, EX_ExamEnd(para))

NM_LONG NM_InstExamMenu(unsigned char *para)
{
    if (!para)
        return CTRL_FAIL;
    if (NM_GETWORD(para) == 0xffff)
        return CTRL_SUCCESS;
    return EX_ExamMenu(para);
}

/* the exercises: the resource */
EX_INST_NUMBER(ExamFillBlank, NM_GETWORD(para), EX_ExamFillBlank)
EX_INST_NUMBER(ExamChoice, NM_GETWORD(para), EX_ExamChoice)
EX_INST_NUMBER(ExamMchoice, NM_GETWORD(para), EX_ExamMchoice)
EX_INST_NUMBER(ExamTorF, NM_GETWORD(para), EX_ExamTorF)

NM_LONG NM_InstExamListen(unsigned char *para)
{
    NM_DWORD id = 0;
    NM_LONG soundType = 0;

    if (!para)
        return CTRL_FAIL;
    id = NM_GETWORD(para);
    soundType = para[2];
    return EX_ExamListen(id, soundType);
}

EX_INST_NUMBER(ExamReading, NM_GETWORD(para), EX_ExamReading)

NM_LONG NM_InstUDFExam(unsigned char *para)
{
    unsigned char themeKind = 0;
    unsigned char topicKind = 0;
    unsigned char kind = 0;
    NM_DWORD id = 0;

    if (!para)
        return CTRL_FAIL;
    kind = para[0];
    topicKind = para[1];
    themeKind = para[2];
    id = NM_GETWORD(para + 3);
    return EX_ExamUDF(kind, topicKind, themeKind, id);
}

NM_LONG NM_OnMsg_Exam(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    return EX_OnMsgExam(hwnd, message, wParam, lParam);
}

EX_INST_NUMBER(ModiFalse, NM_GETWORD(para), EX_ExamCorrection)

NM_LONG NM_Leap_Addr(NM_DWORD addr)
{
    return EX_Leap_Addr(addr);
}

EX_INST(RichTextExam, RichTextExam(para))

NM_DWORD NM_GetNepExamEnvSize()
{
    return sizeof(T_ExamEnv);
}

/* the strokes of a Chinese character: does nothing */
EX_INST(HanBishun, CTRL_SUCCESS)
}
