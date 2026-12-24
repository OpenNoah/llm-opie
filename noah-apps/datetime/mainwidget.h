// The window: lunar date and time, the calendar, two menus.
#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <qpixmap.h>
#include <nmqwidget.h>
#include "chinesecalendar.h"

class DateTable;
class MyList;
class QHBoxLayout;
class QLabel;
class QListBoxItem;
class QVBoxLayout;
class TimeLabel;

class MainWidget : public NMQWidget
{
    Q_OBJECT
public:
    MainWidget( QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = TRUE );
    ~MainWidget();
    QImage GetButtonImage( WindowDecorationInterface::Button b, int state ) const;
    void ButtonClicked( WindowDecorationInterface::Button b );
    int GetButtonWidth( WindowDecorationInterface::Button b );
    int GetButtonIntervalWidth( WindowDecorationInterface::Button b );

signals:
    void sigChineseCalendar( const QDate & );

protected slots:
    void setAppDate( const QDate &date );
    void freshChineseDisp();
    void showFuncDialog( QListBoxItem *item );
    void showSpecificDialog( QListBoxItem *item );
    void setWidgetDate();
    void showSpec( int x, int y );

protected:
    bool eventFilter( QObject *o, QEvent *e );
    void keyPressEvent( QKeyEvent *e );
    void mousePressEvent( QMouseEvent *e );
    void resizeEvent( QResizeEvent *e );

private:
    void freshChineseLab();
    void proTodayEvent();
    QDate judgeDate( const QDate &date );

    // RE: the first three are not used
    QWidget *m_reserved[2];
    QPixmap m_pixmaps[4];
    int m_unused;
    DateTable *m_table;
    QLabel *m_chineseLabel;
    TimeLabel *m_timeLabel;
    MyList *m_funcList;
    MyList *m_specList;
    QDate m_date;
    ChineseCalendar *m_calendar;
    QLabel *m_bar;
    QHBoxLayout *m_barLayout;
    QVBoxLayout *m_layout;
};

#endif
