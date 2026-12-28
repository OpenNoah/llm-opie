#include <qpainter.h>
#include "wdjkfillgrade.h"
#include <qdatetime.h>
#include "wdjkfilldisplay.h"
#include "cfill.h"
#include "wdjksortmainwidget.h" // not needed; with it the compiler makes the same code as the vendor's
#include <qtextcodec.h>
#include <ctype.h>
#include <qmap.h>               // not needed; with it the compiler makes the same code as the vendor's
#include <vector>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <qpixmap.h>
#include "wdjkglobal.h"
#include "wjlabel.h"
#include "sentencesave.h"       // not needed; with it the compiler makes the same code as the vendor's
#include "wdjkanswerresult.h"
#include <stdlib.h>
#include "mytextview.h"         // not needed; with it the compiler makes the same code as the vendor's

#define PIC(name) QImage(DATAPATH + "/pics/np1000/wdjk/" + name)

// A key of the input method (Qtopia sends the text itself)
#define EVENT_TEXT 85
class TextEvent : public QEvent
{
public:
    TextEvent() : QEvent((QEvent::Type)EVENT_TEXT) {}
    QString text() const { return m_text; }
private:
    QString m_text;
};

static QString s_typed("");

#define IS_LETTER_OR_DIGIT(s) \
    ((s >= "a" && s <= "z") || (s >= "A" && s <= "Z") || (s >= "0" && s <= "9"))

CFill::CFill(QString sentences, QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, WType_TopLevel, TRUE)
{
    m_rest = sentences;
    setCaption(tr("句子填空"));
    setBackgroundPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "bg_1.png"));
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    createSelectWidget();
    init();
    parseSentence(m_rest);
    paintToS();
}

CFill::~CFill()
{
}

void CFill::init()
{
    SetCustomButtons(2);
    setFixedSize(320, 240);
    m_answer = "";
    m_english = "";
    m_chinese = "";
    m_all = m_rest.contains("<br>");
    m_right = 0;
    m_gap = 0;
    m_length = 0;
    m_closed = 0;
}

void CFill::createSelectWidget()
{
    m_label = 0;
    m_label = new WJLabel(this, "WDJK-label");
    if (m_label == 0)
        printf("m_lable constructed Failed!~\n");
    m_label->setTextFormat(RichText);
    m_label->setAlignment(AlignLeft | AlignTop);
    m_label->setBackgroundOrigin(ParentOrigin);
    m_label->setBackgroundPixmap(*backgroundPixmap());
}

void CFill::hideFill()
{
    hide();
}

void CFill::showFill()
{
    show();
}

void CFill::closeFill()
{
    m_closed = 1;
    close();
}

void CFill::closeEvent(QCloseEvent *e)
{
    if (m_closed != 1) {
        WDJKFillGrade grade(this, "grade");
        grade.initParams(m_all, m_right);
        grade.exec(FALSE);
    }
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    s_typed = "";
    QDialog::closeEvent(e);
}

bool CFill::event(QEvent *e)
{
    if (e == 0)
        return FALSE;
    if (e->type() == EVENT_TEXT) {
        QString text = ((TextEvent *)e)->text();
        if (text.length() != 0) {
            if (IS_LETTER_OR_DIGIT(text)) {
                s_typed += text;
                if (m_length >= s_typed.length()) {
                    m_label->setText(s_typed);
                } else {
                    s_typed = s_typed.mid(0, m_length);
                    m_label->setText(s_typed);
                }
            }
        }
    }
    return NMQDialog::event(e);
}

void CFill::paintEvent(QPaintEvent *e)
{
    QWidget::paintEvent(e);
    paintToS();
}

// Draws the sentence word by word; the gap gets the label and a line below it.
void CFill::paintToS()
{
#ifdef NOAH_HOST_RESIZE
    const int right = width() - 20;
#else
#define right 300
#endif
    QPainter p;
    p.begin(this);
    p.setPen(Qt::black);
    int i = 0;
    int x = 10;
    int y = 8;
    for (QStringList::Iterator it = m_words.begin(); it != m_words.end(); ++it) {
        int w = p.fontMetrics().width(*it);
        x += w;
        if (x > right) {
            x = 10 + w;
            y += 20;
        }
        if (i == m_gap) {
            m_answer = *it;
            m_length = (*it).length();
            int gap = m_length * p.fontMetrics().width("W");
            x = x - w + gap;
            if (x > right) {
                x = 10 + gap;
                y += 20;
            }
            m_label->setFixedWidth(gap);
            m_label->setFixedHeight(20);
            m_label->move(x - gap, y);
            p.setPen(DashLine);
            p.drawLine(x - gap, y + 20, x, y + 20);
        } else {
            p.drawText(x - w, y, w, 20, AlignLeft, *it);
        }
        i++;
    }
    p.end();
}

