/* The interfaces of libPLObjectImpl.so: packages of words, their contents and the learner's records.
   RE: the library has no public source; the classes are read from its virtual tables. */
#ifndef PLOBJECT_H
#define PLOBJECT_H

#include <string.h>
#include <qcstring.h>
#include <qlist.h>
#include <qstring.h>
#include <qdatetime.h>

/* RE: the vendor built libPLObjectImpl.so with an older version of this file (NOAH_PL_FIRST, set in the library's
   Makefile), in which the last functions of ten interfaces were missing; pocketeng has them. In the library the calls
   then go straight to the classes that implement them (PLObjectImpl.h, SqliteDAO.h). */
#ifdef NOAH_PL_FIRST
#define PL_ADDED
#define PL_PURE
#else
#define PL_ADDED virtual
#define PL_PURE = 0
#endif

// A list that owns its elements
template <class T> class List
{
public:
    List() : list(0)
    {
        list = new QList<T>;
        list->setAutoDelete(TRUE);
    }
    ~List()
    {
        if (list)
            delete list;
    }
    void append(T *item) { list->append(item); }
    QList<T> *list;
};

class Package;
class Category;
class CategoryMap;
class Group;
class Division;
class GroupTestLevel;

class Account
{
public:
    virtual ~Account() {}
    virtual QString getName() = 0;
    virtual void setName(QString name) = 0;
    virtual int getLevel() = 0;
    virtual void setLevel(int level) = 0;
    virtual void login() = 0;
    virtual void logout() = 0;
    PL_ADDED int getID() PL_PURE;
};

class Word
{
public:
    virtual ~Word() {}
    virtual Division *ownerDivision() = 0;
    virtual QString getHeadword() = 0;
    virtual QByteArray *getPronunciation() = 0;        // an mp3, 0: none
    virtual QString getExplain() = 0;
    virtual int getIndex() = 0;
    virtual bool inherits(const char *name) const { return strcmp(name, "Word") == 0; }
    PL_ADDED int getID() PL_PURE;
};

class Division
{
public:
    virtual ~Division() {}
    virtual Group *ownerGroup() = 0;
    virtual int getIndex() = 0;
    virtual List<Word> *getWords() = 0;
    virtual bool inherits(const char *name) const { return strcmp(name, "Division") == 0; }
    PL_ADDED int getID() PL_PURE;
};

class GroupExercise
{
public:
    virtual ~GroupExercise() {}
    virtual Group *getGroup() = 0;
    virtual Account *getAccount() = 0;
    virtual int getPassedCount() = 0;
    virtual int getTipsUsedCount() = 0;
    virtual int getTotalCount() = 0;
};

class Group
{
public:
    virtual ~Group() {}
    virtual Category *ownerCategory() = 0;
    virtual int getIndex() = 0;
    virtual QString getName() = 0;
    virtual GroupExercise *getExerciseStat(Account *account) = 0;
    virtual List<Division> *getDivisions() = 0;
    virtual bool inherits(const char *name) const { return strcmp(name, "Group") == 0; }
    virtual GroupTestLevel *getTestLevel(Account *account) = 0;
    PL_ADDED int getID() PL_PURE;
};

class Category
{
public:
    virtual ~Category() {}
    virtual Package *ownerPackage() = 0;
    virtual QString getName() = 0;
    virtual List<Group> *getGroups() = 0;
    virtual int getIndex() = 0;
    virtual bool inherits(const char *name) const { return strcmp(name, "Category") == 0; }
    PL_ADDED int getID() PL_PURE;
};

class Package
{
public:
    virtual ~Package() {}
    virtual int getMID() = 0;
    virtual QString getVersion() = 0;                  // "1.0.0"
    virtual QString getName() = 0;
    virtual QString getPath() = 0;
    virtual List<Category> *getCategories() = 0;
    virtual List<CategoryMap> *getCategoryMaps() = 0;
    virtual bool inherits(const char *name) const { return strcmp(name, "Package") == 0; }
    PL_ADDED int getID() PL_PURE;
};

class PackageManager
{
public:
    virtual ~PackageManager() {}
    virtual bool renewPackages() = 0;
    virtual bool addPackage(Package *package) = 0;
    virtual bool removePackage(Package *package) = 0;
    virtual bool updatePackage(Package *package) = 0;
    virtual Package *getCurrentPackage() = 0;
    virtual bool renewNFlashFileList() = 0;
};

class PackageManagerImpl : public PackageManager
{
public:
    PackageManagerImpl();
    ~PackageManagerImpl();
    bool renewPackages();
    bool addPackage(Package *package);
    bool removePackage(Package *package);
    bool updatePackage(Package *package);
    Package *getCurrentPackage();
    bool renewNFlashFileList();
    bool newPackage(QString path);
};

class ExerciseRecord
{
public:
    virtual ~ExerciseRecord() {}
    virtual Account *getAccount() const = 0;
    virtual Word *getWord() const = 0;
    virtual QDateTime getDateTime() const = 0;
    virtual int getStatus() const = 0;
    virtual int getTimeUsed() const = 0;
    virtual void setAccount(Account *account) = 0;
    virtual void setWord(Word *word) = 0;
    virtual void setDateTime(QDateTime time) = 0;
    virtual void setTimeUsed(int time) = 0;
    PL_ADDED int getID() PL_PURE;
    PL_ADDED void setStatus(int status) PL_PURE;
};

class ExerciseStatus
{
public:
    virtual ~ExerciseStatus() {}
    virtual Account *getAccount() = 0;
    virtual QDateTime getLastDateTime() = 0;
};

