#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include <qpe/config.h>
#include <qfile.h>
#include <qheader.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include "nk2skinbutton.h"
#include "wdjksearcherwin.h"
#include "wdjktextview.h"
#include "wdjkwaiting.h"
#include "wdjkdictanalyze.h"
#include "cmsgforwindow.h"
#include "cmsgwindow.h"
#include "wdjkglobal.h"

extern WDJKTextView *g_pTextView;       // main.cpp
extern int transferNum;

QString DICTPATH = QString::fromLocal8Bit("/mnt/UsrDisk/搜学/句子搜学/无敌句库1000.ssl");

WDJKSearcherWin::WDJKSearcherWin(QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, WType_TopLevel, TRUE)
{
    initUI();
    m_timer = 0;
}

WDJKSearcherWin::~WDJKSearcherWin()
{
    if (m_pListViewMenu) {
        delete m_pListViewMenu;
        m_pListViewMenu = 0;
    }
    if (m_pDownPullButton) {
        delete m_pDownPullButton;
        m_pDownPullButton = 0;
    }
    WDJKDictAnalyze::clear();
    for (unsigned int i = 0; i < SentencePages.size(); i++)
        WDJKDictAnalyze::DeleteVTSentence(SentencePages[i]);
    SentencePages.clear();
    Global::hideInputMethod();
    destory_threadvariable();
    dlclose(ghandle);
}

void WDJKSearcherWin::paintEvent(QPaintEvent *e)
{
    QWidget::paintEvent(e);
}

void WDJKSearcherWin::showEvent(QShowEvent *e)
{
    QWidget::showEvent(e);
    m_timer = startTimer(10);
}

// The first look at the library comes when the window is there.
void WDJKSearcherWin::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == m_timer) {
        killTimers();
        QString path;
        Config cfg("wdjk");
        cfg.setGroup("wdjkpath");
        QString saved = cfg.readEntry("path");
        if (!saved.isEmpty()) {
            path = cfg.readEntry("path");
        } else {
            cfg.writeEntry("path", DICTPATH);
            cfg.write();
            cfg.write("/Settings/wdjk.conf");
#ifndef NOAH_HOST_PORT
            system("sync");
#endif
            path = cfg.readEntry("path");
        }
        if (!QFile::exists(path)) {
            CMsgWindow msg(this);
            if (msg.exec() != QDialog::Accepted)
                close();
        } else {
            DICTPATH = path;
        }
    }
}

void WDJKSearcherWin::initUI()
{
    setCaption(tr("句子搜学"));
    setName("SearchWindow");
    clearWFlags(WStyle_Minimize);
    setFixedSize(320, 214);
    setBackgroundPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "background.png"));
    m_pKeyWord = 0;
    m_pItem = 0;

    QVBoxLayout *layout = new QVBoxLayout(this, 0);
    layout->addSpacing(48);
    QHBoxLayout *row = new QHBoxLayout(layout);
    QSpacerItem *below = new QSpacerItem(0, 0, QSizePolicy::Minimum, QSizePolicy::Expanding);
    layout->addItem(below);
    QSpacerItem *left = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);
    row->addItem(left);

    m_pLineEdit = new WDJKLineEdit(this);
    m_pLineEdit->setCursorPosition(0);
    m_pLineEdit->setFrame(FALSE);
    m_pLineEdit->setFixedWidth(159);
    m_pLineEdit->setFixedHeight(25);
    m_pLineEdit->setDefInputMethods(31, 0);
    connect(m_pLineEdit, SIGNAL(returnPressed()), this, SLOT(clickedSearch()));
    connect(m_pLineEdit, SIGNAL(pressed()), this, SLOT(clickedSearch()));
    connect(m_pLineEdit, SIGNAL(clickKeyEscape()), this, SLOT(windowsClose()));
    connect(m_pLineEdit, SIGNAL(clickLineEdit()), this, SLOT(closeListView()));
    row->addWidget(m_pLineEdit, 0, 4);
    row->addSpacing(22);

    NK2SkinButton *search = new NK2SkinButton(this, QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "button.png"),
                                              QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "button.png"),
                                              QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "button_gry.png"),
                                              tr("搜索"));
    connect(search, SIGNAL(clicked()), this, SLOT(clickedSearch()));
    row->addWidget(search, 0, AlignLeft | AlignVCenter);
    NK2SkinButton *clear = new NK2SkinButton(this, QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "button.png"),
                                             QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "button.png"),
                                             QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "button_gry.png"),
                                             tr("清空"));
    connect(clear, SIGNAL(clicked()), this, SLOT(clickedClearBt()));
    row->addWidget(clear, 0, AlignLeft | AlignVCenter);
    QSpacerItem *right = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);
    row->addItem(right);
