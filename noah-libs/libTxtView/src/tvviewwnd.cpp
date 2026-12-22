// TVViewWnd (see tvviewwnd.h): vendor object 3.

#include "tvviewwnd.h"
#include "tvskinbutton.h"
#include "tvoptionwnd.h"
#include "tvinputwnd.h"
#include "tvmsgwnd.h"
#include "tvconfig.h"
#include "tvpublic.h"
#include "../../libTTS/dictmmap.h"
#include "../../libCaptureWord/captureword.h"
#include "../../libDictQueryClient/dictquery.h"
#include <qpe/config.h>
#include <qapplication.h>
#include <qtextcodec.h>
#include <qscrollbar.h>
#include <qlabel.h>
#include <qpainter.h>
#include <qpopupmenu.h>
#include <qdatetime.h>
#include <qdir.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/time.h>

bool pthread_state;
TTSParam m_playMode;
pthread_mutex_t access_thread_mutex;

// The page number in the bottom bar ("<page>/<pages>"; translated).
static QString TV_PAGE_FORMAT = "%1/%1";
// The TTS engine's resource file.
static QString TV_TTS_RESOURCE = QString(getenv("OPIEDIR")) + "/data/tts/Resource.dat";

// The options file (each user has its own copy in .rodata, as in the vendor).
static const char TV_OPTION_FILE[] = "/Settings/txtview/option.conf";

// The reading thread (procTTSClicked starts it).
static void *ttsThread(void *arg);

// Whether c is a Latin-1 letter or digit (part of a word).
static inline bool tvIsWordChar(QChar c)
{
    return c.latin1() && !ispunct(c.latin1()) && !iscntrl(c.latin1()) && !isspace(c.latin1());
}

void TVViewWnd::init()
{
    m_lines.clear();
    m_curLine = 0;
    m_lastLine = 0;
    m_selStart = -1;
    m_selEnd = -1;
}

void TVViewWnd::drawScreen()
{
    if (!m_ready)
        return;
    QFontMetrics fm(m_painter->font());
    uint count = m_lines.size();
    uint last = m_curLine + m_pageLines;
    if (count - m_curLine <= (uint)m_pageLines)
        last = count;
    m_lastLine = last - 1;

    // Keyword matches on the screen (and around it): pairs of first and last index.
    std::vector<unsigned long> keyMarks;
    if (m_maxKeyLen != 0) {
        int s = m_lines.at(m_curLine) - m_maxKeyLen;
        uint e;
        if (m_lastLine == count - 1)
            e = m_text.length() - 1;
        else
            e = m_maxKeyLen + m_lines.at(m_lastLine + 1);
        if (e > m_text.length() - 1)
            e = m_text.length() - 1;
        if (s < 0)
            s = 0;
        QString str = m_text.mid(s, e - s + 1);
        for (QStringList::Iterator it = m_keywords.begin(); it != m_keywords.end(); ++it) {
            int pos = -1;
            while ((pos = str.find(*it, pos + 1, FALSE)) != -1) {
                // A Latin-1 keyword only as a whole word.
                if ((*it)[0].latin1() && pos > 0 && pos + (*it).length() < str.length()
                    && (tvIsWordChar(str[pos - 1]) || tvIsWordChar(str[pos + (*it).length()])))
                    continue;
                keyMarks.push_back(s + pos);
                keyMarks.push_back(s + pos + (*it).length() - 1);
            }
        }
    }

    // Matches of the last "Find" text, the same way.
    std::vector<unsigned long> findMarks;
    if (m_findText.length() != 0) {
        int s = m_lines.at(m_curLine) - m_findText.length();
        uint e;
        if (m_lastLine == count - 1)
            e = m_text.length() - 1;
        else
            e = m_findText.length() + m_lines.at(m_lastLine + 1);
        if (e > m_text.length() - 1)
            e = m_text.length() - 1;
        if (s < 0)
            s = 0;
        QString str = m_text.mid(s, e - s + 1);
        int pos = -1;
        while ((pos = str.find(m_findText, pos + 1, FALSE)) != -1) {
            if (m_findText[0].latin1() && pos > 0 && pos + m_findText.length() < str.length()
                && (tvIsWordChar(str[pos - 1]) || tvIsWordChar(str[pos + m_findText.length()])))
                continue;
            findMarks.push_back(s + pos);
            findMarks.push_back(s + pos + m_findText.length() - 1);
        }
    }

    // The lines, a character at a time: selection, "Find" matches, keywords, text.
    int row = 0;
    for (uint line = m_curLine; line < m_lines.size(); line++, row++) {
        if (row * (fm.height() + 1) + fm.height() > m_textHeight)
            break;
        uint from = m_lines.at(line);
        uint to;
        if (line == m_lines.size() - 1)
            to = m_text.length();
        else
            to = m_lines.at(line + 1);
        int y = fm.height() + row * (fm.height() + 1);
        int x = 2;
        for (uint i = from; (int)i < (int)to; i++) {
            if ((int)i < m_selStart || m_selEnd < (int)i) {
                bool isKey = FALSE;
                for (uint k = 0; k < keyMarks.size() / 2; k++)
                    if (keyMarks.at(2 * k) <= i && i <= keyMarks.at(2 * k + 1)) {
                        isKey = TRUE;
                        break;
                    }
                bool isFind = FALSE;
                for (uint k = 0; k < findMarks.size() / 2; k++)
                    if (findMarks.at(2 * k) <= i && i <= findMarks.at(2 * k + 1)) {
                        isFind = TRUE;
                        break;
                    }
                if (isFind)
                    m_painter->setPen(QColor(0x0000ff));
                else if (isKey)
                    m_painter->setPen(QColor(0xff0000));
                else
                    m_painter->setPen(QColor((QRgb)m_fontColor));
            } else
                m_painter->setPen(QColor(0xb848ff));
            m_painter->drawText(x, y, QString(m_text[i]), -1);
            x += fm.width(m_text[i]);
        }
    }
}

