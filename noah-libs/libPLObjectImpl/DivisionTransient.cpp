#include "PLObjectImpl.h"

DivisionTransient::DivisionTransient(int index, Group *group) : DivisionImpl(-1, index, group)
{
    m_words = new List<Word>;
}

DivisionTransient::~DivisionTransient()
{
    m_words->list->setAutoDelete(FALSE);
    for (Word *word = m_words->list->first(); word; word = m_words->list->first()) {
        m_words->list->remove(word);
        delete word;
    }

    QList<Word> *list = m_words->list;

    list->setAutoDelete(TRUE);
    delete m_words;
}

List<Word> *DivisionTransient::getWords()
{
    return m_words;
}
