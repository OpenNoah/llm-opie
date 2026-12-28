#include "PLObjectImpl.h"

TestRecordImpl::~TestRecordImpl()
{
}

Account *TestRecordImpl::getAccount() const
{
    return m_account;
}

int TestRecordImpl::getTimeUsed() const
{
    return m_timeUsed;
}

int TestRecordImpl::getStatus() const
{
    return m_status;
}

Word *TestRecordImpl::getWord() const
{
    return m_word;
}

TestRecordImpl::TestRecordImpl(Account *account, Word *word, int status, int timeUsed)
{
    m_account = account;
    m_word = word;
    m_status = status;
    m_timeUsed = timeUsed;
}
