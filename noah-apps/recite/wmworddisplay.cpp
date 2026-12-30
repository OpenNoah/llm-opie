/*
 * wmworddisplay.cpp: WMWordDisplay (see wmworddisplay.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qapplication.h>
#include <qevent.h>
#include <qimage.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpainter.h>
#include <qregexp.h>
#ifdef NOAH_HOST_PORT
#include <qstringlist.h>
#endif
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include <parserbase.h>
#include <parsefactory.h>
#include <metaengine.h>
#include <speakword.h>
#include "nmgui.h"
#include "wmworddisplay.h"
#include "wmglobal.h"

/* Draw the title bar again (its buttons depend on the word). */
#define REPAINT_TITLE() \
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE))

/* Up to grade 24 the sounds are found by the word, after that by their name. */
#define LAST_HEADWORD_GRADE 24

QImage WMWordDisplay::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    QString s;
    bool pressed = (state & QWSButton::MouseOver) && (state & QWSButton::Clicked);
    s += "/pics/np1000/dict/";
    if (pressed) {
        switch (button) {
        case WindowDecorationInterface::ExtraA:
            if (m_index == g_WM_ptGlobalVar->groupWords)
                s += "pgdn_gry.png";
            else
                s += "pgdn_clk.png";
            break;
        case WindowDecorationInterface::ExtraB:
            if (m_index == 1)
                s += "pgup_gry.png";
            else
                s += "pgup_clk.png";
            break;
        case WindowDecorationInterface::ExtraC:
            if (g_WM_ptGlobalVar->canSpeak)
                s += "truevoice_clk.png";
            else
                s += "truevoice_gry.png";
            break;
        }
    } else {
        switch (button) {
        case WindowDecorationInterface::ExtraA:
            if (m_index == g_WM_ptGlobalVar->groupWords)
                s += "pgdn_gry.png";
            else
                s += "pgdn.png";
            break;
        case WindowDecorationInterface::ExtraB:
            if (m_index == 1)
                s += "pgup_gry.png";
            else
                s += "pgup.png";
            break;
        case WindowDecorationInterface::ExtraC:
            if (g_WM_ptGlobalVar->canSpeak)
                s += "truevoice.png";
            else
                s += "truevoice_gry.png";
            break;
        }
    }
    return QImage(g_WM_ptGlobalVar->opieDir + s);
}

QString WMWordDisplay::GetButtonTip(WindowDecorationInterface::Button button)
{
    QString s = "";
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        s = QObject::tr("next word");
        break;
    case WindowDecorationInterface::ExtraB:
        s = QObject::tr("previous word");
        break;
    case WindowDecorationInterface::ExtraC:
        s = QObject::tr("sound");
        break;
    default:
        s = NMTitleButtonsInterface::GetButtonTip(button);
        break;
    }
    return s;
}

#ifdef NOAH_HOST_PORT
/* The word as it is typed: without tags, the dictionaries' marks for syllables and stress, and the spaces around it. */
static QString wmAnswer(ParserBase *parser, const char *word)
{
    const QString s = parser->StripHeadword(parser->ParseHeadword(word));
    QString r;
    for (uint i = 0; i < s.length(); i++) {
        switch (s[i].unicode()) {
        case '`':
        case '*':
        case 0x00b7:
        case 0x02c8:
        case 0x02cc:
        case 0x2022:
        case 0x2027:
        case 0x30fb:
            break;
        default:
            r += s[i];
        }
    }
    return r.stripWhiteSpace();
}

/* Whether typed is the answer, or one of them if commas divide it ("in case,just in case"). */
static bool wmIsAnswer(const QString &typed, const QString &answer)
{
    const QString s = typed.stripWhiteSpace();
    if (s.isEmpty())
        return FALSE;
    if (s == answer)
        return TRUE;
    QStringList l = QStringList::split(',', answer);
    for (QStringList::Iterator it = l.begin(); it != l.end(); ++it)
        if ((*it).stripWhiteSpace() == s)
            return TRUE;
    return FALSE;
}
#endif

