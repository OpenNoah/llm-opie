#include "ViewHistoryControl.h"

#include "ViewHistoryUI.h"

ViewHistoryControl::ViewHistoryControl(List<StampHistory> *stamps, QDate date, unsigned char stamp)
{
    m_ui = new ViewHistoryUI(this, stamp);
    m_year = date.year();
    m_month = date.month();
    m_day = date.day();
    m_ui->SetDateStruct(date);
    m_ui->SetPressStampArray(stamps);
}

ViewHistoryControl::~ViewHistoryControl()
{
    if (m_ui)
        delete m_ui;
    m_ui = 0;
}

void ViewHistoryControl::showView()
{
    m_ui->ShowView();
}

void ViewHistoryControl::closeView()
{
    m_ui->close();
}

void ViewHistoryControl::prevMonth()
{
    StampDAO *dao = gDAOFactory->createProductStampDAO();
    if (m_month > 1) {
        m_month--;
    } else {
        m_month = 12;
        m_year--;
        if (m_year < 1980)
            m_year = 2099;
    }
    QDate from(m_year, m_month, 1);
    int days = from.daysInMonth();
    QDate to(m_year, m_month, days);
    List<StampHistory> *stamps = dao->getStampHistories(gCurrentAccount, from, to);
    delete dao;
    m_ui->SetPressStampArray(stamps);
    delete stamps;
    QDate date(m_year, m_month, m_day);
    m_ui->SetCurDateTime(date);
    m_ui->SetCurEveryDay(date);
}

void ViewHistoryControl::nextMonth()
{
    StampDAO *dao = gDAOFactory->createProductStampDAO();
    if (m_month < 12) {
        m_month++;
    } else {
        m_month = 1;
        m_year++;
        if (m_year > 2099)
            m_year = 1980;
    }
    QDate from(m_year, m_month, 1);
    int days = from.daysInMonth();
    QDate to(m_year, m_month, days);
    List<StampHistory> *stamps = dao->getStampHistories(gCurrentAccount, from, to);
    delete dao;
    m_ui->SetPressStampArray(stamps);
    delete stamps;
    QDate date(m_year, m_month, m_day);
    m_ui->SetCurDateTime(date);
    m_ui->SetCurEveryDay(date);
}

void ViewHistoryControl::currentMonth()
{
    QDate today = QDate::currentDate();
    m_year = today.year();
    m_month = today.month();
    m_day = today.day();
    StampDAO *dao = gDAOFactory->createProductStampDAO();
    QDate from(m_year, m_month, 1);
    int days = from.daysInMonth();
    QDate to(m_year, m_month, days);
    List<StampHistory> *stamps = dao->getStampHistories(gCurrentAccount, from, to);
    delete dao;
    m_ui->SetPressStampArray(stamps);
    delete stamps;
    m_ui->SetCurDateTime(today);
    m_ui->SetCurEveryDay(today);
}

void ViewHistoryControl::stamp()
{
    StampDAO *dao = gDAOFactory->createProductStampDAO();
    StampHistory *history = gGenericFactory->createStampHistory(gCurrentAccount, QDate::currentDate());
    dao->saveStampHistory(history);
    delete history;
    delete dao;
}
