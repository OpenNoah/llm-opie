// The units of a kind and their numbers (unit). Reconstructed from the vendor's binary.
#include <iostream>
#include <qapplication.h>
#include <qimage.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qscrollview.h>
#include <qpe/qpeapplication.h>
#include "myskinbutton.h"
#include "nk2unitwidget.h"

const char *pConLengthStr[] = {
    "米", "公里", "海里", "英里", "分米", "厘米", "毫米", "英码", "英寸", "英尺", "市尺", "营造尺", "台尺", "千分之寸"
};
const char *pConAreaStr[] = {
    "平方米", "公顷", "台甲", "英亩", "公亩", "坪", "平方英码", "平方英尺", "平方分米", "平方英寸", "平方厘米", "平方毫米"
};
const char *pConVolumeStr[] = {
    "立方米", "毫升", "立方分米", "升", "立方英码", "立方英尺", "英加仑", "美加仑", "台升", "美夸脱", "美品脱", "立方英寸", "立方厘米", "立方毫米", "蒲式耳"
};
const char *pConWeightStr[] = {
    "千克", "吨", "美吨", "英担", "市担", "公斤", "台斤", "市斤", "磅", "市两", "台两", "盎司", "公克", "克拉"
};
const char *pConPowerStr[] = {
    "千瓦特", "英马力", "公马力", "瓦特"
};
const char *pConTempStr[] = {
    "摄氏", "开氏", "华氏"
};
const char *pConPressureStr[] = {
    "帕", "毫米汞柱"
};
const char *pConEnergyStr[] = {
    "焦耳", "千瓦时", "千卡"
};

// the size of the units, in the order of the names
static const double s_lengthRatio[] = {
    1.0, 0.001, 0.00053996, 0.00062137, 10.0, 100.0, 1000.0, 1.09361, 39.37008, 3.28084, 3.0, 3.125,
    3.3, 39370.08
};
static const double s_areaRatio[] = {
    1.0, 0.0001, 0.0001031, 0.0002471, 0.01, 0.3025, 1.19599, 10.7639, 100.0, 1550.0, 10000.0, 1000000.0
};
static const double s_volumeRatio[] = {
    1.0, 1000000.0, 1000.0, 1000.0, 1.30796, 35.3147, 219.969, 264.172, 554.35097, 1056.7, 2113.38,
    61023.7, 1000000.0, 1000000000.0, 28.3776
};
static const double s_weightRatio[] = {
    1.0, 0.001, 0.0011023, 0.0196841, 0.02, 1.0, 1.6667, 2.0, 2.2046, 20.0, 26.6667, 35.2734, 1000.0,
    5000.0
};
static const double s_powerRatio[] = {
    1.0, 1.34102, 1.3596215, 1000.0
};
static const double s_tempRatio[] = {
    1.0, 274.15, 33.8
};
static const double s_pressureRatio[] = {
    1.0, 0.0075006
};
static const double s_energyRatio[] = {
    1.0, 2.77777e-07, 0.00023885
};

const double *unitratio[] = {
    s_lengthRatio, s_areaRatio, s_volumeRatio, s_weightRatio, s_powerRatio, s_tempRatio, s_pressureRatio, s_energyRatio
};

const char **pConunitStr[] = {
    pConLengthStr, pConAreaStr, pConVolumeStr, pConWeightStr, pConPowerStr, pConTempStr, pConPressureStr, pConEnergyStr
};

static const int s_unitCount[8] = { 14, 12, 15, 14, 4, 3, 2, 3 };

NK2Label::NK2Label(QWidget *parent, const char *name, WFlags f)
    : QLabel(parent, name, f)
{
    setFocusPolicy(NoFocus);
}

NK2Label::NK2Label(const QString &text, QWidget *parent, const char *name, WFlags f)
    : QLabel(text, parent, name, f)
{
    setFocusPolicy(NoFocus);
}

NK2Label::~NK2Label()
{
}

void NK2Label::mousePressEvent(QMouseEvent *e)
{
    emit focusInSign();
    QWidget::mousePressEvent(e);
}

NK2LineEdit::NK2LineEdit(QWidget *parent, const char *name)
    : QLineEdit(parent, name)
{
}

NK2LineEdit::NK2LineEdit(const QString &text, QWidget *parent, const char *name)
    : QLineEdit(text, parent, name)
{
}

