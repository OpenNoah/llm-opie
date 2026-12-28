#include "NFlash.h"

NFlashWordGroupTransient::NFlashWordGroupTransient(int index, Category *category) : NFlashWordGroup(index, category)
{
    m_divisions = 0;
    m_divisions = new List<Division>;
}

NFlashWordGroupTransient::~NFlashWordGroupTransient()
{
    if (m_divisions) {
        delete m_divisions;
        m_divisions = 0;
    }
}

List<Division> *NFlashWordGroupTransient::getDivisions()
{
    m_divisions->list->clear();

    int count = (((NFlashFile *)ownerCategory())->getWordCount() - getIndex() * WORDS_IN_GROUP) / WORDS_IN_DIVISION;

    if ((((NFlashFile *)ownerCategory())->getWordCount() - getIndex() * WORDS_IN_GROUP) % WORDS_IN_DIVISION > 0)
        count++;
    if (count > DIVISIONS_IN_GROUP)
        count = DIVISIONS_IN_GROUP;
    for (int i = 0; i < count; i++) {
        Division *division = new NFlashWordDivisionTransient(i, this);

        m_divisions->append(division);
    }
    return m_divisions;
}

bool NFlashWordGroupTransient::inherits(const char *name) const
{
    return strcmp(name, "NFlashWordGroupTransient") == 0 || strcmp(name, "Group") == 0 || NFlashWordGroup::inherits(name);
}
