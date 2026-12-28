#ifndef PRIMARYCASFUNCTIONCHNCHN_H
#define PRIMARYCASFUNCTIONCHNCHN_H

#include <qframe.h>
#include <qstring.h>

class QComboBox;
class QGroupBox;

// Two lists with the Chinese names of functions of the computer algebra system, for primary school.
class PrimaryCASFunctionChnChn : public QFrame
{
    Q_OBJECT
public:
    PrimaryCASFunctionChnChn(QWidget *parent = 0, const char *name = 0);
    ~PrimaryCASFunctionChnChn();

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
    QString    m_text;          // +200, the last choice
};

#endif // PRIMARYCASFUNCTIONCHNCHN_H
