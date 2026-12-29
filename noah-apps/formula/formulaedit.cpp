// The calculator of a formula. Reconstructed from the vendor's binary.
#include <iostream>
#include <string.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qlabel.h>
#include <qlayout.h>
#include "formulaedit.h"
#include "nk2number.h"
#include "sciparser.h"

NK2LineEdit::NK2LineEdit(QWidget *parent, const char *name)
    : QLineEdit(parent, name)
{
}

NK2LineEdit::~NK2LineEdit()
{
}

void NK2LineEdit::keyPressEvent(QKeyEvent *e)
{
    QString str = text();
    if (e->key() == Key_Enter) {
        emit num_clicked(e->key());
        return;
    }
    if (e->key() == Key_Up || e->key() == Key_Down || e->key() == Key_Prior || e->key() == Key_Next) {
        QLineEdit::keyPressEvent(e);
    } else if (e->key() >= '0' && e->key() <= '9') {
        if (hasMarkedText() != true) {
            int pos = str.find(".");
            if (pos != -1) {
                int len = str.length() - pos - 1;
                if (!(len > 4)) {
                    QLineEdit::keyPressEvent(e);
                }
            } else {
                QLineEdit::keyPressEvent(e);
            }
        } else {
            QLineEdit::keyPressEvent(e);
        }
    } else if (e->key() == '.') {
        if (str.length() == 0)
            return;
        int pos = str.find(".");
        if (hasMarkedText()) {
            if (markedText().find(".") != -1) {
                if (text().left(markedText().length()) != markedText()) {
                    QLineEdit::keyPressEvent(e);
                }
            }
        } else if (pos == -1) {
            QLineEdit::keyPressEvent(e);
        }
    } else if (e->key() == Key_Delete) {
        if (str.length() == 0)
            return;
        if (!hasMarkedText() && cursorPosition() == (int)str.length()) {
            setCursorPosition(cursorPosition() - 1);
            str = str.remove(str.length() - 1, 1);
            setText(str);
            return;
        }
        QLineEdit::keyPressEvent(e);
    } else {
        QLineEdit::keyPressEvent(e);
    }
}

// not used
void NK2LineEdit::setInputText(QString &input)
{
    if (!hasFocus())
        return;
    QString str = text();
    if (input.compare(".") == 0) {
        if (str.find(".") == -1)
            str += ".";
    } else if (input.compare("del") == 0) {
        if (hasMarkedText()) {
            setText(text().remove(cursorPosition() - markedText().length(), markedText().length()));
            return;
        }
        if ((int)str.length() > 1) {
            str = str.remove(str.length() - 1, 1);
            if (str.compare("-") == 0)
                str = "";
        } else
            str = "";
    } else if (input.compare("backdel") == 0) {
        str = "";
    } else {
        int len = str.length();
        if (len != 0) {
            int pos = str.find(".");
            if (pos != -1 && len - pos > 5)
                input = "";
            if (str.compare("0") != 0)
                str = str += input;
            else
                str = input;
        } else
            str = input;
    }
    setText(str);
    if (str.compare(".") == 0) {
        str = QString::null;
        setText(str);
    }
}

void NK2LineEdit::setMyText(QString &text)
{
    setText(text);
}

NK2UnitLine::NK2UnitLine(QString name, QWidget *parent, const char *name2)
    : QWidget(parent, name2)
{
    m_name = name;
    QHBoxLayout *layout = new QHBoxLayout(this);
    m_label = new QLabel(tr(m_name.ascii()), this);
    QFont font;
    QFontMetrics fm(font);
    int width = fm.width(m_label->text());
    if (width > 48)
        m_label->setFixedWidth(width);
    else
        m_label->setFixedWidth(48);
    m_label->setAlignment(AlignCenter);
    layout->addWidget(m_label);
    m_edit = new NK2LineEdit(this);
    m_edit->setMaxLength(10);
    m_edit->setAlignment(AlignLeft);
    m_edit->setFrame(true);
    m_edit->setInputMethodEnable(false);
    connect(m_edit, SIGNAL(num_clicked(int)), this, SLOT(incept_click(int)));
    layout->addWidget(m_edit);
    layout->addStretch();
}

NK2UnitLine::~NK2UnitLine()
{
}

void NK2UnitLine::setInputText(QString &text)
{
    m_edit->setInputText(text);
}

void NK2UnitLine::setMyText(QString &text)
{
    m_edit->setMyText(text);
}

void NK2UnitLine::setFocus(bool focus)
{
    if (focus)
        m_edit->setFocus();
}

