// The page of the pupil.
#ifndef MYUSERINFOVIEW_H
#define MYUSERINFOVIEW_H

#include <qwidget.h>

class NMRadioButton;
class QButtonGroup;
class QComboBox;
class QGridLayout;
class QHBoxLayout;
class QLabel;
class QLineEdit;
class QPushButton;
class QScrollView;

class MyUserInfoView : public QWidget
{
    Q_OBJECT
public:
    MyUserInfoView( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~MyUserInfoView();
    bool IsChanged();
    void saveConfig();

public slots:
    void slotProcBirthdayClicked();
    void slotProcTermClicked();

private:
    void readConfig();

    QScrollView *m_scroll;
    QWidget *m_page;
    QLabel *m_nameLabel;
    QLineEdit *m_name;
    QLabel *m_sexLabel;
    NMRadioButton *m_male;
    NMRadioButton *m_female;
    QButtonGroup *m_sex;
    QLabel *m_birthdayLabel;
    QPushButton *m_birthday;
    QLabel *m_gradeLabel;
    QComboBox *m_grade;
    QLabel *m_termLabel;
    QPushButton *m_term;
    QLabel *m_provinceLabel;
    QLineEdit *m_province;
    QLabel *m_cityLabel;
    QLineEdit *m_city;
    QLabel *m_schoolLabel;
    QLineEdit *m_school;
    QLabel *m_telLabel;
    QLineEdit *m_tel;
    QLabel *m_qqLabel;
    QLineEdit *m_qq;
    QHBoxLayout *m_sexLayout;
    QGridLayout *m_grid;
    bool m_oldMale;             // as in the file
    int m_oldGrade;
    bool m_changed;
};

#endif