NK2LineEdit::~NK2LineEdit()
{
}

void NK2LineEdit::keyPressEvent(QKeyEvent *e)
{
    QString str;
    int key[15] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '.', Key_Backspace, '-', Key_Delete, Key_F35 };
    QString text[15] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", ".", "del", "-", "del", "del" };
    int valid[21] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '.', Key_Backspace, '-', Key_Delete,
                      Key_Up, Key_Down, Key_Left, Key_Right, Key_Prior, Key_Next, Key_F35 };
    int i;
    if (e->key() == Key_Minus) {
        double value = this->text().toDouble();
        value = -value;
        if (value == 0)
            value = 0;
        setText(QString::number(value, 'g', 12));
        return;
    }
    int k;
    for (k = 0; k < 20; k++) {
        if (e->key() == valid[k])
            break;
    }
    if (k >= 20)
        return;
    if (hasMarkedText() || e->key() == Key_Left || e->key() == Key_Right || e->key() == Key_Up || e->key() == Key_Down
        || e->key() == Key_Prior || e->key() == Key_Next
        || (e->key() == Key_Backspace && this->text().length() > 1)
        || (e->key() == Key_Delete && this->text().length() > 1 && this->text().length() > 1)) {
        QString old = this->text();
        if (e->key() == Key_Backspace && this->text().length() > 1) {
            if (cursorPosition() == 0 && old.length() > 0)
                setCursorPosition(cursorPosition() + 1);
        }
        if (e->key() == Key_Delete && cursorPosition() == this->text().length()) {
            if (cursorPosition() == old.length())
                setCursorPosition(cursorPosition() - 1);
        }
        int len = this->text().length();
        QString marked;
        marked = markedText();
        if (len != marked.length()) {
            double value = old.toDouble();
            if (value > 1e20 || value < -1e20 || "+" == marked || "-" == marked) {
                if (e->key() != Key_Backspace) {
                    if (e->key() != Key_Delete)
                        return;
                }
            }
        } else {
            if (e->key() == '.')
                return;
        }
        if (old.find('.') != -1 && e->key() == '.') {
            if (marked.find('.') != -1) {
                QLineEdit::keyPressEvent(e);
                return;
            }
        } else {
            QLineEdit::keyPressEvent(e);
            return;
        }
    }
    // the vendor's slip: 18 of 15 keys; the three after the end are pointers and equal no key
#ifndef __mips__
    for (i = 0; i < 15; i++) {
#else
    for (i = 0; i < 18; i++) {
#endif
        if (e->key() == key[i]) {
            str = text[i];
            break;
        }
    }
    if (hasFocus()) {
        int pos = cursorPosition();
        QString now = this->text();
        if (cursorPosition() == 0 && (e->key() == '0' || e->key() == '.')) {
            if (now.compare("") == 0) {
                if (str.compare(".") == 0)
                    now = "0.";
                else
                    now = str;
            }
            setText(now);
            return;
        }
        if (str.compare("-") == 0) {
            now = QString::number(0 - now.toDouble(), 'g', 12);
            pos++;
        } else if (str.compare("del") == 0) {
            if (now.compare("0") != 0) {
                int len = now.length();
                if (len <= 1) {
                    now = "0";
                    pos = 1;
                } else {
                    now = now.remove(len - 1, 1);
                    if (now.compare("-") == 0) {
                        now = "0";
                        pos = 1;
                    }
                }
            }
        } else if (str.compare("clr") == 0) {
            now = "0";
            pos = 1;
        } else if (str.compare(".") == 0) {
            if (now.find('.') == -1) {
                if ((int)now.length() < 12) {
                    now = now.insert(cursorPosition(), str);
                    pos++;
                }
            }
        } else if (now.compare("0") == 0) {
            now = str;
        } else {
            double value = now.toDouble();
            if (value > 1e20 || value < -1e20)
                return;
            if ((int)now.length() < 12) {
                now = now.insert(cursorPosition(), str);
                pos++;
            }
        }
        setText(now);
        setCursorPosition(pos);
    }
}

void NK2LineEdit::focusInEvent(QFocusEvent *e)
{
    emit focusInSign();
    QLineEdit::focusInEvent(e);
}

void NK2LineEdit::focusOutEvent(QFocusEvent *e)
{
    emit focusOutSign();
    QLineEdit::focusOutEvent(e);
}

