#include "PLObjectImpl.h"
#include <qtextcodec.h>

/* RE: vendor: the length of the name is not checked. It is stored in the locale's code and read
   as GBK. */
GroupImpl::GroupImpl(int id, QString name, int index, Category *category)
{
    m_index = index;
    m_category = category;
    m_id = id;
    memset(m_name, 0, sizeof(m_name));
#ifdef __mips__
    strcpy(m_name, name.local8Bit());
#else
    if (name.length())
        strncat(m_name, name.local8Bit(), sizeof(m_name) - 1);
#endif
    m_name[sizeof(m_name) - 1] = 0;
}

bool GroupImpl::inherits(const char *name) const
{
    return strcmp(name, "GroupImpl") == 0 || Group::inherits(name);
}

GroupImpl::~GroupImpl()
{
}

QString GroupImpl::getName()
{
    return QTextCodec::codecForName("gbk")->toUnicode(m_name);
}

List<Division> *GroupImpl::getDivisions()
{
    ResourceDAO *dao = gDAOFactory->createProductResourceDAO();
    List<Division> *divisions = dao->getDivisions(this);

    delete dao;
    return divisions;
}

GroupTestLevel *GroupImpl::getTestLevel(Account *account)
{
    TestDAO *dao = gDAOFactory->createProductTestDAO();
    GroupTestLevel *level = dao->getGroupTestLevel(account, this);

    delete dao;
    return level;
}

GroupExercise *GroupImpl::getExerciseStat(Account *account)
{
    ExerciseDAO *dao = gDAOFactory->createProductExerciseDAO();
    GroupExercise *exercise = dao->getGroupExercise(account, this);

    delete dao;
    return exercise;
}

int GroupImpl::getIndex()
{
    return m_index;
}

Category *GroupImpl::ownerCategory()
{
    return m_category;
}

int GroupImpl::getID()
{
    return m_id;
}