#ifdef NOAH_HOST_RESIZE         // placed once; then they follow the picture
    layout->activate();
    delete layout;
#endif

    m_pDownPullButton = 0;
    m_pListViewMenu = 0;
    m_pDownPullButton = new QPushButton(this);
    if (m_pDownPullButton == 0)
        printf("m_pDownPullButton constructed Failed~~\n");
    m_pDownPullButton->setGeometry(182, 51, 19, 19);
    m_pListViewMenu = new QListView(this);
    if (m_pListViewMenu == 0)
        printf("m_pListViewMenu constructed Failed~~\n");
    m_pListViewMenu->setGeometry(22, 74, 181, 80);
    m_pListViewMenu->setSorting(-1);
    m_pListViewMenu->addColumn(tr("title"));
    m_pListViewMenu->setColumnWidth(0, 177);
    m_pListViewMenu->header()->hide();
    m_pListViewMenu->hide();
    connect(m_pListViewMenu, SIGNAL(clicked(QListViewItem *)), this, SLOT(cpStrAndHideListView(QListViewItem *)));

    Config cfg("wdjk");
    cfg.setGroup("wdjkKeyword");
    QString saved = cfg.readEntry("keyword");
    QString keywords = "";
    if (!saved.isEmpty())
        keywords = cfg.readEntry("keyword");
    listViewValue(keywords);
}

// keywords: each followed by "<br>"
void WDJKSearcherWin::listViewValue(QString &keywords)
{
    QString rest(keywords);
    int num = rest.contains("<br>");
    if (num != 0) {
        for (int i = 0; i < num; i++) {
            int pos = rest.find("<br>") + 4;
            if (pos != -1) {
                QString keyword = rest.left(pos - 4);
                m_pItem = new QListViewItem(m_pListViewMenu);
                m_pItem->setText(0, keyword);
            }
            rest = rest.right(rest.length() - pos);
        }
        m_pListViewMenu->setCurrentItem(m_pListViewMenu->firstChild());
    }
    if (m_pListViewMenu->childCount() == 0) {
        m_pDownPullButton->setPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "pulldown_gry.png"));
    } else {
        m_pDownPullButton->setPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "pulldown.png"));
        connect(m_pDownPullButton, SIGNAL(pressed()), this, SLOT(clickPixmapForButton()));
        connect(m_pDownPullButton, SIGNAL(released()), this, SLOT(PixmapForButton()));
        connect(m_pDownPullButton, SIGNAL(clicked()), this, SLOT(showListView()));
    }
}

void WDJKSearcherWin::PixmapForButton()
{
    m_pDownPullButton->setPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "pulldown.png"));
}

void WDJKSearcherWin::clickPixmapForButton()
{
    m_pDownPullButton->setPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "pulldown_clk.png"));
}

void WDJKSearcherWin::showListView()
{
    Global::hideInputMethod();
    m_pListViewMenu->show();
}

void WDJKSearcherWin::closeListView()
{
    m_pListViewMenu->hide();
}

void WDJKSearcherWin::cpStrAndHideListView(QListViewItem *item)
{
    if (item == 0) {
        m_pListViewMenu->hide();
        return;
    }
    m_pLineEdit->setText(item->text(0));
    m_pListViewMenu->hide();
}

