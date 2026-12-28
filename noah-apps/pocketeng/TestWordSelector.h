#ifndef TESTWORDSELECTOR_H
#define TESTWORDSELECTOR_H

#include "PLObject.h"

// Picks the words of a test
class TestWordSelector
{
public:
    TestWordSelector();
    ~TestWordSelector();
    void select(List<Word> *words, Group *group, int count);
};

#endif