/* Vendor bug: with grades 25 to 31 and the word book, what is typed in is compared with the name of the sound (m_sound),
   not with the word. In the np1501's FenJDict.bin these differ for 2,719 of the 34,484 words of grades 25 to 31: "heir"
   is only right as "air", "elastic" as "elastic 1", "accelerate" as "accelerate_081111".
   NOAH_HOST_PORT: with the word. */
bool WMWordDisplay::event(QEvent *e)
{
#ifndef __mips__
    if (m_entry == 0)               /* init() failed or closed */
        return NMQWidget::event(e);
#endif
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            WM_PRINT("Key_Escape!\n");
            close();
            break;
        case Key_Left:
        case Key_F9:
            WM_PRINT("Key_PageUp!\n");
            procPrevWord();
            break;
        case Key_Right:
        case Key_F10:
            WM_PRINT("Key_PageDown!\n");
            procNextWord();
            break;
        case Key_Return:
        case Key_Enter:
            WM_PRINT("Key_Enter!\n");
            if (g_WM_ptGlobalVar->setting->method == WM_WORD) {
#ifdef NOAH_HOST_PORT
                if (wmIsAnswer(m_edit->text(), m_answer)) {
#else
                if (m_edit->text() == m_sound) {
#endif
                    m_timer->start(2000, TRUE);
                    QMessageBox box(this);
                    box.setCaption(tr("结果"));
                    box.setText(tr("输入单词正确,准备下一个"));
                    QTimer::singleShot(1500, &box, SLOT(accept()));
                    box.exec();
                } else {
                    QMessageBox box(this);
                    box.setCaption(tr("结果"));
                    box.setText(tr("输入单词错误,请重新输入"));
                    QTimer::singleShot(1500, &box, SLOT(accept()));
                    box.exec();
                }
            } else if (g_WM_ptGlobalVar->setting->method == WM_EXPLAIN) {
                if (m_shown) {
                    procNextWord();
                    m_shown = FALSE;
                } else {
                    display(WM_SCAN);
                    m_shown = TRUE;
                }
            } else {
                procNextWord();
            }
            break;
        case Key_F5:
            WM_PRINT("Key_F31!\n");
            procSound();
            break;
        }
        REPAINT_TITLE();
    } else if (e->type() == QEvent::WindowDeactivate) {
        if (g_WM_ptGlobalVar->setting->method != WM_WORD && g_WM_ptGlobalVar->setting->speed != 0)
            m_timer->stop();
    } else if (e->type() == QEvent::WindowActivate) {
        if (g_WM_ptGlobalVar->setting->method != WM_WORD && g_WM_ptGlobalVar->setting->speed != 0)
            m_timer->start(300);
    }
    return NMQWidget::event(e);
}

WMWordDisplay::WMWordDisplay(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
#ifndef __mips__
    /* Not set by the vendor before initWindow() or if init() fails. */
    m_entry = 0;
    m_index = 0;
    m_shown = FALSE;
    m_word = 0;
    m_view = 0;
    m_edit = 0;
    m_timer = 0;
    m_soundTimer = 0;
#endif
#ifdef NOAH_HOST_PORT
    m_learnt = FALSE;
#endif
    setCaption(QObject::tr("Recite"));
    setName("recite-wmworddisplay");
    setFixedSize(320, 216);
    setBackgroundColor(QColor(white));
    initWindow();
    qt_vendor_reserved = TRUE;
    SetCustomButtons(3);
    clearWFlags(WStyle_Minimize);
}

