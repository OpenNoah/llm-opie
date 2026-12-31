#include "ExerciseControl.h"

#include <stdio.h>

#include "ExerciseUI.h"
#include "ExerciseUICheck.h"
#include "ExerciseUIResult.h"
#include "ViewHistoryControl.h"

ExerciseControl::ExerciseControl(Group *group)
    : QWidget(), m_group(group), m_divisions(0), m_words(0), m_index(0), m_last(false), m_ui(0), m_result(0), m_check(0),
      m_records(0), m_state(Exercise)
{
    initExerciseUI(Exer_Next);
}

ExerciseControl::~ExerciseControl()
{
    if (m_divisions)
        delete m_divisions;
    if (m_words)
        delete m_words;
    if (m_records)
        delete m_records;
    if (m_ui)
        delete m_ui;
    if (m_check)
        delete m_check;
    if (m_result)
        delete m_result;
}

int ExerciseControl::getCurrentWordIndex()
{
    return m_index;
}

void ExerciseControl::showView()
{
    if (m_ui == 0) {
        printf("oops! error in %s:%d\n", __PRETTY_FUNCTION__, 292);
        return;
    }
    m_state = Exercise;
    m_ui->exec(false);
    printf("SUCCESS executed %s:%d\n", __PRETTY_FUNCTION__, 300);
}

void ExerciseControl::initExerciseUI(E_EXERMODE mode)
{
    m_last = false;
    m_divisions = 0;
    m_words = 0;
    m_records = 0;
    m_index = 0;
    m_records = new List<ExerciseRecord>;
    ExerciseDAO *dao = gDAOFactory->createProductExerciseDAO();
    m_divisions = m_group->getDivisions();
    Division *learned = dao->getLastLearnedDivision(gCurrentAccount, m_group);
    Division *division = 0;
    if (learned == 0) {
        division = m_divisions->list->at(0);
    } else {
        switch (mode) {
        case Exer_Next: {
            int i = 0;
            while (i < (int)m_divisions->list->count()) {
                Division *p = m_divisions->list->at(i);
                if (p->getIndex() == learned->getIndex()) {
                    i++;
                    if (i < (int)m_divisions->list->count()) {
                        division = m_divisions->list->at(i);
                        if (i == (int)m_divisions->list->count() - 1)
                            m_last = true;
                        break;
                    }
                    m_last = true;
                } else {
                    i++;
                }
            }
            if (division == 0)
                division = m_divisions->list->first();
            break;
        }
        case Exer_Unfinished:
            m_words = new List<Word>;
            for (Division *p = m_divisions->list->first(); p; p = m_divisions->list->next()) {
                List<Word> *words = dao->getUnpassedWords(p, gCurrentAccount);
                if (words) {
                    words->list->setAutoDelete(FALSE);
                    for (Word *word = words->list->first(); word; word = words->list->next())
                        m_words->list->append(word);
                    delete words;
                }
            }
            if (m_words->list->count() == 0) {
                delete m_words;
                m_words = 0;
            } else {
                m_last = true;
            }
            break;
        case Exer_Again:
            m_last = m_divisions->list->count() == 1;
            division = m_divisions->list->at(0);
            break;
        }
        delete learned;
    }
    if (division)
        m_words = division->getWords();
    if (m_words) {
        m_words->list->first();
        m_ui = new ExerciseUI(m_words, this);
    }
    m_result = new ExerciseUIResult(this, m_last);
    m_check = new ExerciseUICheck(this, m_last);
    delete dao;
}

// The first exercise of a day earns a stamp
inline void ExerciseControl::checkStamp()
{
    StampDAO *dao = gDAOFactory->createProductStampDAO();
    QDate now = QDate::currentDate();
    QDate last = dao->getLastStampDate(gCurrentAccount);
    if (last != now) {
        QDate today = QDate::currentDate();
        QDate from(today.year(), today.month(), 1);
        int days = from.daysInMonth();
        QDate to(today.year(), today.month(), days);
        StampDAO *stampDao = gDAOFactory->createProductStampDAO();
        List<StampHistory> *stamps = stampDao->getStampHistories(gCurrentAccount, from, to);
        delete stampDao;
        ViewHistoryControl control(stamps, from, true);
        delete stamps;
        control.showView();
    }
    delete dao;
}

inline void ExerciseControl::clear()
{
    if (m_ui) {
        delete m_ui;
        m_ui = 0;
    }
    if (m_check) {
        delete m_check;
        m_check = 0;
    }
    if (m_result) {
        delete m_result;
        m_result = 0;
    }
    if (m_divisions) {
        delete m_divisions;
        m_divisions = 0;
    }
    if (m_words) {
        delete m_words;
        m_words = 0;
    }
    if (m_records) {
        delete m_records;
        m_records = 0;
    }
    m_state = Exercise;
}

void ExerciseControl::acceptResult()
{
    checkStamp();
    m_result->close();
    m_state = Check;
    m_check->updateView(m_records);
    m_check->exec(false);
}

void ExerciseControl::nextExercise()
{
    checkStamp();
    m_check->close();
    clear();
    initExerciseUI(Exer_Next);
    showView();
}

void ExerciseControl::unFinshExercise()
{
    m_check->close();
    clear();
    initExerciseUI(Exer_Unfinished);
    showView();
}

void ExerciseControl::reExercise()
{
    m_check->close();
    clear();
    initExerciseUI(Exer_Again);
    showView();
}

void ExerciseControl::closeView()
{
    switch (m_state) {
    case Exercise:
        m_ui->close();
        break;
    case Result:
        checkStamp();
        m_result->close();
        break;
    case Check:
        m_check->close();
        break;
    }
}

void ExerciseControl::nextWord()
{
    m_index++;
    Word *word = m_words->list->next();
    if (word)
        m_ui->updateView();
    else
        divisionCompleted();
}

void ExerciseControl::redo()
{
    if (m_words->list->current())
        m_ui->updateView();
    else
        divisionCompleted();
}

void ExerciseControl::divisionCompleted()
{
    appendRecord();
    m_ui->close();
    m_state = Result;
    m_result->updateView(m_records);
    m_result->exec(false);
}

void ExerciseControl::appendRecord()
{
    TransactionalDAO *transaction = gDAOFactory->createProductTranxDAO();
    ExerciseDAO *dao = gDAOFactory->createProductExerciseDAO();
    transaction->beginTransaction("appendRecord");
    ExerciseRecord *r;
    for (r = m_records->list->first(); r; r = m_records->list->next()) {
        if (!dao->saveRecored(r)) {
            transaction->rollbackTransaction("appendRecord");
            break;
        }
    }
    if (r == 0)
        transaction->commitTransaction("appendRecord");
    delete dao;
    delete transaction;
}

void ExerciseControl::wordComplete(int status, int time)
{
    Account *account = gCurrentAccount;
    Word *word = m_words->list->current();
    ExerciseRecord *record = gGenericFactory->createExerciseRecord(account, word, status, time);
    for (ExerciseRecord *r = m_records->list->first(); r; r = m_records->list->next()) {
        if (r->getWord()->getIndex() == word->getIndex()) {
            m_records->list->remove(r);
            break;
        }
    }
    m_records->list->append(record);
}
