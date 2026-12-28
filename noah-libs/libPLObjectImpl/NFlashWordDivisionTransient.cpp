#include "NFlash.h"

bool NFlashWordDivisionTransient::inherits(const char *name) const
{
    return strcmp(name, "NFlashWordDivisionTransient") == 0 || strcmp(name, "Division") == 0 || NFlashWordDivision::inherits(name);
}

NFlashWordDivisionTransient::NFlashWordDivisionTransient(int index, Group *group) : NFlashWordDivision(index, group)
{
    m_words = 0;
    m_words = new List<Word>;
}

NFlashWordDivisionTransient::~NFlashWordDivisionTransient()
{
    if (m_words) {
        delete m_words;
        m_words = 0;
    }
}

List<Word> *NFlashWordDivisionTransient::getWords()
{
    m_words->list->clear();

    NFlashFile *file = (NFlashFile *)ownerGroup()->ownerCategory();
    int count = file->getWordCount();

    for (int i = 0; i < WORDS_IN_DIVISION; i++) {
        int index = ownerGroup()->getIndex() * WORDS_IN_GROUP + getIndex() * WORDS_IN_DIVISION + i;

        if (index >= count)
            break;

        Word *word = new NFlashWordTransient(index, this);

        m_words->append(word);
    }
    return m_words;
}
