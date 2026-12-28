#include <qpe/qpeapplication.h>
#include "sentencerows.h"
#include <qlayout.h>
#include "nk2skinbutton.h"
#include <qregexp.h>
#include <iostream>
#include "clistview.h"
#include "wdjkglobal.h"
#include <qmessagebox.h>
#include <qpe/config.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <string.h>
#include <unistd.h>
#include "clistviewopen.h"
#include "cfill.h"
#include "sqlitedecl.h"
#include <qlistview.h>
#include "captureword.h"
#include "jzsx.h"
#include "wdjksortmainwidget.h"

#define GBK(s) QTextCodec::codecForName("GBK")->toUnicode(s)
#define PIC(name) QImage(DATAPATH + "/pics/np1000/wdjk/" + name)

static QString TABLE("<table border=\"0\" cellspacing=\"0\" cellpadding=\"0\"> ");
static QString TABLE_END("</table>");
static QString TR("<tr>");
static QString TR_END("</tr>");
static QString TD_NUMBER("<td valign=\"top\" align=\"center\" width=\"%1\">");
static QString TD_TEXT(" <td valign=\"top\" align=\"left\">");
static QString TD_END("</td>");
static QString FONT("<font color=\"#0000FF\">");
static QString FONT_END("</font>");

static std::vector<VTSentence *> s_pages;   // the sentences of the favourite, ten to a page
static unsigned long s_pagesNum;
static unsigned long s_resultNum;
static unsigned long s_maxPages;

CListViewOpen::CListViewOpen(char *keyword, CListView *list, QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, WType_TopLevel)
{
    m_keyword = keyword;
    QString title = "";
    m_list = list;
    QString left = m_list->currentItem()->text(0).left(5);
    if (m_list->currentItem()->text(0).length() > 5)
        title = left + "...";
    else
        title = m_list->currentItem()->text(0);
    setCaption(title);
    QString sentences = m_list->currentItem()->text(1);
    m_font = 1;
    m_page = 0;
    s_maxPages = 0;
    s_resultNum = 0;
    s_pagesNum = 0;
    m_allSelected = FALSE;
    m_anySelected = FALSE;
    CLEAR_ROWS(m_checked);
    CreateTTSHandle();
    m_playing = FALSE;
    m_stop = FALSE;
    m_text = 0;
    initUI();
    parse(sentences);
    resetStatusButton();
}

CListViewOpen::~CListViewOpen()
{
    stopTTSthread();
    if (m_text) {
        delete[] m_text;
        m_text = 0;
    }
    for (int i = 0; i < s_pages.size(); i++) {
        if (s_pages[i] == 0)
            return;
        for (unsigned long j = 0; j < s_pages[i]->size(); j++) {
            char *sentence = (*s_pages[i])[j].sentence;
            char *translation = (*s_pages[i])[j].translation;
            if (translation)
                delete[] translation;
            if (sentence)
                delete[] sentence;
        }
        s_pages[i]->clear();
        delete s_pages[i];
        s_pages[i] = 0;
    }
    s_pages.clear();
    s_maxPages = 0;
    s_resultNum = 0;
    s_pagesNum = 0;
}

