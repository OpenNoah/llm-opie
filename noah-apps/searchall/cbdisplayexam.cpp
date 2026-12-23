/*
 * cbdisplayexam.cpp: see cbdisplayexam.h. Reconstructed from the vendor
 * binary (NP1501, g++ 4.1.2).
 *
 * A question is text up to a tab, one character with the answer (A to D), a tab
 * and the analysis; 6 and 8 are marks that are left out, 13 is a line break.
 */
#include <stdio.h>
#include <string.h>
#include <qapplication.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include "mynmqtextview.h"
#include "cbanswerresult.h"
#include "mybutton.h"
#include "cbdisplayexam.h"
#include "cbdisplaytext.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

/* libNMCommonWidget; its header cannot be used together with nmqtextview.h. */
QString Dict_qembed_findData(const char *name);

CBDisplayExam::CBDisplayExam(int attr, QWidget *parent, const char *name, WFlags f, bool)
    : NMQWidget(parent, name, f), m_title(""), m_hasAnalysis(TRUE)
{
    setCaption(tr("诺亚词霸"));
    qt_vendor_reserved = TRUE;
    clearWFlags(WStyle_Minimize);
#ifdef NOAH_HOST_RESIZE
    setFixedSize(320, 214);     /* what shows of it */
#else
    setFixedSize(320, 240);
#endif
    m_label = new QLabel(this);
    m_label->setGeometry(8, 1, 312, 25);
    char color[7] = "000000";
    sprintf(color, "%06x", 0xde4200);
    m_title = QString("<font color=\"#%1\">%2</font>").arg(QString(color))
                  .arg(g_KS_ptGlobalVar->word);
    m_label->setAlignment(AlignLeft | AlignVCenter);
    m_label->setFont(QFont("noah", 16, QFont::Bold));
    /* Vendor bug: latin1() of the title: a Chinese word is not shown. */
#ifdef NOAH_HOST_PORT
    m_label->setText(noahFromGbk(m_title));
#else
    m_label->setText(tr(m_title.latin1()));
#endif
    m_analysis = "";
    m_answer = "";
    m_current = 0;
    m_buttonA = 0;
    m_buttonB = 0;
    m_buttonC = 0;
    m_buttonD = 0;
    m_result = 0;
    m_attr = attr;
    m_count = g_CB_ptWord->attr[m_attr].count;
    createWidget();
    SetCustomButtons(3);
    DisplayContext();
#ifdef NOAH_HOST_RESIZE
    NoahPage *page = new NoahPage(this);
    page->add(m_label, 8, 1, NoahPage::End, 26);
    page->add(m_view, 0, 25, NoahPage::End, NoahPage::End - 20);
    page->add(m_frame, 0, NoahPage::End - 20, NoahPage::End, NoahPage::End);
#endif
}