NK2unitLine::NK2unitLine(QString text, int unit, int index, QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    m_unit = unit;
    m_index = index;
    setFixedWidth(320);
    QGridLayout *grid = new QGridLayout(this, 24, 31, 0, 0);
    m_label = new NK2Label(text, this);
    m_label->setBackgroundPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/labback.png"));
    m_label->setAlignment(AlignCenter);
    m_label->setFixedHeight(23);
    grid->addMultiCellWidget(m_label, 0, 22, 0, 7);
    m_labelLine = new QWidget(this);
    m_labelLine->setBackgroundColor(QColor(255, 255, 255));
    grid->addMultiCellWidget(m_labelLine, 23, 23, 0, 7);
    m_punitLineEdit = new NK2LineEdit("0", this);
    m_punitLineEdit->setInputMethodEnable(false);
    m_punitLineEdit->setAlignment(AlignRight);
    m_punitLineEdit->setFrame(false);
    m_punitLineEdit->setText("0");
    m_punitLineEdit->setFixedHeight(23);
    m_punitLineEdit->setInputMethodEnable(false);
    grid->addMultiCellWidget(m_punitLineEdit, 0, 22, 8, 28);
    m_editLine = new QWidget(this);
    m_editLine->setBackgroundColor(QColor(118, 209, 255));
    grid->addMultiCellWidget(m_editLine, 23, 23, 8, 28);
    connect(m_punitLineEdit, SIGNAL(textChanged( const QString& )), this, SLOT(watchLineEditText( const QString & )));
    if (m_unit == 5) {
        if (m_index == 0)
            m_punitLineEdit->setText("0");
        else if (m_index == 1)
            m_punitLineEdit->setText("273.15");
        else if (m_index == 2)
            m_punitLineEdit->setText("32");
    }
    connect(m_label, SIGNAL(focusInSign()), m_punitLineEdit, SIGNAL(focusInSign()));
    connect(m_punitLineEdit, SIGNAL(focusInSign()), this, SLOT(setLabelFocusInBackgroundColor( )));
    connect(m_punitLineEdit, SIGNAL(focusOutSign()), this, SLOT(setLabelFocusOutBackgroundColor( )));
}

NK2unitLine::~NK2unitLine()
{
}

void NK2unitLine::setLabelFocusInBackgroundColor()
{
    if ("" == m_punitLineEdit->text())
        m_punitLineEdit->setText("0");
    m_punitLineEdit->setFocus();
    m_label->setBackgroundPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/labbackf.png"));
    m_punitLineEdit->deselect();
    m_punitLineEdit->end(false);
    m_punitLineEdit->setCursorPosition(m_punitLineEdit->text().length());
}

void NK2unitLine::setLabelFocusOutBackgroundColor()
{
    m_label->setBackgroundPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/labback.png"));
    if ("" == m_punitLineEdit->text()) {
        m_punitLineEdit->setFocus();
        m_punitLineEdit->setText("0");
        emit cleanZeroButtonSignal(14);
    }
    m_punitLineEdit->deselect();
}

void NK2unitLine::cleanInputText()
{
    m_punitLineEdit->setText("0");
}

void NK2unitLine::watchLineEditText(const QString &text)
{
    if (m_punitLineEdit->hasFocus())
        emit lineEditTextChanged(m_index, text);
}

void NK2unitLine::setLineEditText(int index, const QString &text)
{
    bool ok = false;
    double value = text.toDouble(&ok);
    if (ok && m_index != index) {
        if (m_unit == 5)
            value = tempConResult(value, index, m_index);
        else
            value = value * unitratio[m_unit][m_index] / unitratio[m_unit][index];
        m_punitLineEdit->setText(QString::number(value, 'g', 12));
    }
}

// 0 Celsius, 1 Kelvin, 2 Fahrenheit
double NK2unitLine::tempConResult(double value, int from, int to)
{
    if (from == 0) {
        if (to == 2)
            return value * 9 / 5 + 32;
        else if (to == 1)
            return value + 273.15;
    } else if (from == 2) {
        if (to == 0)
            return (value - 32) * 5 / 9;
        else if (to == 1)
            return (value + 459.67) * 5 / 9;
    } else if (from == 1) {
        if (to == 0)
            return value - 273.15;
        else if (to == 2)
            return value * 9 / 5 - 459.67;
    }
    return 0;
}

