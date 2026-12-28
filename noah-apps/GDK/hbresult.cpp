// HBResult (see hbresult.h).

#include <iostream>
#include "hbresult.h"
#include "wspublic.h"

#include <qapplication.h>
#include <qtextcodec.h>
#include <qstringlist.h>
#include <qregexp.h>
#include <qframe.h>
#include <qiconview.h>
#include <qlayout.h>
#include <qtimer.h>
#include <qbrush.h>
#include <stdlib.h>
#include <string.h>

#include "nk2skinbutton.h"
#include "nk2spinbox.h"
#include "nk2messagebox.h"
#include "nk2waitdialog.h"
#include "gdkcodes.h"
#include "gdkviewhtml.h"
#include "wstextbrowser.h"

static QString s_pageInfo(" 第 %1 页 共 %2 页");
static QSize s_spinSize(52, 18);
static QSize s_btnSize(24, 18);         // unused

#include "wsformat.h"
#include "wslink.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

static QColor s_white(Qt::white);       // unused

// The joined results of the text search, and how many of them are in the window's list.
static tagFileItemStruct *s_results;
static ulong s_pos;
static ulong s_total;

HBResult *HBResult::s_pWinList = 0;
HBResult *HBResult::s_pSameList = 0;

int HBResult::GetResult(ulong count, tagFileItemStruct **results, tagFileItemStruct **result)
{
    int n = 0;
    *result = (tagFileItemStruct *)malloc(count * sizeof(tagFileItemStruct));
    for (ulong i = 0; i < m_packCount; i++) {
        for (ulong j = 0; j < m_ends[i]; j++) {
            (*result)[n] = results[i][j];
            n++;
        }
    }
    return count;
}

int HBResult::GetNextPageResult(ulong count, tagFileItemStruct **result)
{
    int n = 0;
    *result = (tagFileItemStruct *)malloc(count * sizeof(tagFileItemStruct));
    if (!s_results)
        return 0;
    while (s_pos < s_total && (ulong)n < count) {
        (*result)[n] = s_results[s_pos];
        n++;
        s_pos++;
    }
    return n;
}

void HBResult::closeEvent(QCloseEvent *e)
{
    NK2Window::closeEvent(e);
    if (m_type == EIT_SAME) {
        if (s_pSameList) {
            delete s_pSameList;
            s_pSameList = 0;
        }
    } else {
        if (s_pWinList) {
            delete s_pWinList;
            s_pWinList = 0;
        }
    }
}

void HBResult::showEvent(QShowEvent *e)
{
    NK2Window::showEvent(e);
}

