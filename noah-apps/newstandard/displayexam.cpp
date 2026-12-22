/*
 * displayexam.cpp: NKBDisplayExam, the test window (see displayexam.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <string.h>
#include <qpixmap.h>
#include <qtextview.h>
#include <qscrollview.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include "nkbglobal.h"
#include "displayexam.h"
#include "displaytext.h"
#include "answerresult.h"
#include "labalbutton.h"

int NKBDisplayExam::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
    case WindowDecorationInterface::ExtraB:
    case WindowDecorationInterface::ExtraC:
        return 1;
    default:
        return 0;
    }
}

int NKBDisplayExam::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

/* Shows the result for a second. */
void NKBDisplayExam::JudgeAnswer(QString answer)
{
    if (m_answer.compare(answer) == 0) {
        m_pResult = new NKBAnswerResult(0, 10, FALSE, 0, 0);
        m_pResult->exec(FALSE);
        delete m_pResult;
        m_pResult = 0;
    } else {
        m_pResult = new NKBAnswerResult(1, 10, FALSE, 0, 0);
        m_pResult->exec(FALSE);
        delete m_pResult;
        m_pResult = 0;
    }
}

/* Repaints the title bar strip (its buttons). */
void NKBDisplayExam::repaintTitleBar()
{
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void NKBDisplayExam::doChangeHeight()
{
    repaint();
}

/* Lays the question and the answers out below each other. */
void NKBDisplayExam::paintEvent(QPaintEvent *e)
{
    QWidget::paintEvent(e);
    m_pQuestion->adjustSize();
    int y = m_pQuestion->height();
    int h1 = m_pA->getButtonHeight();
    m_pA->setGeometry(0, y, 320, h1);
    int h2 = m_pB->getButtonHeight();
    m_pB->setGeometry(0, y + h1, 320, h2);
    int h3 = m_pC->getButtonHeight();
    m_pC->setGeometry(0, y + (h1 + h2), 320, h3);
    int h4 = m_pD->getButtonHeight();
    m_pD->setGeometry(0, y + (h1 + h2 + h3), 320, h4);
    y += h1 + h2 + h3 + h4 + 20;
    if (y < 214)
        y = 214;
    m_pContent->setFixedSize(320, y);
    if (y == 214)
        m_pScroll->setVScrollBarMode(QScrollView::AlwaysOff);
    else
        m_pScroll->setVScrollBarMode(QScrollView::AlwaysOn);
}

bool NKBDisplayExam::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Escape) {
            close();
        } else if (ke->key() == Key_Left || ke->key() == Key_F9) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_Prior, ke->ascii(), ke->state());
            QApplication::postEvent(m_pQuestion, ev);
            return TRUE;
        } else if (ke->key() == Key_Right || ke->key() == Key_F10) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_Next, ke->ascii(), ke->state());
            QApplication::postEvent(m_pQuestion, ev);
            return TRUE;
        }
    }
    return NMQWidget::event(e);
}

/* The picture of a title button, as GetButtonImage() picks it. */
QString NKBDisplayExam::loadBtnPic(WindowDecorationInterface::Button b, QString next, QString prev,
                                   QString analyse) const
{
    QString pic;
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        pic = next;
        break;
    case WindowDecorationInterface::ExtraB:
        pic = prev;
        break;
    case WindowDecorationInterface::ExtraC:
        pic = analyse;
        break;
    default:
        break;
    }
    return pic;
}

NKBDisplayExam::~NKBDisplayExam()
{
    if (m_pQuestion) {
        delete m_pQuestion;
        m_pQuestion = 0;
    }
    if (m_pA) {
        delete m_pA;
        m_pA = 0;
    }
    if (m_pB) {
        delete m_pB;
        m_pB = 0;
    }
    if (m_pC) {
        delete m_pC;
        m_pC = 0;
    }
    if (m_pD) {
        delete m_pD;
        m_pD = 0;
    }
    if (m_pResult) {
        delete m_pResult;
        m_pResult = 0;
    }
    if (m_pAnalyse) {
        delete m_pAnalyse;
        m_pAnalyse = 0;
    }
    if (m_pContent) {
        delete m_pContent;
        m_pContent = 0;
    }
    if (m_pScroll) {
        delete m_pScroll;
        m_pScroll = 0;
    }
    if (m_pList)
        delete[] m_pList;
}

