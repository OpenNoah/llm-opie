// The page of the parents.
#ifndef MYPARENTINFOVIEW_H
#define MYPARENTINFOVIEW_H

#include <qwidget.h>

class QGridLayout;
class QLabel;
class QLineEdit;
class QPushButton;
class QScrollView;
class QVBoxLayout;

class MyParentInfoView : public QWidget
{
    Q_OBJECT
public:
    MyParentInfoView( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~MyParentInfoView();
    bool IsChanged();
    void saveConfig();

public slots:
    void slotProcMotherBirthdayClicked();
    void slotProcFatherBirthdayClicked();

private:
    void readConfig();

    QScrollView *m_scroll;
    QWidget *m_page;
    QLabel *m_motherLabel;
    QLabel *m_motherLine;
    QLabel *m_motherNameLabel;
    QLineEdit *m_motherName;
    QLabel *m_motherBirthdayLabel;
    QPushButton *m_motherBirthday;
    QLabel *m_motherTelLabel;
    QLineEdit *m_motherTel;
    QLabel *m_motherEmailLabel;
    QLineEdit *m_motherEmail;
    QLabel *m_fatherLabel;
    QLabel *m_fatherLine;
    QLabel *m_fatherNameLabel;
    QLineEdit *m_fatherName;
    QLabel *m_fatherBirthdayLabel;
    QPushButton *m_fatherBirthday;
    QLabel *m_fatherTelLabel;
    QLineEdit *m_fatherTel;
    QLabel *m_fatherEmailLabel;
    QLineEdit *m_fatherEmail;
    QGridLayout *m_motherGrid;
    QGridLayout *m_fatherGrid;
    QVBoxLayout *m_motherLayout;
    QVBoxLayout *m_fatherLayout;
    QVBoxLayout *m_layout;
    bool m_changed;
};

#endif
