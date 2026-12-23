// HBResult (see hbresult.h).

#include "hbresult.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#endif
#include "wspublic.h"

#include <qapplication.h>
#include <qtextcodec.h>
#include <qstringlist.h>
#include <qframe.h>
#include <qlayout.h>
#include <qlistview.h>
#include <qpopupmenu.h>
#include <qtimer.h>
#include <qbrush.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#include "nk2skinbutton.h"
#include "nk2spinbox.h"
#include "nk2tts.h"
#include "nk2config.h"
#include "nk2messagebox.h"
#include "nk2inputdialog.h"
#include "nk2waitdialog.h"
#include "nk2playwnd.h"
#include "captureword.h"
#include "dictquery.h"
#include "txtview.h"
#ifdef WIKIPEDIASEARCH
#include "wsfavorites.h"
#else
#include "hbbookmark.h"
#endif
#include "wstextbrowser.h"

static const QString s_pageInfo(" P%1 of %2 Pages");
static QSize s_spinSize(52, 18);
static QSize s_btnSize(24, 18);         // unused

#include "wsformat.h"
#include "wslink.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

#ifdef WIKIPEDIASEARCH
static const QString s_titleTips[5] = { "TTS", "save", "option", "link", "search" };
static const char *s_titleIcons[5] = { "tts", "save", "option", "link", "search" };
#else
static const QString s_titleTips[4] = { "TTS", "bookmark", "option", "search" };
static const char *s_titleIcons[4] = { "tts", "bookmark", "option", "search" };
#endif

// The TTS thread's state: 1 reading, 2 stopped, 3 stop requested.
static pthread_mutex_t s_ttsMutex;
static int s_ttsState;

// Cancels a pending translation (procTranslate()) when the text view is clicked.
class TranslateCanceler : public QObject
{
public:
    TranslateCanceler(QObject *parent) : QObject(parent, 0), m_canceled(false) {}

    bool eventFilter(QObject *, QEvent *e)
    {
        if (e->type() == QEvent::MouseButtonPress && !m_canceled) {
            m_canceled = true;
            puts("TranslateCanceler");
            return false;
        }
        return false;
    }

    bool m_canceled;
};

HBResult *HBResult::s_pWinList = 0;
HBResult *HBResult::s_pWinText = 0;
HBResult *HBResult::s_pWinMention = 0;
HBResult *HBResult::s_pTopWindow = 0;
HBResult *HBResult::s_pMidWindow = 0;
HBResult *HBResult::s_pBottomWindow = 0;
int HBResult::s_parentInputMethodHint;
ulong HBResult::s_dwTextPosition = 0;
ulong HBResult::s_dwCurFontSize = 16;

void HBResult::procPageFirst()
{
    showPage(0);
}

int HBResult::resumeSearchResult(ulong index)
{
    if (m_searchFlag == NK2_NOH_GetSearchFlag())
        return 1;
    // another search ran since: search again and skip to index
    if (NK2_NOH_Search(QTextCodec::codecForName("GBK")->fromUnicode(m_keyword).data(),
                       &m_searchFlag) == (ulong)-1) {
        m_textView->setText(QTextCodec::codecForName("GBK")->toUnicode(
                NK2_NOH_GetLastErrorString()), QString::null);
        return 0;
    }
    tagFileItemStruct *items = 0;
    if (NK2_NOH_GetNextPageResult(index, &items) == (ulong)-1) {
        m_textView->setText(QTextCodec::codecForName("GBK")->toUnicode(
                NK2_NOH_GetLastErrorString()), QString::null);
        return 0;
    }
    if (items)
        free(items);
    return 1;
}

void HBResult::loadConfig()
{
    if (m_type == EIT_CONTENT) {
        // txtview's settings
        char name[6];      // RE: 6 or 7 (the vendor's stack layout); "bg_%02d" fits
        NK2Config cfg(QString("/Settings/txtview/option.conf"));
        cfg.setGroup(QString("Font"));
        s_dwCurFontSize = cfg.readNumEntry(QString("FontSize"), 16);
        int color = cfg.readNumEntry(QString("FontColor"), -1);
        int bg = cfg.readNumEntry(QString("Background"), 0);
        sprintf(name, "bg_%02d", bg);
        QString path = QString(getenv("OPIEDIR")) + "/pics/np1000/txtview/";
        QPixmap pix = hbLoadPixmap(path, QString(name));
        QBrush brush(m_textView->paper());
        if (pix.isNull()) {
            pix = QPixmap(320, 240);
            pix.fill(colorGroup().background());
        }
        brush.setPixmap(pix);
        m_textView->setPaper(brush);
        if (color != -1) {
            QColorGroup cg(m_textView->paperColorGroup());
            cg.setColor(QColorGroup::Text, QColor((QRgb)color));
            m_textView->setPaperColorGroup(cg);
        }
        changeTextViewFont();
    } else {
        changeTextViewFont();
    }
}

void HBResult::freeWindow()
{
    if (s_pWinList) {
        delete s_pWinList;
        s_pWinList = 0;
    }
    if (s_pWinText) {
        delete s_pWinText;
        s_pWinText = 0;
    }
    if (s_pWinMention) {
        delete s_pWinMention;
        s_pWinMention = 0;
    }
}

void HBResult::setFontSize(ulong size)
{
    if (size == 12 || size == 16)
        s_dwCurFontSize = size;
}

ulong HBResult::getFontSize()
{
    return s_dwCurFontSize;
}

void HBResult::setTextPosition(ulong pos)
{
    s_dwTextPosition = pos;
}

