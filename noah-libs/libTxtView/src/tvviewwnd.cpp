// TVViewWnd (see tvviewwnd.h): vendor object 3.

#include "tvviewwnd.h"
#include <qcombobox.h>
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
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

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
#ifdef NOAH_HOST_RESIZE
    resizeEvent(0);
#endif
}

void TVViewWnd::procDownClicked()
{
    if (m_curLine + m_pageLines < m_lines.size())
        setCurrentLine(m_curLine + 1);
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
        cfg.removeEntry(keys.last());
        cfg.write(QString::null);
    }
    QString text;
    uint cur = m_curLine;
    if (cur != m_lines.size() - 1)
        text = m_text.mid(m_lines.at(cur), m_lines.at(cur + 1) - m_lines.at(cur));
    else
        text = m_text.mid(m_lines.at(cur), m_text.length() - m_lines.at(cur));
    if (text.stripWhiteSpace() != "" && text != QString::null) {
        cfg.writeEntry(QString("%1").arg(m_lines.at(m_curLine), 6), text.stripWhiteSpace());
        cfg.write(QString::null);
        TVMsgWnd::showWindow(tr("Add bookmark \n successfully!"), 2000, this);
    } else
        TVMsgWnd::showWindow(tr("can not add bookmark \n on whitespace"), 2000, this);
#ifndef NOAH_NO_SYNC     // host builds: no flush
    sync();
#endif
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

