#ifndef EXAMANSWER_H
#define EXAMANSWER_H

#include <stdlib.h>

// The answers of one test: kinds of questions are selection (6), filling in (12), 0x2d and 0x27
struct ExamAnswer
{
    ExamAnswer()
    {
        m_iTestType = 0;
        m_iState = 0;
        m_iTotalTime = 0;
        m_iScore = 0;
        m_iCurrType = 0;
        m_iCurrIndex = 0;
        m_iCurrTheme = 0;
        m_iSelectDone = 0;
        m_iSelectCount = 0;
        m_pSelectAnswer = 0;
        m_pSelectScore = 0;
        m_iSelectTotal = 0;
        m_iFillDone = 0;
        m_iFillCount = 0;
        m_iFillScore = 0;
        m_pFillScore = 0;
        m_iFillTotal = 0;
        m_iAnswerDone = 0;
        m_iAnswerCount = 0;
        m_pAnswerNote = 0;
        m_pAnswerScore = 0;
        m_iAnswerTotal = 0;
        m_iProveDone = 0;
        m_iProveCount = 0;
        m_pProveNote = 0;
        m_pProveScore = 0;
        m_iProveTotal = 0;
        m_pThemeState = 0;
        m_pThemeScore = 0;
        m_pThemeAnswer = 0;
        m_iTotalScore = 0;
    }
    ~ExamAnswer()
    {
        if (m_pSelectAnswer) {
            free(m_pSelectAnswer);
            free(m_pSelectScore);
        }
        if (m_pFillScore)
            free(m_pFillScore);
        if (m_pAnswerScore)
            free(m_pAnswerScore);
        if (m_pAnswerNote) {
            for (int i = 0; i < m_iAnswerCount; i++) {
                if (m_pAnswerNote[i])
                    free(m_pAnswerNote[i]);
            }
            free(m_pAnswerNote);
        }
        if (m_pProveScore)
            free(m_pProveScore);
        if (m_pProveNote) {
            for (int i = 0; i < m_iProveCount; i++) {
                if (m_pProveNote[i])
                    free(m_pProveNote[i]);
            }
            free(m_pProveNote);
        }
        if (m_pThemeState)
            free(m_pThemeState);
        if (m_pThemeScore)
            free(m_pThemeScore);
        if (m_pThemeAnswer)
            free(m_pThemeAnswer);
    }

    int m_iTestType;        // 0 training, 1 term, 2 school exam, 3 unit
    int m_iState;
    int m_iCurrType;
    int m_iCurrIndex;
    int m_iCurrTheme;
    int m_iTotalTime;
    int m_iScore;
    int m_iTotalScore;
    int m_iSelectDone;      // 20
    int m_iSelectCount;
    char *m_pSelectAnswer;
    int *m_pSelectScore;
    int m_iSelectTotal;     // 30
    int m_iFillDone;
    int m_iFillCount;
    int m_iFillScore;
    int *m_pFillScore;      // 40
    int m_iFillTotal;
    int m_iAnswerDone;
    int m_iAnswerCount;
    char **m_pAnswerNote;   // 50
    int *m_pAnswerScore;
    int m_iAnswerTotal;
    int m_iProveDone;
    int m_iProveCount;      // 60
    char **m_pProveNote;
    int *m_pProveScore;
    int m_iProveTotal;
    int *m_pThemeState;     // 70
    int *m_pThemeScore;
    char *m_pThemeAnswer;
};

#endif
