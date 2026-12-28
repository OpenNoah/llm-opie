#ifndef JUNIORCASFUNCTION_H
#define JUNIORCASFUNCTION_H

#include <qframe.h>
#include <qstring.h>

class QComboBox;
class QGroupBox;

// Six lists with the names of functions of the computer algebra system, for junior middle school.
class JuniorCASFunction : public QFrame
{
    Q_OBJECT
public:
    JuniorCASFunction(QWidget *parent = 0, const char *name = 0);
    ~JuniorCASFunction();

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
    char       m_text[40];      // +216, the last choice
};

#endif // JUNIORCASFUNCTION_H
