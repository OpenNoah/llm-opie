// Two buttons, right and wrong (libtutorship.so).
#ifndef CSTJUDGEGROUP_H
#define CSTJUDGEGROUP_H

#include <qframe.h>
#include <qradiobutton.h>

class CSTJudgeGroup : public QFrame
{
    Q_OBJECT
public:
    CSTJudgeGroup(QWidget *parent = 0, const char *name = 0);

    void setValue(QString &value);
    QString result() { return right->isChecked() ? tr("对") : tr("错"); }

public slots:
    void right_state();
    void wrong_state();

private:
    QRadioButton *right;        // 188
    QRadioButton *wrong;        // 192
};

#endif
