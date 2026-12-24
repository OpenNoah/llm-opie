// The currencies and their numbers (rate). Reconstructed from the vendor's binary.
#include <iostream>
#include <stdio.h>
#include <qapplication.h>
#include <qfile.h>
#include <qimage.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qscrollview.h>
#include <qpe/qpeapplication.h>
#include "myskinbutton.h"
#include "nk2rateset.h"
#include "nk2ratewidget.h"
#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds

const char *pExcMoenyStr[28] = {
    "美元", "人民币", "港币", "日圆", "欧元", "英镑", "瑞士法郎", "新加坡元", "瑞典克朗",
    "丹麦克朗", "挪威克朗", "加拿大元", "澳元", "菲比索", "泰国铢", "印度卢比", "韩国元",
    "马来西亚币", "新台币", "南非币", "卢布", "新西兰币", "澳门元", "越南盾", "其他一",
    "其他二", "其他三"
};

double gRateRatio[27];

// for one dollar
static const double s_defaultRate[27] = {
    1.0, 8.2781, 7.7999, 108.7, 0.7771, 0.5318, 1.2059, 1.6598, 1.2059, 5.7896, 6.3533,
    1.2226, 1.3077, 54.8, 37.852, 43.77, 2.2, 3.8005, 32.473, 6.1525, 27.883, 1.4045, 8.318,
    15846.0, 100.0, 200.0, 300.0
};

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
    if (e->key() == Key_Escape) {
        QLineEdit::keyPressEvent(e);
        return;
    }
    m_saveFalg = 1;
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

NK2RateLine::NK2RateLine(QString text, int index, QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    m_index = index;
    setFixedWidth(320);
    QGridLayout *grid = new QGridLayout(this, 24, 31, 0, 0);
    m_label = new NK2Label(text, this);
    m_label->setBackgroundPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/labback.png"));
    m_label->setAlignment(AlignCenter);
    m_label->setFixedHeight(23);
    grid->addMultiCellWidget(m_label, 0, 22, 0, 7);
    m_labelLine = new QWidget(this);
    m_labelLine->setBackgroundColor(QColor(255, 255, 255));
    grid->addMultiCellWidget(m_labelLine, 23, 23, 0, 7);
    m_edit = new NK2LineEdit("0", this);
    m_edit->setAlignment(AlignRight);
    m_edit->setFrame(false);
    m_edit->setText("0");
    m_edit->setFixedHeight(23);
    m_edit->setInputMethodEnable(false);
    grid->addMultiCellWidget(m_edit, 0, 22, 8, 28);
    m_editLine = new QWidget(this);
    m_editLine->setBackgroundColor(QColor(118, 209, 255));
    grid->addMultiCellWidget(m_editLine, 23, 23, 8, 28);
    connect(m_edit, SIGNAL(textChanged( const QString& )), this, SLOT(watchLineEditText( const QString & )));
    connect(m_label, SIGNAL(focusInSign()), m_edit, SIGNAL(focusInSign()));
    connect(m_edit, SIGNAL(focusInSign()), this, SLOT(setLabelFocusInBackgroundColor( )));
    connect(m_edit, SIGNAL(focusOutSign()), this, SLOT(setLabelFocusOutBackgroundColor( )));
}

NK2RateLine::~NK2RateLine()
{
}

void NK2RateLine::setLabelFocusInBackgroundColor()
{
    if ("" == m_edit->text())
        m_edit->setText("0");
    m_edit->setFocus();
    m_label->setBackgroundPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/labbackf.png"));
    m_edit->deselect();
    m_edit->end(false);
    m_edit->setCursorPosition(m_edit->text().length());
}

void NK2RateLine::setLabelFocusOutBackgroundColor()
{
    m_label->setBackgroundPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/labback.png"));
    if ("" == m_edit->text()) {
        m_edit->setFocus();
        m_edit->setText("0");
        emit cleanZeroButtonSignal(14);
    }
    m_edit->deselect();
}

void NK2RateLine::watchLineEditText(const QString &text)
{
    if (m_edit->hasFocus())
        emit lineEditTextChanged(m_index, text);
}