void NK2unitLine::setInputText(QString &text)
{
    std::cout << "m_punitLineEdit->hasFocus()=" << m_punitLineEdit->hasFocus() << std::endl;
    if (m_punitLineEdit->hasFocus()) {
        QString now = m_punitLineEdit->text();
        if (text.compare("-") == 0) {
            now = QString::number(0 - now.toDouble(), 'g', 12);
        } else if (text.compare("del") == 0) {
            if (now.compare("0") != 0) {
                int len = now.length();
                if (len <= 1) {
                    now = "0";
                } else {
                    now = now.remove(len - 1, 1);
                    if (now.compare("-") == 0)
                        now = "0";
                }
            }
        } else if (text.compare("clr") == 0) {
            now = "0";
        } else if (text.compare(".") == 0) {
            if (now.find('.') == -1) {
                if ((int)now.length() < 12)
                    now = now += text;
            }
        } else if (now.compare("0") == 0) {
            now = text;
        } else {
            if ((int)now.length() < 12)
                now = now += text;
        }
        m_punitLineEdit->setText(now);
    }
}

void NK2unitLine::setFocus(bool focus)
{
    if (focus)
        m_punitLineEdit->setFocus();
}

void NK2unitLine::NK2unitLineSetFocus()
{
    m_punitLineEdit->setFocus();
}

NK2unitDisplay::NK2unitDisplay(int unit, QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    setWFlags(getWFlags() | WStyle_Customize);
    setFont(QFont("times", 16));
    m_unit = unit;
    if (m_unit < 0 || m_unit >= 8) {
        std::cout << " out of the range of unit!!!" << std::endl;
    } else {
        m_line = 0;
        m_lines = QList<NK2unitLine>();
        int count = s_unitCount[m_unit];
        QGridLayout *grid = new QGridLayout(this, count + 1, 1, 0, 0);
        for (int i = 0; i < count; i++) {
            NK2unitLine *line = new NK2unitLine(tr(pConunitStr[m_unit][i]), m_unit, i, this);
            connect(line, SIGNAL(lineEditTextChanged( int &, const QString &)), this, SLOT(setAllLineEditText( int &, const QString &)));
            connect(line, SIGNAL(cleanZeroButtonSignal(int)), this, SIGNAL(throwSignalCleanZeroButtonSignal(int)));
            m_lines.append(line);
            grid->addWidget(line, i, 0);
        }
        grid->setRowStretch(count, 0);
        m_line = m_lines.at(0);
        m_line->setFocus(true);
    }
}

NK2unitDisplay::~NK2unitDisplay()
{
}

void NK2unitDisplay::setAllLineEditText(int &index, const QString &text)
{
    for (int i = 0; i < (int)m_lines.count(); i++) {
        m_line = m_lines.at(i);
        m_line->setLineEditText(index, text);
    }
}

void NK2unitDisplay::getInputText(QString &text)
{
    for (int i = 0; i < (int)m_lines.count(); i++) {
        m_line = m_lines.at(i);
        m_line->setInputText(text);
    }
}

void NK2unitDisplay::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape) {
        QWidget::keyPressEvent(e);
        return;
    }
    int page = m_lines.count();
    if (page >= 7)
        page = 7;
    int line = 0;
    for (int i = 0; i < (int)m_lines.count(); i++) {
        if (m_lines.at(i)->m_punitLineEdit == qApp->focusWidget()) {
            line = i;
            break;
        }
    }
    int next;
    if (e->key() == Key_Up) {
        if (line == 0) {
            next = m_lines.count() - 1;
            emit signalScrollMax();
        } else {
            focusNextPrevChild(false);
            next = line - 1;
        }
    } else if (e->key() == Key_Down) {
        if (line == (int)m_lines.count() - 1) {
            emit signalScrollMin();
            next = 0;
        } else {
            focusNextPrevChild(true);
            next = line + 1;
        }
    } else if (e->key() == Key_Prior) {
        if (line - page > 0)
            next = line - page;
        else
            next = 0;
    } else if (e->key() == Key_Next) {
        if (line + page < (int)m_lines.count() - 1)
            next = line + page;
        else
            next = m_lines.count() - 1;
    } else {
        QWidget::keyPressEvent(e);
        return;
    }
    m_lines.at(next)->NK2unitLineSetFocus();
    QWidget::keyPressEvent(e);
}

