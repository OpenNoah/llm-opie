/* The entities of libPLObjectImpl.so. An ...Impl comes from the database and gets its contents
   from there when asked, a ...Transient is not in the database yet and owns its contents.
   RE: the names of the classes and functions are the vendor's, those of the members ours. */
#ifndef PLOBJECTIMPL_H
#define PLOBJECTIMPL_H

#include "PLObject.h"
#include "GroupTestLevel.h"

// Never made
class CategoryMap
{
public:
    virtual ~CategoryMap() {}
};

class AccountImpl : public Account
{
public:
    AccountImpl(int id, QString name, int level);
    ~AccountImpl();
    QString getName();
    void setName(QString name);
    int getLevel();
    void setLevel(int level);
    void login();
    void logout();
    virtual int getID();

private:
    QString m_name;
    int m_level;
    int m_id;
};

class CategoryImpl : public Category
{
public:
    CategoryImpl(int id, QString name, int index, Package *package);
    ~CategoryImpl();
    Package *ownerPackage();
    QString getName();
    List<Group> *getGroups();
    int getIndex();
    bool inherits(const char *name) const;
    virtual int getID();

private:
    QString m_name;
    int m_index;
    Package *m_package;
    int m_id;
};

class CategoryTransient : public CategoryImpl
{
public:
    CategoryTransient(QString name, int index, Package *package);
    ~CategoryTransient();
    List<Group> *getGroups();

private:
    List<Group> *m_groups;
};

class DivisionImpl : public Division
{
public:
    DivisionImpl(int id, int index, Group *group);
    ~DivisionImpl();
    Group *ownerGroup();
    int getIndex();
    List<Word> *getWords();
    bool inherits(const char *name) const;
    virtual int getID();

private:
    Group *m_group;
    int m_index;
    int m_id;
};

class DivisionTransient : public DivisionImpl
{
public:
    DivisionTransient(int index, Group *group);
    ~DivisionTransient();
    List<Word> *getWords();

private:
    List<Word> *m_words;
};

class ExerciseRecordImpl : public ExerciseRecord
{
public:
    ExerciseRecordImpl(Account *account, Word *word, int id, QDateTime time, int status, int timeUsed);
    ExerciseRecordImpl(Account *account, Word *word, int status, int timeUsed);
    ~ExerciseRecordImpl();
    Account *getAccount() const;
    Word *getWord() const;
    QDateTime getDateTime() const;
    int getStatus() const;
    int getTimeUsed() const;
    void setAccount(Account *account);
    void setWord(Word *word);
    void setDateTime(QDateTime time);
    void setTimeUsed(int time);
    virtual int getID();
    virtual void setStatus(int status);

private:
    Account *m_account;
    Word *m_word;
    QDateTime m_time;
    int m_status;
    int m_timeUsed;
    int m_id;
};

class ExerciseStatusImpl : public ExerciseStatus
{
public:
    ExerciseStatusImpl(Account *account, QDateTime last);
    ~ExerciseStatusImpl();
    Account *getAccount();
    QDateTime getLastDateTime();

private:
    Account *m_account;
    QDateTime m_last;
};

class GroupExerciseImpl : public GroupExercise
{
public:
    GroupExerciseImpl(int passed, int tipsUsed, int total, Group *group, Account *account);
    ~GroupExerciseImpl();
    Group *getGroup();
    Account *getAccount();
    int getPassedCount();
    int getTipsUsedCount();
    int getTotalCount();

private:
    Group *m_group;
    Account *m_account;
    int m_passed;
    int m_tipsUsed;
    int m_total;
};

class GroupImpl : public Group
{
public:
    GroupImpl(int id, QString name, int index, Category *category);
    ~GroupImpl();
    Category *ownerCategory();
    int getIndex();
    QString getName();
    GroupExercise *getExerciseStat(Account *account);
    List<Division> *getDivisions();
    bool inherits(const char *name) const;
    GroupTestLevel *getTestLevel(Account *account);
    virtual int getID();

private:
    Category *m_category;
    char m_name[128];
    int m_index;
    int m_id;
};