// Cuts the text of the favourite, "sentence\ttranslation<br>" each, into pages.
void CListViewOpen::parse(QString &sentences)
{
    for (int i = 0; i < s_pages.size(); i++) {
        if (s_pages[i] == 0)
            return;
        for (unsigned long j = 0; j < s_pages[i]->size(); j++) {
            char *sentence = (*s_pages[i])[j].sentence;
            char *translation = (*s_pages[i])[j].translation;
            if (translation)
                delete[] translation;
            if (sentence)
                delete[] sentence;
        }
        if (s_pages[i]) {
            s_pages[i]->clear();
            delete s_pages[i];
        }
    }
    s_pages.clear();
    QString all = "";
    all = sentences;
    all = all.stripWhiteSpace();
    if (all == "")
        return;
    s_resultNum = all.contains("<br>");
    s_maxPages = (s_resultNum % 10 != 0) + s_resultNum / 10;
    int length = all.length();
    VTSentence *page = 0;
    int start = 0;
    int end = 0;
    do {
        if (page == 0)
            page = new VTSentence;
        QString one = "";
        end = all.find("<br>", end) + 4;
        if (end != -1) {
            if (start == 0) {
                one = all.mid(0, end - 4);
                int tab = one.find("\t");
                QString sentence = one.mid(0, tab);
                QString translation = one.mid(tab + 1, end - tab - 5);
                Tag_Sentence tag;
                tag.sentence = new char[tab + 1];
                tag.translation = new char[end - tab - 4];
                memset(tag.sentence, 0, tab + 1);
                memset(tag.translation, 0, end - tab - 4);
                strncpy(tag.sentence, sentence.latin1(), tab);
                strncpy(tag.translation, translation.latin1(), end - tab - 5);
                page->push_back(tag);
            } else {
                one = all.mid(start, end - start - 4);
                int tab = one.find("\t");
                QString sentence = one.mid(0, tab);
                QString translation = one.mid(tab + 1, end - start - tab - 5);
                Tag_Sentence tag;
                tag.sentence = new char[tab + 1];
                tag.translation = new char[end - start - tab - 4];
                memset(tag.sentence, 0, tab + 1);
                memset(tag.translation, 0, end - start - tab - 4);
                strncpy(tag.sentence, sentence.latin1(), tab);
                strncpy(tag.translation, translation.latin1(), end - start - tab - 5);
                page->push_back(tag);
            }
            start = end;
        }
        if (page->size() == 10) {
            pthread_mutex_lock(&recmutex);
            s_pages.push_back(page);
            s_pagesNum++;
            page = 0;
            pthread_mutex_unlock(&recmutex);
        }
    } while (end < length);
    if (page) {
        pthread_mutex_lock(&recmutex);
        s_pages.push_back(page);
        s_pagesNum++;
        page = 0;
        pthread_mutex_unlock(&recmutex);
    }
}

// Takes the rows ticked out of the favourite.
void CListViewOpen::updateSentence()
{
    QString all = "";
    all = m_list->currentItem()->text(1);
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        if (m_check[i]->isChecked())
            count++;
    }
    if (count == 0) {
        QMessageBox::warning(this, GBK("提示"), GBK("请选择要删除的句子！"), GBK("确定"));
    } else if (QMessageBox::warning(this, GBK("删除"), GBK("是否删除选中的例句？"), GBK("确定"), GBK("取消")) == 0) {
        m_allSelected = FALSE;
        m_anySelected = FALSE;
        pthread_mutex_lock(&recmutex);
        VTSentence *page = s_pages[m_page];
        for (unsigned long i = 0; i < page->size(); i++) {
            QString one = "";
            NEW_TEXT()
            char *translation = (*page)[i].translation;
            char *sentence = (*page)[i].sentence;
            if (m_check[i]->isChecked()) {
                strcat(m_text, sentence);
                strcat(m_text, "\t");
                strcat(m_text, translation);
                strcat(m_text, "<br>");
            }
            pthread_mutex_unlock(&recmutex);    // vendor bug: once for every row
            one = m_text;
            int length = one.length();
            all = all.remove(all.find(one), length);
            if (m_text) {
                delete[] m_text;
                m_text = 0;
            }
        }
        sqlite3 *db;
        if (sqlite3_open(JZSX_DB, &db) != 0)
            return;
        QListViewItem *item = m_list->currentItem();
        int pos = m_list->itemPos(item);
        char *sql = sqlite3_mprintf("update %q set %q='%q' where rowid=%u", JZSX_TABLE, JZSX_SENTENCES, (const char *)all.utf8(),
        item->text(2).toInt());
        if (sqlite3_exec(db, sql, 0, 0, 0) != 0)
            QMessageBox::warning(this, GBK("删除"), GBK("删除数据错误！"), GBK("确定"));
        sqlite3_free(sql);
        sqlite3_close(db);
        m_list->listRecord(0, 0);
        QListViewItemIterator it(m_list);
        it += pos / 22;
        m_list->setCurrentItem(it.current());
    }
}

