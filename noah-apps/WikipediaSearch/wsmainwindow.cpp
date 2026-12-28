// WSMainWindow (see wsmainwindow.h).

#include "wsmainwindow.h"
#include <qlistbox.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qdir.h>
#include <qpe/qpeapplication.h>
#include <qpe/applnk.h>
#include <qpe/global.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "nmfilebrowser.h"
#include "nk2lineedit.h"
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include "nk2searchfiledialog.h"
#include "nk2config.h"
#include "nk2noh.h"
#include "hbresult.h"
#include "wsdatapackview.h"
#include "wsfavorites.h"
#include <qlayout.h>
#include <qhbox.h>
#include <qmessagebox.h>
#include <qtextbrowser.h>
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#endif
#ifdef NOAH_HOST_RESIZE
#include "hbpublic.h"
#endif

static const char s_usrDisk[] = "/mnt/UsrDisk";
static const char s_mmc[] = "/mnt/mmc";

// The widgets' places on the background picture.
static QRect s_inputRect(24, 50, 154, 23);
static QRect s_btnDownRect(178, 50, 23, 23);
static QRect s_listRect(23, 74, 179, 92);
static QRect s_btnEnterRect(203, 47, 55, 20);
static QRect s_btnSearchRect(262, 47, 55, 20);
static QString PLEASE_INPUT_KEYWORD("Please Input KeyWord");
// wsdata.conf keys
static QString s_keyFontSize("FontSize");
static QString s_keyDataName("DataName");
static QString s_keyKeywordList("KeywordList");     // the history, tab-separated
static QPoint s_btnHelpPos(108, 140);

void WSMainWindow::hideLemmaList()
{
    if (m_list->isVisible()) {
        m_list->hide();
        m_input->setFocus();
        Global::showInputMethod();
    }
}

void WSMainWindow::procViewPackInfo()
{
    WSDataPackView::showInfo(this, 0);
}

void WSMainWindow::showFavorites()
{
    hideLemmaList();
    WSFavorites::showWindow(this);
}

void WSMainWindow::closeEvent(QCloseEvent *e)
{
    NK2Window::closeEvent(e);
    QPEApplication::setInputMethodHint(this, QPEApplication::Normal);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
}

void WSMainWindow::mousePressEvent(QMouseEvent *e)
{
    NK2Window::mousePressEvent(e);
    hideLemmaList();
}

#ifdef NOAH_HOST_RESIZE
void WSMainWindow::resizeEvent(QResizeEvent *e)
{
    const QPoint d((width() - 320) / 2, 0);
    setBackgroundPixmap(hbBackground(QString("background"), width(), height()));
    m_btnEnter->move(s_btnEnterRect.topLeft() + d);
    m_btnSearch->move(s_btnSearchRect.topLeft() + d);
    m_input->move(s_inputRect.topLeft() + d);
    m_btnDown->move(s_btnDownRect.topLeft() + d);
    m_btnHelp->move(s_btnHelpPos + d);
    m_list->move(s_listRect.topLeft() + d);
    NK2Window::resizeEvent(e);
}
#endif

void WSMainWindow::slotInputBoxFocusIn()
{
    if (m_list->isVisible())
        Global::hideInputMethod();
}

// A pack found by the search in loadDataPack(): takes the first one.
void WSMainWindow::findAPackage(const QString &file)
{
    if (m_file.isEmpty()) {
        tagDataPackInfo info;
        if (NK2_NOH_FileIsType(file.local8Bit(), NOH_DATA_WIKI, &info))
            m_file = file;      // RE: vendor: nothing emits stopFindPackage()
    }
}

void WSMainWindow::showLemmaList()
{
    if (m_list->count()) {
        if (m_list->isVisible()) {
            m_list->setFocus();
            return;
        }
        int index = 0;
        for (int i = 0; i < m_list->numRows(); i++) {
            if (m_list->text(i) == m_input->text()) {
                index = i;
                break;
            }
        }
        m_list->setCurrentItem(index);
        m_list->show();
        Global::hideInputMethod();
    }
}