class TestRecord
{
public:
    virtual ~TestRecord() {}
    virtual Account *getAccount() const = 0;
    virtual Word *getWord() const = 0;
    virtual int getStatus() const = 0;
    virtual int getTimeUsed() const = 0;
};

class StampHistory
{
public:
    virtual ~StampHistory() {}
    virtual Account *getAccount() = 0;
    virtual QDate getDate() = 0;
    virtual void save() = 0;
    PL_ADDED int getID() PL_PURE;
};

class WelcomeWord
{
public:
    virtual ~WelcomeWord() {}
    virtual QString getText() = 0;
    virtual QString getSound() = 0;
    virtual QString getEmotion() = 0;
    virtual int getType() = 0;
    PL_ADDED int getID() PL_PURE;
};

class Receptionist
{
public:
    virtual ~Receptionist() {}
    virtual WelcomeWord *welcome(Account *account) const = 0;
};

class AccountDAO
{
public:
    virtual ~AccountDAO() {}
    virtual Account *createAccount(QString name) = 0;
    virtual bool deleteAccount(Account *account) = 0;
    virtual bool updateAccount(Account *account) = 0;
    virtual Account *getAccount(QString name) = 0;
    virtual List<Account> *getAllAccounts() = 0;
};

class ResourceDAO
{
public:
    virtual ~ResourceDAO() {}
    virtual List<Package> *getPackages() = 0;
    virtual List<Category> *getCategories(Package *package) = 0;
    virtual List<Group> *getGroups(Category *category) = 0;
    virtual List<Division> *getDivisions(Group *group) = 0;
    virtual List<Word> *getWords(Division *division) = 0;
    virtual bool addPackage(Package *package) = 0;
    virtual bool removePackage(Package *package) = 0;
    virtual bool updatePackage(Package *package) = 0;
    virtual Package *getPackage(int id) = 0;
    PL_ADDED QString getPackageVersion(int id) PL_PURE;
    PL_ADDED bool updatePackageVersion(Package *package) PL_PURE;
};

class WelcomeDAO
{
public:
    virtual ~WelcomeDAO() {}
    virtual List<WelcomeWord> *getAllWelcomeWords() = 0;
};

class ExerciseDAO
{
public:
    virtual ~ExerciseDAO() {}
    virtual ExerciseStatus *getExerciseStatus(Account *account) = 0;
    virtual bool saveRecored(ExerciseRecord *record) = 0;
    virtual GroupExercise *getGroupExercise(Account *account, Group *group) = 0;
    virtual Division *getLastLearnedDivision(Account *account, Group *group) = 0;
    virtual List<Word> *getUnpassedWords(Division *division, Account *account) = 0;
    virtual bool clearRecords(Account *account) = 0;
};

class StampDAO
{
public:
    virtual ~StampDAO() {}
    virtual bool saveStampHistory(StampHistory *history) = 0;
    virtual List<StampHistory> *getStampHistories(Account *account, QDate from, QDate to) = 0;
    virtual QDate getLastStampDate(Account *account) = 0;
    virtual bool clearHistories(Account *account) = 0;
};

class TestDAO
{
public:
    virtual ~TestDAO() {}
    virtual bool saveGroupTestLevel(GroupTestLevel *level) = 0;
    virtual GroupTestLevel *getGroupTestLevel(Account *account, Group *group) = 0;
    virtual bool clearGroupTestLevel(Account *account) = 0;
};

class TransactionalDAO
{
public:
    virtual void beginTransaction(QCString name) = 0;
    virtual void commitTransaction(QCString name) = 0;
    virtual void rollbackTransaction(QCString name) = 0;
};

class DAOFactory
{
public:
    virtual ~DAOFactory() {}
    virtual AccountDAO *createProductAccountDAO() = 0;
    virtual ResourceDAO *createProductResourceDAO() = 0;
    virtual WelcomeDAO *createProductWelcomeDAO() = 0;
    virtual ExerciseDAO *createProductExerciseDAO() = 0;
    virtual StampDAO *createProductStampDAO() = 0;
    virtual TestDAO *createProductTestDAO() = 0;
    virtual TransactionalDAO *createProductTranxDAO() = 0;
};

class SqliteDAOFactory : public DAOFactory
{
public:
    SqliteDAOFactory();
    AccountDAO *createProductAccountDAO();
    ResourceDAO *createProductResourceDAO();
    WelcomeDAO *createProductWelcomeDAO();
    ExerciseDAO *createProductExerciseDAO();
    StampDAO *createProductStampDAO();
    TestDAO *createProductTestDAO();
    TransactionalDAO *createProductTranxDAO();
};

class GenericFactory
{
public:
    virtual ~GenericFactory() {}
    virtual ExerciseRecord *createExerciseRecord(Account *account, Word *word, int status, int time) = 0;
    virtual TestRecord *createTestRecord(Account *account, Word *word, int status, int time) = 0;
    virtual Receptionist *createReceptionist() = 0;
    virtual GroupTestLevel *createGroupTestLevel(Account *account, Group *group, int level) = 0;
    virtual StampHistory *createStampHistory(Account *account, QDate date) = 0;
};

class SqliteGenericFactory : public GenericFactory
{
public:
    SqliteGenericFactory();
    ~SqliteGenericFactory();
    ExerciseRecord *createExerciseRecord(Account *account, Word *word, int status, int time);
    TestRecord *createTestRecord(Account *account, Word *word, int status, int time);
    Receptionist *createReceptionist();
    GroupTestLevel *createGroupTestLevel(Account *account, Group *group, int level);
    StampHistory *createStampHistory(Account *account, QDate date);
};

#undef PL_ADDED
#undef PL_PURE

extern DAOFactory *gDAOFactory;
extern GenericFactory *gGenericFactory;
extern Account *gCurrentAccount;

#endif