void WMWordDisplay::initWindow()
{
    if (init() == 0) {
        close();
        return;
    }
    m_shown = FALSE;
    m_index = 1;
    getWord(g_WM_ptGlobalVar->setting->grade, g_WM_ptGlobalVar->setting->group, m_index, m_entry);
    m_view = new NMQTextView(this);
    m_view->setTextFormat(RichText);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setFrameStyle(QFrame::NoFrame);
    if (g_WM_ptGlobalVar->setting->method == WM_WORD) {
        m_view->setGeometry(0, 24, 320, 192);
        m_edit = new QLineEdit(this);
        m_edit->setGeometry(3, 0, 315, 24);
        m_edit->setAlignment(AlignLeft | AlignVCenter);
        m_edit->setFrame(FALSE);
        m_edit->setDefInputMethods(19, 1);
        QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
        setFocusProxy(m_edit);
    } else {
        m_view->setGeometry(0, 0, 320, 216);
    }
    if (g_WM_ptGlobalVar->setting->method == WM_WORD) {
        m_timer = new QTimer(this);
        connect(m_timer, SIGNAL(timeout()), this, SLOT(procTimeout()));
    } else if (g_WM_ptGlobalVar->setting->speed != 0) {
        m_timer = new QTimer(this);
        m_tick = 0;
        m_ticks = g_WM_ptGlobalVar->setting->speed * 3;
        m_timer->start(300);
        connect(m_timer, SIGNAL(timeout()), this, SLOT(procTimeout()));
    }
    m_soundTimer = new QTimer(this);
    connect(m_soundTimer, SIGNAL(timeout()), this, SLOT(procSound()));
    m_soundTimer->start(500, TRUE);
    display(g_WM_ptGlobalVar->setting->method);
}

void WMWordDisplay::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        procNextWord();
        break;
    case WindowDecorationInterface::ExtraB:
        procPrevWord();
        break;
    case WindowDecorationInterface::ExtraC:
        procSound();
        break;
    }
}

/* The time does not run while a word is read aloud. */
void WMWordDisplay::procTimeout()
{
    if (g_WM_ptGlobalVar->setting->method != WM_WORD) {
        if (SpeakwordIsPlaying())
            m_tick = 0;
        else
            m_tick++;
        if (m_tick != m_ticks)
            return;
        m_tick = 0;
    }
    procNextWord();
}

/* With the last word the group is written into the history. */
void WMWordDisplay::procNextWord()
{
#ifndef __mips__
    if (m_entry == 0)               /* closed; the vendor writes through the null pointer */
        return;
#endif
    if (m_index < g_WM_ptGlobalVar->groupWords) {
        m_soundTimer->stop();
        m_index++;
        if (g_WM_ptGlobalVar->setting->method == WM_WORD)
            m_edit->clear();
        if (m_index == g_WM_ptGlobalVar->groupWords && g_WM_ptGlobalVar->mode != WM_WORDLIB) {
            WMTeam team;
            team.grade = g_WM_ptGlobalVar->setting->grade;
            team.group = g_WM_ptGlobalVar->setting->group;
#ifdef NOAH_HOST_PORT
            /* Once for a window, not each time the last word is shown. The group is no longer due: the vendor
               leaves it on the review list until the user deletes it, which also forgets how often it was studied. */
            if (!m_learnt) {
                m_learnt = TRUE;
                WMModifySleightHistory(&team);
                removeReview(&team);
            }
#else
            WMModifySleightHistory(&team);
#endif
        }
        m_shown = FALSE;
        getWord(g_WM_ptGlobalVar->setting->grade, g_WM_ptGlobalVar->setting->group, m_index, m_entry);
        display(g_WM_ptGlobalVar->setting->method);
        m_soundTimer->start(500, TRUE);
    }
}

void WMWordDisplay::procPrevWord()
{
#ifndef __mips__
    if (m_entry == 0)               /* closed; the vendor writes through the null pointer */
        return;
#endif
    if (m_index > 1) {
        m_soundTimer->stop();
        m_index--;
        if (g_WM_ptGlobalVar->setting->method == WM_WORD)
            m_edit->clear();
        m_shown = FALSE;
        getWord(g_WM_ptGlobalVar->setting->grade, g_WM_ptGlobalVar->setting->group, m_index, m_entry);
        display(g_WM_ptGlobalVar->setting->method);
        m_soundTimer->start(500, TRUE);
    }
}