void HBResult::windowClosed(HBResult *w)
{
    if (!w)
        return;
    if (w == s_pTopWindow) {
        s_pTopWindow = s_pMidWindow;
        s_pMidWindow = s_pBottomWindow;
        s_pBottomWindow = 0;
    } else if (w == s_pMidWindow) {
        s_pMidWindow = s_pBottomWindow;
        s_pBottomWindow = 0;
    } else if (w == s_pBottomWindow) {
        s_pBottomWindow = 0;
    }
}

void HBResult::disableTitleButtons()
{
    for (int i = 0; i < TITLE_BUTTONS; i++) {
        if (m_titleButtons[i])
            m_titleButtons[i]->setEnabled(false);
    }
}

void HBResult::enableTitleButtons()
{
    for (int i = 0; i < TITLE_BUTTONS; i++) {
        if (m_titleButtons[i])
            m_titleButtons[i]->setEnabled(true);
    }
}

void HBResult::showAndActive()
{
    setActiveWindow();
}

// RE: vendor: empty, nothing calls it (the 8 bytes after showAndActive; name ours)
void HBResult::reserved()
{
}

void HBResult::procPageUp()
{
    showPage(m_curPage - 1);
}

static void setTTSState(int state)
{
    if (pthread_mutex_lock(&s_ttsMutex) == 0) {
        s_ttsState = state;
        pthread_mutex_unlock(&s_ttsMutex);
    }
}

static int getTTSState()
{
    int state = 1;
    if (pthread_mutex_lock(&s_ttsMutex) == 0) {
        state = s_ttsState;
        pthread_mutex_unlock(&s_ttsMutex);
    }
    return state;
}

int HBResult::searchIndex()
{
    char title[256] = "";
    if (!NK2_NOH_GetFileName(m_item.offset, title))
        return 0;
    m_fileName = QTextCodec::codecForName("GBK")->toUnicode(title);
    setCaption(m_fileName);
    if (m_keyword.isEmpty())
        m_keyword = m_fileName;
    QStringList keys = QStringList::split(' ', m_keyword);
    m_findText = keys.first();
    m_textView->setText(QString(""), QString::null);
    NK2WaitDialog *wait = new NK2WaitDialog(QString(""), this, "WaitDlg");
    wait->start();
    qApp->processEvents();
    char *text = 0;
    if (NK2_NOH_GetFileAllContent(m_item, &text) == (ulong)-1) {
        m_textView->setText(QTextCodec::codecForName("GBK")->toUnicode(
                NK2_NOH_GetLastErrorString()), QString::null);
        wait->stop();
        delete wait;
        return 0;
    }
    QString html = WSFormat::convText(text);
    if (text) {
        free(text);
        text = 0;
    }
    m_textView->setText(html, QString::null);
    m_textView->setContentsPos(0, s_dwTextPosition);
    s_dwTextPosition = 0;
    wait->stop();
    delete wait;
    return 1;
}

void HBResult::stopTTS()
{
    if (m_tts && getTTSState() == 1) {
        setTTSState(3);
        m_tts->stop();
        int i = 1;
        while (getTTSState() != 2) {
            if (i % 30 == 0) {
                puts("stopTTS again");
                m_tts->stop();
            }
            i++;
            usleep(100000);
        }
        puts("HBResult::stopTTS OKOKOOOOOOOOOOOOK");
    }
}

void HBResult::hideShowWindow(HBResult *w)
{
    if (!w || w == s_pTopWindow)
        return;
    if (!s_pTopWindow && w->parentWidget()) {
        QWidget *p = w->parentWidget();
        s_parentInputMethodHint = QPEApplication::inputMethodHint(p);
        QPEApplication::setInputMethodHint(p, QPEApplication::Normal);
        QPEApplication::setInputMethodHint(p, QPEApplication::AlwaysOff);
    }
    if (w == s_pMidWindow) {
        s_pMidWindow = s_pTopWindow;
    } else {
        s_pBottomWindow = s_pMidWindow;
        s_pMidWindow = s_pTopWindow;
    }
    s_pTopWindow = w;
    w->showMaximized();
    if (s_pBottomWindow)
        s_pBottomWindow->hide();
    if (s_pMidWindow)
        s_pMidWindow->hide();
}

void HBResult::showEvent(QShowEvent *e)
{
    NK2Window::showEvent(e);
}

void HBResult::closeEvent(QCloseEvent *e)
{
    if (this == s_pWinText && m_tts)
        stopTTS();
    windowClosed(this);
    if (s_pTopWindow) {
        s_pTopWindow->showMaximized();
        QTimer::singleShot(50, s_pTopWindow, SLOT(showAndActive()));
    } else if (parentWidget()) {
        QWidget *p = parentWidget();
        QPEApplication::setInputMethodHint(p, QPEApplication::Normal);
        QPEApplication::setInputMethodHint(p,
                (QPEApplication::InputMethodHint)s_parentInputMethodHint);
    }
    NK2Window::closeEvent(e);
}

void HBResult::setResultList(tagFileItemStruct *items, ulong count)
{
    m_results.clear();
    if (items && count) {
        for (ulong i = 0; i < count; i++)
            m_results.append(items[i]);
    }
    m_count = m_results.count();
}

