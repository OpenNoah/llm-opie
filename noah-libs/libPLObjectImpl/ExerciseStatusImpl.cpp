#include "PLObjectImpl.h"

ExerciseStatusImpl::ExerciseStatusImpl(Account *account, QDateTime last) : m_account(account), m_last(last)
{
}

QDateTime ExerciseStatusImpl::getLastDateTime()
{
    return m_last;
}

ExerciseStatusImpl::~ExerciseStatusImpl()
{
}

Account *ExerciseStatusImpl::getAccount()
{
    return m_account;
}