// not used
void NK2RateLine::setInputText(QString &text)
{
    if (m_edit->hasFocus()) {
        QString now = m_edit->text();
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
        m_edit->setText(now);
    }
}

QString NK2RateLine::getLineeditText()
{
    return m_edit->text();
}

void NK2RateLine::setLineEditText(int index, const QString &text)
{
    bool ok = false;
    double value = text.toDouble(&ok);
    if (ok) {
        if (m_index != index) {
            value = value * gRateRatio[m_index] / gRateRatio[index];
            m_edit->setText(QString::number(value, 'g', 12));
        }
    }
}

void NK2RateLine::setLineEditText(const QString &text)
{
    bool ok = false;
    double value = text.toDouble(&ok);
    if (ok)
        m_edit->setText(QString::number(value, 'g', 12));
}

void NK2RateLine::setFocus(bool focus)
{
    if (focus)
        m_edit->setFocus();
}

void NK2RateLine::NK2rateLineSetFocus()
{
    m_edit->setFocus();
}

NK2RateDisplay::NK2RateDisplay(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    m_line = 0;
    m_lines = QList<NK2RateLine>();
    QGridLayout *grid = new QGridLayout(this, 28, 1, 0, 0);
    for (int i = 0; i < 27; i++) {
        NK2RateLine *line = new NK2RateLine(tr(pExcMoenyStr[i]), i, this);
        connect(line, SIGNAL(lineEditTextChanged( int &, const QString &)), this, SLOT(setAllLineEditText( int &, const QString &)));
        connect(line, SIGNAL(cleanZeroButtonSignal(int)), this, SIGNAL(throwSignalCleanZeroButtonSignal(int)));
        m_lines.append(line);
        grid->addWidget(line, i, 0);
    }
    grid->setRowStretch(27, 0);
    m_line = m_lines.at(0);
    m_line->setFocus(true);
}

NK2RateDisplay::~NK2RateDisplay()
{
}

void NK2RateDisplay::disconnectSignalSlot()
{
    for (int i = 0; i < (int)m_lines.count(); i++) {
        m_line = m_lines.at(i);
        m_line->disconnect(this, SLOT(setAllLineEditText( int &, const QString &)));
    }
    m_line = m_lines.at(0);
}

void NK2RateDisplay::setAllLineEditText(int &index, const QString &text)
{
    for (int i = 0; i < (int)m_lines.count(); i++) {
        m_line = m_lines.at(i);
        m_line->setLineEditText(index, text);
    }
    m_line = m_lines.at(0);
}

void NK2RateDisplay::clearZeroExchangeRate()
{
    QString text = "0";
    for (int i = 0; i < (int)m_lines.count(); i++) {
        m_line = m_lines.at(i);
        m_line->setLineEditText(text);
    }
    m_line = m_lines.at(0);
}

void NK2RateDisplay::setCurExchangeRate()
{
    QString text;
    for (int i = 0; i < (int)m_lines.count(); i++) {
        text = QString::number(gRateRatio[i], 'g', 12);
        m_line = m_lines.at(i);
        m_line->setLineEditText(text);
    }
    m_line = m_lines.at(0);
}

void NK2RateDisplay::loadDefaultExchangeRate()
{
    for (int i = 0; i < 27; i++)
        gRateRatio[i] = s_defaultRate[i];
}

// The rates are 27 doubles in the byte order of the device.
void NK2RateDisplay::loadExchangeRate()
{
    if (QFile::exists("/Settings/rateExchange.conf")) {
        FILE *file = fopen(NOAH_PATH_C("/Settings/rateExchange.conf"), "rb");
        if (file) {
            double value = 0;
            for (int i = 0; i < 27; i++) {
                fseek(file, i * sizeof(double), SEEK_SET);
                fread(&value, sizeof(double), 1, file);
                gRateRatio[i] = value;
            }
            fclose(file);
        } else {
#ifdef __mips__
            fclose(file);       // the vendor closes the null pointer
#endif
            saveDefaultExchangeRateFile();
        }
    } else
        saveDefaultExchangeRateFile();
}

