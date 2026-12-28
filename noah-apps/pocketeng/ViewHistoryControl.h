#ifndef VIEWHISTORYCONTROL_H
#define VIEWHISTORYCONTROL_H

#include <qdatetime.h>

#include "PLObject.h"

class ViewHistoryUI;

class ViewHistoryControl
{
public:
    ViewHistoryControl(List<StampHistory> *stamps, QDate date, unsigned char stamp);
    ~ViewHistoryControl();
    void showView();
    void closeView();
    void stamp();
    void prevMonth();
    void nextMonth();
    void currentMonth(); // RE: called by nobody, its name is not in the program

private:
    ViewHistoryUI *m_ui;
    unsigned short m_year;
    unsigned short m_month;
    unsigned short m_day;
};

#endif
