// The user's own card
#ifndef RTXINFORMATIONWND_H
#define RTXINFORMATIONWND_H

#include <qcombobox.h>
#include <qlabel.h>
#include <qpushbutton.h>
#include <qwidget.h>

#include "nk2dialog.h"
#include "nk2lineedit.h"

class NK2DateEdit;

class RTXInformationSet : public QWidget
{
    Q_OBJECT
public:
    RTXInformationSet(QWidget *parent = 0, const char *name = 0);
    ~RTXInformationSet();

    void loadData();
    int saveData();             // 0: something is missing

private slots:
    void procChangeHead();
    void procDateChanged();

private:
    void initUI();
    void setHead(int head);

    NK2LineEdit *m_name;
    NK2LineEdit *m_age;
    NK2LineEdit *m_university;
    NK2LineEdit *m_interest;
    QComboBox *m_sex;
    NK2LineEdit *m_remark;
    QLabel *m_face;
    NK2DateEdit *m_birthday;
    int m_head;
};

class RTXInformationWnd : public NK2Dialog
{
    Q_OBJECT
public:
    RTXInformationWnd(QWidget *parent = 0, const char *name = 0);
    ~RTXInformationWnd();

private slots:
    void procOkClicked();

private:
    void initUI();

    QPushButton *m_ok;
    QPushButton *m_cancel;
    RTXInformationSet *m_set;
};

#endif
