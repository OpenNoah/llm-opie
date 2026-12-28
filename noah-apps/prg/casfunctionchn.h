#ifndef CASFUNCTIONCHN_H
#define CASFUNCTIONCHN_H

#include <qframe.h>
#include <qstring.h>

class QComboBox;
class QGroupBox;

// Ten lists with the Chinese names of functions of the computer algebra system.
class CASFunctionChn : public QFrame
{
    Q_OBJECT
public:
    CASFunctionChn(QWidget *parent = 0, const char *name = 0);
    ~CASFunctionChn();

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
    void InputStatistics(int);
    void InputOther(int);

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
    QComboBox *m_statistics;    // +224
    QComboBox *m_other;         // +228
    QString    m_text;          // +232, the last choice
};

#endif // CASFUNCTIONCHN_H
