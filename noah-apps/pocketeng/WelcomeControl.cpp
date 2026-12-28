#include "WelcomeControl.h"

#include "MainEntryControl.h"
#include "PLObject.h"
#include "ViewHistoryControl.h"
#include "WelcomeUI.h"

WelcomeControl::WelcomeControl(WelcomeWord *word, MainEntryControl *entry)
    : m_ui(0), m_word(word), m_entry(entry)
{
    m_ui = new WelcomeUI(this);
}

WelcomeControl::~WelcomeControl()
{
    if (m_ui)
        delete m_ui;
}

void WelcomeControl::showView()
{
    QString text = m_word->getText();
    QString sound = m_word->getSound();
    QString emotion = m_word->getEmotion();
    m_ui->updateView(text, sound, emotion);
    m_ui->exec(false);
}

void WelcomeControl::closeView()
{
    m_ui->close();
    m_entry->welcomeUIClosed();
}

void WelcomeControl::skip()
{
    m_ui->close();
    m_entry->welcomeUIClosed();
}

// The stamps of this month
void WelcomeControl::viewHistory()
{
    StampDAO *dao = gDAOFactory->createProductStampDAO();
    QDate today = QDate::currentDate();
    QDate from = today.addDays(1 - today.day());
    QDate to = from.addDays(from.daysInMonth() - 1);
    List<StampHistory> *stamps = dao->getStampHistories(gCurrentAccount, from, to);
    delete dao;
    ViewHistoryControl control(stamps, from, false);
    control.showView();
}