void print_debug_run_time(const char *tag)
{
    if (tag)
        printf("%s:", tag);
    else
        printf("now time is:");
    QDate date = QDate::currentDate();
    QTime time = QTime::currentTime();
    printf("%04d-%02d-%02d %02d:%02d:%02d:%03d\n", date.year(), date.month(), date.day(),
           time.hour(), time.minute(), time.second(), time.msec());
}

// Adds the first line of the screen to the bookmark list (gs_BookmarkInfo; group: the
// item id, or "DefaultGroup"), keyed by its index; the oldest of more than 9 goes.
void TVViewWnd::procBookmarkClicked()
{
    if (gs_BookmarkInfo[0] == '\0')
        return;
    TVConfig cfg(QString("%1").arg(QString(gs_BookmarkInfo)));
    if (gs_BookmarkInfo[256] != '\0')
        cfg.setGroup(QString("%1").arg(QString(gs_BookmarkInfo + 256)));
    else
        cfg.setGroup(QString("DefaultGroup"));
    QStringList keys = cfg.readGroupKeys(QString::null);
    if (keys.count() > 9) {
        printf("%d\n", keys.count());
        cfg.removeEntry(keys.first());
        cfg.write(QString::null);
    }
    QString text;
    if (m_curLine != m_lines.size() - 1)
        text = m_text.mid(m_lines.at(m_curLine), m_lines.at(m_curLine + 1) - m_lines.at(m_curLine));
    else
        text = m_text.mid(m_lines.at(m_curLine), m_text.length() - m_lines.at(m_curLine));
    if (text.stripWhiteSpace() != "" && text != QString::null) {
        cfg.writeEntry(QString("%1").arg(m_lines.at(m_curLine), 6), text.stripWhiteSpace());
        cfg.write(QString::null);
        TVMsgWnd::showWindow(tr("Add bookmark \n successfully!"), 2000, this);
    } else
        TVMsgWnd::showWindow(tr("can not add bookmark \n on whitespace"), 2000, this);
    sync();
}

QString TVViewWnd::dataBetween2Point(QPoint &p1, QPoint &p2)
{
    long start = -1;
    long end = -1;
    if (indexBetween2Point(p1, p2, &start, &end, FALSE) == 0)
        return m_text.mid(start, end - start + 1);
    return QString::null;
}

long tv_get_now_time()
{
    struct timeval tv;
    tv.tv_sec = 0;
    tv.tv_usec = 0;
    if (gettimeofday(&tv, 0) != 0)
        return 0;
    return (tv.tv_sec * 1000000 + tv.tv_usec) / 1000;
}

