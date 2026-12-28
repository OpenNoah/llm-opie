#include "NFlash.h"

NFlashFileListTransient::NFlashFileListTransient()
{
    m_categories = 0;
    m_categories = new List<Category>;
}

NFlashFileListTransient::~NFlashFileListTransient()
{
    if (m_categories) {
        delete m_categories;
        m_categories = 0;
    }
}

List<Category> *NFlashFileListTransient::getCategories()
{
    m_categories->list->clear();

    int count = getItemCount();

    for (int i = 0; i < count; i++) {
        Category *category = new NFlashFileTransient(i, this);

        m_categories->append(category);
    }
    return m_categories;
}

bool NFlashFileListTransient::inherits(const char *name) const
{
    return strcmp(name, "NFlashFileListTransient") == 0 || strcmp(name, "Package") == 0 || NFlashFileList::inherits(name);
}
