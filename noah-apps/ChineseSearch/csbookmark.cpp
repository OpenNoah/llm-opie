// CSBookmark (see csbookmark.h).

#include "csbookmark.h"
#include <qlistview.h>
#include <qheader.h>
#include <qtextcodec.h>
#include <qstringlist.h>
#include <qpe/qpeapplication.h>
#include <unistd.h>
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include "cspublic.h"
#include "hbresult.h"
#include <qpe/applnk.h>

CSBookmark *CSBookmark::s_pWindow = 0;

void CSBookmark::showWindow(QWidget *parent)
{
    s_pWindow = new CSBookmark(parent, 0);
    s_pWindow->exec(true);
    if (s_pWindow) {
        delete s_pWindow;
        s_pWindow = 0;
    }
}

void CSBookmark::procDelete()
{
    QListViewItem *item = m_list->currentItem();
    if (!item)
        return;
    if (NK2MessageBox::query(QString(""), tr("Do you want to delete this item?"), tr("Yes"),
                             tr("No"), this, 0)) {
        QString key;
        if (m_showingBooks) {
            key = item->text(1);
            m_config.removeGroup(key);
        } else {
            key = item->text(0);
            m_config.setGroup(m_group);
            m_config.removeEntry(key);
        }
        QListViewItem *above = item->itemAbove();
        m_list->removeItem(item);
        if (above)
            m_list->setSelected(above, true);
    }
    m_config.write(QString::null);
#ifndef NOAH_NO_SYNC     // host builds: no flush
    sync();
#endif
}

void CSBookmark::procClear()
{
    if (m_list->childCount() <= 0)
        return;
    if (NK2MessageBox::query(QString(""), tr("Do you want to clear all items?"), tr("Yes"),
                             tr("No"), this, 0)) {
        if (m_showingBooks)
            m_config.removeAllGroup();
        else
            m_config.removeGroup(m_group);
        m_list->clear();
    }
    m_config.write(QString::null);
#ifndef NOAH_NO_SYNC     // host builds: no flush
    sync();
#endif
}

void CSBookmark::initTitleWidgets()
{
    // RE: declared in this order, the arrays land icons first as in the binary.
    static const char *tips[3] = { "delete", "clear", "escape" };
    static const char *icons[3] = { "delete", "clear", "up" };
    for (int i = 0; i < 3; i++) {
        m_titleButtons[i] = new NK2SkinButton(customBar(),
                csLoadPixmap(QString(icons[i])),
                csLoadPixmap(QString(icons[i]) + "_clk"),
                csLoadPixmap(QString(icons[i]) + "_gry"),
                tr(tips[i]));
        connect(m_titleButtons[i], SIGNAL(clicked()), this, SLOT(procTitleButtonClicked()));
    }
}

void CSBookmark::loadBookmarks(const QString &group)
{
    QStringList parts = QStringList::split(',', group);
    bool ok;
    m_file.offset = parts[0].toUInt(&ok);
    if (!ok) {
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, tr("Sorry, Not found this book!"));
        return;
    }
    m_file.size = parts[1].toUInt(&ok);
    if (m_selectMode)
        m_titleButtons[2]->hide();
    else
        m_titleButtons[2]->show();
    m_list->clear();
    m_list->setSorting(1, true);
    m_config.setGroup(group);
    QStringList keys = m_config.readGroupKeys(QString::null);
    uint count = keys.count();
    if (count > 10)
        count = 10;
    QString value("");
    for (uint i = 0; i < count; i++) {
        value = m_config.readEntry(keys[i]);
        value.stripWhiteSpace();    // RE: vendor: the result is not used
        int n = 12 - value.length();
        for (int j = 0; j < n; j++)
            value.insert(0, QString("0"));
        QListViewItem *item = new QListViewItem(m_list, keys[i], value);
        item->setPixmap(0, m_markPix);
        if (i == 0)
            m_list->setSelected(item, true);
    }
    m_showingBooks = false;
    setName("marklist");
}

void CSBookmark::loadBookName()
{
    // RE: same behaviour, not instruction-identical: one inlined list destructor.
    m_titleButtons[2]->hide();
    m_list->clear();
    m_list->setSorting(0, true);
    QStringList groups = m_config.groupList();
    QStringList parts;
    QString name;
    char buf[256] = "";
    for (uint i = 0; i < groups.count(); i++) {
        parts = QStringList::split(',', groups[i]);
        bool ok;
        ulong offset = parts[0].toUInt(&ok);
        if (!ok)
            continue;
        parts[1].toUInt(&ok);
        if (!ok)
            continue;
        ok = NK2_NOH_GetFileName(offset, buf) != 0;
        if (!ok)
            continue;
        name = QTextCodec::codecForName("GBK")->toUnicode(buf);
        if (!ok || m_config.groupIsEmpty(groups[i]))
            continue;
        QListViewItem *item = new QListViewItem(m_list, name, groups[i]);
        item->setPixmap(0, m_folderPix);
        if (m_group == groups[i])
            m_list->setSelected(item, true);
    }
    if (!m_list->selectedItem())
        m_list->setSelected(m_list->firstChild(), true);
    m_showingBooks = true;
    setName("bookmark");
}