#if defined(WIKIPEDIASEARCH) || defined(CHINESESEARCH)
void HBResult::showWindow(const QString &keyword, tagFileItemStruct item, QWidget *parent,
                          const char *name)
{
    if (s_pWinText) {
        if (s_pWinText == s_pTopWindow) {
            s_pWinText->change(item, keyword);
            return;
        }
        windowClosed(s_pWinText);
        if (s_pWinText) {
            delete s_pWinText;
            s_pWinText = 0;
        }
    }
    puts("access showWindow NULL==s_pWinText || s_pTopWindow!=s_pWinText");
    s_pWinText = new HBResult(EIT_CONTENT, item, keyword, parent, name);
    hideShowWindow(s_pWinText);
}
#else
void HBResult::showWindow(const QString &keyword, tagFileItemStruct item, QWidget *,
                          const char *)
{
    char title[256] = "";
    if (!NK2_NOH_GetFileName(item.offset, title))
        return;
    char *text = 0;
    ulong len = NK2_NOH_GetFileAllContent(item, &text);
    if (len == (ulong)-1)
        return;
    // the reader breaks lines at '\n' only
    for (ulong i = 0; i < len - 4; ) {
        if (text[i] == '<' && text[i + 1] == 'b' && text[i + 2] == 'r' && text[i + 3] == '/'
            && text[i + 4] == '>') {
            text[i] = ' ';
            text[i + 1] = ' ';
            text[i + 2] = ' ';
            text[i + 3] = ' ';
            text[i + 4] = '\n';
            i += 5;
        } else {
            i++;
        }
    }
    char key[256];
    char bookmark[256];
    char id[256];
    memset(key, 0, sizeof(key));
    memset(bookmark, 0, sizeof(bookmark));
    memset(id, 0, sizeof(id));
    if (keyword != QString::null && keyword != "")
        strcpy(key, QTextCodec::codecForName("GBK")->fromUnicode(keyword).data());
    strcpy(bookmark, QTextCodec::codecForName("GBK")->fromUnicode(g_strBookmarkName).data());
    sprintf(id, NK2_PRI32 "," NK2_PRI32, item.offset, item.size);
    TV_OpenFileInSSL(bookmark, id, title, text, s_dwTextPosition, key);
    setTextPosition(0);
    if (text)
        free(text);
}
#endif

HBResult::HBResult(E_ResultType type, const QString &keyword, QWidget *parent, const char *)
    : NK2Window(parent, type == EIT_MENTION ? "mention" : "list", 1, 0), m_type(type),
      m_keyword(keyword)
{
    m_item.offset = (nk2_ulong32)-1;
    m_item.size = (nk2_ulong32)-1;
    memset(&m_bookInfo, 0, sizeof(m_bookInfo));
    initUI();
}

static void *ttsThread(void *arg)
{
    setTTSState(1);
    if (arg)
        ((HBResult *)arg)->runTTS();
    setTTSState(2);
    pthread_exit(0);
}

void HBResult::procPageDown()
{
    showPage(m_curPage + 1);
}

HBResult::~HBResult()
{
    if (m_tts) {
        stopTTS();
        if (m_tts) {
            delete m_tts;
            m_tts = 0;
        }
    }
    for (int i = 0; i < TITLE_BUTTONS; i++) {
        if (m_titleButtons[i]) {
            delete m_titleButtons[i];
            m_titleButtons[i] = 0;
        }
    }
    if (m_canceler) {
        delete m_canceler;
        m_canceler = 0;
    }
    if (m_textView) {
        delete m_textView;
        m_textView = 0;
    }
    if (m_btnFirst) {
        delete m_btnFirst;
        m_btnFirst = 0;
    }
    if (m_btnUp) {
        delete m_btnUp;
        m_btnUp = 0;
    }
    if (m_btnDown) {
        delete m_btnDown;
        m_btnDown = 0;
    }
    if (m_btnLast) {
        delete m_btnLast;
        m_btnLast = 0;
    }
    if (m_btnGoTo) {
        delete m_btnGoTo;
        m_btnGoTo = 0;
    }
    if (m_spinPage) {
        delete m_spinPage;
        m_spinPage = 0;
    }
    if (m_statusLayout) {
        delete m_statusLayout;
        m_statusLayout = 0;
    }
    if (m_statusBar) {
        delete m_statusBar;
        m_statusBar = 0;
    }
}

void HBResult::procTranslate()
{
    if (!m_canceler->m_canceled)
        DictQueryClient::Query(m_translateWord, DICT_TRANSLATE);
}

void HBResult::stopTTS2()
{
    if (m_tts && getTTSState() == 1) {
        if (m_tts->isPlaying()) {
            setTTSState(3);
            m_tts->stop();
        }
        puts("HBresult::stopTTS2 ");
    }
}

// Strips leading characters up to the first letter or CJK character.
void HBResult::disposeString(QString &str)
{
    if (str.isEmpty())
        return;
    for (;;) {
        QChar ch = str.at(0);
        if (ch == QChar::null)
            return;
        ushort c = ch.unicode();
        if (c >= 'A' && c <= 'Z')
            return;
        if (c >= 'a' && c <= 'z')
            return;
        if (c >= 0x3447 && c <= 0x9fa5)
            return;
        if (str.length() < 2) {
            str = QString::null;
            return;
        }
        str = str.right(str.length() - 1);
    }
}

void HBResult::change(tagFileItemStruct item, const QString &keyword)
{
    setCaption(QString(""));
    disableTitleButtons();
    stopTTS();
    m_item = item;
    m_keyword = keyword;
    m_textView->setText(QString(""), QString::null);
    m_textView->resetHighlightedText();
    QTimer::singleShot(50, this, SLOT(startSearch()));
}