bool NK2RateDisplay::saveDefaultExchangeRateFile()
{
    FILE *file;
    m_saved = true;
    if (!QFile::exists("/Settings/rateExchange.conf")) {
        file = fopen(NOAH_PATH_C("/Settings/rateExchange.conf"), "ab");
#ifndef __mips__
        if (file)                   // the vendor closes the null pointer
#endif
        fclose(file);
    }
    file = fopen(NOAH_PATH_C("/Settings/rateExchange.conf"), "r+b");
#ifndef __mips__
    if (!file) {                    // the vendor uses the null pointer
        for (int i = 0; i < 27; i++)
            gRateRatio[i] = s_defaultRate[i];
        return m_saved;
    }
#endif
    fseek(file, 0, SEEK_SET);
    for (int i = 0; i < 27; i++) {
        gRateRatio[i] = s_defaultRate[i];
        fwrite(&s_defaultRate[i], sizeof(double), 1, file);
    }
    fclose(file);
    return m_saved;
}

// A rate of 0 is refused: the one in the file comes back.
bool NK2RateDisplay::saveExchangeRate()
{
    FILE *file;
    m_saved = true;
    if (!QFile::exists("/Settings/rateExchange.conf")) {
        file = fopen(NOAH_PATH_C("/Settings/rateExchange.conf"), "ab");
#ifndef __mips__
        if (file)                   // the vendor closes the null pointer
#endif
        fclose(file);
    }
    file = fopen(NOAH_PATH_C("/Settings/rateExchange.conf"), "r+b");
#ifndef __mips__
    if (!file) {                    // the vendor uses the null pointer
        m_saved = false;
        return m_saved;
    }
#endif
    fseek(file, 0, SEEK_SET);
    double value = 0;
    for (int i = 0; i < 27; i++) {
        m_line = m_lines.at(i);
        QString text = m_line->getLineeditText();
        value = text.toDouble();
        if (value != 0) {
            gRateRatio[i] = value;
            if (fwrite(&value, sizeof(double), 1, file) == 1)
                continue;
        } else {
            fseek(file, i * sizeof(double), SEEK_SET);
            fread(&value, sizeof(double), 1, file);
            gRateRatio[i] = value;
            text = QString::number(value, 'g', 12);
            m_line->setLineEditText(text);
            m_saved = false;
        }
        std::cout << "write file error!!!" << std::endl;
    }
    fclose(file);
    m_line = m_lines.at(0);
    return m_saved;
}

void NK2RateDisplay::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape) {
        QWidget::keyPressEvent(e);
        return;
    }
    int page = m_lines.count();
    if (page >= 8)
        page = 8;
    int line = 0;
    for (int i = 0; i < (int)m_lines.count(); i++) {
        if (m_lines.at(i)->m_edit == qApp->focusWidget()) {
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
    m_lines.at(next)->NK2rateLineSetFocus();
    QWidget::keyPressEvent(e);
}

NK2RateWidget::NK2RateWidget(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    m_unused = 0;
    m_label = new QLabel("", this);
    m_label->setFocusPolicy(NoFocus);
    m_label->setGeometry(2, 191, 316, 25);
    QPixmap background;
    background.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_background.png"));
    m_label->setBackgroundPixmap(background);
    QPixmap normal, pressed, disabled;
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_0.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_0b.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_0.png"));
    m_button0 = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_1.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_1b.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_1.png"));
    m_button1 = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_2.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_2b.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_2.png"));
    m_button2 = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_3.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_3b.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_3.png"));
    m_button3 = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_4.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_4b.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_4.png"));
    m_button4 = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_5.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_5b.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_5.png"));
    m_button5 = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_6.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_6b.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_6.png"));
    m_button6 = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_7.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_7b.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_7.png"));
    m_button7 = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_8.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_8b.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_8.png"));
    m_button8 = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_9.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_9b.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_9.png"));
    m_button9 = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_dot.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_dotb.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_dot.png"));
    m_buttonDot = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_del.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_delb.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_del.png"));
    m_buttonDel = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_minus.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_minusb.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_minus_gray.png"));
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
    m_scroll->setGeometry(0, 0, 320, 191);
    m_display = new NK2RateDisplay(this);
    m_display->loadExchangeRate();
    m_scroll->addChild(m_display);
    m_scroll->setHScrollBarMode(QScrollView::AlwaysOff);
    m_scroll->setVScrollBarMode(QScrollView::AlwaysOn);
    connect(&m_group, SIGNAL(clicked(int)), this, SLOT(dealDigitBtnGrp(int)));
    connect(m_display, SIGNAL(throwSignalCleanZeroButtonSignal(int)), this, SLOT(dealDigitBtnGrp(int)));
    connect(m_display, SIGNAL(signalScrollMax()), this, SLOT(pressKeyUp()));
    connect(m_display, SIGNAL(signalScrollMin()), this, SLOT(pressKeyDown()));
}

void NK2RateWidget::clearZeroExchangeRate()
{
    m_display->clearZeroExchangeRate();
}

NK2RateWidget::~NK2RateWidget()
{
}

void NK2RateWidget::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Prior)
        pressPageUp();
    else if (e->key() == Key_Next)
        pressPageDown();
    else if (e->key() == Key_Escape)
        emit sendCloseWindowSign();
}

