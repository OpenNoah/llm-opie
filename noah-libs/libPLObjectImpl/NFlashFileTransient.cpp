#include "NFlash.h"

NFlashFileTransient::NFlashFileTransient(int index, Package *package) : NFlashFile(index, package)
{
    m_groups = 0;
    m_groups = new List<Group>;
}

NFlashFileTransient::~NFlashFileTransient()
{
    if (m_groups) {
        delete m_groups;
        m_groups = 0;
    }
}

List<Group> *NFlashFileTransient::getGroups()
{
    m_groups->list->clear();

    int count = getWordCount();
    int groups = count / WORDS_IN_GROUP;

    if (count % WORDS_IN_GROUP > 0)
        groups++;
    for (int i = 0; i < groups; i++) {
        Group *group = new NFlashWordGroupTransient(i, this);

        m_groups->append(group);
    }
    return m_groups;
}

bool NFlashFileTransient::inherits(const char *name) const
{
    return strcmp(name, "NFlashFileTransient") == 0 || strcmp(name, "Category") == 0 || NFlashFile::inherits(name);
}