void HBResult::initStatusBar()
{
    m_btnFirst = new NK2SkinButton(m_statusBar, QIconSet(),
            QTextCodec::codecForName("gb2312")->toUnicode("[首页]"));
    connect(m_btnFirst, SIGNAL(clicked()), this, SLOT(procPageFirst()));
    m_btnUp = new NK2SkinButton(m_statusBar, QIconSet(),
            QTextCodec::codecForName("gb2312")->toUnicode("[上一页]"));
    connect(m_btnUp, SIGNAL(clicked()), this, SLOT(procPageUp()));
    m_btnDown = new NK2SkinButton(m_statusBar, QIconSet(),
            QTextCodec::codecForName("gb2312")->toUnicode("[下一页]"));
    connect(m_btnDown, SIGNAL(clicked()), this, SLOT(procPageDown()));
    m_btnLast = new NK2SkinButton(m_statusBar, QIconSet(),
            QTextCodec::codecForName("gb2312")->toUnicode("[末页]"));
    connect(m_btnLast, SIGNAL(clicked()), this, SLOT(procPageLast()));
    m_spinPage = new NK2SpinBox(m_statusBar, 0);
    m_spinPage->setFixedSize(s_spinSize);
    m_btnGoTo = new NK2SkinButton(m_statusBar, QIconSet(), QString("GO"));
    connect(m_btnGoTo, SIGNAL(clicked()), this, SLOT(procPageGoTo()));
    m_statusLayout = new QHBoxLayout(m_statusBar, 0, 5, 0);
    m_statusLayout->addWidget(m_btnFirst);
    m_statusLayout->addWidget(m_btnUp);
    m_statusLayout->addWidget(m_btnDown);
    m_statusLayout->addWidget(m_btnLast);
    m_statusLayout->addWidget(m_spinPage);
    m_statusLayout->addWidget(m_btnGoTo);
    m_btnFirst->setEnabled(false);
    m_btnUp->setEnabled(false);
    m_btnDown->setEnabled(false);
    m_btnLast->setEnabled(false);
    m_btnGoTo->setEnabled(false);
    m_btnFirst->hide();
    m_btnLast->hide();
    m_spinPage->hide();
    m_btnGoTo->hide();
}

void HBResult::changeTextViewFont()
{
    if (m_type == EIT_CONTENT) {
        // keep the position in the text
        int y = m_textView->contentsY();
        uint h = m_textView->contentsHeight();
        QFont font = m_textView->font();
        font.setPointSize(s_dwCurFontSize);
        m_textView->setFont(font);
        m_textView->setText(m_textView->text(), QString::null);
        int newY = (y * m_textView->contentsHeight()) / h;
        m_textView->setContentsPos(0, newY);
    } else {
        QFont font = m_textView->font();
        font.setPointSize(12);
        m_textView->setFont(font);
    }
}

void HBResult::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                  bool)
{
    if (m_btnClicked)
        return;
    QString word = text.stripWhiteSpace();
    disposeString(word);
    if (!(word == "") && !(word == QString::null)) {
        QPopupMenu menu(this, 0);
        menu.insertItem(tr("capture word"), 101, 0);
        menu.insertItem(tr("translate"), 102, 1);
        int id = menu.exec(pos, 0);
        if (id == 101) {
            CaptureWord capture(word, rect, pos, this, "CaptureWord", true, 0);
            capture.exec(false);
        } else if (id == 102) {
            m_canceler->m_canceled = false;
            m_translateWord = word;
            QTimer::singleShot(0, this, SLOT(procTranslate()));
        }
    }
}

bool HBResult::searchSenior()
{
    // RE: same behaviour, not instruction-identical: registers only.
    tagFileItemStruct *items = 0;
    ulong count = NK2_NOH_SeniorSearch(&m_bookInfo, (ulong)-1, &items);
    m_count = count;
    if (count == (ulong)-1) {
        m_textView->setText(QTextCodec::codecForName("GBK")->toUnicode(
                NK2_NOH_GetLastErrorString()), QString::null);
        return 0;
    }
    if (count == 0) {
        QString text = tr("Not found:") + "<br>"
            + tr("Book Name: ") + QTextCodec::codecForName("GBK")->toUnicode((const char *)m_bookInfo.name) + "<br>"
            + tr("Author: ") + QTextCodec::codecForName("GBK")->toUnicode((const char *)m_bookInfo.isbn) + "<br>"
            + tr("Content: ") + QTextCodec::codecForName("GBK")->toUnicode((const char *)m_bookInfo.text);
        text.insert(0, QString("<font size=\"5\">"));
        text += QString("</font>");
        m_textView->setText(text, QString::null);
        return 0;
    }
    if (count > 1000)
        count = 1000;
    m_results.clear();
    for (ulong i = 0; i < count; i++)
        m_results.append(items[i]);
    if (items)
        free(items);
    return 1;
}

bool HBResult::searchNormal()
{
    ulong count = NK2_NOH_Search(QTextCodec::codecForName("GBK")->fromUnicode(m_keyword).data(),
                                 &m_searchFlag);
    m_count = count;
    if (count == (ulong)-1) {
        m_textView->setText(QTextCodec::codecForName("GBK")->toUnicode(
                NK2_NOH_GetLastErrorString()), QString::null);
        return 0;
    }
    if (count == 0) {
        QString text("");
        if (m_type == EIT_NORMAL) {
            text = tr("Not found:") + "<br>" + m_keyword;
        } else {
            text += "<p>" + tr("This lemma was mentioned in below:") + "</p>";
            text += tr("null");
        }
        text.insert(0, QString("<font size=\"5\">"));
        text += QString("</font>");
        m_textView->setText(text, QString::null);
        return 0;
    }
    if (count > 1000)
        count = 1000;
    m_results.clear();
    // the items are fetched page by page (showPage())
    for (ulong i = 0; i < count; i++) {
        tagFileItemStruct item;
        item.offset = (nk2_ulong32)-1;
        item.size = (nk2_ulong32)-1;
        m_results.append(item);
    }
    return 1;
}

