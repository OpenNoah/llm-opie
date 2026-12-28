#include "StudyControl.h"

#include "ExerciseControl.h"
#include "StudyUI.h"
#include "StudyUICheck.h"

StudyControl::StudyControl(List<Word> *words)
    : m_words(words), m_ui(0), m_check(0), m_index(0), m_state(Study)
{
    m_ui = new StudyUI(words, this);
    m_check = new StudyUICheck(this);
}

StudyControl::~StudyControl()
{
    if (m_ui)
        delete m_ui;
    if (m_check)
        delete m_check;
}

void StudyControl::setManual()
{
}

void StudyControl::setAuto()
{
}

int StudyControl::getCurrentWordIndex()
{
    return m_index;
}

void StudyControl::showView()
{
    m_ui->exec(false);
}

void StudyControl::nextWord()
{
    m_index++;
    Word *word = m_words->list->next();
    if (word) {
        m_ui->updateView();
    } else {
        m_state = Check;
        m_check->exec(false);
    }
}

void StudyControl::prevWord()
{
    m_index--;
    Word *word = m_words->list->prev();
    if (word) {
        m_ui->updateView();
    } else {
        m_index++;
        m_words->list->first();
    }
}

void StudyControl::closeView()
{
    switch (m_state) {
    case Study:
        m_ui->close();
        break;
    case Check:
        m_check->close();
        break;
    }
}

void StudyControl::gotoEexrcise()
{
    Group *group = m_words->list->first()->ownerDivision()->ownerGroup();
    ExerciseControl control(group);
    control.showView();
    m_check->close();
}
