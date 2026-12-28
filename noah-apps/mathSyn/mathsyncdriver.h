#ifndef MATHSYNCDRIVER_H
#define MATHSYNCDRIVER_H

#include <qstring.h>
#include <qfile.h>
#include <qmap.h>
#include <vector>
#include <map>

// State of the decoder of the texts (one tree of codes for ASCII, one for Chinese)
struct ExtractStruct
{
    signed char ch;
    unsigned char reserved1;
    signed char bit;
    unsigned char reserved2;
    signed char newBit;
    unsigned char reserved3[3];
    short bitPos;
    short bytePos;
};

int convertCharToInt(char *, int);
QString ExtractByteString(char, char *, int, bool);
int getTestLevelNumber(QString);
QString getABCD(QString);
QString string2img(QString, QString, int);
QString dealHtmlSubSup(QString);
QString dealFileAndHtml(QString);
QString filterPunctuationCh(QString);

// A question
class MathTestClass
{
public:
    MathTestClass() {}
    MathTestClass(QFile *, int);
    ~MathTestClass();
    void init();
    void loadTestInfo(int);
    void setValue(int, QString);
    void loadMathTest(MathTestClass *);
    int getConfigTestAddr(int);
    QString getTextPrompt();
    QString getTestContent();
    QString getTestMain();
    QString getTestAnswer();
    QString getTestParse();

    QFile *m_pFile;
    bool m_bOk;
    int m_iConfigAddr;
    QString m_strPrompt;
    QString m_strContent;   // 10
    QString m_strMain;
    QString m_strAnswer;
    QString m_strParse;
    QString m_strKnow;      // 20
    int m_iType;            // 6 selection, 12 filling in, 39 proof, 45 answer
    int m_iScore;
    QString m_strLevel;
    int m_iLevel;           // 30
    int m_iIndex;
    std::vector<int> m_config;
};

// A question of the same kind to train with
class MathConfigTestClass
{
public:
    MathConfigTestClass(QFile *);
    void init();
    void loadTestInfo(int);
    void setValue(int, QString);
    QString getTestContent();
    QString getTestMain();
    QString getTestAnswer();
    QString getTestParse();

    QFile *m_pFile;
    bool m_bOk;
    QString m_strMain;
    QString m_strAnswer;
    QString m_strParse;     // 10
    QString m_strKnow;
    int m_iType;
    int m_iScore;
    QString m_strLevel;     // 20
    int m_iLevel;
    QString m_strContent;
};

// A piece of knowledge with its demonstrations
class DMSTechKnowledge
{
public:
    DMSTechKnowledge(QFile *);
    void init();
    void loadKnowInfo(int);
    void parseTechKnowInfo(QString &);
    void execParse();
    void save();
    bool loadNwfFile(QString);
    QString getTestContent();

    QFile *m_pFile;
    bool m_bOk;
    bool m_bParsed;
    QString m_strDmsFile;
    QString m_strTitle;
    QString m_strContent;   // 10
    QString m_strTeach;
    QString m_strExplore;
    QString m_strTeacherImage;
    QString m_strTeacher;   // 20
    std::vector<QString> m_teachFiles;
    std::map<QString, int> m_nwfFiles;
    std::vector<QString> m_buttons;
    std::vector<QString> m_texts;
    std::vector<QString> m_results;
    std::vector<QString> m_voices;
};

class MathDirClass
{
public:
    MathDirClass(QFile *, int);
    void init();
    void loadDirInfo(int);
    int getDirMark(int);
    QString getDirName(int);
    int getDirIndex(QString);

    int m_iParent;
    int m_iCount;
    std::vector<int> m_mark;    // 1 directory, 2 contents
    std::vector<int> m_nameAddr;
    std::vector<QString> m_name;
    std::vector<int> m_addr;
    QFile *m_pFile;
    bool m_bOk;
    int m_iBase;
    int m_iDirOffset;
    int m_iNameOffset;
};

class MathContentDir
{
public:
    MathContentDir(QFile *, int, int, int);
    void init();
    void loadContentDir(int);
    int getCountOfMark(int);
    int getTestStartIndex();
    int getTestAddr(int);
    int getKnowAddr(int);

    bool m_bOk;
    QFile *m_pFile;
    int m_iTestTab;
    int m_iKnowTab;
    int m_iBase;
    int m_iOffset;
    int m_iReserved;
    int m_iCount;
    std::vector<int> m_mark;    // 1 questions, 2 knowledge
    std::vector<int> m_number;
    std::vector<int> m_start;
    std::vector<int> m_knowAddr;
    std::vector<int> m_testAddr;
};

// Reader of the lesson packages (*.syn)
class MathSyncDriver
{
public:
    QString getName() { return m_strName; }
    QString getPath() { return m_strPath; }
    MathSyncDriver(QString);
    ~MathSyncDriver();
    bool readLibHeader();
    bool readLibInfo();
    bool readLibIndex();
    bool readExtractTab();
    int readKnowledgeIndex(int, int *);
    int readTestIndex(int, int *);
    bool readDirLib(int);
    bool readDirContentLib(int);
    bool readTestLib(int, int);
    bool readTestConfig(int);
    int readKnowledgeLib(int);
    int readOtherFileLib(int, QString &);
    bool readOtherFileNwf(QString, int);
    QString getOtnerFileName(int);
    QString findAddressInString(QString);
    int cdDir(int);
    int cdDir(QString);
    bool cdDirAbsPath(QString);
    bool backDir();
    void addPwd(QString);
    void decPwd();
    bool setReadTest(int);
    int setReadConfigTest(int);
    int setReadKnowledge(int);
    void clearMathTestList();
    void clearMathKnowList();
    int getTestTotalTime();
    int getTestTotalScore();

    static int iDirDepth;

    QString m_strFile;
    QFile *m_pFile;
    bool m_bOk;
    int m_iReserved;
    bool m_bContent;        // 10
    QString m_strPath;
    std::vector<QString> m_tmpFiles;
    DMSTechKnowledge *m_pKnow;  // 24
    QMap<int, DMSTechKnowledge *> m_knowMap;
    MathTestClass *m_pTest;
    QMap<int, MathTestClass *> m_testMap;   // 30
    int m_iTotalTime;
    int m_iTotalScore;
    MathConfigTestClass *m_pConfigTest;
    MathDirClass *m_pDir;       // 40
    QString m_strName;
    MathContentDir *m_pContentDir;
    int m_iVersion;
    char m_cYear;               // 50
    int m_iMonth;
    int m_iEngTab;
    int m_iEngSize;
    int m_iChnTab;              // 60
    int m_iChnSize;
    int m_iContentTestTab;
    int m_iContentKnowTab;
    int m_iConfigTab;           // 70
    int m_iDirTab;
    int m_iTestTab;
    int m_iKnowTab;
    int m_iConfigTestTab;       // 80
    int m_iOtherTab;
};

extern MathSyncDriver *m_pMathSyncDriver;

#endif
