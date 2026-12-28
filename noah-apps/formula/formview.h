#ifndef FORMVIEW_H
#define FORMVIEW_H

#include <iostream>
#include <map>
#include <qlist.h>
#include <qstring.h>
#include <nmqdialog.h>

class NK2Dir;
class NK2Driver;
class QTextBrowser;
class QVBoxLayout;
class NK2FormulaEdit;

// The formulas of a directory, one at a time.
class NK2FormView : public NMQDialog
{
    Q_OBJECT
public:
    NK2FormView(NK2Driver *driver, NK2Dir *dir, QWidget *parent = 0, char *name = 0, bool modal = false, WFlags f = 0,
                bool hasTaskBar = false);
    ~NK2FormView();

    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    int GetButtonWidth(WindowDecorationInterface::Button b);
    void ButtonClicked(WindowDecorationInterface::Button b);
    int GetButtonIntervalWidth(WindowDecorationInterface::Button b);

public slots:
    void dispFormulaCalc();
    void acceptEditClose();

protected:
    bool eventFilter(QObject *o, QEvent *e);

private:
    void initUI();
    void dispCurrFormula(bool next);
    void setButtonEnable();
    void addAutoChangeLine(QString *text);
    void getConstValMap(std::map<QString, QString> *map);
    void getConstExpMap(std::map<QString, QString> *map);

    NK2Driver *m_driver;
    NK2Dir *m_dir;
    QList<QString> *m_info;     // text, constants, equations
    QVBoxLayout *m_layout;
    QTextBrowser *m_browser;
    NK2FormulaEdit *m_edit;
    QString *m_text;
    std::map<QString, QString> *m_constVal;
    std::map<QString, QString> *m_constExp;
    int m_current;
    int m_sum;
    bool m_canCalc;
    bool m_editOpen;
};

#endif
