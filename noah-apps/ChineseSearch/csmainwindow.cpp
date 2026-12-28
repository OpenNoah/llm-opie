// CSMainWindow (see csmainwindow.h).

#include "csmainwindow.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#endif
#include <qlistbox.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include <qpe/applnk.h>
#include <qpe/global.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "nk2lineedit.h"
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include "nk2config.h"
#include "nk2noh.h"
#include "cspublic.h"
#include "hbresult.h"
#include "wsdatapackview.h"
#include "csbookmark.h"
#include "csviewmenu.h"
#include "csadvanced.h"
#include <qlayout.h>

// The widgets' places on the background picture.
static QRect s_inputRect(24, 50, 154, 23);
static QRect s_btnDownRect(178, 50, 23, 23);
static QRect s_listRect(23, 74, 179, 92);
static QPoint s_btnSearchPos(203, 46);
static QPoint s_btnAdvancedPos(25, 75);
static QPoint s_btnViewMenuPos(100, 75);
static QPoint s_btnBookmarkPos(175, 75);
static QColor s_linkColor(Qt::blue);
QString PLEASE_INPUT_KEYWORD("Please Input KeyWord");
// csdata.conf keys
static QString s_keyFontSize("FontSize");
static QString s_keyKeywordList("KeywordList");     // the history, tab-separated
static QPoint s_btnHelpPos(108, 140);               // unused

void CSMainWindow::resizeEvent(QResizeEvent *e)
{
    m_btnAdvanced->update();
    m_btnViewMenu->update();
    m_btnBookmark->update();
#ifdef NOAH_HOST_RESIZE
    const QPoint d((width() - 320) / 2, 0);
    setBackgroundPixmap(hbBackground(QString("background"), width(), height()));
    m_btnSearch->move(s_btnSearchPos + d);
    m_btnAdvanced->move(s_btnAdvancedPos + d);
    m_btnViewMenu->move(s_btnViewMenuPos + d);
    m_btnBookmark->move(s_btnBookmarkPos + d);
    m_input->move(s_inputRect.topLeft() + d);
    m_btnDown->move(s_btnDownRect.topLeft() + d);
    m_list->move(s_listRect.topLeft() + d);
#endif
    NK2Window::resizeEvent(e);
}

void CSMainWindow::hideLemmaList()
{
    if (m_list->isVisible()) {
        m_list->hide();
        m_input->setFocus();
        Global::showInputMethod();
    }
}

void CSMainWindow::keyPressEvent(QKeyEvent *e)
{
    if (e) {
        if (e->key() == Key_Escape) {
            if (m_list->isVisible()) {
                hideLemmaList();
                return;
            }
            if (m_input->text() != "") {
                m_input->setText(QString(""));
                m_input->setFocus();
                return;
            }
        } else if (e->key() == Key_Enter && !m_list->isVisible()) {
            procBtnSearchClicked();
        }
        NK2Window::keyPressEvent(e);
    }
}

void CSMainWindow::mousePressEvent(QMouseEvent *e)
{
    NK2Window::mousePressEvent(e);
    hideLemmaList();
}

void CSMainWindow::procAdvancedSearch()
{
    hideLemmaList();
    CSAdvanced::showWindow(this);
}

void CSMainWindow::procViewByMenu()
{
    hideLemmaList();
    CSViewMenu::showWindow(m_title, this);
}

void CSMainWindow::procViewPackInfo()
{
    WSDataPackView::showInfo(this, 0);
}

void CSMainWindow::slotInputBoxFocusIn()
{
    if (m_list->isVisible())
        Global::hideInputMethod();
}

void CSMainWindow::lineEditKeyPressed(QKeyEvent *e)
{
    if (e && (e->key() == Key_Up || e->key() == Key_Down)) {
        showLemmaList();
        m_list->setFocus();
    }
}

void CSMainWindow::procBtnDownClicked()
{
    showLemmaList();
}

void CSMainWindow::procListClicked()
{
    if (!m_list->text(m_list->currentItem()).isEmpty())
        m_input->setText(m_list->text(m_list->currentItem()));
    m_list->hide();
    m_input->setFocus();
}

