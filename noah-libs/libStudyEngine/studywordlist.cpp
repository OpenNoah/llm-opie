/*
 * studywordlist.cpp: StudyListBox and StudyWordList, the window with the
 * attributes of an entry of the 诺亚词霸 dictionary (see studywordlist.h).
 * Reconstructed from the vendor library (NP1501, g++ 4.1.2).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qapplication.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qmap.h>
#include <qpushbutton.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qtextview.h>
#define DICTDATAPARSER_COLORPINYIN
#include "dictdataparser.h"
#include "studywordlist.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif
#include "studylistbox.h"
#include "studydata.h"
#include "studydisplay.h"
#include "studydisplayexam.h"

CBEntry *g_CB_ptWord;
CBAttrNames *g_CB_pttAttr;
StudyGlobalVar *g_Study_ptGlobalVar;

/* Row in the list box -> attribute index (the entry need not have all). */
static QMap<int, int> s_attrs;

StudyListBox::StudyListBox(QWidget *parent, const char *name)
    : QListBox(parent, name)
{
}

StudyListBox::~StudyListBox()
{
}

void StudyListBox::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Up:
    case Key_Down:
        e->ignore();
        break;
    case Key_Enter:
        e->ignore();
        break;
    default:
        QListBox::keyPressEvent(e);
        break;
    }
}

StudyWordList::StudyWordList(QString word, unsigned int index, QWidget *parent,
                             const char *name, WFlags f, bool)
    : NMQWidget(parent, name, f), m_title(""), m_count(0)
{
    /* Vendor quirk: never freed. */
    g_Study_ptGlobalVar = new StudyGlobalVar;
    g_Study_ptGlobalVar->index = 0;
    g_Study_ptGlobalVar->word = word;
    char head[5] = { 0 };
    strncpy(head, g_Study_ptGlobalVar->word.ascii(), 4);
    int c = (unsigned char)head[0];
    if (c < 0x80)
        g_Study_ptGlobalVar->english = TRUE;
    else
        g_Study_ptGlobalVar->english = FALSE;
    g_Study_ptGlobalVar->index = index;
    setCaption(QObject::tr("entend study"));    /* Vendor bug: for "extend study" */
#ifdef NOAH_HOST_RESIZE
    setFixedSize(320, 214);     /* what shows of it */
#else
    setFixedSize(320, 240);
#endif
    SetCustomButtons(2);
    m_current = 0;
    m_downEvent = new QKeyEvent(QEvent::KeyPress, Key_Down, 0, 0);
    m_upEvent = new QKeyEvent(QEvent::KeyPress, Key_Up, 0, 0);
    g_CB_ptWord = (CBEntry *)malloc(sizeof(CBEntry));
    memset(g_CB_ptWord, 0, sizeof(CBEntry));
    g_CB_pttAttr = (CBAttrNames *)malloc(sizeof(CBAttrNames));
    memset(g_CB_pttAttr, 0, sizeof(CBAttrNames));
    m_label = new QLabel(this);
    m_label->setGeometry(-2, -2, 324, 26);
    char color[7] = "000000";
    sprintf(color, "%06x", 0xde4200);
    m_title = QString("<font color=\"#%1\">%2</font>").arg(QString(color))
                  .arg(g_Study_ptGlobalVar->word);
    m_label->setAlignment(AlignLeft | AlignVCenter);
    m_label->setFont(QFont("noah", 16, QFont::Bold));
    /* Vendor bug: latin1() of the title: a Chinese word is not shown. */
#ifdef NOAH_HOST_PORT
    m_label->setText(noahFromGbk(m_title));
#else
    m_label->setText(tr(m_title.latin1()));
#endif
    m_label->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    m_label->setLineWidth(2);
    m_list = new StudyListBox(this);
    m_list->setGeometry(0, 24, 145, 188);
    m_list->setVScrollBarMode(QScrollView::AlwaysOn);
    m_list->setHScrollBarMode(QScrollView::AlwaysOff);
    m_list->setFrameStyle(QFrame::NoFrame);
    connect(m_list, SIGNAL(clicked(QListBoxItem *)), this, SLOT(procPressed(QListBoxItem *)));
    m_view = new QTextView(this);
    m_view->setGeometry(160, 24, 160, 188);
    m_view->setTextFormat(RichText);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setVScrollBarMode(QScrollView::AlwaysOff);
    m_view->setFrameStyle(QFrame::NoFrame);
    m_view->setDisabled(TRUE);
    getDataAndDsp(g_Study_ptGlobalVar->word);
#ifdef NOAH_HOST_RESIZE
    NoahPage *page = new NoahPage(this);
    page->add(m_label, -2, -2, NoahPage::End + 2, 24);
    page->add(m_list, 0, 24, NoahPage::Mid - 15, NoahPage::End - 2);
    page->add(m_view, NoahPage::Mid, 24, NoahPage::End, NoahPage::End - 2);
#endif
    qt_vendor_reserved = TRUE;
    m_list->setFocus();
    show();
}