void TVViewWnd::procPageUpClicked()
{
    setCurrentLine(m_curLine - m_pageLines);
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

void TVViewWnd::procPageDownClicked()
{
    if (m_curLine + m_pageLines < m_lines.size())
        setCurrentLine(m_curLine + m_pageLines);
}

void TVViewWnd::timerEvent(QTimerEvent *e)
{
#ifdef NOAH_HOST_PORT
    if (m_readTimer && e->timerId() == m_readTimer) {
        if (TTS_GetCurrentState() == 1)
            return;
        const uint next = m_curLine + m_pageLines;
        if (next >= m_lines.size()) {
            stopTTS();
            return;
        }
        setCurrentLine(next);
        readPage();
        return;
    }
#endif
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
#ifdef NOAH_HOST_RESIZE
    new NoahPage(this);
#endif
    connect(this, SIGNAL(selectedText(const QString& ,const QRect& , const QPoint& , bool )),
            this, SLOT(procSelectedText(const QString& ,const QRect& , const QPoint& , bool )));
}

void TVViewWnd::procTTSClicked()
{
    if (m_ttsRunning) {
        stopTTS();
        return;
    }
#ifdef NOAH_HOST_PORT
    if (m_lines.empty())
        return;
    m_ttsRunning = TRUE;
    m_readPos = m_lines.at(m_curLine);
    readPage();
    if (m_ttsRunning)
        m_readTimer = startTimer(50);
    return;
#endif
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

void TVViewWnd::setBottomBarState()
{
    m_pageLabel->setText(tr(TV_PAGE_FORMAT.latin1())
                         .arg((m_lastLine + m_pageLines) / m_pageLines)
                         .arg((uint)((m_lines.size() + m_pageLines - 1) / m_pageLines)));
    m_home->setEnabled(m_curLine != 0);
    m_prior->setEnabled(m_curLine != 0);
    m_next->setEnabled(m_lastLine != m_lines.size() - 1);
    m_end->setEnabled(m_lastLine != m_lines.size() - 1);
}

int TVViewWnd::lineHeight()
{
    QFontMetrics fm(m_painter->font());
    return fm.height();
}

void TVViewWnd::iniMember()
{
    m_textWidth = 304;
    m_textHeight = 194;
    m_textTop = 26;
    m_timerId = 0;
    m_scrollBar = 0;
    m_bottomBar = 0;
    m_map = 0;
    m_painter = 0;
    m_ready = FALSE;
    m_fullScreen = FALSE;
    m_ttsRunning = FALSE;
    m_ttsStop = FALSE;
#ifdef NOAH_HOST_PORT
    m_readTimer = 0;
    m_readPos = 0;
#endif
    m_curLine = 0;
    m_lastLine = 0;
    m_selStart = -1;
    m_selEnd = -1;
    m_pressed = FALSE;
    m_moved = FALSE;
    m_dblClicked = FALSE;
    m_keywords.clear();
    m_findText = QString::null;
    m_maxKeyLen = 0;
}

int TVViewWnd::calcLines()
{
    int h = lineHeight();
    return (m_textHeight - h) / (h + 1) + 1;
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

void TVViewWnd::procLine(int line)
{
    m_selStart = -1;
    m_curLine = line;
    m_selEnd = -1;
    if (m_curLine >= m_lines.size())
        m_curLine = m_lines.size() - 1;
    update();
}

void TVViewWnd::procHomeClicked()
{
    puts("home clicked");
    setCurrentLine(0);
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

void TVViewWnd::procUpClicked()
{
    if (m_curLine != 0)
        setCurrentLine(m_curLine - 1);
}

// Line breaking: a line ends before the character that would make it wider than the
// text area (less 4 pixels), at the start of a word of Latin-1 letters and digits
// when possible; a word wider than a line is broken where it overflows. '\n' ends a
// line too (and stays at its end).
void TVViewWnd::typeset()
{
    init();
    QFontMetrics fm(m_painter->font());
    unsigned long i = 0;
    unsigned long lastBreak = 0;   // last character after which the line may end
    int wordWidth = 0;             // the word being read
    int lineWidth = 0;             // the line up to lastBreak
    m_lines.push_back(0);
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
                        if (lineWidth + fm.width(cj) <= m_textWidth - 4)
                            lineWidth += fm.width(cj);
                        else {
                            lastBreak = j - 1;
                            i = j;
                            m_lines.push_back(i);
                            lineWidth = 0;
                            wordWidth = 0;
                            break;
                        }
                    }
                    continue;
                }
                lineWidth += wordWidth;
                if (lineWidth <= m_textWidth - 4)
                    lastBreak = i - 1;
                else {
                    // The word goes to the next line.
                    i = lastBreak + 1;
                    m_lines.push_back(i);
                    lineWidth = 0;
                    wordWidth = 0;
                    continue;
                }
            }
            lineWidth += fm.width(c);
            if (lineWidth <= m_textWidth - 4) {
                lastBreak = i;
                wordWidth = 0;
                i++;
            } else {
                i = lastBreak + 1;
                m_lines.push_back(i);
                lineWidth = 0;
                wordWidth = 0;
            }
        } else if (ispunct(ch) || iscntrl(ch) || isspace(ch)) {
            if (wordWidth) {
                if (wordWidth > m_textWidth - 4) {
                    // The word does not fit on a line: break it where it overflows.
                    for (unsigned long j = lastBreak + 1; j < i; j++) {
                        QChar cj = m_text[j];
                        if (lineWidth + fm.width(cj) <= m_textWidth - 4)
                            lineWidth += fm.width(cj);
                        else {
                            lastBreak = j - 1;
                            i = j;
                            m_lines.push_back(i);
                            lineWidth = 0;
                            wordWidth = 0;
                            break;
                        }
                    }
                    continue;
                }
                lineWidth += wordWidth;
                if (lineWidth <= m_textWidth - 4)
                    lastBreak = i - 1;
                else {
                    // The word goes to the next line.
                    i = lastBreak + 1;
                    m_lines.push_back(i);
                    lineWidth = 0;
                    wordWidth = 0;
                    continue;
                }
            }
            lineWidth += fm.width(c);
            if (ch == '\n') {
                i++;
                m_lines.push_back(i);
                lineWidth = 0;
                wordWidth = 0;
                lastBreak = i;
            } else if (lineWidth <= m_textWidth - 4) {
                lastBreak = i;
                wordWidth = 0;
                i++;
            } else {
                i = lastBreak + 1;
                m_lines.push_back(i);
                lineWidth = 0;
                wordWidth = 0;
            }
        } else {
            wordWidth += fm.width(c);
            i++;
        }
    }
}

