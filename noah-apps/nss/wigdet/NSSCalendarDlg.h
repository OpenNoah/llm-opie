#ifndef NSSCALENDARDLG_H
#define NSSCALENDARDLG_H

#include <iostream>
#include <qcolor.h>
#include <qdatetime.h>
#include <qlist.h>
#include <qpixmap.h>
#include <qstring.h>
#include <qvaluelist.h>
#include "NSSCalendarDom.h"
#include "NSSQDialog.h"

class NSSDateWidget;
class NSSLearningLabel;
class NSSPushButton;

// What was learned on the days of a week and what is due today. RE: not opened
// anywhere in the program.
class NSSCalendarDlg : public NSSQDialog
{
    Q_OBJECT
public:
    NSSCalendarDlg( QWidget *parent = 0 );
    ~NSSCalendarDlg();

public slots:
    void back();
    void leftPage();
    void rightPage();
    void clear();
    void showContent();
    void showData( int index );

protected:
    virtual bool eventFilter( QObject *o, QEvent *e );
    virtual void keyPressEvent( QKeyEvent *e );

private:
    void initUI();
    void initTabs( int change );
    void initData( int index );
    void update();
    QString getChangeDate( QDate date );
    QPixmap getPixmap( const QString &name );   // RE: not called, name free

    NSSLearningLabel        *m_pDate;
    NSSPushButton           *m_pLeft;
    NSSPushButton           *m_pRight;
    NSSPushButton           *m_pClear;
    NSSPushButton           *m_pBack;
    NSSPushButton           *m_pHelp;
    NSSDateWidget           *m_pDays;
    QPixmap                  m_icon;
    QPixmap                  m_iconHit;
    QList<QWidget>           m_pages;
    QValueList<int>          m_loaded;      // 1: the page is filled
    QList<RZCalendarContent> m_data;        // of one day
    int                      m_dayCount;
    QColor                   m_color;
    QDate                    m_today;
    QDate                    m_begin;
    QDate                    m_end;
    int                      m_width;
    int                      m_index;
    NSSCalendarDom          *m_pCalendar;
};

#endif