void HBResult::showPage(ulong page)
{
    if (page >= m_pageCount)
        return;
    if (page == m_curPage)
        return;
    NK2WaitDialog *wait = new NK2WaitDialog(QString(""), this, "WaitDlg");
    wait->start();
    qApp->processEvents();
    ulong first = page * 10;
    ulong last = first + 9;
    if (last >= m_results.count())
        last = m_results.count() - 1;
    char *content = 0;
#ifndef WIKIPEDIASEARCH
    char *voice = 0;
#endif
    QString title;
    char fileName[256] = "";
    QString text("");
    QString titleKeys;
    QString textKeys;
    if (m_type != EIT_MENTION) {
        if (m_type == EIT_NORMAL) {
            titleKeys = m_keyword;
            textKeys = m_keyword;
        } else {
            titleKeys = QTextCodec::codecForName("GBK")->toUnicode((const char *)m_bookInfo.name);
            textKeys = QTextCodec::codecForName("GBK")->toUnicode((const char *)m_bookInfo.text);
        }
    }
    tagFileItemStruct item = m_results[first];
    if (item.offset == (nk2_ulong32)-1) {
        // this page's items are not fetched yet
        if (!resumeSearchResult(first)) {
            wait->stop();
            delete wait;
            return;
        }
        tagFileItemStruct *items = 0;
        ulong count = NK2_NOH_GetNextPageResult(last - first + 1, &items);
        if (count == (ulong)-1) {
            m_textView->setText(QTextCodec::codecForName("GBK")->toUnicode(
                    NK2_NOH_GetLastErrorString()), QString::null);
            wait->stop();
            delete wait;
            return;
        }
        for (ulong j = 0; j < count; j++)
            m_results[first + j] = items[j];
        if (items) {
            free(items);
            items = 0;
        }
    }
    for (ulong i = first; i <= last; i++) {
        item = m_results[i];
        if (!NK2_NOH_GetFileName(item.offset, fileName))
            continue;
        if (m_type == EIT_MENTION) {
            if (m_keyword != QTextCodec::codecForName("GBK")->toUnicode(fileName)) {
                title = WSFormat::convMention(fileName, item);
                text += title + "<br/>";
            }
        } else {
#ifdef WIKIPEDIASEARCH
            title = WSFormat::convTitle(fileName, titleKeys, item, 0);
#else
            if (NK2_NOH_GetCoursewareName(item, &voice) != (ulong)-1 && voice) {
                QString path = QTextCodec::codecForName("GBK")->toUnicode("/PoetryCW/%1")
                    .arg(QTextCodec::codecForName("GBK")->toUnicode(voice));
                tagFileItemStruct cw = NK2_NOH_GetFileIndexInPack(
                        QTextCodec::codecForName("GBK")->fromUnicode(path).data());
                if (voice) {
                    free(voice);
                    voice = 0;
                }
                if (cw.offset != (nk2_ulong32)-1 && cw.size != 0) {
                    voice = (char *)malloc(256);
                    memset(voice, 0, 256);
                    sprintf(voice, NK2_PRI32 "," NK2_PRI32, cw.offset, cw.size);
                }
            }
            title = WSFormat::convTitle(fileName, titleKeys, item, voice);
            if (voice) {
                free(voice);
                voice = 0;
            }
#endif
            bool more = false;
            if (item.size > 0x2800) {
                more = true;
                item.size = 0x2800;
            }
            if (NK2_NOH_GetFileAllContent(item, &content) != (ulong)-1) {
                text += title;
                text += WSFormat::getSummary(content, textKeys, more);
            }
            if (content) {
                free(content);
                content = 0;
            }
        }
    }
    if (m_type == EIT_MENTION) {
        if (text.isEmpty())
            text = tr("null");
        text.insert(0, "<p>" + tr("This lemma was mentioned in below:") + "</p>");
    }
    m_textView->setText(text, QString::null);
    m_curPage = page;
    showPageInfo(page + 1, m_pageCount);
    bool up = m_curPage != 0;
    bool down = m_curPage < m_pageCount - 1;
    m_btnFirst->setEnabled(up);
    m_btnUp->setEnabled(up);
    m_btnDown->setEnabled(down);
    m_btnLast->setEnabled(down);
    wait->stop();
    delete wait;
}

void HBResult::procPageLast()
{
    showPage(m_pageCount - 1);
}