void NKBDisplayExam::createWidget()
{
    m_pContent = new QWidget(this, 0, 0);
    m_pContent->setFixedWidth(320);
    m_pQuestion = new QTextView(m_pContent, 0);
    m_pQuestion->setTextFormat(Qt::RichText);
    m_pQuestion->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pQuestion->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pQuestion->setFrameStyle(QFrame::NoFrame);
    m_pQuestion->setGeometry(0, 0, 320, 214);
    m_pQuestion->setFixedWidth(320);
    m_pQuestion->setFocusPolicy(QWidget::NoFocus);
    m_pA = new NKBLabalButton(QString(""), QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_wordtest_a.png")),
                              QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_wordtest_a_sele.png")),
                              QPixmap(0), QString("A"), m_pContent, 0);
    m_pB = new NKBLabalButton(QString(""), QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_wordtest_b.png")),
                              QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_wordtest_b_sele.png")),
                              QPixmap(0), QString("B"), m_pContent, 0);
    m_pC = new NKBLabalButton(QString(""), QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_wordtest_c.png")),
                              QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_wordtest_c_sele.png")),
                              QPixmap(0), QString("C"), m_pContent, 0);
    m_pD = new NKBLabalButton(QString(""), QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_wordtest_d.png")),
                              QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_wordtest_d_sele.png")),
                              QPixmap(0), QString("D"), m_pContent, 0);
    connect(m_pA, SIGNAL(buttonClick_signals()), this, SLOT(ButtonAClick()));
    connect(m_pB, SIGNAL(buttonClick_signals()), this, SLOT(ButtonBClick()));
    connect(m_pC, SIGNAL(buttonClick_signals()), this, SLOT(ButtonCClick()));
    connect(m_pD, SIGNAL(buttonClick_signals()), this, SLOT(ButtonDClick()));
    m_pScroll = new QScrollView(this, 0, 0);
    m_pScroll->setFrameStyle(QFrame::NoFrame);
    m_pScroll->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pScroll->setVScrollBarMode(QScrollView::AlwaysOn);
    m_pScroll->setGeometry(0, 0, 320, 214);
    m_pScroll->addChild(m_pContent, 0, 0);
}

void NKBDisplayExam::ButtonDClick()
{
    JudgeAnswer(QString("D"));
}

void NKBDisplayExam::ButtonCClick()
{
    JudgeAnswer(QString("C"));
}

void NKBDisplayExam::ButtonBClick()
{
    JudgeAnswer(QString("B"));
}

void NKBDisplayExam::ButtonAClick()
{
    JudgeAnswer(QString("A"));
}

void NKBDisplayExam::DisplayAnalyse(QString text)
{
    if (m_pAnalyse) {
        delete m_pAnalyse;
        m_pAnalyse = 0;
    }
    m_pAnalyse = new NKBDisplayText(text, this, "ListAnalyse");
    m_pAnalyse->showMaximized();
}

QString NKBDisplayExam::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("下一题");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("上一题");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("试题分析");
        break;
    default:
        tip = NMQWidget::GetButtonTip(b);
        break;
    }
    return tip;
}

