#include "PLObjectImpl.h"

Account *gCurrentAccount = 0;

AccountImpl::~AccountImpl()
{
}

AccountImpl::AccountImpl(int id, QString name, int level) : m_name(name)
{
    m_level = level;
    m_id = id;
}

QString AccountImpl::getName()
{
    return m_name;
}

void AccountImpl::setName(QString name)
{
    m_name = name;
}

int AccountImpl::getID()
{
    return m_id;
}

void AccountImpl::setLevel(int level)
{
    m_level = level;
}

int AccountImpl::getLevel()
{
    return m_level;
}

void AccountImpl::logout()
{
    if (gCurrentAccount == this)
        gCurrentAccount = 0;
}

void AccountImpl::login()
{
    gCurrentAccount = this;
}
