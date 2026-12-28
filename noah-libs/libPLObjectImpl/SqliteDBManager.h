/* The only connection to the database PocketListening.db.
   RE: the names of the class and its functions are the vendor's, those of the members ours. */
#ifndef SQLITEDBMANAGER_H
#define SQLITEDBMANAGER_H

#include <qobject.h>
#include <sqlite3.h>

class SqliteDBManager : public QObject
{
    Q_OBJECT
public:
    static SqliteDBManager *createInstance();
    ~SqliteDBManager();
    bool open();
    void close();
    sqlite3 *Handle();

private slots:
    void aboutToClose();

private:
    SqliteDBManager();
    bool CreateTable();
    void rollback_trans(const char *name);
    void Init();

    static SqliteDBManager *DBManager;
    sqlite3 *m_db;
    bool m_open;
    bool m_quit;
};

/* the tables */
static const char T_WELCOMES[] = "Welcomes";
static const char T_ACCOUNTS[] = "Accounts";
static const char T_STAMPS[] = "StampHistory";
static const char T_PACKAGES[] = "SourceBag";
static const char T_CATEGORIES[] = "WordType";
static const char T_GROUPS[] = "WordGroup";
static const char T_DIVISIONS[] = "WordDivision";
static const char T_WORDS[] = "Words";
static const char T_EXERCISES[] = "ExerciseBook";
static const char T_PICTURES[] = "Pictures";
static const char T_LEVELS[] = "AccountGroupLevel";

/* and their columns */
static const char C_WELCOMENO[] = "WelcomeNo";
static const char C_TYPENO[] = "TypeNo";
static const char C_TEXT[] = "Text";
static const char C_SOUNDPATH[] = "SoundPath";
static const char C_EMOTIONPATH[] = "EmotionPath";
static const char C_ACCOUNTNO[] = "AccountNo";
static const char C_ACCOUNTNAME[] = "AccountName";
static const char C_LEVEL[] = "Level";
static const char C_HISTORYNO[] = "HistoryNo";
static const char C_STAMPDATE[] = "StampDate";
static const char C_SOURCEBAGNO[] = "SourceBagNo";
static const char C_BAGMID[] = "BagMID";
static const char C_BAGVERSION[] = "BagVersion";
static const char C_BAGNAME[] = "BagName";
static const char C_BAGPATH[] = "BagPath";
static const char C_TYPECOUNT[] = "TypeCount";
static const char C_GROUPCOUNT[] = "GroupCount";
static const char C_DIVISIONCOUNT[] = "DivisionCount";
static const char C_WORDCOUNT[] = "WordCount";
static const char C_WORDTYPENO[] = "WordTypeNo";
static const char C_TYPEINDEX[] = "TypeIndex";
static const char C_TYPENAME[] = "TypeName";
static const char C_WORDGROUPNO[] = "WordGroupNo";
static const char C_GROUPINDEX[] = "GroupIndex";
static const char C_GROUPNAME[] = "GroupName";
static const char C_WORDDIVISIONNO[] = "WordDivisionNo";
static const char C_DIVISIONINDEX[] = "DivisionIndex";
static const char C_WORDNO[] = "WordNo";
static const char C_WORDINDEX[] = "WordIndex";
static const char C_EXERCISENO[] = "ExerciseNo";
static const char C_STATUS[] = "Status";
static const char C_EXERCISEDATE[] = "ExerciseDate";
static const char C_TIMEUSED[] = "TimeUsed";
static const char C_PICTURENO[] = "PictureNo";
static const char C_PICINDEX[] = "PicIndex";
static const char C_MODEL[] = "Model";
static const char C_AGLEVELNO[] = "AGLevelNo";
static const char C_RISE[] = "Rise";

#endif