class GroupTransient : public GroupImpl
{
public:
    GroupTransient(QString name, int index, Category *category);
    ~GroupTransient();
    List<Division> *getDivisions();

private:
    List<Division> *m_divisions;
};

class PackageImpl : public Package
{
public:
    PackageImpl(int id, QString name, int mid, QString version, QString path);
    ~PackageImpl();
    int getMID();
    QString getVersion();
    QString getName();
    QString getPath();
    List<Category> *getCategories();
    List<CategoryMap> *getCategoryMaps();
    bool inherits(const char *name) const;
    virtual int getID();

private:
    int m_id;
    QString m_name;
    int m_mid;
    QString m_version;
    QString m_path;
};

class PackageTransient : public PackageImpl
{
public:
    PackageTransient(QString name, int mid, QString version, QString path);
    ~PackageTransient();
    List<Category> *getCategories();
    List<CategoryMap> *getCategoryMaps();

private:
    List<Category> *m_categories;
    List<CategoryMap> *m_categoryMaps;
};

class ReceptionistImpl : public Receptionist
{
public:
    WelcomeWord *welcome(Account *account) const;
};

class StampHistoryImpl : public StampHistory
{
public:
    StampHistoryImpl(int id, Account *account, QDate date);
    ~StampHistoryImpl();
    Account *getAccount();
    QDate getDate();
    void save();
    virtual int getID();

private:
    Account *m_account;
    QDate m_date;
    int m_id;
};

class TestRecordImpl : public TestRecord
{
public:
    TestRecordImpl(Account *account, Word *word, int status, int timeUsed);
    ~TestRecordImpl();
    Account *getAccount() const;
    Word *getWord() const;
    int getStatus() const;
    int getTimeUsed() const;

private:
    Account *m_account;
    Word *m_word;
    int m_status;
    int m_timeUsed;
};

class GroupTestLevelImpl : public GroupTestLevel
{
public:
    GroupTestLevelImpl(Account *account, Group *group, int level);
    GroupTestLevelImpl(int id, Account *account, Group *group, int level, int rise);
    Account *getAccount() const;
    Group *getGroup() const;
    int getLevel() const;
    int getRise() const;

private:
    int m_id;
    Account *m_account;
    Group *m_group;
    int m_level;
    int m_rise;
};

class WelcomeWordImpl : public WelcomeWord
{
public:
    WelcomeWordImpl(int id, int type, QString text, QString sound, QString emotion);
    ~WelcomeWordImpl();
    QString getText();
    QString getSound();
    QString getEmotion();
    int getType();
    virtual int getID();

private:
    int m_id;
    int m_type;
    QString m_text;
    QString m_sound;
    QString m_emotion;
};

class WordImpl : public Word
{
public:
    WordImpl(int id, int index, Division *division);
    ~WordImpl();
    Division *ownerDivision();
    QString getHeadword();
    QByteArray *getPronunciation();
    QString getExplain();
    int getIndex();
    bool inherits(const char *name) const;
    virtual int getID();

private:
    Division *m_division;
    int m_index;
    int m_id;
};

class WordTransient : public WordImpl
{
public:
    WordTransient(int index, Division *division);
    ~WordTransient();
};

#ifdef NOAH_PL_FIRST
// see PLObject.h; the NFlash classes have getID() at the same place
inline int Account::getID() { return static_cast<AccountImpl *>(this)->getID(); }
inline int Category::getID() { return static_cast<CategoryImpl *>(this)->getID(); }
inline int Division::getID() { return static_cast<DivisionImpl *>(this)->getID(); }
inline int ExerciseRecord::getID() { return static_cast<ExerciseRecordImpl *>(this)->getID(); }
inline int Group::getID() { return static_cast<GroupImpl *>(this)->getID(); }
inline int Package::getID() { return static_cast<PackageImpl *>(this)->getID(); }
inline int StampHistory::getID() { return static_cast<StampHistoryImpl *>(this)->getID(); }
inline int WelcomeWord::getID() { return static_cast<WelcomeWordImpl *>(this)->getID(); }
inline int Word::getID() { return static_cast<WordImpl *>(this)->getID(); }
inline void ExerciseRecord::setStatus(int status) { static_cast<ExerciseRecordImpl *>(this)->setStatus(status); }
#endif

#endif
