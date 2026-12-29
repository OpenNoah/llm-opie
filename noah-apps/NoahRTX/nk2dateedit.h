// NK2DateEdit: a date with a button that opens the calendar (libDateSetup)
#ifndef NK2DATEEDIT_H
#define NK2DATEEDIT_H

#include <qlineedit.h>
#include <qpushbutton.h>
#include <qstring.h>
#include <qwidget.h>

class NK2DateEdit : public QWidget
{
    Q_OBJECT
public:
    NK2DateEdit(QWidget *parent = 0, const char *name = 0);
    NK2DateEdit(QString date, QWidget *parent = 0, const char *name = 0);
    ~NK2DateEdit();

    void setDate(int year, int month, int day);
    void setDate(QString date);         // "2008-08-08"
    int year();
    int month();
    int day();
    void setFrame(bool on);

signals:
    void dateChanged(const QString &);

protected:
    void resizeEvent(QResizeEvent *e);

private slots:
    void procSelectDate();

private:
    void initUI();

    QLineEdit *m_edit;
    QPushButton *m_button;
    QString m_date;
    int m_year;
    int m_month;
    int m_day;
};

#endif