void CSMainWindow::showLemmaList()
{
    if (m_list->count()) {
        if (m_list->isVisible()) {
            m_list->setFocus();
            return;
        }
        m_list->show();
        int index = 0;
        for (int i = 0; i < m_list->numRows(); i++) {
            if (m_list->text(i) == m_input->text()) {
                index = i;
                break;
            }
        }
        m_list->setCurrentItem(index);
        Global::hideInputMethod();
    }
}

void CSMainWindow::readConfig()
{
    NK2Config cfg(CS_SETTINGS_PATH + "csdata.conf");
    QString value("");
    value = cfg.readEntry(s_keyFontSize);
    HBResult::setFontSize(value.toUInt());
    value = cfg.readEntry(s_keyKeywordList);
    m_history = QStringList::split(QChar('\t'), value);
}

void CSMainWindow::saveConfig()
{
    NK2Config cfg(CS_SETTINGS_PATH + "csdata.conf");
    cfg.writeEntry(s_keyFontSize, QString::number(HBResult::getFontSize()));
    QString list("");
    for (uint i = 0; i < m_history.count(); i++)
        list += m_history[i] + "\t";
    cfg.writeEntry(s_keyKeywordList, list);
    cfg.write(QString::null);
#ifndef NOAH_NO_SYNC     // host builds: no flush
    sync();
#endif
}

void CSMainWindow::initUI()
{
    readConfig();
    setCaption(m_title);
    m_unused1 = 0;
    m_unused2 = 0;
    setBackgroundPixmap(csLoadPixmap(QString("background")));
    m_btnSearch = new NK2SkinButton(this, csLoadPixmap(QString("search_button")),
                                    csLoadPixmap(QString("search_button_clk")),
                                    csLoadPixmap(QString("search_button_gry")), QString(""));
    m_btnSearch->move(s_btnSearchPos);
    m_btnSearch->setDefault(true);
    connect(m_btnSearch, SIGNAL(clicked()), this, SLOT(procBtnSearchClicked()));
    m_btnAdvanced = new NK2SkinButton(this, QIconSet(), tr("Advanced"));
    m_btnAdvanced->setTextColor(s_linkColor);
    m_btnAdvanced->setTextUnderLine(true);
    m_btnAdvanced->move(s_btnAdvancedPos);
    connect(m_btnAdvanced, SIGNAL(clicked()), this, SLOT(procAdvancedSearch()));
    m_btnViewMenu = new NK2SkinButton(this, QIconSet(), tr("View Menu"));
    m_btnViewMenu->setTextColor(s_linkColor);
    m_btnViewMenu->setTextUnderLine(true);
    m_btnViewMenu->move(s_btnViewMenuPos);
    connect(m_btnViewMenu, SIGNAL(clicked()), this, SLOT(procViewByMenu()));
    m_btnBookmark = new NK2SkinButton(this, QIconSet(), tr("Bookmark"));
    m_btnBookmark->setTextColor(s_linkColor);
    m_btnBookmark->setTextUnderLine(true);
    m_btnBookmark->move(s_btnBookmarkPos);
    connect(m_btnBookmark, SIGNAL(clicked()), this, SLOT(procMyBookmark()));
    m_input = new NK2LineEdit(this, 0);
    m_input->setFrame(false);
    m_input->setGeometry(s_inputRect);
    m_input->setMaxLength(128);
    QFont inputFont(m_input->font());
    inputFont.setPointSize(16);
    m_input->setFont(inputFont);
    m_input->setDefInputMethods(0x1b, 8);
    connect(m_input, SIGNAL(focusIn()), this, SLOT(slotInputBoxFocusIn()));
    connect(m_input, SIGNAL(doubleClicked()), this, SLOT(showLemmaList()));
    connect(m_input, SIGNAL(clicked()), this, SLOT(hideLemmaList()));
    connect(m_input, SIGNAL(keyPressed(QKeyEvent *)), this, SLOT(lineEditKeyPressed(QKeyEvent *)));
    m_btnDown = new NK2SkinButton(this, csLoadPixmap(QString("pulldown")),
                                  csLoadPixmap(QString("pulldown_clk")),
                                  csLoadPixmap(QString("pulldown_gry")), QString(""));
    m_btnDown->setGeometry(s_btnDownRect);
    connect(m_btnDown, SIGNAL(clicked()), this, SLOT(procBtnDownClicked()));
    m_btnHelp = 0;
    m_list = new QListBox(this, 0, 0);
    m_list->setGeometry(s_listRect);
    m_list->hide();
    connect(m_list, SIGNAL(clicked(QListBoxItem *)), this, SLOT(procListClicked(void)));
    connect(m_list, SIGNAL(doubleClicked(QListBoxItem *)), this, SLOT(procListClicked(void)));
    connect(m_list, SIGNAL(returnPressed(QListBoxItem *)), this, SLOT(procListClicked(void)));
    for (uint i = 0; i < m_history.count(); i++)
        m_list->insertItem(m_history[i], -1);
    if (m_list->numRows() < 1)
        m_btnDown->setEnabled(false);
    setFocusProxy(m_input);
    showMaximized();
}