QImage NKBDisplayExam::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path("");
    bool pressed = (state & 1) && (state & 2);
    if (pressed) {
        path += loadBtnPic(b, QString("/pics/np1000/dict/test_next_clk.png"), QString("/pics/np1000/dict/test_prev_clk.png"),
                           QString("/pics/np1000/dict/analyse_clk.png"));
    } else {
        QString next, prev;
        if (m_count == 1) {
            path += loadBtnPic(b, QString("/pics/np1000/dict/test_next_gry.png"), QString("/pics/np1000/dict/test_prev_gry.png"),
                               QString("/pics/np1000/dict/analyse.png"));
        } else {
            if (m_index == 0)
                prev = QString("/pics/np1000/dict/test_prev_gry.png");
            else
                prev = QString("/pics/np1000/dict/test_prev.png");
            if (m_count - 1 == m_index)
                next = QString("/pics/np1000/dict/test_next_gry.png");
            else
                next = QString("/pics/np1000/dict/test_next.png");
            path += loadBtnPic(b, next, prev, QString("/pics/np1000/dict/analyse.png"));
        }
    }
    if (path.isEmpty())
        return QImage(0);
    return QImage(Dict_qembed_findData(path.latin1()));
}

/* Splits a test into the question, the answers and the analysis, shows
   them and returns the question with the answers (no caller uses it). The
   text is GBK in Latin-1 characters. */
QString NKBDisplayExam::parseString(QString text)
{
    QString mark("【考题】");
    QString ret("");
    QString part("");
    QString s(text);
    s = s.right(s.length() - mark.length());
    int pos = s.find('\t');
    part = s.left(pos);
    ret = part;
    m_pQuestion->setText(QTextCodec::codecForName("gbk")->toUnicode(ret.latin1()));
    s = s.right(s.length() - pos - 1);
    pos = s.find('\t');
    part = s.left(pos);
    ret = ret + "<br>" + "\t\t" + part;
    s = s.right(s.length() - pos - 1);
    m_pA->setLabelCaption(part.right(part.length() - 2));
    pos = s.find('\t');
    part = s.left(pos);
    ret = ret + "<br>" + "\t\t" + part;
    s = s.right(s.length() - pos - 1);
    m_pB->setLabelCaption(part.right(part.length() - 2));
    pos = s.find('\t');
    part = s.left(pos);
    ret = ret + "<br>" + "\t\t" + part;
    s = s.right(s.length() - pos - 1);
    m_pC->setLabelCaption(part.right(part.length() - 2));
    pos = s.find('\t');
    part = s.left(pos);
    ret = ret + "<br>" + "\t\t" + part;
    s = s.right(s.length() - pos - 1);
    m_pD->setLabelCaption(part.right(part.length() - 2));
    mark = "【分析】";
    s = s.right(s.length() - mark.length());
    mark = "答案";
    pos = s.find(mark);
    m_answer = s.mid(pos + mark.length(), 1);
    m_analyse = s;
    m_analyse = QTextCodec::codecForName("gbk")->toUnicode(m_analyse.latin1());
    return ret;
}

void NKBDisplayExam::DisplayContext()
{
    repaintTitleBar();
    QString s(m_pList[m_index].text);
    parseString(s);
    doChangeHeight();
}

void NKBDisplayExam::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (m_index < m_count - 1) {
            m_index++;
            DisplayContext();
        }
        break;
    case WindowDecorationInterface::ExtraB:
        if (m_index > 0) {
            m_index--;
            DisplayContext();
        }
        break;
    case WindowDecorationInterface::ExtraC:
        DisplayAnalyse(m_analyse);
        break;
    default:
        break;
    }
}

NKBDisplayExam::NKBDisplayExam(tagNkbAttr *list, int count, QWidget *parent, const char *name)
    : NMQWidget(parent, name, 0, FALSE)
{
    setCaption(tr("新课标"));
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    clearWFlags(WStyle_Minimize);
    m_analyse = "";
    m_answer = "";
    m_index = 0;
    m_pQuestion = 0;
    m_pA = 0;
    m_pB = 0;
    m_pC = 0;
    m_pD = 0;
    m_pResult = 0;
    m_pAnalyse = 0;
    m_pScroll = 0;
    m_pContent = 0;
    m_count = count;
    m_pList = new tagNkbAttr[count];
    memcpy(m_pList, list, m_count * sizeof(tagNkbAttr));
    createWidget();
    SetCustomButtons(3);
    if (m_pList)
        DisplayContext();
    showMaximized();
}