void HBResult::startSearch()
{
    // RE: same behaviour, not instruction-identical: block order and registers.
    if (m_type == EIT_CONTENT) {
        if (searchIndex())
            enableTitleButtons();
        return;
    }
    if (m_type == EIT_LIST) {
        m_type = EIT_NORMAL;
        startShowPage();
        return;
    }
    NK2WaitDialog *wait = new NK2WaitDialog(QString(""), this, "WaitDlg");
    wait->start();
    qApp->processEvents();
    m_results.clear();
    bool found;
    if (m_type == EIT_MENTION)
        found = searchNormal();
    else if (m_type == EIT_NORMAL)
        found = searchNormal();
    else
        found = searchSenior();
    wait->stop();
    delete wait;
#ifdef NOAH_HOST_PORT
    if (!found && m_count == (ulong)-1 && NK2_NOH_NoEngine()) {
        m_count = 0;
        noahNotSupported(this);
    }
#endif
    if (!found) {
        m_pageCount = 0;
        showPageInfo(0, 0);
        m_btnFirst->setEnabled(false);
        m_btnUp->setEnabled(false);
        m_btnDown->setEnabled(false);
        m_btnLast->setEnabled(false);
        m_btnGoTo->setEnabled(false);
        m_spinPage->setMinValue(0);
        m_spinPage->setMaxValue(0);
    } else {
        startShowPage();
    }
}

void HBResult::procPageGoTo()
{
    showPage(m_spinPage->value() - 1);
}

void HBResult::startShowPage()
{
    ulong count = m_results.count();
    m_curPage = (ulong)-1;
    m_pageCount = count / 10;
    if (count % 10)
        m_pageCount++;
    m_spinPage->setMinValue(1);
    m_spinPage->setMaxValue(m_pageCount);
    m_btnGoTo->setEnabled(true);
    showPage(0);
}

void HBResult::runTTS()
{
    QString text = m_textView->getCurPageText();
    while (getTTSState() == 1) {
        m_tts->speak(QTextCodec::codecForName("GBK")->fromUnicode(text).data());
        if (getTTSState() != 1)
            break;
        text = m_textView->getNextPageText();
        if (text.isEmpty())
            break;
        m_textView->scrollBy(0, m_textView->visibleHeight());
        qApp->processEvents();
    }
}

void HBResult::procTTS()
{
    puts("access proc TTs");
    if (m_tts) {
        if (getTTSState() == 1) {
            stopTTS();
            usleep(500000);
            return;
        }
        if (m_tts->speak(",") == 0) {
            NK2MessageBox::setCloseTime(2000);
            NK2MessageBox::information(this, QString::null,
                    QTextCodec::codecForName("GBK")->toUnicode("声音设备正在使用！"));
            m_textView->viewport()->update();
            return;
        }
        pthread_t thread = 0;
        pthread_create(&thread, 0, ttsThread, this);
    }
    puts("exit proc tts");
}

bool HBResult::event(QEvent *e)
{
    return NK2Window::event(e);
}

void HBResult::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    switch (e->key()) {
    case Key_Escape:
        if (m_tts && m_tts->isPlaying()) {
            stopTTS();
            return;
        }
        break;
    case Key_Enter:
        // find again (from the top when not found below)
        if (m_type == EIT_CONTENT && !m_findText.isEmpty()
            && !m_textView->findNextString(m_findText)
            && !m_textView->findFirstString(m_findText)) {
            NK2MessageBox::setCloseTime(2000);
            NK2MessageBox::information(this, QString::null,
                                       tr("Not found:") + "\n" + m_findText);
        }
        break;
    case Key_Left:
        if (m_type != EIT_CONTENT)
            showPage(m_curPage - 1);
        break;
    case Key_Right:
        if (m_type != EIT_CONTENT)
            showPage(m_curPage + 1);
        break;
    case Key_F31:
        procTTS();
        break;
    }
    NK2Window::keyPressEvent(e);
}

void HBResult::procBtnFindClicked()
{
    bool ok = false;
    static QString s_text(m_keyword);
    if (!m_findText.isEmpty())
        s_text = m_findText;
    NK2InputDialog::setPixmap(hbLoadPixmap(QString("bg_find")));
    s_text = NK2InputDialog::getText(tr("Search"), tr("Please enter keyword:"), s_text, &ok,
                                     this, "input");
    if (ok && !s_text.isEmpty()) {
        if (s_text == m_findText && m_textView->findNextString(m_findText))
            return;
        NK2WaitDialog *wait = new NK2WaitDialog(QString(""), this, "WaitDlg");
        wait->start();
        qApp->processEvents();
        bool found = m_textView->findFirstString(s_text);
        wait->stop();
        delete wait;
        if (!found) {
            m_findText = "";
            NK2MessageBox::setCloseTime(2000);
            NK2MessageBox::information(this, QString::null, tr("Not found:") + "\n" + s_text);
        } else {
            m_findText = s_text;
        }
    }
}

void HBResult::procTitleButtonClicked()
{
    if (m_busy)
        return;
    m_busy = true;
    int no = -1;
    for (int i = 0; i < TITLE_BUTTONS; i++) {
        if (sender() == m_titleButtons[i]) {
            no = i;
            break;
        }
    }
    if (no < 0)
        return;         // RE: vendor: m_busy stays set
    switch (no) {
    case 0:
        procTTS();
        break;
    case 1:
        stopTTS();
        procAddBookmark();
        // RE: vendor: __LINE__ of the vendor's source (line 1205 there)
        printf("[%s:%d]: run here ok\n", __FILE__, 1205);
        break;
    case 2:
        stopTTS();
        if (TV_SetOption() == 0)
            loadConfig();
        break;
#ifdef WIKIPEDIASEARCH
    case 3:
        stopTTS();
        procBtnLinkClicked();
        break;
#endif
    case TITLE_BUTTONS - 1:
        stopTTS();
        procBtnFindClicked();
        break;
    }
    m_busy = false;
}

