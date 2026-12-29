#ifndef NSSTHEMEHANDLE_H
#define NSSTHEMEHANDLE_H

#include <vector>
#include <qlist.h>
#include <qstring.h>
#include <qstringlist.h>
#include <qvaluelist.h>

// Kinds of questions
enum NSSTestType
{
    TEST_NONE,
    TEST_SINGLE,            // one of several answers
    TEST_MULTI,             // some of them
    TEST_JUDGE,             // right or wrong
    TEST_FILL,              // words into gaps
    TEST_SUBJECTIVE,        // gaps, by hand
    TEST_ANSWER,            // free answer
    TEST_CORRECTION,        // find the errors
    TEST_LINE,              // join by lines
    TEST_LINE_MULTI,
    TEST_CLOZE,
    TEST_WORDSORTING,
    TEST_SENTENCESORTING,
    TEST_READING,
    TEST_LISTENING
};

struct STChoose
{
    QString     title;
    QStringList options;
};

struct STJudge
{
    QString title;
};

struct STFillTest
{
    QString     title;
    QString     text;
    QStringList words;
};

struct STSubjectiveTest
{
    QString     title;
    QString     text;
    QStringList reserved;
    int         count;
};

struct STCorrectionTest
{
    QString     title;
    QStringList lines;
    QStringList answers;
};

struct STLineTest
{
    QString                 title;
    QValueList<QStringList> left;
    QValueList<QStringList> right;
    QStringList             answers;
};

struct STClozeTest
{
    QString                 title;
    QString                 text;
    QValueList<QStringList> options;
};

struct STWordSorting
{
    QString     title;
    QStringList words;
};

struct NSSQuestion;

struct STReading
{
    bool               english;
    QString            text;
    QList<NSSQuestion> questions;
};

struct STListening
{
    bool               english;
    int                number;      // so often the recording can be played
    QString            file;
    QString            text;
    QList<NSSQuestion> questions;
};

// The text of a question taken apart.
class NSSThemeHandle
{
public:
    NSSThemeHandle() {}

    void getThemeParse( int type, QString text, void *data );

    void getChooseParse( STChoose *data );
    void getFillInParse( STFillTest *data );
    void getMoreFillInParse( STSubjectiveTest *data );
    void getTranslateExerciseParse( STSubjectiveTest *data );
    void getCorrectionParse( STCorrectionTest *data );
    void getLineParse( STLineTest *data );
    void ParseCloze( STClozeTest *data );
    void getWordSortingParse( STWordSorting *data );
    void getSentenceSortingParse( STWordSorting *data );

    QStringList getSplit( QString text, QString begin, QString end );
    QStringList getNewList( QStringList list );
    int getLineType( QString text );
    bool getAddrList( std::vector<int> &addr, QString text );

private:
    QString m_text;
};

#endif
