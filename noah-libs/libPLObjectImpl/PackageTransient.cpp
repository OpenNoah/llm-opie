#include "PLObjectImpl.h"

PackageTransient::PackageTransient(QString name, int mid, QString version, QString path)
    : PackageImpl(-1, name, mid, version, path)
{
    m_categories = new List<Category>;
    m_categoryMaps = new List<CategoryMap>;
}

PackageTransient::~PackageTransient()
{
    if (m_categories)
        delete m_categories;
    if (m_categoryMaps)
        delete m_categoryMaps;
}

List<CategoryMap> *PackageTransient::getCategoryMaps()
{
    return m_categoryMaps;
}

List<Category> *PackageTransient::getCategories()
{
    return m_categories;
}
