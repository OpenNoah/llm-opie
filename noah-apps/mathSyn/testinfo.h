#ifndef TESTINFO_H
#define TESTINFO_H

#include <qstring.h>

// Which question is to be loaded; m_iConfig: a training question of the same kind, or -1
struct TestLoadArg
{
    int m_iTest;
    int m_iConfig;
};

// Texts and kind of the question on the screen
struct TestInfo
{
    TestInfo()
    {
        m_iType = 0;
        m_iScore = 0;
        m_strLevel = "";
        m_bConfig = false;
    }

    QString m_strPrompt;
    QString m_strMain;
    QString m_strAnswer;
    QString m_strParse;
    QString m_strKnow;
    int m_iType;
    int m_iScore;
    QString m_strLevel;
    bool m_bConfig;
};

// What the student did with it; m_iScore is -1 before the answer
struct TestAnswer
{
    TestAnswer()
    {
        m_iScore = -1;
        m_iState = 0;
        m_strAnswer = "";
        m_bPrompt = false;
        m_bNote = false;
    }

    int m_iScore;
    int m_iState;
    QString m_strAnswer;
    bool m_bPrompt;
    bool m_bNote;
};

// 1 right, 2 half right, 3 wrong
struct CheckResult
{
    CheckResult()
    {
        m_iResult = 3;
        m_iScore = 0;
    }

    int m_iResult;
    int m_iScore;
};

#endif