NK2unitWidget::NK2unitWidget(int unit, QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    m_label = new QLabel("", this);
    m_label->setFocusPolicy(NoFocus);
    m_label->setBackgroundColor(QColor(255, 255, 255));
    m_label->setGeometry(2, 171, 316, 25);
    {
        QPixmap background;
        background.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_background.png"));
        m_label->setBackgroundPixmap(background);
        QPixmap normal, pressed, disabled;
        normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_0.png"));
        pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_0b.png"));
        disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_0.png"));
        m_button0 = new MySkinButton("", m_label, normal, pressed, disabled);
        normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_1.png"));
        pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_1b.png"));
        disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_1.png"));
        m_button1 = new MySkinButton("", m_label, normal, pressed, disabled);
        normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_2.png"));
        pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_2b.png"));
        disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_2.png"));
        m_button2 = new MySkinButton("", m_label, normal, pressed, disabled);
        normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_3.png"));
        pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_3b.png"));
        disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_3.png"));
        m_button3 = new MySkinButton("", m_label, normal, pressed, disabled);
        normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_4.png"));
        pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_4b.png"));
        disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_4.png"));
        m_button4 = new MySkinButton("", m_label, normal, pressed, disabled);
        normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_5.png"));
        pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_5b.png"));
        disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_5.png"));
        m_button5 = new MySkinButton("", m_label, normal, pressed, disabled);
        normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_6.png"));
        pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_6b.png"));
        disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_6.png"));
        m_button6 = new MySkinButton("", m_label, normal, pressed, disabled);
        normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_7.png"));
        pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_7b.png"));
        disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_7.png"));
        m_button7 = new MySkinButton("", m_label, normal, pressed, disabled);
        normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_8.png"));
        pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_8b.png"));
        disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_8.png"));
        m_button8 = new MySkinButton("", m_label, normal, pressed, disabled);
        normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_9.png"));
        pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_9b.png"));
        disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_9.png"));
        m_button9 = new MySkinButton("", m_label, normal, pressed, disabled);
        normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_dot.png"));
        pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_dotb.png"));
        disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_dot.png"));
        m_buttonDot = new MySkinButton("", m_label, normal, pressed, disabled);
        normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_del.png"));
        pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_delb.png"));
        disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_del.png"));
        m_buttonDel = new MySkinButton("", m_label, normal, pressed, disabled);
        normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_minus.png"));
        pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_minusb.png"));
        disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/unit/pic/" + "pic_unit_number_minus_gray.png"));
        m_buttonMinus = new MySkinButton("", m_label, normal, pressed, disabled);
        m_button0->setFixedSize(QSize(22, 18));
        m_button1->setFixedSize(QSize(22, 18));
        m_button2->setFixedSize(QSize(22, 18));
        m_button3->setFixedSize(QSize(22, 18));
        m_button4->setFixedSize(QSize(22, 18));
        m_button5->setFixedSize(QSize(22, 18));
        m_button6->setFixedSize(QSize(22, 18));
        m_button7->setFixedSize(QSize(22, 18));
        m_button8->setFixedSize(QSize(22, 18));
        m_button9->setFixedSize(QSize(22, 18));
        m_buttonDot->setFixedSize(QSize(22, 18));
        m_buttonDel->setFixedSize(QSize(27, 18));
        m_buttonMinus->setFixedSize(QSize(27, 18));
    }
    if (m_itemno == 5)
        m_buttonMinus->setDisabled(false);
    else
        m_buttonMinus->setDisabled(true);
    QHBoxLayout *layout = new QHBoxLayout(m_label);
    layout->addSpacing(4);
    layout->addWidget(m_button0);
    layout->addWidget(m_button1);
    layout->addWidget(m_button2);
    layout->addWidget(m_button3);
    layout->addWidget(m_button4);
    layout->addWidget(m_button5);
    layout->addWidget(m_button6);
    layout->addWidget(m_button7);
    layout->addWidget(m_button8);
    layout->addWidget(m_button9);
    layout->addWidget(m_buttonDot);
    layout->addWidget(m_buttonDel);
    layout->addWidget(m_buttonMinus);
    m_group.setFrameStyle(QFrame::NoFrame);
    m_group.insert(m_button0);
    m_group.insert(m_button1);
    m_group.insert(m_button2);
    m_group.insert(m_button3);
    m_group.insert(m_button4);
    m_group.insert(m_button5);
    m_group.insert(m_button6);
    m_group.insert(m_button7);
    m_group.insert(m_button8);
    m_group.insert(m_button9);
    m_group.insert(m_buttonDot);
    m_group.insert(m_buttonDel);
    m_group.insert(m_buttonMinus);
    m_scroll = new QScrollView(this);
    m_scroll->setGeometry(0, 0, 320, 171);
    m_display = new NK2unitDisplay(unit, this);
    m_scroll->addChild(m_display);
    m_scroll->setHScrollBarMode(QScrollView::AlwaysOff);
    m_scroll->setVScrollBarMode(QScrollView::AlwaysOn);
    setWFlags(getWFlags() | WStyle_Customize);
    connect(this, SIGNAL(sendButtonText( QString &)), m_display, SLOT(getInputText(QString &)));
    connect(m_display, SIGNAL(singal_ProgressPos( NK2unitLine *)), this, SLOT(setProgressPos(NK2unitLine *)));
    connect(&m_group, SIGNAL(clicked(int)), this, SLOT(dealDigitBtnGrp(int)));
    connect(m_display, SIGNAL(throwSignalCleanZeroButtonSignal(int)), this, SLOT(dealDigitBtnGrp(int)));
    connect(m_display, SIGNAL(signalScrollMax()), this, SLOT(pressKeyUp()));
    connect(m_display, SIGNAL(signalScrollMin()), this, SLOT(pressKeyDown()));
}

