#ifndef NSSDRIVER_H
#define NSSDRIVER_H

#include <qfile.h>
#include <qlist.h>
#include <qmap.h>
#include <qstring.h>
#include <vector>

class NSSDriver;

// Kinds of the entries of a directory
enum NSSSign
{
    SIGN_KNOWLEDGE = 0x40,
    SIGN_COURSE    = 0x41,
    SIGN_TEST      = 0x43,
    SIGN_WORD      = 0x44,
    SIGN_LISTEN    = 0x45,
    SIGN_NOTES     = 0x90
};

int convertCharToInt( char *buf, int size );

// State of the decoder of the texts
#pragma pack( push, 1 )
struct ExtractStruct
{
    signed char ch;
    char        reserved1;
    signed char bit;
    char        reserved2;
    signed char newBit;
    char        reserved3[2];
    short       bitPos;
    short       bytePos;
};
#pragma pack( pop )

// A question
class NSSTestClass
{
public:
    NSSTestClass( NSSDriver *driver, QFile *file );
    ~NSSTestClass();

    void init();
    void loadTestInfo( int addr );
    void setValue( int index, QString value );

    QString getTestMain( const QString &dir, bool files = true, bool deal = true );
    QString getTestAnswer( const QString &dir, bool files = true );
    QString getTestParse( const QString &dir, bool files = true );
    QString getTestContent( const QString &dir, bool files = true );

    QFile     *m_pFile;
    bool       m_bOk;
    QString    m_strReserved;
    int        m_iType;
    int        m_iId;
    int        m_iScore;
    QString    m_strMain;
    QString    m_strAnswer;
    QString    m_strParse;
    QString    m_strContent;
    int        m_iIndex;
    NSSDriver *m_pDriver;
};

// A word of a word list
class NSSWordClass
{
public:
    NSSWordClass() {}
    NSSWordClass( NSSDriver *driver, QFile *file );
    ~NSSWordClass();

    void init();
    void loadWordInfo( int addr, int base );
    void loadNSSWord( NSSWordClass *word );
    void setValue( QString value );

    QString getWord( const QString &dir, bool files = true );
    QString getWordSymbol( const QString &dir, bool files = true );
    QString getWordType( const QString &dir, bool files = true );
    QString getWordExplain( const QString &dir, bool files = true );
    QString getWordExample( const QString &dir, bool files = true );
    QString getWordEgExplain( const QString &dir, bool files = true );

    QFile     *m_pFile;
    bool       m_bOk;
    int        m_iSound;
    int        m_iEgSound;
    int        m_iPicture;
    int        m_iId;
    QString    m_strWord;
    QString    m_strSymbol;
    QString    m_strType;
    QString    m_strExplain;
    QString    m_strExample;
    QString    m_strEgExplain;
    int        m_iIndex;
    NSSDriver *m_pDriver;
};

// A directory
class NSSDirClass
{
public:
    NSSDirClass( NSSDriver *driver, QFile *file, int base );
    ~NSSDirClass();

    void init();
    void loadDirInfo( int addr );
    void setDirInfo( int size );

    int getDirMark( int index );
    int getDirContentSign( int index );
    int getDirIndex( QString name );
    QString getDirName( int index );
    QString getInitName( int index );
    QString getBrief( int index );
    QString getInfo( const QString &path );

    int                    m_iParent;
    int                    m_iCount;
    std::vector<int>       m_mark;       // 1 directory, 2 contents
    std::vector<int>       m_nameAddr;
    std::vector<QString>   m_name;
    std::vector<int>       m_sign;
    std::vector<int>       m_addr;
    QFile                 *m_pFile;
    bool                   m_bOk;
    int                    m_iBase;
    int                    m_iDirOffset;
    int                    m_iNameOffset;
    int                    m_iNoteStart;
    int                    m_iNoteCount;
    QMap<QString, QString> m_info;
    std::vector<QString>   m_brief;
    NSSDriver             *m_pDriver;
};

// What a leaf of the directories holds
class NSSContentDir
{
public:
    NSSContentDir( NSSDriver *driver, QFile *file, int tab, int base, int sign );

    void init();
    void loadContentDir( int addr );
    void loadLibDetailDir();
    void loadSpecialDir( int addr );

    int getTestAddr( int index );
    int getWordAddr( int index );
    int getCourseAddr( int index );
    int getMp3Addr( int index );
    int getLrcAddr( int index );
    QString getKnowContent( const QString &dir, bool raw );

