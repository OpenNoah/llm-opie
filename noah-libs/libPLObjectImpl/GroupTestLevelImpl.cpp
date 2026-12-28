#include "PLObjectImpl.h"

GroupTestLevelImpl::GroupTestLevelImpl(Account *account, Group *group, int level)
{
    m_account = account;
    m_group = group;
    m_level = level;
    m_id = -1;
    m_rise = -1;
}

int GroupTestLevelImpl::getRise() const
{
    return m_rise;
}

int GroupTestLevelImpl::getLevel() const
{
    return m_level;
}

Group *GroupTestLevelImpl::getGroup() const
{
    return m_group;
}

Account *GroupTestLevelImpl::getAccount() const
{
    return m_account;
}

GroupTestLevelImpl::GroupTestLevelImpl(int id, Account *account, Group *group, int level, int rise)
{
    m_id = id;
    m_account = account;
    m_group = group;
    m_level = level;
    m_rise = rise;
}
