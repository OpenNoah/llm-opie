#include "NFlash.h"

bool NFlashWordDivision::inherits(const char *name) const
{
    return strcmp(name, "NFlashWordDivision") == 0 || Division::inherits(name);
}

NFlashWordDivision::NFlashWordDivision(int index, Group *group)
{
    m_index = index;
    m_group = group;
    m_id = -1;
}

List<Word> *NFlashWordDivision::getWords()
{
    ResourceDAO *dao = gDAOFactory->createProductResourceDAO();
    List<Word> *words = dao->getWords(this);

    delete dao;
    return words;
}

int NFlashWordDivision::getIndex()
{
    return m_index;
}

Group *NFlashWordDivision::ownerGroup()
{
    return m_group;
}

int NFlashWordDivision::getID()
{
    return m_id;
}

NFlashWordDivision::NFlashWordDivision(int id, int index, Group *group)
{
    m_index = index;
    m_group = group;
    m_id = id;
}
