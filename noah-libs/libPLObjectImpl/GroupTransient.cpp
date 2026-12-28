#include "PLObjectImpl.h"

GroupTransient::GroupTransient(QString name, int index, Category *category) : GroupImpl(-1, name, index, category)
{
    m_divisions = new List<Division>;
}

GroupTransient::~GroupTransient()
{
    if (m_divisions)
        delete m_divisions;
}

List<Division> *GroupTransient::getDivisions()
{
    return m_divisions;
}
