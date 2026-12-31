#include "PLObjectImpl.h"

PackageImpl::~PackageImpl()
{
}

bool PackageImpl::inherits(const char *name) const
{
    return strcmp(name, "PackageImpl") == 0 || Package::inherits(name);
}

PackageImpl::PackageImpl(int id, QString name, int mid, QString version, QString path)
    : m_id(id), m_name(name), m_mid(mid), m_version(version), m_path(path)
{
}

QString PackageImpl::getVersion()
{
    return m_version;
}

QString PackageImpl::getName()
{
    return m_name;
}

QString PackageImpl::getPath()
{
    return m_path;
}

/* RE: vendor: without a return */
List<CategoryMap> *PackageImpl::getCategoryMaps()
{
#ifndef __mips__
    return 0;
#endif
}

List<Category> *PackageImpl::getCategories()
{
    ResourceDAO *dao = gDAOFactory->createProductResourceDAO();
    List<Category> *categories = dao->getCategories(this);

    delete dao;
    return categories;
}

int PackageImpl::getID()
{
    return m_id;
}

int PackageImpl::getMID()
{
    return m_mid;
}