int TVViewWnd::indexBetween2Point(QPoint &p1, QPoint &p2, long *start, long *end, bool word)
{
    if (!start || !end)
        return -1;
    *start = -1;
    *end = -1;
    int lh = lineHeight();
    // Screen rows (from 1) of the points; a is the first point in reading order.
    int h = lh + 1;
    int row1 = (p1.y() + h) / h;
    int row2 = (p2.y() + h) / h;
    int ax, ay, bx, by;
    uint arow, brow;
    if (row1 < row2) {
        ax = p1.x(); ay = p1.y(); arow = row1;
        bx = p2.x(); by = p2.y(); brow = row2;
    } else if (row1 == row2) {
        arow = brow = row1;
        if (p2.x() < p1.x()) {
            ax = p2.x(); ay = p2.y();
            bx = p1.x(); by = p1.y();
        } else {
            ax = p1.x(); ay = p1.y();
            bx = p2.x(); by = p2.y();
        }
    } else {
        ax = p2.x(); ay = p2.y(); arow = row2;
        bx = p1.x(); by = p1.y(); brow = row1;
    }
    uint rows = m_lastLine - m_curLine + 1;
    if (arow > rows)
        return -1;
    if ((int)(arow * (lh + 1) - 1) < ay)
        return -1;
    if (brow > rows)
        brow = rows;
    else if ((int)(brow * (lh + 1) - 1) < by)
        brow = rows;

    unsigned long s = m_lines.at(m_curLine + arow - 1);
    unsigned long e = m_lines.at(m_curLine + brow - 1);
    int lineEnd;
    if (m_curLine + arow < m_lines.size() - 1)
        lineEnd = m_lines.at(m_curLine + arow);
    else
        lineEnd = m_text.length();
    QFontMetrics fm(m_painter->font());
    bool found = FALSE;
    // The character under a.
    int w = 0;
    for (; (int)s <= lineEnd - 1; s++) {
        QChar cs = m_text[s];
        if (ax <= w + fm.width(cs)) {
            found = TRUE;
            break;
        }
        w += fm.width(cs);
    }
    // The character after the one under b.
    if (m_curLine + brow < m_lines.size() - 1)
        lineEnd = m_lines.at(m_curLine + brow);
    else
        lineEnd = m_text.length();
    w = 0;
    for (; (int)e <= lineEnd - 1; e++) {
        QChar ce = m_text[e];
        if (bx < w + fm.width(ce)) {
            e++;
            found = TRUE;
            break;
        }
        w += fm.width(ce);
    }
    if ((int)(brow - arow) < 2 && !found)
        return -1;

    // Widen to whole words.
    e--;
    QChar c = m_text[s];
    char ch = c.latin1();
    if (ch && !ispunct(ch) && !iscntrl(ch) && !isspace(ch)) {
        for (; (int)s >= 0; s--) {
            c = m_text[s];
            ch = c.latin1();
            if (!ch || ispunct(ch) || iscntrl(ch) || isspace(ch))
                break;
        }
        s++;
        if ((int)s < 0)
            s = 0;
    }
    c = m_text[e];
    ch = c.latin1();
    if (ch && !ispunct(ch) && !iscntrl(ch) && !isspace(ch)) {
        for (; e < m_text.length(); e++) {
            c = m_text[e];
            ch = c.latin1();
            if (!ch || ispunct(ch) || iscntrl(ch) || isspace(ch))
                break;
        }
        e--;
        if (e >= m_text.length())
            e = m_text.length() - 1;
    }
    *start = s;
    *end = e;
    return 0;
}

void TVViewWnd::procUpClicked()
{
    if (m_curLine != 0)
        setCurrentLine(m_curLine - 1);
}

void TVViewWnd::procFullScreenClicked()
{
    m_fullScreen = !m_fullScreen;
    if (m_fullScreen) {
        m_textWidth = 320;
        m_textHeight = 240;
        m_textTop = 0;
        m_pageLines = calcLines();
        m_scrollBar->setFixedHeight(240);
        m_bottomBar->hide();
        SetTitleVisible(FALSE);
    } else {
        m_textWidth = 304;
        m_textHeight = 194;
        m_textTop = 26;
        m_pageLines = calcLines();
        m_scrollBar->setFixedHeight(194);
        m_bottomBar->show();
        SetTitleVisible(TRUE);
    }
    m_scrollBar->setMaxValue(m_lines.size() - m_pageLines);
    showMaximized();
}

void TVViewWnd::procSelectedText(const QString &text, const QRect &rect, const QPoint &pos,
                                 bool moved)
{
    if (m_busy) {
        m_selStart = -1;
        m_selEnd = -1;
        return;
    }
    QString word = text.stripWhiteSpace();
    if (word == "" || word == QString::null) {
        m_selStart = -1;
        m_selEnd = -1;
        return;
    }
    QPopupMenu menu(this, 0);
    menu.insertItem(tr("capture word"), 101, 0);
    menu.insertItem(tr("translate"), 102, 1);
    int ret = menu.exec(pos, 0);
    if (ret == 101)
        procCaptureWord(text, rect, pos);
    else if (ret == 102)
        procTranslate(text);
    else
        printf(">>>>>>>>>ret:%d<<<<<<<<<<<<\n", ret);
    m_selStart = -1;
    m_selEnd = -1;
}

void TVViewWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    if (m_busy) {
        puts("foreClicked has not over");
        NMTitleButtonsInterface::ButtonClicked(b);
        return;
    }
    m_busy = TRUE;
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (m_ttsRunning)
            stopTTS();
        procFindClicked();
        break;
    case WindowDecorationInterface::ExtraB:
        procTTSClicked();
        break;
    case WindowDecorationInterface::ExtraC:
        if (m_ttsRunning)
            stopTTS();
        procBookmarkClicked();
        break;
    case WindowDecorationInterface::ExtraD:
        if (m_ttsRunning)
            stopTTS();
        procOptionClicked();
        break;
    case WindowDecorationInterface::ExtraE:
        procFullScreenClicked();
        break;
    default:
        NMTitleButtonsInterface::ButtonClicked(b);
        break;
    }
    m_busy = FALSE;
    puts("title button program over");
}

void TVViewWnd::setCurrentLine(int line)
{
    m_selStart = -1;
    m_selEnd = -1;
    if (line < 0)
        line = 0;
    if ((uint)line >= m_lines.size())
        line = m_lines.size() - 1;
    m_scrollBar->setValue(line);
}