bool HBResult::searchSenior()
{
    ulong total = 0;
    for (int kp = 0; kp < 6; kp++) {
        if ((m_kinds + 1)[kp]) {
            tagFileItemStruct *items = 0;
            ulong count = NK2_GDK_SearchKpName((T_NOH_KP)kp,
                    QTextCodec::codecForName("GBK")->fromUnicode(m_keyword), &items);
            if (count == (ulong)-1)
                return false;
            if (count > 1000)
                count = 1000;
            total += count;
            for (ulong i = 0; i < count; i++)
                m_results.append(items[i]);
            if (items) {
                free(items);
                items = 0;
            }
        }
    }
    m_count = total;
    return true;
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

bool HBResult::searchNormal()
{
    ulong count = NK2_NOH_Search(QTextCodec::codecForName("GBK")->fromUnicode(m_keyword).data(),
                                 &m_searchFlag);
    m_count = count;
    if (count == (ulong)-1)
        return false;
    if (count > 1000)
        count = 1000;
    m_results.clear();
    // the items are filled in page by page (showPage())
    for (ulong i = 0; i < count; i++) {
        tagFileItemStruct item;
        item.offset = (nk2_ulong32)-1;
        item.size = (nk2_ulong32)-1;
        m_results.append(item);
    }
    return true;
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

void HBResult::initUI()
{
    setFixedSize(320, 214);
    setCaption(QString(""));
    m_curPage = (ulong)-1;
    m_pageCount = 0;
    m_results.clear();
    m_fileName = "";
    m_count = 0;
    m_searchFlag = 0;
    m_textView = new WSTextBrowser(this, 0);
    m_textView->setHScrollBarMode(QScrollView::AlwaysOff);
    QColorGroup group(colorGroup());
    QColor color(group.foreground());
    if (color.red() == 255) {
        m_dark = 1;
        m_textView->setPaper(QBrush(QColor(128, 128, 128)));
    } else {
        m_dark = 0;
    }
    connect(m_textView, SIGNAL(linkClicked(const QString &)),
            this, SLOT(procLinkClicked(const QString &)));
    m_statusBar = new QFrame(this, 0, 0, true);
    m_statusBar->setBackgroundPixmap(gdkLoadPixmap(QString("status_bar")));
    m_statusBar->setFixedSize(320, 20);
    initStatusBar();
    m_textView->setFixedSize(320, 194);
    m_textView->move(0, 0);
    m_statusBar->move(0, m_textView->height());    // the text view is at (0, 0)
#ifdef NOAH_HOST_RESIZE
    m_page->add(m_textView, 0, 0, NoahPage::End, NoahPage::End - 20);
    m_page->add(m_statusBar, 0, NoahPage::End - 20, NoahPage::End, NoahPage::End);
#endif
    if (m_type != EIT_SAME) {
        m_packCount = 0;
        for (QIconViewItem *item = m_packs->firstItem(); item; item = item->nextItem()) {
            m_packFiles[m_packCount] = item->key();
            m_packCount++;
            if (m_packCount >= GDK_MAX_PACKS)
                break;
        }
    }
    if (m_type != EIT_SAME)
        QTimer::singleShot(50, this, SLOT(startSearch()));
    else
        QTimer::singleShot(50, this, SLOT(showSame()));
}

HBResult::HBResult(E_ResultType type, tagFileItemStruct *items, ulong count, QWidget *parent, const char *name)
    : NK2Window(parent, "list", 1, 0), m_type(type)
{
    m_itemCount = count;
    if (count == (ulong)-1)
        m_itemCount = 0;
    m_items = (tagFileItemStruct *)malloc(m_itemCount * sizeof(tagFileItemStruct));
    for (ulong i = 0; i < m_itemCount; i++)
        m_items[i] = items[i];
    initUI();
}

void HBResult::showWindow(tagFileItemStruct *items, ulong count, QWidget *parent, const char *name)
{
    if (s_pSameList) {
        delete s_pSameList;
        s_pSameList = 0;
    }
    s_pSameList = new HBResult(EIT_SAME, items, count, parent, name);
    s_pSameList->showMaximized();
}

HBResult::HBResult(bool *kinds, QIconView *packs, E_ResultType type, const QString &keyword, QWidget *parent,
                   const char *name)
    : NK2Window(parent, "list", 1, 0), m_packs(packs), m_type(type), m_keyword(keyword)
{
    m_item.offset = (nk2_ulong32)-1;
    m_item.size = (nk2_ulong32)-1;
    memset(&m_bookInfo, 0, sizeof(m_bookInfo));
    for (int i = 0; i < 7; i++)
        m_kinds[i] = kinds[i];
    initUI();
}

void HBResult::showWindow(bool *kinds, QIconView *packs, E_ResultType type, const QString &keyword,
                          QWidget *parent, const char *name)
{
    if (s_pWinList) {
        delete s_pWinList;
        s_pWinList = 0;
    }
    s_pWinList = new HBResult(kinds, packs, type, keyword, parent, name);
    s_pWinList->showMaximized();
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

HBResult::~HBResult()
{
    if (m_type == EIT_SAME) {
        if (m_items) {
            free(m_items);
            m_items = 0;
        }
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

bool HBResult::initEngine(const QString &file)
{
    QString name;       // the pack's name: not used
    if (NK2_NOH_Init(file.local8Bit(), NOH_DATA_GDK)) {
        tagDataPackInfo info;
        if (NK2_NOH_GetDataPackInfo(&info, 0))
            name = QTextCodec::codecForName("GBK")->toUnicode(info.name);
        else
            name = QTextCodec::codecForName("GBK")->toUnicode("几何辞典");
        return true;
    } else {
        QString msg = tr("");
        msg += QTextCodec::codecForName("GBK")->toUnicode(NK2_NOH_GetLastErrorString());
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, msg);
        return false;
    }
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
    NK2WaitDialog *wait = new NK2WaitDialog(QString(""), this, "WaitDlg");
    wait->start();
    qApp->processEvents();
    // Opens the pack the theme is in.
    ulong first = m_curPage * 10;
    for (int i = 0; i < 10; i++) {
        ulong index = first + i;
#ifndef __mips__
        if (index >= m_results.count())         // Vendor bug: not tested; a list of EIT_SAME has none
            break;
#endif
        if (item.offset == m_results[index].offset) {
            if (index <= m_ends[0] - 1) {
                if (m_found[0]) {
                    NK2_NOH_Unload();
                    initEngine(m_packFiles[0]);
                }
                break;
            }
            for (ulong j = 1; j < m_packCount; j++) {
                if (index >= m_ends[j - 1] && index <= m_ends[j] - 1 && m_found[j]) {
                    NK2_NOH_Unload();
                    initEngine(m_packFiles[j]);
                    break;
                }
            }
        }
    }
    if (item.offset != (nk2_ulong32)-1) {
        char *content = 0;
        char name[256] = "";
        NK2_GDK_GetPathName(item, name);
        NK2_NOH_GetFileAllContent(item, &content);
        QString path(name);
        QString text(content);
        if (content) {
            free(content);
            content = 0;
        }
        wait->stop();
        delete wait;
        GDKViewHtml::showWindow(item, path, text, 0, 0);
    }
#ifndef __mips__
    else {                                      // Vendor bug: it stays
        wait->stop();
        delete wait;
    }
#endif
}

void HBResult::showPageInfo(ulong page, ulong count)
{
    QString caption;
    if (m_type != EIT_SAME && m_count < m_results.count())
        m_count = m_results.count();
    caption = tr("共 %1 项").arg(m_count);
    caption += QString("  ");
    caption += tr(s_pageInfo.latin1()).arg(page).arg(count);
    setCaption(caption);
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
    if (m_type == EIT_SAME) {
        m_count = m_itemCount;
        if (last >= m_itemCount)
            last = m_itemCount - 1;
    } else {
        if (last >= m_results.count())
            last = m_results.count() - 1;
    }
    char *content = 0;
    QString title;
    char fileName[256] = "";
    QString text("");
    QString titleKeys;
    QString textKeys;
    titleKeys = m_keyword;
    textKeys = m_keyword;
    tagFileItemStruct item;
    if (m_type == EIT_SAME)
        item = m_items[first];
    else
        item = m_results[first];
    if (item.offset == (nk2_ulong32)-1) {
        // this page's items are not filled in yet
        tagFileItemStruct *items = 0;
        ulong count = GetNextPageResult(last - first + 1, &items);
        for (ulong j = 0; j < count; j++)
            m_results[first + j] = items[j];
        if (items) {
            free(items);
            items = 0;
        }
    }
    // Opens the pack the page begins in.
    if (m_type != EIT_SAME) {
        if (first < m_ends[0] - 1 && m_found[0]) {
            NK2_NOH_Unload();
            initEngine(m_packFiles[0]);
        }
        for (ulong j = 1; j < m_packCount; j++) {
            if (first > m_ends[j - 1] && first < m_ends[j] - 1 && m_found[j]) {
                NK2_NOH_Unload();
                initEngine(m_packFiles[j]);
                break;
            }
        }
    }
    for (ulong i = first; i <= last; i++) {
        if (m_type != EIT_SAME) {
            // at the first and the last result of a pack
            if ((i == 0 || m_ends[0] - 1 == i) && m_found[0]) {
                NK2_NOH_Unload();
                initEngine(m_packFiles[0]);
            }
            for (ulong j = 1; j < m_packCount; j++) {
                if ((m_ends[j - 1] == i || m_ends[j] - 1 == i) && m_found[j]) {
                    NK2_NOH_Unload();
                    initEngine(m_packFiles[j]);
                }
            }
        }
        if (m_type == EIT_SAME)
            item = m_items[i];
        else
            item = m_results[i];
        if (!NK2_GDK_GetPathName(item, fileName))
            continue;
        title = WSFormat::convTitle(fileName, titleKeys, item, m_dark);
        bool more = false;
        if (item.size > 0x2800) {
            more = true;
            item.size = 0x2800;
        }
        if (NK2_NOH_GetFileAllContent(item, &content) != (ulong)-1) {
            text += title;
            QString body(content);
            int from;
            int to;
            do {
                from = body.find("<");
                to = body.find(">", from);
                body = body.replace(from, to - from + 1, QString(""));
            } while (from != -1);
            body = body.replace(QRegExp(QString("&nbsp;")), QString(""));
            body = body.replace(QRegExp(QString("＜!")), QString("<!"));
            body = body.replace(QRegExp(QString("/＞")), QString("/>"));
            do {
                from = body.find("<!");
                to = body.find("/>", from);
                body = body.replace(from, to - from + 2, QString(""));
            } while (from != -1);
            text += WSFormat::getSummary(QTextCodec::codecForName("GBK")->fromUnicode(tr(body.latin1())),
                                         textKeys, more);
        }
        if (content) {
            free(content);
            content = 0;
        }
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

void HBResult::showSame()
{
    m_curPage = (ulong)-1;
    m_pageCount = m_itemCount / 10;
    if (m_itemCount % 10)
        m_pageCount++;
    m_spinPage->setMinValue(1);
    m_spinPage->setMaxValue(m_pageCount);
    m_btnGoTo->setEnabled(true);
    showPage(0);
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

void HBResult::startSearch()
{
    NK2WaitDialog *wait = new NK2WaitDialog(QString(""), this, "WaitDlg");
    wait->start();
    qApp->processEvents();
    m_results.clear();
    s_total = 0;
    QString keyword(m_keyword);
    QStringList keys = QStringList::split(QChar(' '), m_keyword);
    QString words("");
    char *list = 0;
    tagFileItemStruct *results[GDK_MAX_PACKS];
    for (int i = 0; i < GDK_MAX_PACKS; i++)
        results[i] = 0;
    bool found = false;
    for (ulong p = 0; p < m_packCount; p++) {
        initEngine(m_packFiles[p]);
        // Every keyword with the pack's synonyms of it.
        m_keyword = "";
        for (uint i = 0; i < keys.count(); i++) {
            int n = NK2_NOH_GetThesList(QTextCodec::codecForName("GBK")->fromUnicode(keys[i]), &list);
            if (n == -1)
                break;
            if (keys.count() == 0)
                m_keyword = keys[i];
            else
                (m_keyword += QString(" ")) += keys[i];
            if (n) {
                (m_keyword += QString(" ")) += QTextCodec::codecForName("GBK")->toUnicode(list);
                m_keyword.replace(QRegExp(QString("\t")), QString(" "));
                if (list) {
                    free(list);
                    list = 0;
                }
            }
            if (words.isEmpty())
                words = m_keyword;
            else
                (words += QString(" ")) += m_keyword;
        }
        if (m_type == EIT_SENIOR)
            found = searchSenior();
        else
            found = searchNormal();
        if (!found)
            break;
        m_ends[p] = NK2_GDK_GetResult(m_count, &results[p]);
        if (m_ends[p] == (ulong)-1) {
            found = false;
            break;
        }
        if (m_ends[p] != 0)
            m_found[p] = 1;
        else
            m_found[p] = 0;
        s_total += m_ends[p];
        s_pos = 0;
        NK2_NOH_Unload();
    }
    wait->stop();
    delete wait;
    if (!found) {
        m_results.clear();
        m_textView->setText(QTextCodec::codecForName("GBK")->toUnicode(
                NK2_NOH_GetLastErrorString()), QString::null);
        NK2_NOH_Unload();
        m_count = 0;
        s_total = 0;
        s_pos = 0;
        for (ulong i = 0; i < m_packCount; i++) {
            m_ends[i] = 0;
            if (results[i]) {
                free(results[i]);
                results[i] = 0;
            }
        }
    } else {
        if (m_type == EIT_SENIOR) {
            m_count = s_total;
        } else {
            m_count = GetResult(s_total, results, &s_results);
            setResultList(s_results, m_count);
        }
        for (ulong i = 0; i < m_packCount; i++) {
            if (results[i]) {
                free(results[i]);
                results[i] = 0;
            }
        }
        if (m_count != 0) {
            for (ulong i = 1; i < m_packCount; i++)
                m_ends[i] += m_ends[i - 1];
            m_keyword = words;
            startShowPage();
            return;
        }
        QString text = tr("没有找到:") + "<br>" + keyword;
        text.insert(0, QString("<font size=\"5\">"));
        text += QString("</font>");
        m_textView->setText(text, QString::null);
    }
}

void HBResult::procPageGoTo()
{
    showPage(m_spinPage->value() - 1);
}

void HBResult::procPageLast()
{
    showPage(m_pageCount - 1);
}

void HBResult::procPageDown()
{
    showPage(m_curPage + 1);
}

void HBResult::procPageUp()
{
    showPage(m_curPage - 1);
}

void HBResult::procPageFirst()
{
    showPage(0);
}

void HBResult::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    switch (e->key()) {
    case Key_Left:
        showPage(m_curPage - 1);
        break;
    case Key_Right:
        showPage(m_curPage + 1);
        break;
    }
    NK2Window::keyPressEvent(e);
}