CSBookmark::CSBookmark(QWidget *parent, const char *name)
    : NK2Window(parent, "bookmark", 0, 0), m_group(""), m_selectMode(false)
{
    initUI();
}

void CSBookmark::procTitleButtonClicked()
{
    int i;
    for (i = 0; i < 3; i++) {
        if (sender() == m_titleButtons[i])
            break;
    }
    switch (i) {
    case 0:
        procDelete();
        break;
    case 1:
        procClear();
        break;
    case 2:
        if (!m_showingBooks)
            loadBookName();
        break;
    }
}

void CSBookmark::refresh()
{
    if (m_showingBooks)
        loadBookName();
    else
        loadBookmarks(m_group);
}

int CSBookmark::add(tagFileItemStruct item, const QString &name, ulong pos, ulong fontSize)
{
    NK2Config *cfg;
    if (!s_pWindow)
        cfg = new NK2Config(g_strBookmarkName);
    else
        cfg = &s_pWindow->m_config;
    QString group = QString("%1,%2").arg(item.offset).arg(item.size);
    cfg->setGroup(group);
    QStringList keys = cfg->readGroupKeys(QString::null);
    if (keys.count() > 9)
        cfg->removeEntry(keys.last());
    cfg->writeEntry(name, QString("%1\t%2").arg(pos).arg(fontSize));
    cfg->write(QString::null);
#ifndef NOAH_NO_SYNC     // host builds: no flush
    sync();
#endif
    if (!s_pWindow)
        delete cfg;
    else
        s_pWindow->refresh();
    return 1;
}

void CSBookmark::initUI()
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    m_file.offset = (nk2_ulong32)-1;
    m_file.size = (nk2_ulong32)-1;
    m_config.load(g_strBookmarkName);
    setCaption(tr("My Bookmark"));
    initTitleWidgets();
    m_list = new QListView(this, 0);
    setCentralWidget(m_list);
    setFocusProxy(m_list);
    m_list->header()->hide();
    m_list->addColumn(QString("Name"));
    m_list->addColumn(QString("Attr"));
    m_list->setAllColumnsShowFocus(true);
    m_list->setHScrollBarMode(QScrollView::AlwaysOff);
    m_list->setColumnWidth(0, 320);
    m_list->setColumnWidth(1, 0);
    m_list->setColumnWidthMode(1, QListView::Manual);
    m_list->setSelectionMode(QListView::Single);
    QFont font(m_list->font());
    font.setPointSize(16);
    m_list->setFont(font);
    connect(m_list, SIGNAL(clicked(QListViewItem *)), this, SLOT(procItemClicked(QListViewItem *)));
    connect(m_list, SIGNAL(doubleClicked(QListViewItem *)), this, SLOT(procItemClicked(QListViewItem *)));
    connect(m_list, SIGNAL(returnPressed(QListViewItem *)), this, SLOT(procItemClicked(QListViewItem *)));
    m_folderPix = csLoadPixmap(QString("folder"));
    m_markPix = csLoadPixmap(QString("bookmark"));
    if (m_selectMode)
        loadBookmarks(m_group);
    else
        loadBookName();
}

void CSBookmark::procItemClicked(QListViewItem *item)
{
    if (!item)
        return;
    if (m_showingBooks) {
        m_group = item->text(1);
        loadBookmarks(m_group);
        return;
    }
    QString value = item->text(1);
    QStringList parts = QStringList::split('\t', value);
#ifndef __mips__
    if (parts.count() < 2)          // vendor: not looked at
        return;
#endif
    ulong pos = parts[0].toUInt();
    ulong fontSize = parts[1].toUInt();
    if (m_file.offset != (nk2_ulong32)-1) {
        m_config.write(QString::null);
        HBResult::setFontSize(fontSize);
        HBResult::setTextPosition(pos);
        if (m_selectMode)
            close();
        else
            HBResult::showWindow(QString(""), m_file, this, 0);
    }
}

CSBookmark::CSBookmark(const QString &group, QWidget *parent, const char *name)
    : NK2Window(parent, "bookmark", 0, 0), m_group(group), m_selectMode(true)
{
    initUI();
}

tagFileItemStruct CSBookmark::selectFromBook(const QString &group, QWidget *parent)
{
    if (s_pWindow) {
        delete s_pWindow;
        s_pWindow = 0;
    }
    s_pWindow = new CSBookmark(group, parent, 0);
    s_pWindow->exec(true);
    tagFileItemStruct file = s_pWindow->m_file;
    delete s_pWindow;
    s_pWindow = 0;
    return file;
}

void CSBookmark::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    if ((e->key() == Key_Escape || e->key() == Key_Return) && !m_showingBooks) {
        loadBookName();
        return;
    }
    NK2Window::keyPressEvent(e);
}

CSBookmark::~CSBookmark()
{
    HBResult::freeWindow();
}