void CBDisplayExam::createWidget()
{
    m_view = new MyNMQTextView(this);
    m_view->setGeometry(0, 25, 320, 169);
    m_view->setTextFormat(RichText);
    m_view->setFrameStyle(QFrame::NoFrame);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setVScrollBarMode(QScrollView::Auto);
    setFocusProxy(m_view);
    m_frame = new QFrame(this);
    m_frame->setGeometry(0, 194, 320, 20);
    m_frame->setFont(QFont("noah", 12, QFont::Normal));
    m_frame->setFixedSize(320, 20);
    m_buttonA = new MyButton(Dict_qembed_findData("/pics/np1000/dict/dui_wordtest_a.png"),
                                Dict_qembed_findData("/pics/np1000/dict/dui_wordtest_a_sele.png"),
                                QString(0), m_frame, "a");
    connect(m_buttonA, SIGNAL(clicked()), this, SLOT(ButtonAClick()));
    m_buttonB = new MyButton(Dict_qembed_findData("/pics/np1000/dict/dui_wordtest_b.png"),
                                Dict_qembed_findData("/pics/np1000/dict/dui_wordtest_b_sele.png"),
                                QString(0), m_frame, "b");
    connect(m_buttonB, SIGNAL(clicked()), this, SLOT(ButtonBClick()));
    m_buttonC = new MyButton(Dict_qembed_findData("/pics/np1000/dict/dui_wordtest_c.png"),
                                Dict_qembed_findData("/pics/np1000/dict/dui_wordtest_c_sele.png"),
                                QString(0), m_frame, "c");
    connect(m_buttonC, SIGNAL(clicked()), this, SLOT(ButtonCClick()));
    m_buttonD = new MyButton(Dict_qembed_findData("/pics/np1000/dict/dui_wordtest_d.png"),
                                Dict_qembed_findData("/pics/np1000/dict/dui_wordtest_d_sele.png"),
                                QString(0), m_frame, "d");
    connect(m_buttonD, SIGNAL(clicked()), this, SLOT(ButtonDClick()));
    m_layout = new QHBoxLayout(m_frame);
    m_layout->addSpacing(28);
    m_layout->addWidget(m_buttonA);
    m_layout->addWidget(m_buttonB);
    m_layout->addWidget(m_buttonC);
    m_layout->addWidget(m_buttonD);
    m_layout->addSpacing(28);
}

CBDisplayExam::~CBDisplayExam()
{
    if (m_view) {
        delete m_view;
        m_view = 0;
    }
    if (m_buttonA) {
        delete m_buttonA;
        m_buttonA = 0;
    }
    if (m_buttonB) {
        delete m_buttonB;
        m_buttonB = 0;
    }
    if (m_buttonC) {
        delete m_buttonC;
        m_buttonC = 0;
    }
    if (m_buttonD) {
        delete m_buttonD;
        m_buttonD = 0;
    }
    if (m_result) {
        delete m_result;
        m_result = 0;
    }
}

QImage CBDisplayExam::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    /* Vendor quirk: the device's directory, not QPEApplication::qpeDir(). */
    QString path = QString::fromLocal8Bit("/opt/QtPalmtop");
    bool first = isFirstAttrFlag();
    bool last = isLastAttrFlag();
    switch (b) {
    case 4:
        if (!last)
            path += QString((state & 1) && (state & 2) ? "/pics/np1000/dict/pgdn_clk.png"
                                                        : "/pics/np1000/dict/pgdn.png");
        else
            path += QString("/pics/np1000/dict/pgdn_gry.png");
        break;
    case 5:
        if (!first)
            path += QString((state & 1) && (state & 2) ? "/pics/np1000/dict/pgup_clk.png"
                                                        : "/pics/np1000/dict/pgup.png");
        else
            path += QString("/pics/np1000/dict/pgup_gry.png");
        break;
    case 6:
        if (m_hasAnalysis)
            path += QString((state & 1) && (state & 2) ? "/pics/np1000/dict/analyse_clk.png"
                                                        : "/pics/np1000/dict/analyse.png");
        else
            path += QString("/pics/np1000/dict/analyse_gry.png");
        break;
    }
    return QImage(path);
}

QString CBDisplayExam::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case 4:
        tip = tr("下一题");         /* next question */
        break;
    case 5:
        tip = tr("上一题");         /* previous question */
        break;
    case 6:
        tip = tr("试题分析");       /* analysis */
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void CBDisplayExam::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case 4:
        if (m_current < m_count - 1) {
            m_current++;
            DisplayContext();
        }
        break;
    case 5:
        if (m_current > 0) {
            m_current--;
            DisplayContext();
        }
        break;
    case 6:
        if (m_hasAnalysis)
            DisplayAnalyse(m_analysis);
        break;
    }
}

void CBDisplayExam::DisplayAnalyse(QString text)
{
    CBDisplayText *window = new CBDisplayText(text, this, "searchExamAnswer");
#ifdef NOAH_HOST_RESIZE
    noahShowPage(window);
#else
    window->showMaximized();
#endif
    window->exec(FALSE);
    delete window;
}

