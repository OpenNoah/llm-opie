#include "TestWordSelector.h"

#include <stdlib.h>
#include <time.h>

TestWordSelector::TestWordSelector()
{
}

TestWordSelector::~TestWordSelector()
{
}

// Up to count words of at most 30 letters
void TestWordSelector::select(List<Word> *words, Group *group, int count)
{
    List<Division> *divisions = group->getDivisions();
    for (Division *division = divisions->list->first(); division; division = divisions->list->next()) {
        List<Word> *part = division->getWords();
        List<Word> *rest = new List<Word>;
        part->list->setAutoDelete(FALSE);
        for (Word *word = part->list->first(); word; word = part->list->next()) {
            if (word->getHeadword().length() > 30)
                rest->list->append(word);
            else
                words->list->append(word);
        }
        delete part;
        delete rest;
    }
    while ((int)words->list->count() > count) {
        srand(time(0));
        int index = rand() % (int)words->list->count();
        Word *word = words->list->at(index);
        words->list->remove(word);
        if (!words->list->autoDelete())
            delete word;
    }
    words->list->count();
}