/* Shows m_entry (or the entry of m_word) and finds its sound. The parsers are not deleted (vendor). */
void WMWordDisplay::display(unsigned short method)
{
    QString s;
    ParserBase *parser;

    if (g_WM_ptGlobalVar->mode != WM_WORDLIB) {
        QString phoneticLine;
        QString phonetic;
        QString headword;
        QString text;
        char color[7] = "000000";
        if (g_WM_ptGlobalVar->setting->grade <= LAST_HEADWORD_GRADE)
            parser = ParseFactory::Produce(DICT_NEC);
        else
            parser = ParseFactory::Produce(DICT_GRADE);
        sprintf(color, "%06x", 0xff7319);
        headword = QString("<font color=\"#%1\"><b>%2</b></font><br>").arg(color).arg(parser->ParseHeadword(m_entry->word));
        phonetic = ParserBase::ParsePhonetic(m_entry->phonetic);
        phonetic = phonetic.replace(QRegExp(QChar(0x0003)), "");
        phonetic = phonetic.replace(QRegExp(QChar(0xe6ca)), "");
        phonetic = phonetic.replace(QRegExp(QChar(0xe6cc)), "");
        if (!phonetic.isNull() && !phonetic.isEmpty()) {
            sprintf(color, "%06x", 0xde4200);
            phoneticLine = QString("<font color=\"#%1\">[%2]</font><br>").arg(color).arg(phonetic);
        }
        text = parser->ParseDefinition(m_entry->text);
        switch (method) {
        case WM_SCAN:
            s = QString(headword).append(phoneticLine).append(text);
            break;
        case WM_WORD:
            s = QString(phoneticLine).append(text);
            break;
        case WM_EXPLAIN:
            s = QString(headword).append(phoneticLine);
            break;
        }
    } else {
        parser = ParseFactory::Produce((E_NM_DICTNAME)m_word->wDict);
#ifndef __mips__
        if (parser == 0) {          /* a dictionary without a parser; the vendor calls through the null pointer */
            g_WM_ptGlobalVar->canSpeak = FALSE;
            m_view->setText("");
#ifdef NOAH_HOST_PORT
            m_answer = "";
#endif
            return;
        }
#endif
        void *entry = Meta_GetEntryByIndex(m_word->wDict, 0, m_word->dwIndex);
        if (method == WM_WORD)
            parser->m_parts = 6;
        else if (method == WM_EXPLAIN)
            parser->m_parts = 5;
        s = parser->Parse(entry);
        Meta_FreeEntry(m_word->wDict, entry);
    }
    /* Take the pictures out. */
    while (1) {
        int start = s.find(QRegExp("<img *src="));
        if (start < 0)
            break;
        printf("imgstart is %d\n", start);
        int end = s.find(QRegExp(">"), start);
        if (end <= start)
            break;
        s.replace(start, end - start + 1, "");
    }
    m_view->setText(s);
#ifdef NOAH_HOST_PORT
    m_answer = wmAnswer(parser, m_entry->word);
#endif
    if (g_WM_ptGlobalVar->mode == WM_WORDLIB) {
        if (m_word->wDict == DICT_NEWSTANDARD || m_word->wDict == DICT_LMDD || m_word->wDict == DICT_NEC
            || m_word->wDict == DICT_CARTON || m_word->wDict == DICT_EEDIC) {
            m_sound = QString(m_entry->mp3);
            g_WM_ptGlobalVar->canSpeak = SpeakwordExistsByMp3Name(m_sound.ascii());
        } else {
            g_WM_ptGlobalVar->canSpeak = FALSE;
        }
    } else if (g_WM_ptGlobalVar->setting->grade <= LAST_HEADWORD_GRADE) {
        QString word;
        word = parser->ParseHeadword(m_entry->word);
        m_sound = parser->StripHeadword(word);
        g_WM_ptGlobalVar->canSpeak = SpeakwordExistsByHeadword(m_sound.ascii());
    } else {
        m_sound = QString(m_entry->mp3);
        g_WM_ptGlobalVar->canSpeak = SpeakwordExistsByMp3Name(m_sound.ascii());
    }
}

WMWordDisplay::~WMWordDisplay()
{
}

/* Reads word index (from 1 on) of the group. The engine counts the words of grades 1 to 24 from 1 on (fjxx.c), those of
   grades 25 to 31 from 0 on (grade.c). */
