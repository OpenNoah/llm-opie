#ifndef PRIMARYCASFUNCTION_H
#define PRIMARYCASFUNCTION_H

#include <qframe.h>
#include <qstring.h>

class QComboBox;
class QGroupBox;

// Two lists with the names of functions of the computer algebra system, for primary school.
class PrimaryCASFunction : public QFrame
{
    Q_OBJECT
public:
    PrimaryCASFunction(QWidget *parent = 0, const char *name = 0);
    ~PrimaryCASFunction();

    void initUI();

public slots:
    void enterBtnClicked(QString);
    void InputCalculator(int);
    void InputInteger(int);

signals:
    void clickinput(QString);

private:
    QGroupBox *m_box;           // +188
    QComboBox *m_calculator;    // +192
    QComboBox *m_integer;       // +196
    char       m_text[40];      // +200, the last choice
};

#endif // PRIMARYCASFUNCTION_H