void CListViewOpen::initUI()
{
    clearWFlags(WStyle_Minimize);
    SetCustomButtons(6);
    setFixedSize(320, 214);
    setSizePolicy(QSizePolicy());
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    m_scroll = new QScrollView(this);
    QWidget *all = new QWidget(this);
    all->setFixedWidth(300);
    QWidget *left = new QWidget(all);
    left->setFixedWidth(18);
    QWidget *right = new QWidget(all);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setResizeMode(QLayout::FreeResize);
    QVBoxLayout *views = new QVBoxLayout(right);
    QHBoxLayout *row = new QHBoxLayout(all);
    row->addSpacing(1);
    int i;
    for (i = 0; i < ROWS; i++) {
        m_check[i] = new QCheckBox(left);
        m_check[i]->setFocusPolicy(NoFocus);
        connect(m_check[i], SIGNAL(clicked()), this, SLOT(status()));
    }
    for (i = 0; i < ROWS; i++) {
        m_view[i] = new myTextView(right);
        m_view[i]->setVScrollBarMode(QScrollView::AlwaysOff);
        m_view[i]->setFrameShape(QFrame::NoFrame);
        m_view[i]->setFrameStyle(QFrame::NoFrame);
        views->addWidget(m_view[i]);
    }
    row->addWidget(left);
    row->addWidget(right);
    m_scroll->addChild(all);
    layout->addWidget(m_scroll);
    for (i = 0; i < ROWS; i++)
        connect(m_view[i], SIGNAL(clickedTextSelected(const QString&,const QRect&,const QPoint&)), this,
    SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& )));
    m_statusBar = new QFrame(this);
    m_statusBar->setFocusPolicy(NoFocus);
    QFont font(m_statusBar->font());
    font.setPointSize(12);
    m_statusBar->setFont(font);
    m_statusBar->setBackgroundPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "status_bar.png"));
    m_statusBar->setFixedHeight(20);
    layout->addWidget(m_statusBar);
    initStatusBar();
}

void CListViewOpen::initStatusBar()
{
    m_label = new QLabel(m_statusBar);
    m_label->setFocusPolicy(NoFocus);
    m_label->setBackgroundOrigin(ParentOrigin);
    m_label->setBackgroundPixmap(*m_label->parentWidget()->backgroundPixmap());
    m_prev = new NK2SkinButton(m_statusBar, QIconSet(), tr("[上一页]"));
    m_prev->setFocusPolicy(NoFocus);
    connect(m_prev, SIGNAL(clicked()), this, SLOT(WillPageUP()));
    m_next = new NK2SkinButton(m_statusBar, QIconSet(), tr("[下一页]"));
    m_next->setFocusPolicy(NoFocus);
    connect(m_next, SIGNAL(clicked()), this, SLOT(WillPageDown()));
    QHBoxLayout *layout = new QHBoxLayout(m_statusBar, 0, 2);
    layout->addStretch(4);
    layout->addWidget(m_label);
    layout->addStretch(5);
    layout->addWidget(m_prev, 0, AlignRight);
    layout->addStretch(2);
    layout->addWidget(m_next, 0, AlignRight);
    layout->addStretch(5);
}

void CListViewOpen::resetStatusButton()
{
    m_prev->setEnabled(TRUE);
    m_next->setEnabled(TRUE);
    if (m_page == 0)
        m_prev->setEnabled(FALSE);
    if (m_page == s_maxPages - 1)
        m_next->setEnabled(FALSE);
}

void CListViewOpen::freshHeight()
{
    for (int i = 0; i < ROWS; i++)
        m_view[i]->setFixedHeight(m_view[i]->contentsHeight());
}