void TVViewWnd::timerEvent(QTimerEvent *e)
{
    if (e->timerId() != m_timerId) {
        NMQDialog::timerEvent(e);
        return;
    }
    if (m_ttsResult == 0)
        return;
    killTimer(e->timerId());
    m_timerId = 0;
    if (m_ttsResult == 1)
        TVMsgWnd::showWindow(tr("audio is busy!"), 2000, this);
    m_ttsResult = 0;
}

int TVViewWnd::GetButtonWidth(WindowDecorationInterface::Button b)
{
    // Vendor quirk: the own buttons get the default width too.
    switch (b) {
    case WindowDecorationInterface::ExtraA:
    case WindowDecorationInterface::ExtraB:
    case WindowDecorationInterface::ExtraC:
    case WindowDecorationInterface::ExtraD:
    case WindowDecorationInterface::ExtraE:
        return NMTitleButtonsInterface::GetButtonWidth(b);
    default:
        return NMTitleButtonsInterface::GetButtonWidth(b);
    }
}

void TVViewWnd::mouseDoubleClickEvent(QMouseEvent *e)
{
    m_dblClicked = TRUE;
    procFullScreenClicked();
    NMQDialog::mouseDoubleClickEvent(e);
}

int TVViewWnd::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
    case WindowDecorationInterface::ExtraB:
    case WindowDecorationInterface::ExtraC:
    case WindowDecorationInterface::ExtraD:
    case WindowDecorationInterface::ExtraE:
        return 2;
    default:
        return NMTitleButtonsInterface::GetButtonIntervalWidth(b);
    }
}

void TVViewWnd::procPageDownClicked()
{
    if (m_curLine + m_pageLines < m_lines.size())
        setCurrentLine(m_curLine + m_pageLines);
}

void TVViewWnd::iniMember()
{
    m_textWidth = 304;
    m_textHeight = 194;
    m_textTop = 26;
    m_timerId = 0;
    m_selEnd = -1;
    m_scrollBar = 0;
    m_bottomBar = 0;
    m_map = 0;
    m_painter = 0;
    m_ready = FALSE;
    m_fullScreen = FALSE;
    m_ttsRunning = FALSE;
    m_ttsStop = FALSE;
    m_curLine = 0;
    m_lastLine = 0;
    m_selStart = -1;
    m_pressed = FALSE;
    m_moved = FALSE;
    m_dblClicked = FALSE;
    m_keywords.clear();
    m_findText = QString::null;
    m_maxKeyLen = 0;
}

void TVViewWnd::initUI()
{
    QDir dir(QString("/Settings"));
    dir.mkdir(QString("txtview"));
    QFont f(font());
    f.setPixelSize(12);
    setFont(f);
    m_scrollBar = new QScrollBar(this, 0);
    m_scrollBar->setGeometry(304, 0, 16, 194);
    m_bottomBar = new QLabel(this, 0, 0);
    m_bottomBar->setGeometry(0, 194, 320, 20);
    m_pageLabel = new QLabel(m_bottomBar, 0, 0);
    QPixmap bg = tvLoadPixmap(QString("STATUS_BAR"));
    m_pageLabel->setGeometry(2, 0, 150, 20);
    if (!bg.isNull()) {
        m_bottomBar->setBackgroundPixmap(bg);
        m_pageLabel->setBackgroundOrigin(QWidget::ParentOrigin);
        m_pageLabel->setBackgroundPixmap(bg);
    }
    m_home = new TVSkinButton(m_bottomBar, QIconSet(), tr("[Home]"), FALSE, 0);
    m_home->setFocusPolicy(NoFocus);
    connect(m_home, SIGNAL(clicked()), this, SLOT(procHomeClicked()));
    m_home->setGeometry(162, 0, 40, 20);
    m_prior = new TVSkinButton(m_bottomBar, QIconSet(), tr("[Prior]"), FALSE, 0);
    m_prior->setFocusPolicy(NoFocus);
    m_prior->setGeometry(204, 0, 40, 20);
    connect(m_prior, SIGNAL(clicked()), this, SLOT(procPageUpClicked()));
    m_next = new TVSkinButton(m_bottomBar, QIconSet(), tr("[Next]"), FALSE, 0);
    m_next->setFocusPolicy(NoFocus);
    m_next->setGeometry(244, 0, 40, 20);
    connect(m_next, SIGNAL(clicked()), this, SLOT(procPageDownClicked()));
    m_end = new TVSkinButton(m_bottomBar, QIconSet(), tr("[End]"), FALSE, 0);
    m_end->setFocusPolicy(NoFocus);
    m_end->setGeometry(284, 0, 40, 20);
    connect(m_end, SIGNAL(clicked()), this, SLOT(procEndClicked()));
    connect(m_scrollBar, SIGNAL(valueChanged(int)), this, SLOT(procLine(int)));
    m_painter = new QPainter(this);
    SetCustomButtons(5);
    connect(this, SIGNAL(selectedText(const QString& ,const QRect& , const QPoint& , bool )),
            this, SLOT(procSelectedText(const QString& ,const QRect& , const QPoint& , bool )));
}

