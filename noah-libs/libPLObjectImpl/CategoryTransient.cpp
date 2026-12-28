#include "PLObjectImpl.h"

CategoryTransient::CategoryTransient(QString name, int index, Package *package) : CategoryImpl(-1, name, index, package)
{
    m_groups = new List<Group>;
}

CategoryTransient::~CategoryTransient()
{
    if (m_groups)
        delete m_groups;
}

List<Group> *CategoryTransient::getGroups()
{
    return m_groups;
}