// Takes the next sentence off sentences.
void CFill::parseSentence(QString &sentences)
{
    QString rest = "";
    rest = sentences;
    rest = rest.stripWhiteSpace();
    if (rest == "")
        return;
    QString one = "";
    int pos = rest.find("<br>") + 4;
    if (pos != -1) {
        one = rest.mid(0, pos - 4);
        rest.replace(0, pos, "");
        m_rest = rest;
        int tab = one.find("\t");
        m_english = one.mid(0, tab);
        m_chinese = one.mid(tab + 1, pos - tab - 5);
        splitSentence(m_english);
    }
}

// Words, and every sign and blank by itself; one of the words becomes the gap.
void CFill::splitSentence(QString &sentence)
{
    m_words.clear();
    sentence += " ";
    int index = -1;
    std::vector<int> words;
    QString s = QTextCodec::codecForName("GBK")->toUnicode(sentence.latin1());
    QString word = QString::null;
    int count = 0;
    for (unsigned int i = 0; i < s.length(); i++) {
        QChar c = s[(int)i];
        char l = c.latin1();
        if ( !l ) {
            if (word != QString::null) {
                m_words.append(word);
                word = QString::null;
                index++;
            }
            m_words.append(QString(c));
            index++;
        } else {
            if (ispunct(l) || iscntrl(l) || isspace(l)) {
                if (word != QString::null) {
                    m_words.append(word);
                    word = QString::null;
                    index++;
                    count++;
                    words.push_back(index);
                }
                m_words.append(QString(c));
                index++;
            } else {
                word += c;
            }
        }
    }
    QDateTime now = QDateTime::currentDateTime();
    QDateTime zero;
    srand(now.secsTo(zero));
    int n = rand();
#ifndef __mips__
    if (count == 0) {                   // vendor bug: a sentence without words divides by zero
        m_gap = -1;
    return;
}
#endif
m_gap = words[n % count];
}

void CFill::submitAnswer()
{
    QString answer(QTextCodec::codecForName("GBK")->fromUnicode(m_label->text()));
    m_label->clear();
    s_typed = "";
    if (answer == m_answer) {
        m_right++;
        WDJKAnswerResult result((T_INFO_Type)0, this, "answer");
        result.exec(FALSE);
        if (m_rest.length() == 0) {
            QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
            m_closed = 1;
            WDJKFillGrade grade(this, "grade");
            connect(&grade, SIGNAL(gradeClose()), this, SLOT(closeFill()));
            grade.initParams(m_all, m_right);
            grade.exec(FALSE);
            close();
        } else {
            parseSentence(m_rest);
            repaint();
        }
    } else {
        WDJKAnswerResult result((T_INFO_Type)1, this, "answer");
        connect(&result, SIGNAL(resultClose()), this, SLOT(hideFill()));
        result.exec(FALSE);
        WDJKFillDisplay display(m_english, m_chinese, (DY_TYPE)2, this, "answer");
        connect(&display, SIGNAL(displayClose()), this, SLOT(showFill()));
        display.setAllAndRight(m_all, m_right);
        display.exec(FALSE);
        if (m_rest.length() == 0) {
            QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
            m_closed = 1;
            WDJKFillGrade grade(this, "grade");
            connect(&grade, SIGNAL(gradeClose()), this, SLOT(closeFill()));
            grade.initParams(m_all, m_right);
            grade.exec(FALSE);
            close();
        } else {
            parseSentence(m_rest);
            repaint();
        }
    }
}

void CFill::keyPressEvent(QKeyEvent *e)
{
    int key = e->key();
    QString text = e->text();
    if (key == Key_Enter) {
        submitAnswer();
    } else if (key == Key_Return) {
        submitAnswer();
    } else if (key == Key_Backspace) {
        if (s_typed == "")
            s_typed == "";              // vendor bug: a comparison, not an assignment
        else
            s_typed = s_typed.mid(0, s_typed.length() - 1);
        m_label->setText(s_typed);
    } else if (key == Key_Escape) {
        QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
        close();
    } else if (text.length() == 0) {
        QDialog::keyPressEvent(e);
    } else if (IS_LETTER_OR_DIGIT(text)) {
        s_typed += text;
        if (m_length >= s_typed.length()) {
            m_label->setText(s_typed);
        } else {
            s_typed = s_typed.mid(0, m_length);
            m_label->setText(s_typed);
        }
    }
}

void CFill::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case 4:
        submitAnswer();
        break;
    default:
        break;
    }
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

QString CFill::GetButtonTip(WindowDecorationInterface::Button button)
{
    QString tip = "";
    switch (button) {
    case 4:
        tip = tr("提交答案");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(button);
        break;
    }
    return tip;
}

QImage CFill::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    bool pressed = (state & 1) && (state & 2);
    switch (button) {
    case 4:
        if (pressed)
            return PIC("submit_clk.png");
        else
            return PIC("submit.png");
    default:
        return QImage();
    }
}