TVViewWnd::TVViewWnd(char *path, QWidget *parent, const char *name)
    : NMQDialog(parent, "libTxtView_viewwnd", TRUE, 0, FALSE)
{
    setCaption(tr("txt view"));
    iniMember();
    if (m_keywords.count() != 0)
        for (QStringList::Iterator it = m_keywords.begin(); it != m_keywords.end(); ++it)
            m_maxKeyLen = QMAX(m_maxKeyLen, (*it).length());
    initUI();
    loadConfig();
    QFont f(m_painter->font());
    f.setPixelSize(m_fontSize);
    m_painter->setFont(f);
    m_pageLines = calcLines();
    LoadFile(path);
    m_ready = FALSE;
    typeset();
    m_scrollBar->setMinValue(0);
    m_scrollBar->setMaxValue(m_lines.size() - m_pageLines);
    m_scrollBar->setLineStep(1);
    m_ready = TRUE;
    m_busy = FALSE;
    initTTS();
}

void TVViewWnd::procFindClicked()
{
    m_findText = TVInputWnd::showWindow(this);
    if (m_findText.length() != 0) {
        int pos = m_text.find(m_findText, 0, FALSE);
        if (pos < 0) {
            TVMsgWnd::showWindow(tr("Not found:%1").arg(m_findText), 2000, this);
        } else {
            // The line holding the text goes to the bottom of the screen.
            for (m_curLine = 0; m_curLine < m_lines.size() - 1; m_curLine++)
                if ((uint)pos < m_lines.at(m_curLine + 1))
                    break;
            setCurrentLine(m_curLine = m_curLine + 1 < (uint)m_pageLines
                                           ? 0 : m_curLine - m_pageLines + 1);
        }
    }
    freshBottomBar();
}

int TVViewWnd::lineHeight()
{
    QFontMetrics fm(m_painter->font());
    return fm.height();
}

void TVViewWnd::procTTSClicked()
{
    if (m_ttsRunning) {
        stopTTS();
        return;
    }
    if (TTS_PlaySound(&m_playMode, ",") == 3) {
        TVMsgWnd::showWindow(tr("audio is busy!"), 2000, this);
        return;
    }
    while (TTS_GetCurrentState() == 1)
        usleep(10000);
    m_ttsResult = 0;
    pthread_t tid = 0;
    pthread_create(&tid, 0, ttsThread, this);
}

void TVViewWnd::loadConfig()
{
    Config cfg(QString(TV_OPTION_FILE), Config::File);
    cfg.setGroup(QString("Font"));
    m_fontSize = cfg.readNumEntry(QString("FontSize"), 16);
    m_fontColor = cfg.readNumEntry(QString("FontColor"), -1);
    m_background = cfg.readNumEntry(QString("Background"), 0);
    // No colour saved: the widget's text colour.
    if (m_fontColor == -1)
        m_fontColor = (((colorGroup().foreground().red() << 8) + colorGroup().foreground().green()) << 8)
                      + colorGroup().foreground().blue();
    char name[8];
    sprintf(name, "bg_%02d", m_background);
    QPixmap bg = tvLoadPixmap(QString(name));
    setBackgroundPixmap(bg);
}

void TVViewWnd::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Up)
        procUpClicked();
    else if (e->key() == Key_Down)
        procDownClicked();
    else if (e->key() == Key_Home)
        procHomeClicked();
    else if (e->key() == Key_End)
        procEndClicked();
    else if (e->key() == Key_Next)
        procPageDownClicked();
    else if (e->key() == Key_Prior)
        procPageUpClicked();
    else if (e->key() == Key_F31)
        procTTSClicked();
    else if (e->key() == Key_Escape) {
        // Escape stops reading aloud, else leaves full screen, else closes.
        if (m_ttsRunning)
            procTTSClicked();
        else if (m_fullScreen)
            procFullScreenClicked();
        else
            NMQDialog::keyPressEvent(e);
    } else
        NMQDialog::keyPressEvent(e);
}

void TVViewWnd::mouseMoveEvent(QMouseEvent *e)
{
    m_moveTime = tv_get_now_time();
    if (m_moveTime - m_pressTime > 50)
        m_moved = TRUE;
    NMQDialog::mouseMoveEvent(e);
}

void TVViewWnd::procLine(int line)
{
    m_selStart = -1;
    m_curLine = line;
    m_selEnd = -1;
    if (m_curLine >= m_lines.size())
        m_curLine = m_lines.size() - 1;
    update();
}