void CBDisplayExam::keyPressEvent(QKeyEvent *e)
{
    QKeyEvent *ev;
    switch (e->key()) {
    case Key_Escape:
        close();
        break;
    case Key_Left:
    case Key_F9:
        if (m_current > 0) {
            m_current--;
            DisplayContext();
        }
        break;
    case Key_Right:
    case Key_F10:
        if (m_current < m_count - 1) {
            m_current++;
            DisplayContext();
        }
        break;
    case Key_Prior:                        /* page the text */
        ev = new QKeyEvent(QEvent::KeyPress, Key_Prior, e->ascii(),
                           e->state());
        QApplication::postEvent(m_view, ev);
        break;
    case Key_Next:
        ev = new QKeyEvent(QEvent::KeyPress, Key_Next, e->ascii(),
                           e->state());
        QApplication::postEvent(m_view, ev);
        break;
    default:
        NMQWidget::keyPressEvent(e);
        break;
    }
}

/* Shows question m_current. */
void CBDisplayExam::DisplayContext()
{
    memset(m_buf, 0, sizeof(char *));   /* Vendor quirk: 4 bytes, not the array */
    CBGetDirAttrContentByIndex(g_CB_ptWord->attr[m_attr].addr[m_current], m_buf);
    QString text = QTextCodec::codecForName("gbk")->toUnicode(m_buf);
    parseString(text);
    repaintTitleBar();
}

/* Splits a question into m_answer and m_analysis; shows and returns the text. */
QString CBDisplayExam::parseString(QString s)
{
    QString result("");
    QString question("");
    QString unused("");
    QString text(s);
    text.replace(QRegExp(QString(QChar(0x0008))), "");
    s.find(QChar(0x0006));              /* Vendor quirk: result unused */
    text = text.replace(QRegExp(QString(QChar(0x0006))), "");
    text = text.replace(QRegExp(QString(QChar(0x0008))), "");
    int pos = text.find('\t');
    question = text.left(pos);
    result += "[";
    result += QTextCodec::codecForName("gbk")->toUnicode(g_CB_pttAttr->attr[m_attr].name);
    result += "]";
    result += "<br>";
    result += question.replace(QRegExp(QString(QChar(0x000d))), "<br>");
    m_view->setText(result);
    text = text.right(text.length() - pos - 1);
    m_answer = text.left(text.find('\t'));
    /* Vendor quirk: starts with the tab after the answer. */
    m_analysis = text.mid(1);
    if (m_analysis.length() > 1)
        m_hasAnalysis = TRUE;
    else
        m_hasAnalysis = FALSE;
    repaintTitleBar();
    return result;
}

void CBDisplayExam::ButtonAClick()
{
    JudgeAnswer("A");
}

void CBDisplayExam::ButtonBClick()
{
    JudgeAnswer("B");
}

void CBDisplayExam::ButtonCClick()
{
    JudgeAnswer("C");
}

void CBDisplayExam::ButtonDClick()
{
    JudgeAnswer("D");
}

/* The buttons change with the question. */
void CBDisplayExam::repaintTitleBar()
{
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void CBDisplayExam::JudgeAnswer(QString answer)
{
    if (m_answer.compare(answer) == 0) {
        m_result = new CBAnswerResult(0, 10, FALSE);
        m_result->exec(FALSE);
        delete m_result;
        m_result = 0;
    } else {
        m_result = new CBAnswerResult(1, 10, FALSE);
        m_result->exec(FALSE);
        delete m_result;
        m_result = 0;
    }
}

int CBDisplayExam::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

int CBDisplayExam::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    return b == 4 || b == 5 || b == 6;
}

bool CBDisplayExam::isLastAttrFlag() const
{
    return m_current == m_count - 1;
}

bool CBDisplayExam::isFirstAttrFlag() const
{
    return m_current == 0;
}
