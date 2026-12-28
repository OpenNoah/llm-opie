#ifndef SENIORCASFUNCTIONCHNCHN_H
#define SENIORCASFUNCTIONCHNCHN_H

#include <qframe.h>
#include <qstring.h>

class QComboBox;
class QGroupBox;

// Nine lists with the Chinese names of functions of the computer algebra system, for senior middle school.
class SeniorCASFunctionChnChn : public QFrame
{
    Q_OBJECT
public:
    SeniorCASFunctionChnChn(QWidget *parent = 0, const char *name = 0);
    ~SeniorCASFunctionChnChn();

    void initUI();

public slots:
    void enterBtnClicked(QString);
    void InputFunction(int);
    void InputCalculator(int);
    void InputMulItem(int);
    void InputInteger(int);
    void InputCalculus(int);
    void InputSimplify(int);
    void InputVector(int);
    void InputTriangle(int);
    void InputSequence(int);

signals:
    void clickinput(QString);

private:
    QGroupBox *m_box;           // +188
    QComboBox *m_calculator;    // +192
    QComboBox *m_integer;       // +196
    QComboBox *m_function;      // +200
    QComboBox *m_calculus;      // +204
    QComboBox *m_simplify;      // +208
    QComboBox *m_mulitem;       // +212
    QComboBox *m_vector;        // +216
    QComboBox *m_triangle;      // +220
    QComboBox *m_sequence;      // +224
    QString    m_text;          // +228, the last choice
};

#endif // SENIORCASFUNCTIONCHNCHN_H