void HBResult::initTitleWidgets()
{
    if (m_type == EIT_CONTENT) {
        for (int i = 0; i < TITLE_BUTTONS; i++) {
            m_titleButtons[i] = new NK2SkinButton(customBar(),
                    hbLoadPixmap(QString(s_titleIcons[i])),
                    hbLoadPixmap(QString(s_titleIcons[i]) + "_clk"),
                    hbLoadPixmap(QString(s_titleIcons[i]) + "_gry"),
                    tr(s_titleTips[i].latin1()));
            connect(m_titleButtons[i], SIGNAL(clicked()), this, SLOT(procTitleButtonClicked()));
        }
        disableTitleButtons();
    } else {
        for (int i = 0; i < TITLE_BUTTONS; i++)
            m_titleButtons[i] = 0;
    }
}

void HBResult::initUI()
{
    setCaption(QString(""));
    m_curPage = (ulong)-1;
    m_pageCount = 0;
    m_results.clear();
    m_fileName = "";
    m_count = 0;
    m_searchFlag = 0;
    initTitleWidgets();
    m_textView = new WSTextBrowser(this, 0);
    m_textView->setTextFormat(Qt::RichText);
    m_textView->resetHighlightedText();
    m_textView->setHScrollBarMode(QScrollView::AlwaysOff);
    connect(m_textView, SIGNAL(linkClicked(const QString &)),
            this, SLOT(procLinkClicked(const QString &)));
    connect(m_textView, SIGNAL(clickedTextSelected(const QString&, const QRect&, const QPoint&, bool)),
            this, SLOT(handleTextSelected(const QString&, const QRect&, const QPoint&, bool)));
    m_statusBar = new QFrame(this, 0, 0, true);
    m_statusBar->setBackgroundPixmap(hbLoadPixmap(QString("status_bar")));
    m_statusBar->setFixedSize(320, 20);
    initStatusBar();
    if (m_type == EIT_CONTENT) {
        m_tts = new NK2TTS;
        m_statusBar->hide();
        m_textView->setFixedSize(320, 214);
        m_textView->move(0, 0);
        connect(m_textView, SIGNAL(contentsMoving(int, int)), this, SLOT(stopTTS2()));
    } else {
        m_tts = 0;
        m_textView->setFixedSize(320, 194);
        m_textView->move(0, 0);
        m_statusBar->move(0, m_textView->height());    // the text view is at (0, 0)
    }
    loadConfig();
    m_canceler = new TranslateCanceler(this);
    m_textView->viewport()->installEventFilter(m_canceler);
    if (m_type == EIT_MENTION)
        startSearch();
    else
        QTimer::singleShot(50, this, SLOT(startSearch()));
    showMaximized();
    setFixedSize(320, 214);
    setSizePolicy(QSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed));
    m_busy = false;
#ifdef NOAH_HOST_RESIZE
    m_page->add(m_textView, 0, 0, NoahPage::End,
                m_type == EIT_CONTENT ? NoahPage::End : NoahPage::End - 20);
    m_page->add(m_statusBar, 0, NoahPage::End - 20, NoahPage::End, NoahPage::End);
#endif
}

void HBResult::enterLemma(const QString &name, QWidget *parent, const char *wname)
{
    // RE: same behaviour, not instruction-identical: block order and registers.
    QString msg("");
    tagFileItemStruct *items = 0;
    NK2WaitDialog *wait = new NK2WaitDialog(QString(""), parent, "WaitDlg");
    wait->start();
    qApp->processEvents();
    ulong count = NK2_NOH_SearchFileName(
            QTextCodec::codecForName("GBK")->fromUnicode(name).data(), &items);
    printf("ggt------search reslut is %d\n", count);
    if (count == (ulong)-1) {
        msg = QTextCodec::codecForName("GBK")->toUnicode(NK2_NOH_GetLastErrorString());
        if (wait) {
            wait->stop();
            delete wait;
        }
        if (items) {
            free(items);
            items = 0;
        }
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(parent, QString::null, msg);
        return;
    }
    if (count == 1) {
        tagFileItemStruct item = items[0];
        if (wait) {
            wait->stop();
            delete wait;
            wait = 0;
        }
        showWindow(name, item, parent, wname);
    } else if (count > 1) {
        windowClosed(s_pWinList);
        if (s_pWinList) {
            delete s_pWinList;
            s_pWinList = 0;
        }
        if (wait) {
            wait->stop();
            delete wait;
            wait = 0;
        }
        s_pWinList = new HBResult(EIT_LIST, name, parent, wname);
        s_pWinList->setResultList(items, count);
        hideShowWindow(s_pWinList);
        } else {
        // not a file name: search the text
        ulong flag = 0;
        ulong found = NK2_NOH_Search(QTextCodec::codecForName("GBK")->fromUnicode(name).data(),
                                     &flag);
        printf("ggt------NK2_NOH_Search search reslut is %d\n", found);
        if (found == 1) {
            if (items) {
                free(items);
                items = 0;
            }
            if (NK2_NOH_GetNextPageResult(1, &items) == (ulong)-1) {
                msg = QTextCodec::codecForName("GBK")->toUnicode(NK2_NOH_GetLastErrorString());
                if (wait) {
                    wait->stop();
                    delete wait;
                }
                if (items) {
                    free(items);
                    items = 0;
                }
                NK2MessageBox::setCloseTime(2000);
                NK2MessageBox::information(parent, QString::null, msg);
                return;
            }
            tagFileItemStruct item = items[0];
            if (wait) {
                wait->stop();
                delete wait;
                wait = 0;
            }
            showWindow(name, item, parent, wname);
        } else {
            if (wait) {
                wait->stop();
                delete wait;
                wait = 0;
            }
            puts("ggt --showWindow(EIT_NORMAL, keyword, parent, name) before");
            showWindow(EIT_NORMAL, name, parent, wname);
        }
    }
    if (wait) {
        wait->stop();
        delete wait;
    }
    if (items) {
        free(items);
        items = 0;
    }
}