CSMainWindow::CSMainWindow(const QString &title, QWidget *parent, const char *name)
    : NK2Window(parent, "mainwindow", 0, 0), m_title(title)
{
    initUI();
}

void CSMainWindow::procHelp()
{
    char pack[256] = "";
    tagFileItemStruct item;
    if (!NK2_NOH_GetHelpFile(pack, &item)) {
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null,
                                   QTextCodec::codecForName("GBK")->toUnicode("未发现演示文件！"));
        return;
    }
#ifdef NOAH_HOST_PORT           // also without the desktop
    noahLaunch("neplayer", QTextCodec::codecForName("gbk")->toUnicode(pack),
               QString("%1 %2 0").arg(item.offset).arg(item.size));
    return;
#endif
    AppLnk lnk(QPEApplication::qpeDir() + "apps2/undisplay/" + "neplayer.desktop");
    if (lnk.isValid()) {
        Global::terminate(&lnk);
        QString cmd = QString("%1######%2######%3######%4######%5").arg(lnk.exec())
                          .arg(QTextCodec::codecForName("gbk")->toUnicode(pack))
                          .arg(item.offset).arg(item.size).arg(0);
        Global::xxExecute(cmd);
    } else {
        char cmd[500];
        memset(cmd, 0, sizeof(cmd));
        sprintf(cmd, "neplayer######%s######%d######%d######%d", pack, item.offset, item.size, 0);
        Global::xxExecute(QTextCodec::codecForName("gbk")->toUnicode(cmd));
    }
}

CSMainWindow::~CSMainWindow()
{
    saveConfig();
    HBResult::freeWindow();
    if (m_unused1) {
        delete m_unused1;
        m_unused1 = 0;
    }
    if (m_unused2) {
        delete m_unused2;
        m_unused2 = 0;
    }
    if (m_input) {
        delete m_input;
        m_input = 0;
    }
    if (m_list) {
        delete m_list;
        m_list = 0;
    }
    if (m_btnSearch) {
        delete m_btnSearch;
        m_btnSearch = 0;
    }
    if (m_btnAdvanced) {
        delete m_btnAdvanced;
        m_btnAdvanced = 0;
    }
    if (m_btnViewMenu) {
        delete m_btnViewMenu;
        m_btnViewMenu = 0;
    }
    if (m_btnBookmark) {
        delete m_btnBookmark;
        m_btnBookmark = 0;
    }
    if (m_btnDown) {
        delete m_btnDown;
        m_btnDown = 0;
    }
}

bool CSMainWindow::checkInput()
{
    // RE: same behaviour, not instruction-identical: block order and registers.
    QString text = m_input->text();
    text.replace(QRegExp(QString("[!-/:-@\\[-`{-\x80]"), true, false), QString(""));
    text = text.stripWhiteSpace();
    if (text != m_input->text())
        m_input->setText(text);
    if (!text.isEmpty()) {
        m_history.remove(text);
        uint count = m_history.count();
        uint n = count - 1;
        if (count < 10)
            n = count;
        else
            m_history.remove(m_history[n]);
        count = n;
        m_history.prepend(text);
        m_list->clear();
        for (uint i = 0; i < count + 1; i++)
            m_list->insertItem(m_history[i], -1);
        m_btnDown->setEnabled(true);
        return true;
    } else {
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, tr(PLEASE_INPUT_KEYWORD.latin1()));
        return false;
    }
}

void CSMainWindow::procBtnSearchClicked()
{
    hideLemmaList();
    if (checkInput())
        HBResult::showWindow(HBResult::EIT_NORMAL, m_input->text(), this, 0);
}

void CSMainWindow::procMyBookmark()
{
    hideLemmaList();
    CSBookmark::showWindow(this);
}
