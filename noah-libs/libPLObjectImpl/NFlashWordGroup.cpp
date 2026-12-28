#include "NFlash.h"

QString NFlashWordGroup::getName()
{
    QString name;

    name = m_category->getName() + QString("_") + QString("%1").arg(m_index);
    return name;
}

bool NFlashWordGroup::inherits(const char *name) const
{
    return strcmp(name, "NFlashWordGroup") == 0 || Group::inherits(name);
}

NFlashWordGroup::NFlashWordGroup(int index, Category *category)
{
    m_index = index;
    m_category = category;
    m_id = -1;
}

NFlashWordGroup::~NFlashWordGroup()
{
}

GroupTestLevel *NFlashWordGroup::getTestLevel(Account *account)
{
    TestDAO *dao = gDAOFactory->createProductTestDAO();
    GroupTestLevel *level = dao->getGroupTestLevel(account, this);

    delete dao;
    return level;
}

List<Division> *NFlashWordGroup::getDivisions()
{
    ResourceDAO *dao = gDAOFactory->createProductResourceDAO();
    List<Division> *divisions = dao->getDivisions(this);

    delete dao;
    return divisions;
}

GroupExercise *NFlashWordGroup::getExerciseStat(Account *account)
{
    ExerciseDAO *dao = gDAOFactory->createProductExerciseDAO();
    GroupExercise *exercise = dao->getGroupExercise(account, this);

    delete dao;
    return exercise;
}

int NFlashWordGroup::getIndex()
{
    return m_index;
}

Category *NFlashWordGroup::ownerCategory()
{
    return m_category;
}

int NFlashWordGroup::getID()
{
    return m_id;
}

NFlashWordGroup::NFlashWordGroup(int id, int index, Category *category)
{
    m_index = index;
    m_category = category;
    m_id = id;
}