#ifdef NOAH_HOST_PORT
// Vendor bug: the semaphore counts every speech that has ended by itself, so
// a later stop does not wait, and the thread works on in a closed window.
static pthread_t s_thread;
static bool s_started = FALSE;
#endif
// The speech runs in a thread of its own.
void CListViewOpen::stopTTSthread()
{
    if (m_playing) {
#ifdef NOAH_HOST_PORT
        m_stop = TRUE;
    }
    if (s_started) {
        pthread_join(s_thread, 0);
        s_started = FALSE;
        m_playing = FALSE;
    }
#else
        m_stop = TRUE;
        sem_wait(&TTSThreadStop);
    }
#endif
}

void CListViewOpen::stopTTS()
{
    stopTTSthread();
}

void CListViewOpen::closeEvent(QCloseEvent *e)
{
    stopTTSthread();
    QDialog::closeEvent(e);
}

// The dictionary entry of the word tapped
void CListViewOpen::handleTextSelected(const QString &word, const QRect &rect, const QPoint &pos)
{
    CaptureWord capture(word, rect, pos, this, "CaptureWord", TRUE);
    capture.exec(FALSE);
}

void CListViewOpen::TTSSentence(const char *text)
{
    m_playing = TRUE;
#ifndef NOAH_HOST_PORT           // a stop may have come already
    m_stop = FALSE;
#endif
    TTS_PlaySound(&m_param, text);
    for (;;) {
        if (m_stop) {
            TTS_PlayStop();
            m_stop = FALSE;
            break;
        }
        if (TTS_GetCurrentState() == 0) {
            m_stop = FALSE;
            break;
        }
#ifdef NOAH_HOST_PORT           // no busy loop
        usleep(20000);
#endif
    }
    m_playing = FALSE;
}

void *TTS2Thread(void *p)
{
    CListViewOpen *view = (CListViewOpen *)p;
    view->TTSSentence(view->m_text);
    sem_post(&TTSThreadStop);
    return 0;
}

void CListViewOpen::resizeEvent(QResizeEvent *e)
{
    QDialog::resizeEvent(e);
#ifdef NOAH_HOST_RESIZE
    if (!m_label->text().isEmpty()) // not before the rows are filled
        FIT_ROWS()
#endif
}

// Are all rows ticked, or any? Empty rows count as ticked.
void CListViewOpen::status()
{
    int empty[ROWS];
    int i;
    CLEAR_ROWS(empty);
    CLEAR_ROWS(m_checked);
    for (i = 0; i < ROWS; i++) {
        if (m_view[i]->text().isEmpty())
            m_check[i]->setChecked(FALSE);
    }
    for (i = 0; i < ROWS; i++) {
        if (!m_view[i]->text().isEmpty())
            empty[i] = 0;
        else
            empty[i] = 1;
    }
    for (i = 0; i < ROWS; i++) {
        if (m_check[i]->isChecked())
            m_checked[i] = 1;
        else
            m_checked[i] = 0;
    }
    if ((m_checked[0] || empty[0]) && (m_checked[1] || empty[1]) && (m_checked[2] || empty[2]) &&
        (m_checked[3] || empty[3]) && (m_checked[4] || empty[4]) && (m_checked[5] || empty[5]) &&
        (m_checked[6] || empty[6]) && (m_checked[7] || empty[7]) && (m_checked[8] || empty[8]) &&
        (m_checked[9] || empty[9]))
    m_allSelected = TRUE;
    else
        m_allSelected = FALSE;
    if (m_checked[0] || m_checked[1] || m_checked[2] || m_checked[3] || m_checked[4] || m_checked[5] ||
        m_checked[6] || m_checked[7] || m_checked[8] || m_checked[9])
    m_anySelected = TRUE;
    else
        m_anySelected = FALSE;
    REPAINT_TITLE();
}

