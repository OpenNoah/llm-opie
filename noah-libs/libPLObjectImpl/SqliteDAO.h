/* The access to the database's tables. RE: the names are the vendor's. */
#ifndef SQLITEDAO_H
#define SQLITEDAO_H

#include "PLObject.h"

class SqliteAccountDAO : public AccountDAO
{
public:
    SqliteAccountDAO();
    ~SqliteAccountDAO();
    Account *createAccount(QString name);
    bool deleteAccount(Account *account);
    bool updateAccount(Account *account);
    Account *getAccount(QString name);
    List<Account> *getAllAccounts();
};

class SqliteResourceDAO : public ResourceDAO
{
public:
    SqliteResourceDAO();
    ~SqliteResourceDAO();
    List<Package> *getPackages();
    List<Category> *getCategories(Package *package);
    List<Group> *getGroups(Category *category);
    List<Division> *getDivisions(Group *group);
    List<Word> *getWords(Division *division);
    bool addPackage(Package *package);
    bool removePackage(Package *package);
    bool updatePackage(Package *package);
    Package *getPackage(int id);
    virtual QString getPackageVersion(int id);
    virtual bool updatePackageVersion(Package *package);
};

class SqliteWelcomeDAO : public WelcomeDAO
{
public:
    SqliteWelcomeDAO();
    ~SqliteWelcomeDAO();
    List<WelcomeWord> *getAllWelcomeWords();

private:
    bool Init();
    void rollback_trans(const char *name);
};

class SqliteExerciseDAO : public ExerciseDAO
{
public:
    SqliteExerciseDAO();
    ~SqliteExerciseDAO();
    ExerciseStatus *getExerciseStatus(Account *account);
    bool saveRecored(ExerciseRecord *record);
    GroupExercise *getGroupExercise(Account *account, Group *group);
    Division *getLastLearnedDivision(Account *account, Group *group);
    List<Word> *getUnpassedWords(Division *division, Account *account);
    bool clearRecords(Account *account);
};

class SqliteStampDAO : public StampDAO
{
public:
    SqliteStampDAO();
    ~SqliteStampDAO();
    bool saveStampHistory(StampHistory *history);
    List<StampHistory> *getStampHistories(Account *account, QDate from, QDate to);
    QDate getLastStampDate(Account *account);
    bool clearHistories(Account *account);
};

class SqliteTestDAO : public TestDAO
{
public:
    SqliteTestDAO();
    ~SqliteTestDAO();
    bool saveGroupTestLevel(GroupTestLevel *level);
    GroupTestLevel *getGroupTestLevel(Account *account, Group *group);
    bool clearGroupTestLevel(Account *account);
};

class SqliteTransactionalDAO : public TransactionalDAO
{
public:
    void beginTransaction(QCString name);
    void commitTransaction(QCString name);
    void rollbackTransaction(QCString name);
};

#ifdef NOAH_PL_FIRST
// see PLObject.h
inline QString ResourceDAO::getPackageVersion(int id) { return static_cast<SqliteResourceDAO *>(this)->getPackageVersion(id); }
inline bool ResourceDAO::updatePackageVersion(Package *package) { return static_cast<SqliteResourceDAO *>(this)->updatePackageVersion(package); }
#endif

#endif
