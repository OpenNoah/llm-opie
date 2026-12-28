#include "PLObjectImpl.h"

StampHistoryImpl::StampHistoryImpl(int id, Account *account, QDate date) : m_account(account), m_date(date), m_id(id)
{
}

QDate StampHistoryImpl::getDate()
{
    return m_date;
}

StampHistoryImpl::~StampHistoryImpl()
{
}

void StampHistoryImpl::save()
{
}

Account *StampHistoryImpl::getAccount()
{
    return m_account;
}

int StampHistoryImpl::getID()
{
    return m_id;
}