// Puts every place of a word in blue; an English word only when it stands alone.
QString CListViewOpen::markupOneWord(const QString &text, char *word)
{
    QString ret(text);
    QString key = QString::fromLocal8Bit(word);
    int pos = ret.find(key, 0, FALSE);
    while (pos >= 0) {
        int end = pos + key.length();
        int len = ret.length();
        int next = pos;
        if ((ret.latin1()[pos] >= 'a' && ret.latin1()[pos] <= 'z') ||
            (ret.latin1()[pos] >= 'A' && ret.latin1()[pos] <= 'Z')) {
            // a letter: only whole words
            bool left = pos == 0;
            if (!left) {
                char c = ret.latin1()[pos - 1];
                if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')))
                    left = TRUE;
            }
            bool right = end == len;
            if (!right) {
                char c = ret.latin1()[pos + key.length()];
                if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')))
                    right = TRUE;
            }
            if (left && right) {
                ret = ret.insert(pos + key.length(), FONT_END);
                ret = ret.insert(pos, FONT);
                next = pos + FONT_END.length() + FONT.length();
            }
        } else {
            ret = ret.insert(pos + key.length(), FONT_END);
            ret = ret.insert(pos, FONT);
            next = pos + FONT_END.length() + FONT.length();
        }
        pos = ret.find(key, next + key.length(), FALSE);
    }
    return ret;
}

// A copy that is safe in rich text
char *CListViewOpen::JustText(const char *text)
{
    QString s(text);
    char field[2] = { 28 };
    char less[] = "<";
    char greater[] = ">";
    QString ret = s.replace(QRegExp(field), "·");
    ret = ret.replace(QRegExp(less), "&lt;");
    ret = ret.replace(QRegExp(greater), "&gt;");
    int len = ret.length();
    char *buf = new char[len + 1];
    if (buf == 0)
        return 0;
    memset(buf, 0, len + 1);
    strcpy(buf, ret.latin1());
    return buf;
}

// keyword: words with a space between them
QString CListViewOpen::makeupFonttext(const QString &text, char *keyword)
{
    QString ret(text);
    char word[250] = "";
    memset(word, 0, sizeof(word));
    int n = 0;
    for (int i = 0; keyword[i]; i++) {
        if (keyword[i] == ' ') {
            if (word[0]) {
                QString s(ret);
                ret = markupOneWord(s, word);
                memset(word, 0, sizeof(word));
                n = 0;
            }
        } else {
            word[n] = keyword[i];
            n++;
        }
    }
    if (word[0]) {
        QString s(ret);
        ret = markupOneWord(s, word);
        memset(word, 0, sizeof(word));
    }
    return ret;
}

QString CListViewOpen::makeupText(unsigned long number, const QString &text, char *keyword)
{
    QString ret;
    QFontMetrics fm(m_view[0]->font());
    int width = fm.width(QString::number(number)) + 27;
    ret += TD_NUMBER.arg(width);
    ret += QString("%1.").arg(number);
    ret += TD_END;
    ret += TD_TEXT;
    ret += makeupFonttext(text, keyword);
    ret += TD_END;
    ret = TR + ret;
    ret += TR_END;
    return ret;
}

