#ifndef JUNIORCASFUNCTIONCHN_H
#define JUNIORCASFUNCTIONCHN_H

#include <qframe.h>
#include <qstring.h>

class QComboBox;
class QGroupBox;

// Six lists with the Chinese names of functions of the computer algebra system, for junior middle school.
class JuniorCASFunctionChn : public QFrame
{
    Q_OBJECT
public:
    JuniorCASFunctionChn(QWidget *parent = 0, const char *name = 0);
    ~JuniorCASFunctionChn();

    void initUI();

public slots:
    void enterBtnClicked(QString);
    void InputFunction(int);
    void InputCalculator(int);
    void InputMulItem(int);
    void InputInteger(int);
    void InputSimplify(int);
    void InputTriangle(int);

signals:
    void clickinput(QString);

private:
    QGroupBox *m_box;           // +188
    QComboBox *m_calculator;    // +192
    QComboBox *m_integer;       // +196
    QComboBox *m_function;      // +200
    QComboBox *m_simplify;      // +204
    QComboBox *m_mulitem;       // +208
    QComboBox *m_triangle;      // +212
    QString    m_text;          // +216, the last choice
};

#endif // JUNIORCASFUNCTIONCHN_H