void WSMainWindow::procBtnDownClicked()
{
    showLemmaList();
}

void WSMainWindow::lineEditKeyPressed(QKeyEvent *e)
{
    if (e && (e->key() == Key_Up || e->key() == Key_Down)) {
        showLemmaList();
        m_list->setFocus();
    }
}

void WSMainWindow::procListClicked()
{
    if (!m_list->text(m_list->currentItem()).isEmpty())
        m_input->setText(m_list->text(m_list->currentItem()));
    hideLemmaList();
}

void WSMainWindow::doRead(const QString &name)
{
    tagFileItemStruct item = NK2_NOH_GetFileIndex(
            QTextCodec::codecForName("GBK")->fromUnicode(name).data());
    if (item.offset == (nk2_ulong32)-1)
        HBResult::showWindow(HBResult::EIT_NORMAL, name, this, 0);
    else
        HBResult::showWindow(QString(""), item, this, 0);
}

void WSMainWindow::initTitleWidgets()
{
    m_btnFavorites = new NK2SkinButton(customBar(), wsLoadPixmap(QString("favorites")),
                                       wsLoadPixmap(QString("favorites_clk")),
                                       wsLoadPixmap(QString("favorites_gry")), tr("favorites"),
                                       false, "favorites");
    connect(m_btnFavorites, SIGNAL(clicked()), this, SLOT(showFavorites()));
    m_unused3 = 0;
    m_unused2 = 0;
    m_unused1 = 0;
}

void WSMainWindow::readConfig()
{
    NK2Config cfg(WS_SETTINGS_PATH + WS_CONFIG_FILE);
    QString value("");
    value = cfg.readEntry(s_keyFontSize);
    HBResult::setFontSize(value.toUInt());
    value = cfg.readEntry(s_keyDataName);
    m_file = value;
    value = cfg.readEntry(s_keyKeywordList);
    m_history = QStringList::split(QChar('\t'), value);
}

void WSMainWindow::saveConfig()
{
    NK2Config cfg(WS_SETTINGS_PATH + WS_CONFIG_FILE);
    cfg.writeEntry(s_keyFontSize, QString::number(HBResult::getFontSize()));
    cfg.writeEntry(s_keyDataName, m_file);
    QString list("");
    for (uint i = 0; i < m_history.count(); i++)
        list += m_history[i] + "\t";
    cfg.writeEntry(s_keyKeywordList, list);
    cfg.write(QString::null);
#ifndef NOAH_NO_SYNC     // host builds: no flush
    sync();
#endif
}

