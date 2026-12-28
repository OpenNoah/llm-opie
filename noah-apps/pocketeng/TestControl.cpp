#include "TestControl.h"

#include <stdio.h>
#include <sys/time.h>

#ifndef __mips__
#include "GroupTestLevel.h"
#endif
#include "SetDifficultyUI.h"
#include "TestEntryUI.h"
#include "TestResultUI.h"
#include "TestUI.h"

TestControl::TestControl(List<Word> *words)
    : m_difficultyUI(0), m_entryUI(0), m_testUI(0), m_resultUI(0), m_words(words), m_rate(0), m_wins(0), m_index(1)
{
#ifndef __mips__
    m_state = Difficulty;
    m_level = 0;
#endif
    m_records = new List<TestRecord>;
    m_difficultyUI = new SetDifficultyUI(m_words, this);
    m_entryUI = new TestEntryUI(m_words, this);
    m_testUI = new TestUI(m_words, this);
    m_resultUI = new TestResultUI(this);
}

TestControl::~TestControl()
{
    if (m_difficultyUI)
        delete m_difficultyUI;
    if (m_entryUI)
        delete m_entryUI;
    if (m_testUI)
        delete m_testUI;
    if (m_resultUI)
        delete m_resultUI;
    if (m_records)
        delete m_records;
}

void TestControl::showView()
{
    printf("TestControl::showView begin\n");
    m_state = Difficulty;
    m_difficultyUI->exec(false);
    printf("TestControl::showView end\n");
}

void TestControl::nextView()
{
    switch (m_state) {
    case Difficulty:
        m_state = Entry;
        m_entryUI->exec(false);
        break;
    case Entry:
        m_state = Test;
        m_wins = 0;
        m_testUI->componnentTxt();
        m_testUI->initParameter();
        m_testUI->exec(false);
        break;
    case Test:
        m_state = Result;
        m_testUI->close();
        m_resultUI->exec(false);
        break;
    case Result:
        m_state = Difficulty;
        break;
    }
}

void TestControl::doReDefy()
{
    m_resultUI->close();
    m_state = Entry;
    nextView();
}

void TestControl::closeView()
{
    switch (m_state) {
    case Difficulty:
        m_difficultyUI->close();
        break;
    case Entry:
        m_state = Difficulty;
        m_entryUI->close();
        break;
    case Test:
        m_state = Entry;
        m_wins = 0;
        m_testUI->close();
        break;
    case Result:
        m_resultUI->close();
        printf("closeView4 TESTCONTROL_ResultUI end\n");
        break;
    }
}

void TestControl::abort()
{
    switch (m_state) {
    case Difficulty:
        m_difficultyUI->close();
        m_state = Result;
        break;
    case Entry:
        m_entryUI->close();
        m_state = Result;
        break;
    case Test:
        m_testUI->close();
        m_state = Result;
        break;
    case Result:
        m_resultUI->close();
        m_state = Result;
        break;
    }
}

void TestControl::nextWord()
{
    m_index++;
    Word *word = m_words->list->next();
    if (word) {
        m_testUI->updateView();
        return;
    }
    int level = 0;
    int right = 0;
    int time = 0;
    calculate(m_records, level, right, time);
    gCurrentAccount->setLevel(level);
    TransactionalDAO *transaction = gDAOFactory->createProductTranxDAO();
    AccountDAO *accounts = gDAOFactory->createProductAccountDAO();
    transaction->beginTransaction("nextWord");
    struct timeval tvStart;
    gettimeofday(&tvStart, 0);
    printf("tvStart.tv_sec = %ld ,tvStart.tv_usec = %ld  \n", tvStart.tv_sec, tvStart.tv_usec);
    printf("msec = %d ,second = %d \n", QTime::currentTime().msec(), QTime::currentTime().second());
    accounts->updateAccount(gCurrentAccount);
    delete accounts;
    Group *group = m_words->list->first()->ownerDivision()->ownerGroup();
    TestDAO *tests = gDAOFactory->createProductTestDAO();
    GroupTestLevel *result = gGenericFactory->createGroupTestLevel(gCurrentAccount, group, level);
    tests->saveGroupTestLevel(result);
    transaction->commitTransaction("nextWord");
    struct timeval tvEnd;
    gettimeofday(&tvEnd, 0);
    printf("00000 tvEnd.tv_sec = %ld ,tvEnd.tv_usec = %ld  \n", tvEnd.tv_sec, tvEnd.tv_usec);
    double lTime = (tvEnd.tv_sec * 1000000.0 + tvEnd.tv_usec) - (tvStart.tv_sec * 1000000.0 + tvStart.tv_usec);
#ifdef __mips__
    // Vendor bug: a double for %ld
    printf(" lTime = %ld \n ", lTime);
#else
    printf(" lTime = %ld \n ", (long)lTime);
#endif
    printf("msec2 = %d second2 = %d\n", QTime::currentTime().msec(), QTime::currentTime().second());
    // Vendor bug: the class is not known here, its destructor is not called
    delete result;
    delete tests;
    delete transaction;
    printf("msec2 = %d second2 = %d\n", QTime::currentTime().msec(), QTime::currentTime().second());
    m_resultUI->updateView(level, right, m_total - right);
    printf("msec2 = %d second2 = %d\n", QTime::currentTime().msec(), QTime::currentTime().second());
    nextView();
    printf("msec2 = %d second2 = %d\n", QTime::currentTime().msec(), QTime::currentTime().second());
}

void TestControl::wordCompleted(int status, int time)
{
    Account *account = gCurrentAccount;
    Word *word = m_words->list->current();
    TestRecord *record = gGenericFactory->createTestRecord(account, word, status, time);
    for (TestRecord *r = m_records->list->first(); r; r = m_records->list->next()) {
        if (r->getWord()->getIndex() == word->getIndex()) {
            m_records->list->remove(r);
            break;
        }
    }
    m_records->list->append(record);
}

void TestControl::calculate(List<TestRecord> *records, int &level, int &right, int &time)
{
    QString word = "";
    m_total = records->list->count();
    for (TestRecord *r = records->list->first(); r; r = records->list->next()) {
        if (r->getStatus() == 0) {
            right++;
            time += r->getTimeUsed();
            word = r->getWord()->getHeadword();
            word = word.lower();
        }
    }
    switch ((int)(right * 10.0 / m_total)) {
    case 10:
        level = 11;
        break;
    case 1:
    case 2:
    case 3:
        level = 2;
        break;
    case 4:
    case 5:
    case 6:
        level = 5;
        break;
    case 7:
    case 8:
    case 9:
        level = 8;
        break;
    case 0:
        level = 0;
        break;
    }
}

void TestControl::setLevel(int level)
{
    m_level = level;
}

int TestControl::getLevel()
{
    return m_level;
}

void TestControl::setCurrentUI(int ui)
{
    m_state = ui;
}

void TestControl::setRate(int rate)
{
    m_rate = rate;
}

int TestControl::getRate()
{
    return m_rate;
}

void TestControl::setWinNum()
{
    m_wins++;
}

int TestControl::getWinNum()
{
    return m_wins;
}

void TestControl::setCurrentWordIndex()
{
    m_index = 1;
}

int TestControl::getCurrentWordIndex()
{
    return m_index;
}