/* Vendor bug: the two tips are swapped (4 is the next attribute). */
QString StudyWordList::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case 4:
        tip = QObject::tr("\xc9\xcf\xd2\xbb\xca\xf4\xd0\xd4");    /* 上一属性 (previous attribute) */
        break;
    case 5:
        tip = QObject::tr("\xcf\xc2\xd2\xbb\xca\xf4\xd0\xd4");    /* 下一属性 (next attribute) */
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

StudyWordList::~StudyWordList()
{
    free(g_CB_ptWord);
    g_CB_ptWord = 0;
    free(g_CB_pttAttr);
    g_CB_pttAttr = 0;
}

QImage StudyWordList::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    /* Vendor quirk: the device's directory, not QPEApplication::qpeDir(). */
    QString path = QString::fromLocal8Bit("/opt/QtPalmtop");
    bool first = isFisrtAttrFlag();
    bool last = isLastAttrFlag();
    if (b == 4) {
        if (!last)
            path += QString((state & 1) && (state & 2) ? "/pics/np1000/dict/pgdn_clk.png"
                                                        : "/pics/np1000/dict/pgdn.png");
        else
            path += QString("/pics/np1000/dict/pgdn_gry.png");
    } else if (b == 5) {
        if (!first)
            path += QString((state & 1) && (state & 2) ? "/pics/np1000/dict/pgup_clk.png"
                                                        : "/pics/np1000/dict/pgup.png");
        else
            path += QString("/pics/np1000/dict/pgup_gry.png");
    }
    return QImage(path);
}

/* word is not used: the entry was found before. */
void StudyWordList::getDataAndDsp(const QString &)
{
    CBGetAttrNameByIndex(g_CB_pttAttr->attr);
    CBGetWordContentByIndex(g_Study_ptGlobalVar->index, g_CB_ptWord);
    displayWordList();
    m_list->setCurrentItem(m_current);
    displayWordContent(m_current);
}

/* Vendor quirk: only the first 16 of the 64 attributes. */
void StudyWordList::displayWordList()
{
    s_attrs.clear();
    m_list->clear();
    m_count = 0;
    m_current = 0;
    for (int i = 0; i < 16; i++) {
        if (g_CB_ptWord->hasAttr[i] == 1) {
            m_list->insertItem(QTextCodec::codecForName("gbk")->toUnicode(g_CB_pttAttr->attr[i].name));
            s_attrs[m_count] = i;
            m_count++;
        }
    }
}

/* The first text of the attribute in this row. */
void StudyWordList::displayWordContent(unsigned int index)
{
    /* Not used. A stand-in: it generates no code, but it shifts gcc 4.1's
       SSA names, which decide the operand order of five comparisons in the
       inlined QMap code. What the vendor had here can't be known. */
    int x = rect().center().x(), y = rect().center().y();
    m_content = QString::null;
    int attr = s_attrs[index];
    char text[CB_TEXT_SIZE];
    memset(text, 0, sizeof(char *));    /* Vendor quirk: 4 bytes, not the array */
    CBGetDirAttrContentByIndex(g_CB_ptWord->attr[attr].addr[0], text);
    if (g_CB_pttAttr->attr[attr].kind == CB_KIND_TEXT) {
        QString s = QTextCodec::codecForName("gbk")->toUnicode(text);
        s.replace(QRegExp(QString(QChar(0x000d))), "<br>");
        s.replace(QRegExp(QString(QChar(0x0008))), "");
        if (g_Study_ptGlobalVar->english)
            m_content += ParserBase::ParseInlinePhonetic(s, QChar(0x0003), FALSE);
        else
            m_content += ParserBase::ParseInlineColorPinyin(s, QChar(0x0007));
        m_view->setText(m_content);
    }
    if (g_CB_pttAttr->attr[attr].kind == CB_KIND_EXAM) {
        m_content = QTextCodec::codecForName("gbk")->toUnicode(text);
        m_content.replace(QRegExp(QString(QChar(0x0006))), "");
        m_content.replace(QRegExp(QString(QChar(0x000d))), "<br>");
        m_content.replace(QRegExp(QString(QChar(0x0008))), "");
        m_view->setText(parseExamString(m_content));
    }
}