void CListViewOpen::showText()
{
    m_size = 0;
    pthread_mutex_lock(&recmutex);
    if (m_page < s_pages.size() && m_page < s_maxPages) {
        VTSentence *page = s_pages[m_page];
        QTextCodec *codec = QTextCodec::codecForName("GBK");
        unsigned long i;
        for (i = 0; i < page->size(); i++) {
            QString html = "";
            char *sentence = (*page)[i].sentence;
            char *translation = (*page)[i].translation;
            sentence = JustText(sentence);
            translation = JustText(translation);
            if (sentence == 0) {
                if (translation)
                    delete[] translation;
                continue;
            }
            if (translation == 0) {
                delete[] sentence;
                continue;
            }
            m_size += strlen(sentence) + strlen(translation) + QString("%1").arg(m_page * 10 + i + 1).length() +
                      QString("()").length() + QString("。").length() + 8;
            QString text = codec->toUnicode(sentence);
            text += "<br>";
            text += codec->toUnicode(translation);
            html += makeupText(m_page * 10 + i + 1, text, m_keyword);
            delete[] sentence;
            delete[] translation;
            html = TABLE + html + TABLE_END;
            switch (i) {
            case 0:
                SHOW_ROW(0, PLACE0(size), html, m_check[0]->close(); m_view[0]->close();)
                break;
            case 1:
                SHOW_ROW(1, PLACE(1, ABOVE1, size), html, m_check[1]->close(); m_view[1]->close();)
                break;
            case 2:
                SHOW_ROW(2, PLACE(2, ABOVE2, size), html, m_check[2]->close(); m_view[2]->close();)
                break;
            case 3:
                SHOW_ROW(3, PLACE(3, ABOVE3, size), html, m_check[3]->close(); m_view[3]->close();)
                break;
            case 4:
                SHOW_ROW(4, PLACE(4, ABOVE4, size), html, m_check[4]->close(); m_view[4]->close();)
                break;
            case 5:
                SHOW_ROW(5, PLACE(5, ABOVE5, size), html, m_check[5]->close(); m_view[5]->close();)
                break;
            case 6:
                SHOW_ROW(6, PLACE(6, ABOVE6, size), html, m_check[6]->close(); m_view[6]->close();)
                break;
            case 7:
                SHOW_ROW(7, PLACE(7, ABOVE7, size), html, m_check[7]->close(); m_view[7]->close();)
                break;
            case 8:
                SHOW_ROW(8, PLACE(8, ABOVE8, size), html, m_check[8]->close(); m_view[8]->close();)
                break;
            case 9:
                SHOW_ROW(9, PLACE(9, ABOVE9, size), html, m_check[9]->close(); m_view[9]->close();)
                break;
            }
        }
        // the rows the last page does not fill
        if (m_page == s_maxPages - 1) {
            for (; i > s_resultNum % 10 - 1 && i < 10; i++) {
                m_view[i]->setText("");
                m_check[i]->hide();
            }
        }
        pthread_mutex_unlock(&recmutex);
        m_label->setText(tr("共%1条 %2/%3页").arg(s_resultNum).arg(m_page + 1).arg(s_maxPages));
    } else {
        pthread_mutex_unlock(&recmutex);
        accept();
    }
}

void CListViewOpen::WillPageDown()
{
    if (m_page < s_maxPages - 1) {
        m_scroll->verticalScrollBar()->setValue(0);
        m_allSelected = FALSE;
        m_anySelected = FALSE;
        CLEAR_ROWS(m_checked);
        REPAINT_TITLE();
        stopTTSthread();
        m_page++;
        if (m_page == s_pagesNum)
            getNext10();
        showText();
        freshHeight();
        resetStatusButton();
    }
}

void CListViewOpen::WillPageUP()
{
    if (m_page > 0) {
        m_scroll->verticalScrollBar()->setValue(0);
        m_allSelected = FALSE;
        m_anySelected = FALSE;
        CLEAR_ROWS(m_checked);
        REPAINT_TITLE();
        stopTTSthread();
        m_page--;
        showText();
        freshHeight();
        resetStatusButton();
    }
}

void CListViewOpen::showEvent(QShowEvent *e)
{
    showText();
    freshHeight();
    QWidget::showEvent(e);
}

// The size of the letters; what was at the top stays there.
void CListViewOpen::setTextviewFont()
{
    int size;
    switch (m_font) {
    case 0:
        size = 12;
        break;
    case 2:
        size = 24;
        break;
    default:
        size = 16;
        break;
    }
    for (int i = 0; i < ROWS; i++) {
        unsigned int y = m_view[i]->contentsY();
        unsigned int height = m_view[i]->contentsHeight();
        QFont font(m_view[i]->font());
        font.setPointSize(size);
        m_view[i]->setFont(font);
        m_view[i]->setText(m_view[i]->text());
        freshHeight();
        switch (i) {
        case 0:
            PLACE0(size)
            break;
        case 1:
            PLACE(1, ABOVE1, size)
            break;
        case 2:
            PLACE(2, ABOVE2, size)
            break;
        case 3:
            PLACE(3, ABOVE3, size)
            break;
        case 4:
            PLACE(4, ABOVE4, size)
            break;
        case 5:
            PLACE(5, ABOVE5, size)
            break;
        case 6:
            PLACE(6, ABOVE6, size)
            break;
        case 7:
            PLACE(7, ABOVE7, size)
            break;
        case 8:
            PLACE(8, ABOVE8, size)
            break;
        case 9:
            PLACE(9, ABOVE9, size)
            break;
        }
        unsigned int now = m_view[i]->contentsHeight();
        m_view[i]->setContentsPos(0, (unsigned int)((float)y * now / height));
    }
}

