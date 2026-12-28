#include "PLObjectImpl.h"

bool DivisionImpl::inherits(const char *name) const
{
    return strcmp(name, "DivisionImpl") == 0 || Division::inherits(name);
}

DivisionImpl::~DivisionImpl()
{
}

List<Word> *DivisionImpl::getWords()
{
    ResourceDAO *dao = gDAOFactory->createProductResourceDAO();
    List<Word> *words = dao->getWords(this);

    delete dao;
    return words;
}

int DivisionImpl::getIndex()
{
    return m_index;
}

Group *DivisionImpl::ownerGroup()
{
    return m_group;
}

int DivisionImpl::getID()
{
    return m_id;
}

DivisionImpl::DivisionImpl(int id, int index, Group *group)
{
    m_group = group;
    m_index = index;
    m_id = id;
}