NK2unitWidget::~NK2unitWidget()
{
}

void NK2unitWidget::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Prior)
        pressPageUp();
    else if (e->key() == Key_Next)
        pressPageDown();
}

// A button was pressed (14: all of the number): it goes to the number as a key.
void NK2unitWidget::dealDigitBtnGrp(int id)
{
    if (id > 15)
        id = 14;
    int key[15] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '.', Key_Backspace, '-', Key_Delete, Key_F35 };
    int ascii[15] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '.', Key_Backspace, '-', Key_Delete, Key_F35 };
    QString text[15] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", ".", "del", "-", "del", "del" };
    if (qApp->focusWidget()) {
        QLineEdit *edit = 0;
        if (qApp->focusWidget()->inherits("QLineEdit"))
            edit = (QLineEdit *)qApp->focusWidget();
#ifndef __mips__
        if (!edit)                  // the vendor writes through the null pointer
            return;
#endif
        edit->setInputMethodEnable(false);
        if (!edit)
            return;
        if (key[id] == Key_F35)
            edit->setText("0");
        else {
            // never deleted
            QApplication::sendEvent(qApp->focusWidget(),
                                    new QKeyEvent(QEvent::KeyPress, key[id], ascii[id], 0, text[id]));
        }
    }
}

void NK2unitWidget::setProgressPos(NK2unitLine *line)
{
    if (line) {
        QPoint pos = mapToGlobal(line->pos());
        m_scroll->setContentsPos(0, pos.y() - 6);
    }
}

void NK2unitWidget::pressPageDown()
{
    if (m_scroll->verticalScrollBar()->value() + m_scroll->verticalScrollBar()->pageStep()
        >= m_scroll->verticalScrollBar()->maxValue())
        m_scroll->verticalScrollBar()->setValue(m_scroll->verticalScrollBar()->maxValue());
    else
        m_scroll->verticalScrollBar()->setValue((m_scroll->verticalScrollBar()->value() + m_scroll->verticalScrollBar()->pageStep()) - -4);
}

void NK2unitWidget::pressPageUp()
{
    if (m_scroll->verticalScrollBar()->value() <= m_scroll->verticalScrollBar()->pageStep())
        m_scroll->verticalScrollBar()->setValue(0);
    else
        m_scroll->verticalScrollBar()->setValue(m_scroll->verticalScrollBar()->value()
                                                - m_scroll->verticalScrollBar()->pageStep() - 4);
}

void NK2unitWidget::pressKeyDown()
{
    m_scroll->verticalScrollBar()->setValue(0);
}

void NK2unitWidget::pressKeyUp()
{
    m_scroll->verticalScrollBar()->setValue(m_scroll->verticalScrollBar()->maxValue());
}