void CListViewOpen::setTTSConfig()
{
    memset(&m_param, 0, sizeof(m_param));
    Config cfg("tts");
    cfg.setGroup("config");
    m_param.volume = cfg.readNumEntry("Volume", 0);
    m_param.speed = cfg.readNumEntry("VoiceSpeed", 1);
    m_param.tone = cfg.readNumEntry("VoiceTone", 2);
    m_param.language = cfg.readNumEntry("Language", 3);
    m_param.role = cfg.readNumEntry("Role", 4);
}

void CListViewOpen::CreateTTSHandle()
{
    QString path = QPEApplication::qpeDir() + "./data/tts/Resource.dat";
    TTS_Init(path.latin1());
    setTTSConfig();
}

QString CListViewOpen::GetButtonTip(WindowDecorationInterface::Button button)
{
    QString tip = "";
    switch (button) {
    case 4:
        tip = tr("排序");
        break;
    case 5:
        tip = tr("填空");
        break;
    case 6:
        tip = tr("放大或者缩小字体");
        break;
    case 7:
        if (m_playing)
            tip = tr("停止朗读");
        else
            tip = tr("朗读本页");
        break;
    case 8:
        tip = tr("删除指定的句子");
        break;
    case 9:
        if (m_allSelected)
            tip = tr("取消选择本页所有句子");
        else
            tip = tr("选择本页所有句子");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(button);
        break;
    }
    return tip;
}

QImage CListViewOpen::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    bool pressed = (state & 1) && (state & 2);
    switch (button) {
    case 4:
        if (m_anySelected) {
            if (pressed)
                return PIC("sort_clk.png");
            else
                return PIC("sort.png");
        } else {
            return PIC("sort_gry.png");
        }
    case 5:
        if (m_anySelected) {
            if (pressed)
                return PIC("fill_clk.png");
            else
                return PIC("fill.png");
        } else {
            return PIC("fill_gry.png");
        }
    case 6:
        if (m_font == 1) {
            if (pressed)
                return PIC("zoomin_clk.png");
            else
                return PIC("zoomin.png");
        } else if (m_font == 2) {
            if (pressed)
                return PIC("zoomout_clk.png");
            else
                return PIC("zoomout.png");
        } else {
            if (pressed)
                return PIC("zoomin_clk.png");
            else
                return PIC("zoomin.png");
        }
    case 7:
        if (pressed)
            return PIC("tts_clk.png");
        else
            return PIC("tts.png");
    case 8:
        if (pressed)
            return PIC("delete_clk.png");
        else
            return PIC("delete.png");
    case 9:
        if (m_allSelected) {
            if (pressed)
                return PIC("unselall_clk.png");
            else
                return PIC("unselall.png");
        } else {
            if (pressed)
                return PIC("selall_clk.png");
            else
                return PIC("selall.png");
        }
    default:
        return QImage();
    }
}