// Line breaking: a line ends before the character that would make it wider than the
// text area (less 4 pixels), at the start of a word of Latin-1 letters and digits
// when possible; a word wider than a line is broken where it overflows. '\n' ends a
// line too (and stays at its end).
void TVViewWnd::typeset()
{
    init();
    QFontMetrics fm(m_painter->font());
    m_lines.push_back(0);
    unsigned long i = 0;
    unsigned long lastBreak = 0;   // last character after which the line may end
    int wordWidth = 0;             // the word being read
    int lineWidth = 0;             // the line up to lastBreak
    while (i < m_text.length()) {
        QChar c = m_text[i];
        char ch = c.latin1();
        if (!ch) {
            // Not Latin-1 (a hanzi): a line may end after each character.
            if (wordWidth) {
                if (wordWidth > m_textWidth - 4) {
                    // The word does not fit on a line: break it where it overflows.
                    for (unsigned long j = lastBreak + 1; j < i; j++) {
                        QChar cj = m_text[j];
                        if (lineWidth + fm.width(cj) > m_textWidth - 4) {
                            lastBreak = j - 1;
                            i = j;
                            m_lines.push_back(i);
                            lineWidth = 0;
                            wordWidth = 0;
                            break;
                        }
                        lineWidth += fm.width(cj);
                    }
                    continue;
                }
                lineWidth += wordWidth;
                if (lineWidth > m_textWidth - 4) {
                    // The word goes to the next line.
                    i = lastBreak + 1;
                    m_lines.push_back(i);
                    lineWidth = 0;
                    wordWidth = 0;
                    continue;
                }
                lastBreak = i - 1;
            }
            lineWidth += fm.width(c);
            if (lineWidth > m_textWidth - 4) {
                i = lastBreak + 1;
                m_lines.push_back(i);
                lineWidth = 0;
                wordWidth = 0;
            } else {
                lastBreak = i;
                wordWidth = 0;
                i++;
            }
        } else if (ispunct(ch) || iscntrl(ch) || isspace(ch)) {
            if (wordWidth) {
                if (wordWidth > m_textWidth - 4) {
                    // The word does not fit on a line: break it where it overflows.
                    for (unsigned long j = lastBreak + 1; j < i; j++) {
                        QChar cj = m_text[j];
                        if (lineWidth + fm.width(cj) > m_textWidth - 4) {
                            lastBreak = j - 1;
                            i = j;
                            m_lines.push_back(i);
                            lineWidth = 0;
                            wordWidth = 0;
                            break;
                        }
                        lineWidth += fm.width(cj);
                    }
                    continue;
                }
                lineWidth += wordWidth;
                if (lineWidth > m_textWidth - 4) {
                    // The word goes to the next line.
                    i = lastBreak + 1;
                    m_lines.push_back(i);
                    lineWidth = 0;
                    wordWidth = 0;
                    continue;
                }
                lastBreak = i - 1;
            }
            lineWidth += fm.width(c);
            if (ch == '\n') {
                i++;
                m_lines.push_back(i);
                lineWidth = 0;
                wordWidth = 0;
                lastBreak = i;
            } else if (lineWidth > m_textWidth - 4) {
                i = lastBreak + 1;
                m_lines.push_back(i);
                lineWidth = 0;
                wordWidth = 0;
            } else {
                lastBreak = i;
                wordWidth = 0;
                i++;
            }
        } else {
            wordWidth += fm.width(c);
            i++;
        }
    }
}

void TVViewWnd::procOptionClicked()
{
    if (TVOptionWnd::showWindow(this) != 1)
        return;
    loadConfig();
    QFont f(m_painter->font());
    if (f.pixelSize() != m_fontSize) {
        // Lay the text out again, keeping the first character of the screen on it.
        m_ready = FALSE;
        unsigned long pos = m_lines.at(m_curLine);
        f.setPixelSize(m_fontSize);
        m_painter->setFont(f);
        m_pageLines = calcLines();
        typeset();
        m_scrollBar->setMinValue(0);
        m_scrollBar->setMaxValue(m_lines.size() - m_pageLines);
        m_scrollBar->setLineStep(1);
        for (m_curLine = 0; m_curLine < m_lines.size() - 1; m_curLine++)
            if (pos < m_lines.at(m_curLine + 1))
                break;
        setCurrentLine(m_curLine);
        m_ready = TRUE;
    }
}

void TVViewWnd::procPageUpClicked()
{
    setCurrentLine(m_curLine - m_pageLines);
}

void TVViewWnd::mouseReleaseEvent(QMouseEvent *e)
{
    if (!m_pressed) {
        NMQDialog::mouseReleaseEvent(e);
        return;
    }
    if (m_dblClicked) {
        m_dblClicked = FALSE;
        NMQDialog::mouseReleaseEvent(e);
        return;
    }
    m_moveTime = tv_get_now_time();
    m_releasePos = e->pos();
    QString text = QString::null;
    if (indexBetween2Point(m_pressPos, m_releasePos, &m_selStart, &m_selEnd, !m_moved) == 0) {
        update();
        text = m_text.mid(m_selStart, m_selEnd - m_selStart + 1);
        emit selectedText(text, QRect(e->globalX(), e->globalY(), 0, 0), e->globalPos(), m_moved);
    }
    m_pressPos = e->pos();
    m_pressed = FALSE;
    NMQDialog::mouseReleaseEvent(e);
}