/* The question: the text up to the first tab. */
QString StudyWordList::parseExamString(QString s)
{
    QString result("");
    QString question("");
    QString text(s);
    question = text.left(text.find('\t'));
    result = question.replace(QRegExp(QString(QChar(0x000d))), "<br>");
    return result;
}

/* The part between two marks as phonetic, in colour. Not used.
   Not identical: the vendor has one more register move. */
QString StudyWordList::parseString(const QString s, const QChar mark)
{
    QString result;
    QString text(s);
    int pos = text.find(mark);
    if (pos == -1) {
        result = s;
    } else {
        if (pos != 0)
            result += text.left(pos);
        text = text.mid(pos + 1);
        char color[7] = "000000";
        sprintf(color, "%06x", 0xde4200);
        result += QString("<font color=\"#%1\">%2</font>").arg(QString(color))
                      .arg(ParserBase::ParseInlinePhonetic(text, mark, FALSE));
        result += text.mid(text.find(mark) + 1);
    }
    return result;
}

void StudyWordList::CurrentIndexChanged()
{
    m_list->setCurrentItem(m_current);
    displayWordContent(m_current);
    /* repaint the title bar (the buttons change) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

void StudyWordList::procSelectionChanged()
{
    m_list->setCurrentItem(m_current);
    displayWordContent(m_current);
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

/* Opens the window for the attribute in this row. */
void StudyWordList::procSelected(int index)
{
    displayWordContent(index);
    int attr = s_attrs[index];
    if (g_CB_pttAttr->attr[attr].kind == CB_KIND_TEXT) {
        StudyDisplay *display = new StudyDisplay(m_content, attr, this, "searchDisplayWnd",
                                                 WType_TopLevel | WStyle_Dialog);
#ifdef NOAH_HOST_RESIZE
        noahShowPage(display);
#else
        display->showMaximized();
#endif
    } else if (g_CB_pttAttr->attr[attr].kind == CB_KIND_EXAM) {
        StudyDisplayExam *exam = new StudyDisplayExam(m_content, attr, this,
                                                      "searchDisplayExamWnd",
                                                      WType_TopLevel | WStyle_Dialog);
#ifdef NOAH_HOST_RESIZE
        noahShowPage(exam);
#else
        exam->showMaximized();
#endif
    }
}

void StudyWordList::prevWord()
{
    if (m_current != 0) {
        m_current--;
        procSelectionChanged();
    }
}

void StudyWordList::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        close();
        break;
    case Key_Up:
        prevWord();
        break;
    case Key_Down:
        nextWord();
        break;
    case Key_Enter:
        m_current = m_list->currentItem();
        procSelected(m_current);
        break;
    default:
        NMQWidget::keyPressEvent(e);
        break;
    }
}

void StudyWordList::procPressed(QListBoxItem *item)
{
    if (item) {
        m_current = m_list->index(item);
        m_list->setCurrentItem(m_current);
        procSelected(m_current);
    } else {
        m_current = m_list->currentItem();
        displayWordContent(m_current);
        QApplication::postEvent(topData()->qwsManager,
                                new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
    }
}

bool StudyWordList::isFisrtAttrFlag() const
{
    return m_current == 0;
}

void StudyWordList::nextWord()
{
    if (m_current < m_count - 1) {
        m_current++;
        procSelectionChanged();
    }
}

bool StudyWordList::isLastAttrFlag() const
{
    return m_current == m_count - 1;
}

void StudyWordList::ButtonClicked(WindowDecorationInterface::Button b)
{
    bool first = isFisrtAttrFlag();
    bool last = isLastAttrFlag();
    switch (b) {
    case 4:
        if (!last)
            nextWord();
        break;
    case 5:
        if (!first)
            prevWord();
        break;
    }
}
