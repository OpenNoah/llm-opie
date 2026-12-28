#include "PLObjectImpl.h"

GroupExerciseImpl::~GroupExerciseImpl()
{
}

int GroupExerciseImpl::getTotalCount()
{
    return m_total;
}

int GroupExerciseImpl::getTipsUsedCount()
{
    return m_tipsUsed;
}

int GroupExerciseImpl::getPassedCount()
{
    return m_passed;
}

Account *GroupExerciseImpl::getAccount()
{
    return m_account;
}

Group *GroupExerciseImpl::getGroup()
{
    return m_group;
}

GroupExerciseImpl::GroupExerciseImpl(int passed, int tipsUsed, int total, Group *group, Account *account)
{
    m_group = group;
    m_account = account;
    m_passed = passed;
    m_tipsUsed = tipsUsed;
    m_total = total;
}