void WMWordDisplay::getWord(unsigned char grade, unsigned short group, int index, T_ZNBDC_Entry *entry)
{
    memset(entry, 0, sizeof(*entry));
    if (g_WM_ptGlobalVar->mode == WM_WORDLIB) {
        memset(m_word, 0, sizeof(*m_word));
        WBGetWordByIndex(WB_DICT_ENGLISH, (group - 1) * WM_GROUPWORDS + index, m_word);
        if (m_word->wDict == DICT_NEWSTANDARD || m_word->wDict == DICT_LMDD || m_word->wDict == DICT_NEC
            || m_word->wDict == DICT_CARTON || m_word->wDict == DICT_EEDIC) {
            char *data = (char *)Meta_GetEntryByIndex(m_word->wDict, 0, m_word->dwIndex);
            if (data != 0) {
                /* The name of the sound in the entry */
                switch (m_word->wDict) {
                case DICT_LMDD:
                    strcpy(m_entry->mp3, data + 0x80);
                    break;
                case DICT_NEC:
                    strcpy(m_entry->mp3, data + 0xed1);
                    break;
                case DICT_NEWSTANDARD:
                    strcpy(m_entry->mp3, data + 0xff);
                    break;
                case DICT_EEDIC:
                    strcpy(m_entry->mp3, data + 0x900);
                    break;
                case DICT_CARTON:
                    strcpy(m_entry->mp3, data + 0x64);
                    break;
                }
                Meta_FreeEntry(m_word->wDict, data);
            }
        }
        Meta_GetHeadwordByIndex(m_word->wDict, 0, m_word->dwIndex, sizeof(entry->word), entry->word);
    } else {
        WMTeam team;
        team.grade = grade;
        team.group = group;
        if (grade > LAST_HEADWORD_GRADE)
            GetEntryByGradTeamIndex(&team, index - 1, entry);
        else
            GetEntryByGradTeamIndex(&team, index, entry);
    }
    REPAINT_TITLE();
}

/* With WM_WORD the speed is 0 and m_timer is not stopped (vendor): closed in the last half second after a right word, it
   runs out later and procNextWord() uses the freed m_entry, which is 0 by then. */
void WMWordDisplay::closeEvent(QCloseEvent *e)
{
    if (g_WM_ptGlobalVar->setting->speed != 0)
#ifndef __mips__
        if (m_timer != 0)
#endif
        m_timer->stop();
#ifdef NOAH_HOST_PORT
    if (m_timer != 0)
        m_timer->stop();
    if (m_soundTimer != 0)
        m_soundTimer->stop();
    if (SpeakwordIsPlaying())
        SpeakwordStop();
#endif
    free(m_entry);
    m_entry = 0;
    free(m_word);
    m_word = 0;
    NMQWidget::closeEvent(e);
}

int WMWordDisplay::init()
{
    m_entry = (T_ZNBDC_Entry *)malloc(sizeof(T_ZNBDC_Entry));
    if (m_entry == 0)
        return 0;
    m_word = (tagWord *)malloc(sizeof(tagWord));
    if (m_word == 0) {
        free(m_entry);
        m_entry = 0;
        return 0;
    }
    return 1;
}

void WMWordDisplay::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
    p.end();
}

void WMWordDisplay::procSound()
{
    if (SpeakwordIsPlaying())
        SpeakwordStop();
    if (g_WM_ptGlobalVar->mode == WM_WORDLIB || g_WM_ptGlobalVar->setting->grade > LAST_HEADWORD_GRADE) {
        if (g_WM_ptGlobalVar->canSpeak)
            SpeakwordByMp3Name(m_sound.ascii());
    } else {
        if (g_WM_ptGlobalVar->canSpeak)
            SpeakwordByHeadword(m_sound.ascii());
    }
}

/* Not used (vendor); the name is ours. */
void WM_Dump(int len, const unsigned char *data)
{
    int offset = 0;
    while (len != 0) {
        int n;
        printf("%04X : ", offset);
        if (len >= 16) {
            n = 16;
            len -= 16;
        } else {
            n = len;
            len = 0;
        }
        for (int i = 0; i < n; i++)
            printf("%02X ", data[i]);
        printf(": ");
        for (int i = 0; i < n; i++)
            printf("%c", isprint(data[i]) ? data[i] : '.');
        printf("\n");
        offset += n;
        data += 16;
    }
}

int WMWordDisplay::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}
