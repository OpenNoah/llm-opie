#include "PLObjectImpl.h"

ExerciseRecordImpl::ExerciseRecordImpl(Account *account, Word *word, int id, QDateTime time, int status, int timeUsed)
    : m_account(account), m_word(word), m_time(time), m_status(status), m_timeUsed(timeUsed), m_id(id)
{
}

QDateTime ExerciseRecordImpl::getDateTime() const
{
    return m_time;
}

ExerciseRecordImpl::ExerciseRecordImpl(Account *account, Word *word, int status, int timeUsed)
    : m_account(account), m_word(word), m_time(QDateTime::currentDateTime()), m_status(status), m_timeUsed(timeUsed), m_id(-1)
{
}

ExerciseRecordImpl::~ExerciseRecordImpl()
{
}

void ExerciseRecordImpl::setTimeUsed(int time)
{
    m_timeUsed = time;
}

void ExerciseRecordImpl::setStatus(int status)
{
    m_status = status;
}

void ExerciseRecordImpl::setDateTime(QDateTime time)
{
    m_time = time;
}

void ExerciseRecordImpl::setWord(Word *word)
{
    m_word = word;
}

void ExerciseRecordImpl::setAccount(Account *account)
{
    m_account = account;
}

int ExerciseRecordImpl::getTimeUsed() const
{
    return m_timeUsed;
}

int ExerciseRecordImpl::getStatus() const
{
    return m_status;
}

Word *ExerciseRecordImpl::getWord() const
{
    return m_word;
}

Account *ExerciseRecordImpl::getAccount() const
{
    return m_account;
}

int ExerciseRecordImpl::getID()
{
    return m_id;
}