HBResult::HBResult(E_ResultType type, const tagBookInfoStruct &info, QWidget *parent,
                   const char *)
    : NK2Window(parent, "list", 1, 0), m_type(type)
{
    m_item.offset = (nk2_ulong32)-1;
    m_item.size = (nk2_ulong32)-1;
    m_keyword = QTextCodec::codecForName("GBK")->toUnicode((const char *)info.name);
    if (!m_keyword.isEmpty())
        m_keyword += QString(" ");
    m_keyword += QTextCodec::codecForName("GBK")->toUnicode((const char *)info.text);
    m_bookInfo = info;
    initUI();
}

void HBResult::showWindow(const tagBookInfoStruct &info, QWidget *parent, const char *name)
{
    windowClosed(s_pWinList);
    if (s_pWinList) {
        delete s_pWinList;
        s_pWinList = 0;
    }
    s_pWinList = new HBResult(EIT_SENIOR, info, parent, name);
    hideShowWindow(s_pWinList);
}

#ifdef WIKIPEDIASEARCH
// Saves the entry to a favorite of the user's choice.
void HBResult::procAddBookmark()
{
    QString name("");
    QString msg("");
    if (name.isEmpty()) {
        msg = tr("It has saved to favorite:");
        name = WSFavorites::selectName(this);
    }
    if (!name.isEmpty()) {
        if (!WSFavorites::addLemma(name, m_item.offset))
            msg = tr("The favorite full:");
        if (name.length() > 8) {
            msg.append(QString(" ")).append(name.left(8));
            msg.append(QString("..."));
        } else {
            msg.append(QString(" ")).append(name);
        }
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, msg);
    }
}
#else
void HBResult::procAddBookmark()
{
    QString name = m_textView->getFirstLineOfCurPage();
    if (name.isEmpty())
        name = QString("Bookmark unnamed");
    int pos = m_textView->contentsY();
    ulong fontSize = s_dwCurFontSize;
    NK2MessageBox::setCloseTime(2000);
    if (HBBookmark::add(m_item, name, pos, fontSize))
        NK2MessageBox::information(this, QString::null, tr("Add bookmark OK!"));
    else
        NK2MessageBox::information(this, QString::null, tr("Add bookmark failed!"));
    m_textView->viewport()->update();
}
#endif

void HBResult::showPageInfo(ulong page, ulong count)
{
    QString caption;
    if (m_type == EIT_MENTION) {
        caption = m_keyword.left(8);
        if (m_keyword.length() > 8)
            caption += QString("...");
    } else {
        if (m_count < m_results.count())
            m_count = m_results.count();
        caption = tr("Got %1 Items").arg(m_count);
    }
    caption += QString("  ");
    caption += tr(s_pageInfo.latin1()).arg(page).arg(count);
    setCaption(caption);
}

void HBResult::showWindow(E_ResultType type, const QString &keyword, QWidget *parent,
                          const char *name)
{
    if (type == EIT_MENTION) {
        windowClosed(s_pWinMention);
        if (s_pWinMention) {
            delete s_pWinMention;
            s_pWinMention = 0;
        }
        s_pWinMention = new HBResult(EIT_MENTION, keyword, parent, name);
        hideShowWindow(s_pWinMention);
    } else if (type == EIT_NORMAL) {
        windowClosed(s_pWinList);
        if (s_pWinList) {
            delete s_pWinList;
            s_pWinList = 0;
        }
        s_pWinList = new HBResult(EIT_NORMAL, keyword, parent, name);
        hideShowWindow(s_pWinList);
    } else {
        puts("HBResult::showWindow: Parameter Error!");
    }
}

void HBResult::procBtnLinkClicked()
{
    stopTTS();
    showWindow(EIT_MENTION, m_fileName, parentWidget(), "links");
}

HBResult::HBResult(E_ResultType type, tagFileItemStruct item, const QString &keyword,
                   QWidget *parent, const char *)
    : NK2Window(parent, "content", 1, 0), m_type(type), m_keyword(keyword), m_item(item)
{
    memset(&m_bookInfo, 0, sizeof(m_bookInfo));
    initUI();
}

void HBResult::procLinkClicked(const QString &link)
{
    int pos = link.find("://");
    QString scheme("");
    QString rest("");
    if (pos > 0)
        scheme = link.left(pos + 3);
    rest = link.right(link.length() - scheme.length());
    // "offset[,size]"
    tagFileItemStruct item;
    int comma = rest.find(',');
    if (comma < 0) {
        item.offset = rest.toUInt();
        item.size = (nk2_ulong32)-1;
    } else {
        item.offset = rest.left(comma).toUInt();
        item.size = rest.right(rest.length() - comma - 1).toUInt();
    }
    if (scheme == WS_TITLE_SCHEME) {
        showWindow(m_keyword, item, parentWidget(), 0);
    } else if (scheme == WS_FILE_SCHEME) {
        tagDataPackInfo info;
        if (item.offset != (nk2_ulong32)-1 && NK2_NOH_GetDataPackInfo(&info, 0))
            NK2PlayWnd::play(info.path, item.offset, item.size, this, 0);
    } else if (rest != m_fileName) {
        stopTTS();
        enterLemma(rest, parentWidget(), 0);
    }
}