void TVViewWnd::paintEvent(QPaintEvent *e)
{
    drawScreen();
    setBottomBarState();
}

void TVViewWnd::mousePressEvent(QMouseEvent *e)
{
    m_selStart = -1;
    m_selEnd = -1;
    m_findText = QString::null;
    long now = tv_get_now_time();
    m_pressTime = now;
    m_releasePos = m_pressPos = e->pos();
    m_moveTime = now;
    m_pressed = TRUE;
    m_moved = FALSE;
    NMQDialog::mousePressEvent(e);
}

void TVViewWnd::setBottomBarState()
{
    m_pageLabel->setText(tr(TV_PAGE_FORMAT.latin1())
                         .arg((m_lastLine + m_pageLines) / m_pageLines)
                         .arg((m_lines.size() + m_pageLines - 1) / m_pageLines));
    m_home->setEnabled(m_curLine != 0);
    m_prior->setEnabled(m_curLine != 0);
    m_next->setEnabled(m_lastLine != m_lines.size() - 1);
    m_end->setEnabled(m_lastLine != m_lines.size() - 1);
}

QString TVViewWnd::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        return tr("find");
    case WindowDecorationInterface::ExtraB:
        return tr("tts");
    case WindowDecorationInterface::ExtraC:
        return tr("add bookmark");
    case WindowDecorationInterface::ExtraD:
        return tr("option");
    case WindowDecorationInterface::ExtraE:
        return tr("fullscreen");
    default:
        return NMTitleButtonsInterface::GetButtonTip(b);
    }
}

void TVViewWnd::procHomeClicked()
{
    puts("home clicked");
    setCurrentLine(0);
}

void TVViewWnd::freshBottomBar()
{
    m_bottomBar->update();
    m_bottomBar->setText(QString(""));
    m_pageLabel->update();
    m_home->update();
    m_prior->update();
    m_next->update();
    m_end->update();
}

void TVViewWnd::initTTS()
{
    Config cfg(QString("tts"), Config::User);
    cfg.setGroup(QString("config"));
    m_playMode.volume = cfg.readNumEntry(QString("Volume"), 0);
    m_playMode.speed = cfg.readNumEntry(QString("VoiceSpeed"), 0);
    m_playMode.tone = cfg.readNumEntry(QString("VoiceTone"), 0);
    m_playMode.language = cfg.readNumEntry(QString("Language"), 0);
    m_playMode.role = cfg.readNumEntry(QString("Role"), 0);
    TTS_Init(TV_TTS_RESOURCE.latin1());
}

void TVViewWnd::procDownClicked()
{
    if (m_curLine + m_pageLines < m_lines.size())
        setCurrentLine(m_curLine + 1);
}

void TVViewWnd::startTTS()
{
    uint line = m_curLine;
    uint last = m_lastLine;
    m_ttsRunning = TRUE;
    m_ttsStop = FALSE;
    while (true) {
        // The characters of lines line..last (end inclusive).
        uint from = m_lines.at(line);
        uint to = last < m_lines.size() - 1 ? m_lines.at(last + 1) - 1 : m_text.length() - 1;
        QString text = m_text.mid(from, to - from + 1);
        int ret = TTS_PlaySound(&m_playMode,
                                QTextCodec::codecForName("GBK")->fromUnicode(text).data());
        if (ret == 3) {
            m_ttsResult = 1;
            break;
        }
        m_ttsResult = 2;
        while (TTS_GetCurrentState() == 1)
            usleep(50000);
        if (m_ttsStop) {
            m_ttsStop = FALSE;
            break;
        }
        int count = m_lines.size();
        if (last == (uint)(count - 1))
            break;
        line = last + 1;
        m_pageLines = calcLines();
        if (m_pageLines < (int)(count - line))
            last = line + m_pageLines - 1;
        else
            last = count - 1;
        setCurrentLine(line);
        qApp->processEvents();
    }
    m_ttsRunning = FALSE;
}

void TVViewWnd::procTranslate(QString text)
{
    QString word = text.stripWhiteSpace();
    if (!(word == "" || word == QString::null))
        DictQueryClient::Query(word, DICT_TRANSLATE);
}

void TVViewWnd::LoadFile(char *path)
{
    if (!m_map) {
        m_map = (DictMap *)malloc(sizeof(DictMap));
        memset(m_map, 0, sizeof(DictMap));
    }
    if (path) {
        if (m_map)
            _UnmapDict(m_map);
        _DictMMap(path, m_map);
        if (!m_map->base) {
            qWarning("dict mmap failed");
            return;
        }
        m_text = QTextCodec::codecForName("GBK")->toUnicode(m_map->data);
    }
}

void TVViewWnd::procEndClicked()
{
    setCurrentLine(m_lines.size() - m_pageLines);
}

int TVViewWnd::calcLines()
{
    int h = lineHeight();
    return (m_textHeight - h) / (h + 1) + 1;
}