// Reads out the rows ticked, or all when none is.
void CListViewOpen::CreateTTSThread()
{
    stopTTSthread();
    NEW_TEXT()
    pthread_mutex_lock(&recmutex);
    VTSentence *page = s_pages[m_page];
    unsigned int i;
    for (i = 0; i < page->size(); i++) {
        char *translation = (*page)[i].translation;
        char *sentence = (*page)[i].sentence;
        if (m_check[i]->isChecked()) {
            strcat(m_text, (QString("%1").arg(m_page * 10 + i + 1) + QString("()") + sentence).latin1());
            strcat(m_text, (translation + QString("。")).latin1());
        }
    }
    if (*m_text == 0) {
        for (i = 0; i < page->size(); i++) {
            char *translation = (*page)[i].translation;
            char *sentence = (*page)[i].sentence;
            strcat(m_text, (QString("%1").arg(m_page * 10 + i + 1) + QString("()") + sentence).latin1());
            strcat(m_text, (translation + QString("。")).latin1());
        }
    }
    pthread_mutex_unlock(&recmutex);
    pthread_t thread;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setscope(&attr, PTHREAD_SCOPE_SYSTEM);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    m_stop = FALSE;
#ifdef NOAH_HOST_PORT
    m_playing = TRUE;
    s_started = pthread_create(&s_thread, 0, TTS2Thread, this) == 0;
    if (!s_started)
        m_playing = FALSE;
#else
    pthread_create(&thread, &attr, TTS2Thread, this);
#endif
}

void CListViewOpen::keyPressEvent(QKeyEvent *e)
{
    int key = e->key();
    if (key == Key_Escape || key == 0) {
        if (!m_playing)
            close();
        else
            stopTTSthread();
    } else if (e->key() == Key_F31) {
        if (!m_playing)
            CreateTTSThread();
        else
            stopTTSthread();
    } else if (e->key() == Key_Prior) {
        m_scroll->scrollBy(0, -m_scroll->visibleHeight());
        if (m_scroll->verticalScrollBar()->value() <= 0)
            WillPageUP();
    } else if (e->key() == Key_Next) {
        m_scroll->scrollBy(0, m_scroll->visibleHeight());
        if (m_scroll->verticalScrollBar()->value() >= m_scroll->verticalScrollBar()->maxValue())
            WillPageDown();
    } else if (e->key() == Key_Up) {
        m_scroll->scrollBy(0, -10);
    } else if (e->key() == Key_Down) {
        m_scroll->scrollBy(0, 10);
    } else if (e->key() == Key_Menu) {
        if (m_playing == TRUE)
            stopTTSthread();
    } else {
        QDialog::keyPressEvent(e);
    }
}

void CListViewOpen::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
        case 4: {
            COLLECT_TICKED(s_pages)
            if (*m_text) {
                if (m_playing)
                    stopTTSthread();
                WDJKSortMainWidget sort(m_text, this, "sentence");
                sort.showMaximized();
                sort.exec(TRUE);
            }
            break;
        }
        case 5: {
            COLLECT_TICKED(s_pages)
            if (*m_text) {
                if (m_playing)
                    stopTTSthread();
                CFill fill(m_text, this, "fill");
                fill.showMaximized();
                fill.exec(TRUE);
            }
            break;
        }
    case 6:
        if (m_playing)
            stopTTSthread();
        m_font++;
        if (m_font > 2)
            m_font = 0;
        setTextviewFont();
        break;
    case 7:
        if (m_playing) {
            stopTTSthread();
        } else {
#ifdef NOAH_HOST_PORT           // sounds are mixed
            int ret = 0;
#else
            int ret = TTS_PlaySound(&m_param, "...");
            TTS_PlayStop();
#endif
            if (ret == 3)
                QMessageBox::warning(0, GBK("提示"), GBK("声音设备正在被占用"), GBK("确定"));
            else
                CreateTTSThread();
        }
        break;
        case 8: {
            if (m_playing)
                stopTTSthread();
            updateSentence();
            m_allSelected = FALSE;
            QString sentences = m_list->currentItem()->text(1);
            parse(sentences);
            showText();
            freshHeight();
            resetStatusButton();
            break;
        }
    case 9:
        if (m_allSelected) {
            for (int i = 0; i < ROWS; i++)
                m_check[i]->setChecked(FALSE);
            m_allSelected = FALSE;
            m_anySelected = FALSE;
        } else {
            for (int i = 0; i < ROWS; i++) {
                if (!m_view[i]->text().isEmpty())
                    m_check[i]->setChecked(TRUE);
            }
            m_allSelected = TRUE;
            m_anySelected = TRUE;
        }
        break;
    default:
        break;
    }
    REPAINT_TITLE();
}