    QFile           *m_pFile;
    bool             m_bOk;
    int              m_iBase;
    int              m_iTab;
    int              m_iSign;
    int              m_iTestCount;
    int              m_iCourseCount;
    int              m_iMp3Count;
    int              m_iStart;           // words
    int              m_iWordNumber;
    int              m_iSpecialCount;
    QString          m_strKnow;
    std::vector<int> m_testAddr;
    std::vector<int> m_courseAddr;
    std::vector<int> m_mp3Addr;
    std::vector<int> m_lrcAddr;
    std::vector<int> m_wordAddr;
    NSSDriver       *m_pDriver;
};

// Reader of the packages (*.nssx)
class NSSDriver
{
public:
    NSSDriver( QString file );
    ~NSSDriver();

    bool isOpen() const { return m_bOk; }
    int subject() const { return m_iSubject; }
    int bookId() const { return m_iBookId; }
    QString getFile() const { return m_strFile; }
    QString getName() const { return m_strName; }
    QString getPwd() const { return m_strPath; }
    QString getIndexPwd() const { return m_strIndexPath; }
    QString getOtherFile() const { return m_strOtherFile; }
    QString getBookName() const { return m_strBookName; }
    QString getOtherName() const { return m_strOtherName; }

    bool readLibHeader();
    bool readLibInfo();
    bool readLibIndex();
    void readFileInfoLib();
    bool readExtractTab();
    bool readDirLib( int addr );
    bool readDirContentLib( int addr );

    int cdDir( int index );
    int cdDir( QString name );
    int cdDirAbsPath( QString path );
    int cdDirIndexAbsPath( QString path );
    int backDir();
    void addPwd( QString name );
    void decPwd();
    int getOriginIndex( QString name );
    int getPercent( QString path, int index );
    QString getSubjectInfo();

    int setReadTest( int index );
    bool readTestLib( int addr, int index );
    void clearNSSTestList();

    int setReadWord( int index );
    int setReadWordFrom( int index );
    bool readWordLib( int addr, int index );
    void clearNSSWordList();
    int setReadSound( QString &file, int addr );
    int setReadPicture( QString &file, int addr );
    static void delWordSportFile();
    static void delTmpFile();

    int getLabType();
    int setReadLab( const QString &dir );
    QString getLabFile( const QString &dir );
    int setAddrReadOther( int addr, const QString &dir );
    int setAddrReadName( int addr, const QString &dir );
    bool readOtherFileLib( int addr, const QString &dir );
    bool readOtherName( int addr, const QString &dir );
    bool readOtherFileNwf( const QString &file, int addr );
    bool getOtherFileLibAddr( int addr, int &pos, int &size );
    QString getOtherNewFileName( int addr );
    QString findAddressInString( QString text, const QString &dir );

    static int iDirDepth;

    QString                    m_strFile;
    QFile                     *m_pFile;
    bool                       m_bOk;
    int                        m_iReserved;
    bool                       m_bContent;
    int                        m_iSign;
    int                        m_iMark;
    QString                    m_strPath;
    QString                    m_strIndexPath;
    std::vector<QString>       m_tmpFiles;
    NSSTestClass              *m_pTest;
    QMap<int, NSSTestClass *>  m_testMap;
    NSSWordClass              *m_pWord;
    QMap<int, NSSWordClass *>  m_wordMap;
    NSSDirClass               *m_pDir;
    QString                    m_strName;
    int                        m_iIndex;
    NSSContentDir             *m_pContentDir;
    int                        m_iVersion;
    char                       m_cYear;
    int                        m_iMonth;
    int                        m_iEngTab;
    int                        m_iEngSize;
    int                        m_iChnTab;
    int                        m_iChnSize;
    int                        m_iContentTab;
    int                        m_iSpecialTab;
    int                        m_iFileInfoTab;
    int                        m_iDirTab;
    int                        m_iDetailTab;
    int                        m_iTestTab;
    int                        m_iWordTab;
    int                        m_iSoundTab;
    int                        m_iPictureTab;
    int                        m_iLabAddr;
    int                        m_iOtherTab;
    QString                    m_strGrade;
    QString                    m_strPress;
    int                        m_iSubject;
    QString                    m_strBookName;
    int                        m_iBookId;
    QString                    m_strOtherFile;   // written last
    QString                    m_strOtherName;   // its name in the package
    int                        m_iOtherPos;
    int                        m_iOtherSize;
    char                      *m_pEngCode;
    char                      *m_pChnCode;
    ExtractStruct              m_extract;
};

#endif