QString NK2UnitLine::getLabelName()
{
    return m_name;
}

QString NK2UnitLine::getInputText()
{
    return m_edit->text();
}

void NK2UnitLine::incept_click(int key)
{
    emit num_clicked(key);
}

NK2FormulaEdit::NK2FormulaEdit(std::map<QString, QString> *constVal, std::map<QString, QString> *constExp, QWidget *parent,
                               const char *name)
    : QWidget(parent, name)
{
    m_constVal = constVal;
    m_constExp = constExp;
    m_line = 0;
    m_lines = QList<NK2UnitLine>();
    m_message = new QLabel(this);
    m_number = new NK2Number(this, "mainWindow");
    connect(m_number, SIGNAL(clicked( QString &)), this, SLOT(inputNumber( QString &)));
    connect(m_number, SIGNAL(num_clicked( int )), this, SLOT(displayCalcResult( int)));
    QHBoxLayout *messageLayout = new QHBoxLayout();
    messageLayout->addSpacing(10);
    messageLayout->addWidget(m_message);
    messageLayout->addStretch();
    QGridLayout *grid = new QGridLayout(this, 1, 1, 2, 2);
    std::map<QString, QString>::iterator it;
    if (m_constExp->size() < 3) {
        grid->expand(4, 1);
        int row = 0;
        for (it = m_constExp->begin(); it != m_constExp->end();) {
            QString name = it->first;
            NK2UnitLine *line = new NK2UnitLine(name, this, "mainWindow");
            connect(line, SIGNAL(num_clicked(int)), this, SLOT(incept_click(int)));
            m_lines.append(line);
            grid->addWidget(line, row, 0);
            row++;
            it++;
        }
        grid->addMultiCellLayout(messageLayout, 2, 2, 0, 0);
        grid->addMultiCellWidget(m_number, 3, 3, 0, 0);
    } else {
        grid->expand(6, 2);
        int row = 0;
        int col = 0;
        for (it = m_constExp->begin(); it != m_constExp->end();) {
            QString name = it->first;
            NK2UnitLine *line = new NK2UnitLine(name, this, "mainWindow");
            connect(line, SIGNAL(num_clicked(int)), this, SLOT(incept_click(int)));
            m_lines.append(line);
            grid->addWidget(line, row, col);
            it++;
            if (col > 0) {
                row++;
                col = 0;
            } else
                col++;
        }
        grid->addMultiCellLayout(messageLayout, 4, 4, 0, 1);
        grid->addMultiCellWidget(m_number, 5, 5, 0, 1);
    }
    m_line = m_lines.at(0);
    m_line->setFocus(true);
}

NK2FormulaEdit::~NK2FormulaEdit()
{
}

void NK2FormulaEdit::closeEvent(QCloseEvent *e)
{
    emit closeEventAppend();
    QWidget::closeEvent(e);
}

void NK2FormulaEdit::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Left || e->key() == Key_Up) {
        focusNextPrevChild(false);
        QWidget *w = focusWidget();
        while (!w->inherits("QLineEdit")) {
            focusNextPrevChild(false);
            w = focusWidget();
        }
    } else if (e->key() == Key_Right || e->key() == Key_Down) {
        focusNextPrevChild(true);
        QWidget *w = focusWidget();
        while (!w->inherits("QLineEdit")) {
            focusNextPrevChild(true);
            w = focusWidget();
        }
    } else if (e->key() == Key_Enter) {
        QWidget *w = focusWidget();
        while (!w->inherits("QLineEdit")) {
            focusNextPrevChild(false);
            w = focusWidget();
        }
        displayCalcResult();
    } else
        QWidget::keyPressEvent(e);
}

// not used
void NK2FormulaEdit::inputNumber(QString &text)
{
    int count = m_lines.count();
    for (int i = 0; i < count; i++) {
        m_line = m_lines.at(i);
        m_line->setInputText(text);
    }
}

void NK2FormulaEdit::incept_click(int key)
{
    if (key == Key_Enter)
        displayCalcResult();
}

void NK2FormulaEdit::displayCalcResult(int id)
{
    if (id == 12)
        displayCalcResult();
}

