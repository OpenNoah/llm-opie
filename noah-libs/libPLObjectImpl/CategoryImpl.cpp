#include "PLObjectImpl.h"

bool CategoryImpl::inherits(const char *name) const
{
    return strcmp(name, "CategoryImpl") == 0 || Category::inherits(name);
}

CategoryImpl::~CategoryImpl()
{
}

CategoryImpl::CategoryImpl(int id, QString name, int index, Package *package) : m_name(name)
{
    m_index = index;
    m_package = package;
    m_id = id;
}

QString CategoryImpl::getName()
{
    return m_name;
}

int CategoryImpl::getIndex()
{
    return m_index;
}

List<Group> *CategoryImpl::getGroups()
{
    ResourceDAO *dao = gDAOFactory->createProductResourceDAO();
    List<Group> *groups = dao->getGroups(this);

    delete dao;
    return groups;
}

Package *CategoryImpl::ownerPackage()
{
    return m_package;
}

int CategoryImpl::getID()
{
    return m_id;
}
