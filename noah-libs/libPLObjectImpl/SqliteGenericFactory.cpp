#include "PLObjectImpl.h"

GenericFactory *gGenericFactory = 0;

SqliteGenericFactory::SqliteGenericFactory()
{
    gGenericFactory = this;
}

ExerciseRecord *SqliteGenericFactory::createExerciseRecord(Account *account, Word *word, int status, int time)
{
    return new ExerciseRecordImpl(account, word, status, time);
}

TestRecord *SqliteGenericFactory::createTestRecord(Account *account, Word *word, int status, int time)
{
    return new TestRecordImpl(account, word, status, time);
}

SqliteGenericFactory::~SqliteGenericFactory()
{
    gGenericFactory = 0;
}

GroupTestLevel *SqliteGenericFactory::createGroupTestLevel(Account *account, Group *group, int level)
{
    return new GroupTestLevelImpl(account, group, level);
}

StampHistory *SqliteGenericFactory::createStampHistory(Account *account, QDate date)
{
    return new StampHistoryImpl(-1, account, date);
}

Receptionist *SqliteGenericFactory::createReceptionist()
{
    return new ReceptionistImpl;
}