// A button was pressed (14: all of the number): it goes to the number as a key.
void NK2RateWidget::dealDigitBtnGrp(int id)
{
    if (id > 15)
        id = 14;
    int key[15] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '.', Key_Backspace, '-', Key_Delete, Key_F35 };
    int ascii[15] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '.', Key_Backspace, '-', Key_Delete, Key_F35 };
    QString text[15] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", ".", "del", "-", "del", "del" };
    if (qApp->focusWidget()) {
        if (!qApp->focusWidget()->inherits("QLineEdit"))
            return;
        QLineEdit *edit = (QLineEdit *)qApp->focusWidget();
        if (!edit)
            return;
        if (key[id] == Key_F35)
            edit->setText("0");
        else {
            // never deleted
            QApplication::sendEvent(edit, new QKeyEvent(QEvent::KeyPress, key[id], ascii[id], 0, text[id]));
        }
    }
}

void NK2RateWidget::pressPageDown()
{
    if (m_scroll->verticalScrollBar()->value() + m_scroll->verticalScrollBar()->pageStep()
        >= m_scroll->verticalScrollBar()->maxValue())
        m_scroll->verticalScrollBar()->setValue(m_scroll->verticalScrollBar()->maxValue());
    else
        m_scroll->verticalScrollBar()->setValue((m_scroll->verticalScrollBar()->value() + m_scroll->verticalScrollBar()->pageStep()) - -4);
}

void NK2RateWidget::pressPageUp()
{
    if (m_scroll->verticalScrollBar()->value() <= m_scroll->verticalScrollBar()->pageStep())
        m_scroll->verticalScrollBar()->setValue(0);
    else
        m_scroll->verticalScrollBar()->setValue(m_scroll->verticalScrollBar()->value()
                                                - m_scroll->verticalScrollBar()->pageStep() - 4);
}

void NK2RateWidget::pressKeyDown()
{
    m_scroll->verticalScrollBar()->setValue(0);
}

void NK2RateWidget::pressKeyUp()
{
    m_scroll->verticalScrollBar()->setValue(m_scroll->verticalScrollBar()->maxValue());
}