void TVViewWnd::procCaptureWord(const QString &text, const QRect &rect, const QPoint &pos)
{
    QString word = text.stripWhiteSpace();
    if (word == "" || word == QString::null)
        return;
    CaptureWord cw(word, rect, pos, this, "CaptureWord", TRUE, 0);
    cw.exec(FALSE);
}

TVViewWnd::TVViewWnd(char *title, char *text, long pos, char *keyword, QWidget *parent,
                     const char *name)
    : NMQDialog(parent, "libTxtView_viewwnd", TRUE, 0, FALSE)
{
    // The caption: title, cut to 120 pixels at 16 pixels with "...".
    QString caption;
    QFont cf(font());
    cf.setPixelSize(16);
    QFontMetrics fm(cf);
    QString t = QTextCodec::codecForName("GBK")->toUnicode(title);
    uint i = 0;
    int w = 0;
    for (; i < t.length(); i++) {
        QChar c = t[i];
        if (w + fm.width(c) > 119) {
            caption.append(QString("..."));
            break;
        }
        w += fm.width(c);
        caption.append(c);
    }
    setCaption(caption);
    iniMember();
    if (keyword && *keyword) {
        QString k = QTextCodec::codecForName("GBK")->toUnicode(keyword);
        m_keywords = QStringList::split(' ', k);
    }
    if (m_keywords.count() != 0)
        for (QStringList::Iterator it = m_keywords.begin(); it != m_keywords.end(); ++it)
            m_maxKeyLen = QMAX(m_maxKeyLen, (*it).length());
    initUI();
    loadConfig();
    QFont f(m_painter->font());
    f.setPixelSize(m_fontSize);
    m_painter->setFont(f);
    m_pageLines = calcLines();
    m_text = QTextCodec::codecForName("GBK")->toUnicode(text);
    m_ready = FALSE;
    typeset();
    m_scrollBar->setMinValue(0);
    m_scrollBar->setMaxValue(m_lines.size() - m_pageLines);
    m_scrollBar->setLineStep(1);
    for (m_curLine = 0; m_curLine < m_lines.size() - 1; m_curLine++)
        if ((unsigned long)pos < m_lines.at(m_curLine + 1))
            break;
    setCurrentLine(m_curLine);
    m_ready = TRUE;
    m_busy = FALSE;
    initTTS();
}

void TVViewWnd::closeEvent(QCloseEvent *e)
{
    if (m_ttsRunning)
        stopTTS();
    NMQDialog::closeEvent(e);
}

void TVViewWnd::stopTTS()
{
    if (!m_ttsRunning)
        return;
    m_ttsStop = TRUE;
    TTS_PlayStop();
    int n = 0;
    while (true) {
        n++;
        if (TTS_GetCurrentState() != 1)
            break;
        if (n == 10) {
            puts("stop tts agin");
            TTS_PlayStop();
        } else if (n == 20)
            break;
        usleep(2000);
    }
    // 1826: the vendor's __LINE__ here.
    printf("[%s:%d]:stop tts ok\n", __FILE__, 1826);
}

QImage TVViewWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    // A pressed button (mouse over and clicked) shows its _CLK picture; while a button
    // is being handled, only find does.
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if ((state & QWSButton::MouseOver) && (state & QWSButton::Clicked))
            return tvLoadImage(QString("FIND_CLK"));
        return tvLoadImage(QString("FIND_NOR"));
    case WindowDecorationInterface::ExtraB:
        if (!m_busy && (state & QWSButton::MouseOver) && (state & QWSButton::Clicked))
            return tvLoadImage(QString("TTS_CLK"));
        return tvLoadImage(QString("TTS_NOR"));
    case WindowDecorationInterface::ExtraC:
        if (!m_busy && (state & QWSButton::MouseOver) && (state & QWSButton::Clicked))
            return tvLoadImage(QString("BOOKMARK_CLK"));
        return tvLoadImage(QString("BOOKMARK_NOR"));
    case WindowDecorationInterface::ExtraD:
        if (!m_busy && (state & QWSButton::MouseOver) && (state & QWSButton::Clicked))
            return tvLoadImage(QString("OPTION_CLK"));
        return tvLoadImage(QString("OPTION_NOR"));
    case WindowDecorationInterface::ExtraE:
        if (!m_busy && (state & QWSButton::MouseOver) && (state & QWSButton::Clicked))
            return tvLoadImage(QString("FULLSCREEN_CLK"));
        return tvLoadImage(QString("FULLSCREEN_NOR"));
    default:
        return NMTitleButtonsInterface::GetButtonImage(b, state);
    }
}

TVViewWnd::~TVViewWnd()
{
    if (m_map) {
        _UnmapDict(m_map);
        delete m_map;
    }
    if (m_painter) {
        delete m_painter;
        m_painter = 0;
    }
}

// The reading thread (procTTSClicked).
static void *ttsThread(void *arg)
{
    puts("ttsThread start");
    TVViewWnd *w = (TVViewWnd *)arg;
    if (w)
        w->startTTS();
    pthread_exit(0);
}