void WDJKSearcherWin::clickedSearch()
{
    if (m_pKeyWord) {
        delete[] m_pKeyWord;
        m_pKeyWord = 0;
    }
    m_pKeyWord = m_pLineEdit->getText();
    if (m_pKeyWord == 0) {
#ifdef NOAH_HOST_PORT
        CMsgForWindow msg(0, this);
#else
        CMsgForWindow msg(0);
#endif
        msg.exec();
        return;
    }
    m_pListViewMenu->hide();

    // the keyword goes to the top of the list, ten remain
    QListViewItem *item = m_pListViewMenu->firstChild();
    while (item != 0) {
        QString text = item->text(0);
        if (text == QTextCodec::codecForName("GBK")->toUnicode(m_pKeyWord)) {
            m_pListViewMenu->takeItem(item);
            break;
        }
        item = item->nextSibling();
    }
    m_pItem = new QListViewItem(m_pListViewMenu);
    m_pItem->setText(0, QTextCodec::codecForName("GBK")->toUnicode(m_pKeyWord));
    m_pListViewMenu->setCurrentItem(m_pListViewMenu->firstChild());
    int count = m_pListViewMenu->childCount();
    if (count > 10) {
        QListViewItemIterator it(m_pListViewMenu);
        it += count - 1;
        m_pListViewMenu->takeItem(it.current());
    }
    m_pListViewMenu->verticalScrollBar()->setValue(0);

#ifdef NOAH_HOST_PORT
    WDJKWaiting waiting(this);
#else
    WDJKWaiting waiting;
#endif
    waiting.setKeyWord(m_pKeyWord);
    waiting.exec();
    if (SentencePages.size() == 0)
        return;
    if (g_pTextView) {
        delete g_pTextView;
        g_pTextView = 0;
    }
    transferNum++;
    g_pTextView = new WDJKTextView(m_pKeyWord, this);
    if (g_pTextView == 0)
        printf("g_pTextView constructed Failed~~~\n");
    g_pTextView->showMaximized();
    g_pTextView->exec(FALSE);
    if (g_pTextView) {
        delete g_pTextView;
        g_pTextView = 0;
    }
    if (count == 0) {
        m_pDownPullButton->setPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "pulldown_gry.png"));
    } else {
        m_pDownPullButton->setPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "pulldown.png"));
#ifndef __mips__                // Vendor bug: connected once more with every search
        m_pDownPullButton->disconnect(this);
#endif
        connect(m_pDownPullButton, SIGNAL(pressed()), this, SLOT(clickPixmapForButton()));
        connect(m_pDownPullButton, SIGNAL(released()), this, SLOT(PixmapForButton()));
        connect(m_pDownPullButton, SIGNAL(clicked()), this, SLOT(showListView()));
    }
}

void WDJKSearcherWin::clickedClearBt()
{
    m_pLineEdit->clear();
    m_pLineEdit->setCursorPosition(0);
}

void WDJKSearcherWin::windowsClose()
{
    close();
}

void WDJKSearcherWin::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape)
        close();
    else
        QDialog::keyPressEvent(e);
}

void WDJKSearcherWin::closeEvent(QCloseEvent *e)
{
    if (m_pListViewMenu->childCount() != 0) {
        QString keywords = "";
        QListViewItem *item = m_pListViewMenu->firstChild();
        int num = 1;
        while (item != 0 && num != 11) {
            QString text = item->text(0);
            if (!text.isEmpty())
                keywords = text + "<br>" + keywords;
            item = item->nextSibling();
            num++;
        }
        Config cfg("wdjk");
        cfg.setGroup("wdjkKeyword");
        cfg.writeEntry("keyword", keywords);
        cfg.write();
        cfg.write("/Settings/wdjk.conf");
#ifndef NOAH_HOST_PORT
        system("sync");
#endif
    }
    QDialog::closeEvent(e);
}

void WDJKSearcherWin::ChildDlgClose()
{
    if (parentWidget())
        parentWidget()->showMaximized();
    for (unsigned int i = 0; i < SentencePages.size(); i++)
        WDJKDictAnalyze::DeleteVTSentence(SentencePages[i]);
    SentencePages.clear();
    if (m_pKeyWord)
        delete[] m_pKeyWord;
    m_pKeyWord = 0;
}