NK2RateSetWidget::NK2RateSetWidget(int, QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    m_label = new QLabel("", this);
    m_label->setFocusPolicy(NoFocus);
    m_label->setGeometry(2, 191, 316, 25);
    QPixmap background;
    background.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_background.png"));
    m_label->setBackgroundPixmap(background);
    QPixmap normal, pressed, disabled;
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_0.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_0b.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_0.png"));
    m_button0 = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_1.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_1b.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_1.png"));
    m_button1 = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_2.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_2b.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_2.png"));
    m_button2 = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_3.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_3b.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_3.png"));
    m_button3 = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_4.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_4b.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_4.png"));
    m_button4 = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_5.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_5b.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_5.png"));
    m_button5 = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_6.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_6b.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_6.png"));
    m_button6 = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_7.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_7b.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_7.png"));
    m_button7 = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_8.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_8b.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_8.png"));
    m_button8 = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_9.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_9b.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_9.png"));
    m_button9 = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_dot.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_dotb.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_dot.png"));
    m_buttonDot = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_del.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_delb.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_del.png"));
    m_buttonDel = new MySkinButton("", m_label, normal, pressed, disabled);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_minus.png"));
    pressed.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_minusb.png"));
    disabled.convertFromImage(QImage(QPEApplication::qpeDir() + "/pics/np1000/Converter/rate/pic/" + "pic_rate_number_minus_gray.png"));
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
    m_scroll->setGeometry(0, 0, 320, 191);
    m_display = new NK2RateDisplay(this);
    m_display->setCurExchangeRate();
    m_scroll->addChild(m_display);
    m_scroll->setHScrollBarMode(QScrollView::AlwaysOff);
    m_scroll->setVScrollBarMode(QScrollView::AlwaysOn);
    m_display->disconnectSignalSlot();
    connect(this, SIGNAL(sendButtonText( QString &)), m_display, SLOT(getInputText(QString &)));    // no such slot
    connect(&m_group, SIGNAL(clicked(int)), this, SLOT(dealDigitBtnGrp(int)));
    connect(m_display, SIGNAL(signalScrollMax()), this, SLOT(pressKeyUp()));
    connect(m_display, SIGNAL(signalScrollMin()), this, SLOT(pressKeyDown()));
}

NK2RateSetWidget::~NK2RateSetWidget()
{
}

void NK2RateSetWidget::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Prior)
        pressPageUp();
    else if (e->key() == Key_Next)
        pressPageDown();
    else if (e->key() == Key_Escape)
        emit sendCloseWindowSign();
}

// A button was pressed (14: all of the number): it goes to the number as a key.
void NK2RateSetWidget::dealDigitBtnGrp(int id)
{
    if (id > 15)
        id = 14;
    int key[15] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '.', Key_Backspace, '-', Key_Delete, Key_F35 };
    int ascii[15] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '.', Key_Backspace, '-', Key_Delete, Key_F35 };
    QString text[15] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", ".", "del", "-", "del", "del" };
    if (qApp->focusWidget()) {
        if (!qApp->focusWidget()->inherits("QLineEdit"))
            return;
        QLineEdit *edit = (QLineEdit *)qApp->focusWidget();
        if (!edit)
            return;
        if (key[id] == Key_F35)
            edit->setText("0");
        else {
            // never deleted
            QApplication::sendEvent(edit, new QKeyEvent(QEvent::KeyPress, key[id], ascii[id], 0, text[id]));
        }
    }
}

void NK2RateSetWidget::pressPageDown()
{
    if (m_scroll->verticalScrollBar()->value() + m_scroll->verticalScrollBar()->pageStep()
        >= m_scroll->verticalScrollBar()->maxValue())
        m_scroll->verticalScrollBar()->setValue(m_scroll->verticalScrollBar()->maxValue());
    else
        m_scroll->verticalScrollBar()->setValue((m_scroll->verticalScrollBar()->value() + m_scroll->verticalScrollBar()->pageStep()) - -4);
}

void NK2RateSetWidget::pressPageUp()
{
    if (m_scroll->verticalScrollBar()->value() <= m_scroll->verticalScrollBar()->pageStep())
        m_scroll->verticalScrollBar()->setValue(0);
    else
        m_scroll->verticalScrollBar()->setValue(m_scroll->verticalScrollBar()->value()
                                                - m_scroll->verticalScrollBar()->pageStep() - 4);
}

void NK2RateSetWidget::pressKeyDown()
{
    m_scroll->verticalScrollBar()->setValue(0);
}

void NK2RateSetWidget::pressKeyUp()
{
    m_scroll->verticalScrollBar()->setValue(m_scroll->verticalScrollBar()->maxValue());
}

bool NK2RateSetWidget::saveNewExchangeRate()
{
    return m_display->saveExchangeRate();
}

void NK2RateSetWidget::loadDefaultExchangeRate()
{
    m_display->loadDefaultExchangeRate();
    m_display->setCurExchangeRate();
}
