#ifndef FORMULAEDIT_H
#define FORMULAEDIT_H

#include <map>
#include <qlineedit.h>
#include <qlist.h>
#include <qstring.h>
#include <qwidget.h>

class QLabel;
class NK2Number;

// A number.
class NK2LineEdit : public QLineEdit
{
    Q_OBJECT
public:
    NK2LineEdit(QWidget *parent = 0, const char *name = 0);
    ~NK2LineEdit();

    void setInputText(QString &text);
    void setMyText(QString &text);

signals:
    void num_clicked(int key);

protected:
    void keyPressEvent(QKeyEvent *e);
};

// A variable of the formula: name and number.
class NK2UnitLine : public QWidget
{
    Q_OBJECT
public:
    NK2UnitLine(QString name, QWidget *parent = 0, const char *name2 = 0);
    ~NK2UnitLine();

    void setInputText(QString &text);
    void setMyText(QString &text);
    void setFocus(bool focus);
    QString getLabelName();
    QString getInputText();

public slots:
    void incept_click(int key);

signals:
    void num_clicked(int key);

private:
    QLabel *m_label;
    NK2LineEdit *m_edit;
    QString m_name;
};

// The calculator of a formula: the variable without a number is calculated from the others.
class NK2FormulaEdit : public QWidget
{
    Q_OBJECT
public:
    NK2FormulaEdit(std::map<QString, QString> *constVal, std::map<QString, QString> *constExp, QWidget *parent = 0,
                   const char *name = 0);
    ~NK2FormulaEdit();

public slots:
    void displayCalcResult();
    void displayCalcResult(int id);
    void inputNumber(QString &text);
    void incept_click(int key);

signals:
    void closeEventAppend();

protected:
    void closeEvent(QCloseEvent *e);
    void keyPressEvent(QKeyEvent *e);

private:
    std::map<QString, QString> *m_constVal;
    std::map<QString, QString> *m_constExp;
    int m_unused;
    QLabel *m_message;
    NK2UnitLine *m_line;
    QList<NK2UnitLine> m_lines;
    NK2Number *m_number;
};

#endif