void NK2FormulaEdit::displayCalcResult()
{
    QString list[1024];
    int total = m_constExp->size();
    int known = 0;
    int empty = -1;
    for (int i = 0; i < (int)m_lines.count(); i++) {
        m_line = m_lines.at(i);
        QString text = m_line->getInputText();
        if (text != "")
            known++;
        else
            empty = i;
        if (text.left(1) == ".") {
            m_message->setText(tr("非法输入:  参数不可以小数点开始!!!"));
            return;
        }
    }
    if (known != total - 1) {
        m_message->setText(tr("输入条件错误，只允许一个变量未知!!"));
        return;
    }
    m_line = m_lines.at(empty);
    QString label = m_line->getLabelName();
    std::map<QString, QString>::iterator it = m_constExp->find(label);
    if (it == m_constExp->end())
        return;
    QString exp = it->second;
    if (exp.contains("acot")) {
        // acot(a/b) = atan(b/a), for names of one letter
        exp.replace(exp.find("acot"), 4, "atan");
        int pos = exp.find("/");
        QString a = exp.mid(pos - 1, 1);
        QString b = exp.mid(pos + 1, 1);
        exp.replace(pos - 1, 1, b);
        exp.replace(pos + 1, 1, a);
    }
    int pos = exp.find("/");
    if (pos != -1) {
        QString rest = exp.mid(pos + 1);
        if (rest.length() == 1)
            rest = "(" + rest + ")";
        exp = exp.left(pos + 1) + rest;
    }
    unsigned char buf[1024];
    memset(buf, 0, 1024);
    strcpy((char *)buf, exp.ascii());
    unsigned int len = strlen((char *)buf);
    if (len == 0) {
        m_message->setText(tr("该变量无法计算!"));
        return;
    }
    // names, numbers and operators
    int i = 0;
    unsigned int count = 0;
    while (buf[i]) {
        unsigned char token[256];
        memset(token, 0, 256);
        int n = 0;
        while (buf[i]) {
            if (buf[i] > 0x80) {
                if (n != 0) {
                    if (buf[i] == 0xa1 && buf[i + 1] == 0xcc)
                        break;
                } else {
                    if (buf[i] == 0xa1 && buf[i + 1] == 0xcc) {
                        token[n++] = buf[i++];
                        token[n++] = buf[i++];
                        break;
                    }
                }
                token[n++] = buf[i++];
                token[n++] = buf[i++];
            } else if (buf[i] == '+' || buf[i] == '-' || buf[i] == '*' || buf[i] == '/' || buf[i] == '^' || buf[i] == '('
                       || buf[i] == ')' || buf[i] == ' ') {
                if (n == 0)
                    token[n++] = buf[i++];
                break;
            } else
                token[n++] = buf[i++];
        }
        if (n != 0) {
            if (n == 1 && token[0] == ' ')
                continue;
            list[count] = (char *)token;
            count++;
        }
    }
    for (int k = 0; k < (int)m_lines.count(); k++) {
        if (k != empty) {
            m_line = m_lines.at(k);
            QString name = m_line->getLabelName();
            QString value = m_line->getInputText();
            for (unsigned int j = 0; j < count; j++) {
                if (list[j] == name)
                    list[j] = value;
                else {
                    QString rest = list[j];
                    if (list[j].contains("atan"))
                        ;
                    else if (list[j].contains("tan")) {
                        rest = rest.replace(rest.find("tan"), 3, "");
                        if (rest == name)
                            list[j] = "tan" + value;
                    } else if (list[j].contains("cot")) {
                        rest = rest.replace(rest.find("cot"), 3, "");
                        if (rest == name)
                            list[j] = "1/(tan" + value + ")";
                    }
                }
            }
        }
    }
    if (m_constVal) {
        for (unsigned int j = 0; j < count; j++) {
            char tmp[256];
            memset(tmp, 0, 256);
            strcpy(tmp, list[j].ascii());
            int n = 0;
            while (tmp[n] >= '0' && tmp[n] <= '9')
                n++;
            if (tmp[n] != 0) {
                std::map<QString, QString>::iterator constant = m_constVal->find(list[j]);
                if (constant != m_constVal->end())
                    list[j] = constant->second;
            }
            if (list[j].find("^") != -1) {
                if (list[j].find("^") != 0)
                    list[j] = "(" + list[j] + ")";
            }
        }
    }
    exp = "";
    for (unsigned int j = 0; j < count; j++)
        exp += list[j];
    char *p = new char[1024];
    memset(p, 0, 1024);
    strcpy(p, exp.ascii());
    double value = FormulationCalcParser(p);
    delete[] p;
    if (_CalcErr) {
        m_message->setText(tr("参数输入不合法或计算结果溢出"));
        return;
    }
    QString result = QString::number(value, 'G', 5);
    m_message->setText("");
    result = result.upper();
    m_line = m_lines.at(empty);
    m_line->setMyText(result);
}