void WSMainWindow::initUI()
{
    readConfig();
    if (!m_title.isEmpty())
        m_file = m_title;
    setCaption(m_file);
    initTitleWidgets();
    setBackgroundPixmap(wsLoadPixmap(QString("background")));
    m_btnEnter = new NK2SkinButton(this, wsLoadPixmap(QString("button")),
                                   wsLoadPixmap(QString("button_clk")),
                                   wsLoadPixmap(QString("button_gry")), tr("Enter Lemma"), true);
    m_btnEnter->setGeometry(s_btnEnterRect);
    m_btnEnter->setDefault(true);
    connect(m_btnEnter, SIGNAL(clicked()), this, SLOT(procBtnEnterClicked()));
    m_btnSearch = new NK2SkinButton(this, wsLoadPixmap(QString("button")),
                                    wsLoadPixmap(QString("button_clk")),
                                    wsLoadPixmap(QString("button_gry")), tr("Search"), true);
    m_btnSearch->setGeometry(s_btnSearchRect);
    connect(m_btnSearch, SIGNAL(clicked()), this, SLOT(procBtnSearchClicked()));
    m_input = new NK2LineEdit(this, 0);
    m_input->setFrame(false);
    m_input->setGeometry(s_inputRect);
    m_input->setMaxLength(128);
    QFont inputFont(m_input->font());
    inputFont.setPointSize(16);
    m_input->setFont(inputFont);
    m_input->setDefInputMethods(0x1f, 8);
    connect(m_input, SIGNAL(focusIn()), this, SLOT(slotInputBoxFocusIn()));
    connect(m_input, SIGNAL(doubleClicked()), this, SLOT(showLemmaList()));
    connect(m_input, SIGNAL(clicked()), this, SLOT(hideLemmaList()));
    connect(m_input, SIGNAL(keyPressed(QKeyEvent *)), this, SLOT(lineEditKeyPressed(QKeyEvent *)));
    m_btnHelp = new NK2SkinButton(this, QIconSet(), tr("--Flash Demo--"));
    m_btnHelp->setTextColor(Qt::red);
    m_btnHelp->setTextUnderLine(true);
    m_btnHelp->move(s_btnHelpPos);
    QFont helpFont(m_btnHelp->font());
    helpFont.setPixelSize(16);
    m_btnHelp->setFont(helpFont);
    connect(m_btnHelp, SIGNAL(clicked()), this, SLOT(procHelp()));
    m_btnDown = new NK2SkinButton(this, wsLoadPixmap(QString("pulldown")),
                                  wsLoadPixmap(QString("pulldown_clk")),
                                  wsLoadPixmap(QString("pulldown_gry")), QString(""));
    m_btnDown->setGeometry(s_btnDownRect);
    connect(m_btnDown, SIGNAL(clicked()), this, SLOT(procBtnDownClicked()));
    m_list = new QListBox(this, 0, 0);
    m_list->setGeometry(s_listRect);
    m_list->hide();
    connect(m_list, SIGNAL(clicked(QListBoxItem *)), this, SLOT(procListClicked(void)));
    connect(m_list, SIGNAL(doubleClicked(QListBoxItem *)), this, SLOT(procListClicked(void)));
    connect(m_list, SIGNAL(returnPressed(QListBoxItem *)), this, SLOT(procListClicked(void)));
    if (m_history.count() > 0) {
        for (uint i = 0; i < m_history.count(); i++)
            m_list->insertItem(m_history[i], -1);
    }
    if (m_list->numRows() < 1)
        m_btnDown->setEnabled(false);
    setFocusProxy(m_input);
    m_unused4 = 0;
    showMaximized();
}

WSMainWindow::WSMainWindow(const QString &title, QWidget *parent, const char *name)
    : NK2Window(parent, "mainwindow", 0, 0)
{
    m_title = title;
    initUI();
}

WSMainWindow::WSMainWindow(QWidget *parent, const char *name)
    : NK2Window(parent, "mainwindow", 0, 0), m_title("")
{
    initUI();
}

// Opens the pack m_file; without one, looks for a pack on the card and the user disk.
void WSMainWindow::loadDataPack()
{
    if (!QDir().exists(m_file, true)) {
        m_file = "";
        NK2SearchFileDialog *dlg = new NK2SearchFileDialog(this, 0);
        connect(dlg, SIGNAL(oneFileHaveFound(const QString &)),
                this, SLOT(findAPackage(const QString &)));
        connect(this, SIGNAL(stopFindPackage()), dlg, SLOT(stop()));
        QStringList list;
        list.append(QString(s_mmc));
        list.append(QString(s_usrDisk));
        dlg->start(list, QString(".ssl"));
        dlg->exec();
        delete dlg;
    }
    if (m_file.isEmpty()) {
        QString msg = QTextCodec::codecForName("GBK")->toUnicode(
#ifdef NOAH_HOST_PORT
            "没有数据包,请到\nwww.noahedu.com下载");
#else
            "没有数据包,请到ww\nw.noahedu.com下载");   // RE: vendor: the line break in "www"
#endif
        NK2MessageBox::setCloseTime(5000);
        NK2MessageBox::information(this, QString::null, msg);
        close();
        return;
    }
    if (!NK2_NOH_Init(m_file.local8Bit(), NOH_DATA_WIKI)) {
        QString msg = tr("Load file failed:\n");
        msg += QTextCodec::codecForName("GBK")->toUnicode(NK2_NOH_GetLastErrorString());
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, msg);
    }
}