void TVViewWnd::paintEvent(QPaintEvent *e)
{
#ifdef NOAH_HOST_RESIZE
    // The window's memory is another one after a resize.
    const QFont f(m_painter->font());
    delete m_painter;
    m_painter = new QPainter(this);
    m_painter->setFont(f);
#endif
    drawScreen();
    setBottomBarState();
}

void TVViewWnd::mouseDoubleClickEvent(QMouseEvent *e)
{
    m_dblClicked = TRUE;
    procFullScreenClicked();
    NMQDialog::mouseDoubleClickEvent(e);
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

/* Not identical: two stack slots and the order of a few loads. */
void TVViewWnd::drawScreen()
{
    if (!m_ready)
        return;
    QFontMetrics fm(m_painter->font());
    uint count = m_lines.size();
    m_lastLine = count - m_curLine > (uint)m_pageLines ? m_curLine + m_pageLines - 1 : count - 1;

    // Keyword matches on the screen (and around it): pairs of first and last index.
    std::vector<unsigned long> keyMarks;
    if (m_maxKeyLen != 0) {
        int s = m_lines.at(m_curLine) - m_maxKeyLen;
        int e;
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
                if ((*it)[0].latin1())
                    if (pos > 0 && pos + (*it).length() < str.length())
                        if (tvIsWordChar(str[pos - 1]) || tvIsWordChar(str[pos + (*it).length()]))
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
        int e;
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
            if (m_findText[0].latin1())
                if (pos > 0 && pos + m_findText.length() < str.length())
                    if (tvIsWordChar(str[pos - 1]) || tvIsWordChar(str[pos + m_findText.length()]))
                        continue;
            findMarks.push_back(s + pos);
            findMarks.push_back(s + pos + m_findText.length() - 1);
        }
    }

    // The lines, a character at a time: selection, "Find" matches, keywords, text.
    int row = 0;
    for (int line = m_curLine; line < m_lines.size(); line++, row++) {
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
        for (int i = from; i < (int)to; i++) {
            if (m_selStart <= i && i <= m_selEnd)
                m_painter->setPen(QColor(0xb848ff));
            else {
                bool isKey = FALSE;
                if (keyMarks.size() != 0) {
                    int n = keyMarks.size() / 2;
                    for (int k = 0; k < n; k++)
                        if (keyMarks.at(2 * k) <= i && i <= keyMarks.at(2 * k + 1)) {
                            isKey = TRUE;
                            break;
                        }
                }
                bool isFind = FALSE;
                if (findMarks.size() != 0) {
                    int n = findMarks.size() / 2;
                    for (int k = 0; k < n; k++)
                        if (findMarks.at(2 * k) <= i && i <= findMarks.at(2 * k + 1)) {
                            isFind = TRUE;
                            break;
                        }
                }
                if (isFind)
                    m_painter->setPen(QColor(0x0000ff));
                else if (isKey)
                    m_painter->setPen(QColor(0xff0000));
                else
                    m_painter->setPen(QColor((QRgb)m_fontColor));
            }
            QChar c = m_text[i];
            m_painter->drawText(x, y, QString(c), -1);
            x += fm.width(c);
        }
    }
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

void TVViewWnd::mouseMoveEvent(QMouseEvent *e)
{
    m_moveTime = tv_get_now_time();
    if (m_moveTime - m_pressTime > 50)
        m_moved = TRUE;
    NMQDialog::mouseMoveEvent(e);
}

void TVViewWnd::stopTTS()
{
    if (!m_ttsRunning)
        return;
#ifdef NOAH_HOST_PORT
    if (m_readTimer)
        killTimer(m_readTimer);
    m_readTimer = 0;
    m_ttsRunning = FALSE;
    TTS_PlayStop();
    return;
#endif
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

/* Not identical: registers and the place of some blocks; the same instructions (read line by line). */
int TVViewWnd::indexBetween2Point(QPoint &p1, QPoint &p2, long *start, long *end, bool word)
{
    uint ret = -1;
    if (!start || !end)
        return -1;
    *start = -1;
    *end = -1;
    int lh = lineHeight();
    // Screen rows (from 1) of the points; a is the first point in reading order.
    QPoint a, b;
    int arow = (p1.y() + lh + 1) / (lh + 1);
    int brow = (p2.y() + lh + 1) / (lh + 1);
    if (arow < brow) {
        a = p1;
        b = p2;
    } else if (arow == brow) {
        a = p1.x() <= p2.x() ? p1 : p2;
        b = p1.x() <= p2.x() ? p2 : p1;
    } else {
        a = p2;
        b = p1;
        int t = arow;
        arow = brow;
        brow = t;
    }
    int ax = a.x(), ay = a.y(), bx = b.x(), by = b.y();
    if (arow <= m_lastLine - m_curLine + 1 && arow * lh + arow - 1 >= ay) {
        if (brow > m_lastLine - m_curLine + 1)
            brow = m_lastLine - m_curLine + 1;
        else if (brow * lh + brow - 1 < by)
            brow = m_lastLine - m_curLine + 1;

        bool found = FALSE;
        long s = m_lines.at(m_curLine + arow - 1);
        long e = m_lines.at(m_curLine + brow - 1);
        int lineEnd, lineEnd2;
        if (m_curLine + arow >= m_lines.size() - 1)
            lineEnd = m_text.length() - 1;
        else
            lineEnd = m_lines.at(m_curLine + arow) - 1;
        QFontMetrics fm(m_painter->font());
        int w = 0, w2 = 0;
        // The character under a.
        while (s <= lineEnd) {
            QChar c = m_text[s];
            if (w + fm.width(c) >= ax) {
                found = TRUE;
                break;
            }
            w += fm.width(c);
            s++;
        }
        // The character after the one under b.
        if (m_curLine + brow >= m_lines.size() - 1)
            lineEnd2 = m_text.length() - 1;
        else
            lineEnd2 = m_lines.at(m_curLine + brow) - 1;
        for (; e <= lineEnd2; e++) {
            QChar c = m_text[e];
            if (w2 + fm.width(c) > bx) {
                e++;
                found = TRUE;
                break;
            }
            w2 += fm.width(c);
        }
        if (brow - arow >= 2 || found) {
            // Widen to whole words (tvIsWordChar written out).
            e--;
            char k = m_text[s].latin1();
            if (k && !ispunct(k) && !iscntrl(k) && !isspace(k)) {
                for (; s >= 0; s--) {
                    char c = m_text[s].latin1();
                    if (c && !ispunct(c) && !iscntrl(c) && !isspace(c))
                        continue;
                    break;
                }
                s++;
                if (s < 0)
                    s = 0;
            }
            k = m_text[e].latin1();
            if (k && !ispunct(k) && !iscntrl(k) && !isspace(k)) {
                for (; e < m_text.length(); e++) {
                    char c = m_text[e].latin1();
                    if (c && !ispunct(c) && !iscntrl(c) && !isspace(c))
                        continue;
                    break;
                }
                e--;
                if (e >= m_text.length())
                    e = m_text.length() - 1;
            }
            *start = s;
            *end = e;
            ret = 0;
        }
    }
    return ret;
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

void TVViewWnd::init()
{
    m_lines.clear();
    m_curLine = 0;
    m_lastLine = 0;
    m_selStart = -1;
    m_selEnd = -1;
}

#ifdef NOAH_HOST_PORT
extern "C" void TTS_Preload(const char *text);      // the host's libTTS

/* Host builds read on a timer: the vendor's thread turns the pages, which
   the GUI does not survive for long.  A sentence is read to its end before
   the page is turned. */

/* The text from pos to the end of the page starting at line, and of the
   sentence there; pos moves behind it. */
QString TVViewWnd::readingText(uint &pos, uint line)
{
    uint last = line + m_pageLines;
    uint end = last < m_lines.size() ? m_lines.at(last) : m_text.length();
    if (end < m_text.length() && end > pos) {
        const QString stops = QString(".!?;\n") + QChar(0x3002) + QChar(0xff01) + QChar(0xff1f)
                              + QChar(0xff1b) + QChar(0x2026);
        for (uint i = end - 1; i < m_text.length() && i < end + 300; i++) {
            if (stops.find(m_text[(int)i]) >= 0) {
                end = i + 1;
                break;
            }
        }
    }
    if (end <= pos)
        return QString("");
    QString text = m_text.mid(pos, end - pos);
    pos = end;
    return text;
}

void TVViewWnd::readPage()
{
    QTextCodec *gbk = QTextCodec::codecForName("GBK");
    if (TTS_PlaySound(&m_playMode, gbk->fromUnicode(readingText(m_readPos, m_curLine)).data())) {
        stopTTS();
        return;
    }
    uint pos = m_readPos;
    if (m_curLine + m_pageLines < m_lines.size())
        TTS_Preload(gbk->fromUnicode(readingText(pos, m_curLine + m_pageLines)).data());
}
#endif

void TVViewWnd::startTTS()
{
    unsigned long line = m_curLine;
    unsigned long last = m_lastLine;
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

QString TVViewWnd::dataBetween2Point(QPoint &p1, QPoint &p2)
{
    long start = -1;
    long end = -1;
    if (indexBetween2Point(p1, p2, &start, &end, FALSE) == 0)
        return m_text.mid(start, end - start + 1);
    return QString::null;
}

void TVViewWnd::procEndClicked()
{
    setCurrentLine(m_lines.size() - m_pageLines);
}

void TVViewWnd::procTranslate(QString text)
{
    QString word = text.stripWhiteSpace();
    if (!(word == "" || word == QString::null))
        DictQueryClient::Query(word, DICT_TRANSLATE);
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

void TVViewWnd::procCaptureWord(const QString &text, const QRect &rect, const QPoint &pos)
{
    QString word = text.stripWhiteSpace();
    if (word == "" || word == QString::null)
        return;
    CaptureWord cw(word, rect, pos, this, "CaptureWord", TRUE, 0);
    cw.exec(FALSE);
}

void TVViewWnd::closeEvent(QCloseEvent *e)
{
    if (m_ttsRunning)
        stopTTS();
    NMQDialog::closeEvent(e);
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
    int w = 0;
    int i = 0;
    for (; i < t.length(); i++) {
        QChar c = t[i];
        if (w + fm.width(c) <= 119) {
            w += fm.width(c);
            caption.append(c);
        } else {
            caption.append(QString("..."));
            break;
        }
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

// The reading thread (procTTSClicked).
static void *ttsThread(void *arg)
{
    puts("ttsThread start");
    TVViewWnd *w = (TVViewWnd *)arg;
    if (w)
        w->startTTS();
    pthread_exit(0);
}

#ifdef NOAH_HOST_RESIZE
void TVViewWnd::resizeEvent(QResizeEvent *e)
{
    if (e)
        NMQDialog::resizeEvent(e);
    const int bar = m_fullScreen ? 0 : 20;
    const int w = width() - 16;
    const int h = height() - bar;
    if (w < 100 || h < 50)
        return;
    // Full screen keeps the lines (vendor).
    const bool wrap = w != m_scrollBar->x();
    m_textWidth = m_fullScreen ? width() : w;
    m_textHeight = h;
    // Not setFixedHeight: Qt limits minimum sizes to the device's screen.
    m_scrollBar->setMinimumSize(0, 0);
    m_scrollBar->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
    m_scrollBar->setGeometry(w, 0, 16, h);
    m_bottomBar->setGeometry(0, h, width(), 20);
    const int d = width() - 320;
    m_home->move(162 + d, 0);
    m_prior->move(204 + d, 0);
    m_next->move(244 + d, 0);
    m_end->move(284 + d, 0);
    m_pageLines = calcLines();
    if (!m_ready)
        return;
    if (wrap) {
        // As for another font size (procOptionClicked).
        m_ready = FALSE;
        const unsigned long pos = m_lines.at(m_curLine);
        m_textWidth = w;
        typeset();
        m_textWidth = m_fullScreen ? width() : w;
        for (m_curLine = 0; m_curLine < m_lines.size() - 1; m_curLine++)
            if (pos < m_lines.at(m_curLine + 1))
                break;
    }
    const int line = m_curLine;
    m_scrollBar->setMaxValue(m_lines.size() - m_pageLines);
    setCurrentLine(line);
    m_ready = TRUE;
    update();
}
#endif