// Nothing calls this slot: lets the user pick another pack.
void WSMainWindow::procOpen()
{
    QString file("");
    NMFileBrowser dlg(0, "", true, 0);
    dlg.setMultiSelection(false);
    dlg.setDir(QString(s_usrDisk));
    dlg.setNameFilter(QString("*.ssl"));
    dlg.showMaximized();
    if (dlg.exec(false) == QDialog::Accepted && dlg.selectedItem()) {
        file = dlg.selectedItem()->getFilePath();
        if (file == m_file)
            return;
        tagDataPackInfo info;
        if (!NK2_NOH_FileIsType(file.local8Bit(), NOH_DATA_WIKI, &info)) {
            NK2MessageBox::setCloseTime(2000);
            NK2MessageBox::information(this, QString::null,
                                       tr("It isn't right data package:\n") + file);
        } else {
            NK2_NOH_Unload();
            m_file = file;
            loadDataPack();
        }
    }
}

void WSMainWindow::procHelp()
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

WSMainWindow::~WSMainWindow()
{
    qDebug("WSMainWindow::~WSMainWindow()");
    saveConfig();
    NK2_NOH_Unload();
    HBResult::freeWindow();
    if (m_unused4) {
        delete m_unused4;
        m_unused4 = 0;
    }
    if (m_btnFavorites) {
        delete m_btnFavorites;
        m_btnFavorites = 0;
    }
    if (m_unused1) {
        delete m_unused1;
        m_unused1 = 0;
    }
    if (m_unused2) {
        delete m_unused2;
        m_unused2 = 0;
    }
    if (m_unused3) {
        delete m_unused3;
        m_unused3 = 0;
    }
    if (m_input) {
        delete m_input;
        m_input = 0;
    }
    if (m_list) {
        delete m_list;
        m_list = 0;
    }
    if (m_btnEnter) {
        delete m_btnEnter;
        m_btnEnter = 0;
    }
    if (m_btnSearch) {
        delete m_btnSearch;
        m_btnSearch = 0;
    }
    if (m_btnDown) {
        delete m_btnDown;
        m_btnDown = 0;
    }
}

// Takes the keyword into the history. strip: drop the ASCII punctuation (full-text search).
bool WSMainWindow::checkInput(bool strip)
{
    QString text = m_input->text();
    printf("strText is %s\n", (const char *)text.local8Bit());
    if (strip)
        text.replace(QRegExp(QString("[!-/:-@\\[-`{-\x80]"), true, false), QString(""));
    printf("strText is %s\n", (const char *)text.local8Bit());
    text = text.stripWhiteSpace();
    if (text != m_input->text())
        m_input->setText(text);
    if (text.isEmpty()) {
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, tr(PLEASE_INPUT_KEYWORD.latin1()));
        return false;
    }
    m_history.remove(text);
    uint count = m_history.count();
    int n = count;
    if (count >= 10) {
        n = count - 1;
        m_history.remove(m_history[n]);
    }
    m_history.prepend(text);
    m_list->clear();
    int num = n + 1;
    for (int i = 0; i < num; i++)
        m_list->insertItem(m_history[i], -1);
    m_btnDown->setEnabled(true);
    return true;
}

void WSMainWindow::procBtnSearchClicked()
{
    hideLemmaList();
    Global::hideInputMethod();
    if (checkInput(true))
        HBResult::showWindow(HBResult::EIT_NORMAL, m_input->text(), this, 0);
}

void WSMainWindow::procBtnEnterClicked()
{
    hideLemmaList();
    Global::hideInputMethod();
    if (checkInput(false))
        HBResult::enterLemma(m_input->text(), this, 0);
}

void WSMainWindow::keyPressEvent(QKeyEvent *e)
{
    if (e) {
        if (e->key() == Key_Escape) {
            if (m_list->isVisible()) {
                hideLemmaList();
                return;
            }
            if (m_input->hasFocus() && !m_input->text().isEmpty()) {
                m_input->setText(QString(""));
                e->ignore();
                return;
            }
        } else if (e->key() == Key_Enter && !m_list->isVisible()) {
            procBtnEnterClicked();
        }
        NK2Window::keyPressEvent(e);
    }
}
