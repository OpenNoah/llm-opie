// GDKMainWindow (see gdkmainwindow.h).

#include <iostream>
#include "gdkmainwindow.h"
#include <qiconview.h>
#include <qlistbox.h>
#include <qcheckbox.h>
#include <qradiobutton.h>
#include <qpushbutton.h>
#include <qtoolbutton.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qfontmetrics.h>
#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include <stdlib.h>
#include "nmqiconviewitem.h"
#include "nk2lineedit.h"
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include "nk2searchfiledialog.h"
#include "nk2noh.h"
#include "hbresult.h"
#include "gdkviewmenu.h"
#include "gdkfavorites.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

static QString PLEASE_INPUT_KEYWORD("请输入关键字");
static QString s_false("FALSE");                    // unused
static QString s_keyKeywordList("KeywordList");     // gdkdata.conf: the history, tab-separated
static QColor s_white(Qt::white);                   // unused
static QRect s_listRect(2, 25, 271, 88);
static QRect s_packsRect(0, 80, 320, 114);
static const QString s_kpNames[3] = { "题干知识点", "问题知识点", "解题知识点" };

static const int s_kpX[3] = { 63, 146, 229 };
static const int s_kpY[3] = { 48, 48, 48 };

void GDKMainWindow::kpChkBoxClicked2()
{
    m_btnContent->setChecked(false);
    m_btnKp->setChecked(true);
    bool any = m_kpBoxes[0]->isChecked();
    if (!any)
        any = m_kpBoxes[1]->isChecked();
    if (!any)
        any = m_kpBoxes[2]->isChecked();
    if (!any) {
        m_btnKp->setChecked(false);
        m_btnContent->setChecked(true);
    }
}

void GDKMainWindow::hideLemmaList()
{
    if (m_list->isVisible()) {
        m_list->hide();
        m_input->setFocus();
        Global::showInputMethod();
    }
}

void GDKMainWindow::slotInputBoxFocusIn()
{
    if (m_list->isVisible())
        Global::hideInputMethod();
}

void GDKMainWindow::showFavorites()
{
    GDKFavorites::showWindow(this);
}

void GDKMainWindow::procDirectPackage()
{
    QTimer::singleShot(100, this, SLOT(loadData()));
}

void GDKMainWindow::showViewWindow(const QString &file)
{
    GDKViewMenu::showWindow(file, this);
}

void GDKMainWindow::keyPressEvent(QKeyEvent *e)
{
    if (e) {
        NK2Window::keyPressEvent(e);
        if (e->key() == Key_Escape || e->key() == Key_Return)
            close();
    }
}

void GDKMainWindow::contentChkBoxClicked()
{
    if (m_btnContent->isChecked()) {
        m_btnKp->setChecked(false);
        for (int i = 0; i < 3; i++)
            m_kpBoxes[i]->setChecked(false);
    } else {
        m_btnKp->setChecked(true);
        kpChkBoxClicked1();
    }
}

void GDKMainWindow::kpChkBoxClicked1()
{
    if (m_btnKp->isChecked()) {
        m_btnContent->setChecked(false);
        for (int i = 0; i < 3; i++)
            m_kpBoxes[i]->setChecked(true);
    } else {
        m_btnContent->setChecked(true);
        contentChkBoxClicked();
    }
}

void GDKMainWindow::procListClicked()
{
    if (!m_list->text(m_list->currentItem()).isEmpty())
        m_input->setText(m_list->text(m_list->currentItem()));
    m_list->hide();
    m_input->setFocus();
}

void GDKMainWindow::showLemmaList()
{
    if (m_list->count()) {
        if (m_list->isVisible()) {
            m_list->hide();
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

void GDKMainWindow::procBtnDownClicked()
{
    showLemmaList();
}

void GDKMainWindow::initIconView()
{
    m_packs->setFrameStyle(QFrame::WinPanel | QFrame::Raised);
    m_packs->setLineWidth(4);
    m_packs->setShowToolTips(false);
    m_packs->setUpdatesEnabled(true);
    m_packs->setItemsMovable(false);
    m_packs->setAutoArrange(true);
    m_packs->setSelectionMode(QIconView::NoSelection);
    m_packs->setMargin(0);
    m_packs->setSpacing(10);
    m_packs->setSorting(true, true);
    m_packs->setVScrollBarMode(QScrollView::AlwaysOn);
    m_packs->setWordWrapIconText(true);
    QFontMetrics metrics(m_packs->font());
    int width = metrics.width(QTextCodec::codecForName("GBK")->toUnicode("国"));
    m_packs->setMaxItemWidth(width * 5);
    connect(m_packs, SIGNAL(clicked(QIconViewItem *)), this, SLOT(procIconViewItemClicked(QIconViewItem *)));
    connect(m_packs, SIGNAL(returnPressed(QIconViewItem *)), this, SLOT(procIconViewItemClicked(QIconViewItem *)));
}

bool GDKMainWindow::initEngine(const QString &file)
{
    if (!NK2_NOH_Init(file.local8Bit(), NOH_DATA_GDK)) {
        QString msg = tr("");
        msg = QTextCodec::codecForName("GBK")->toUnicode(NK2_NOH_GetLastErrorString());
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, msg);
        return false;
    }
    return true;
}

void GDKMainWindow::procIconViewItemClicked(QIconViewItem *item)
{
    if (item) {
        QString file = item->key();
        NK2_NOH_Unload();
        if (!initEngine(file))
            return;
        showViewWindow(file);
    }
}

QString GDKMainWindow::getFileNameByPackName(const QString &name)
{
    for (QIconViewItem *item = m_packs->firstItem(); item; item = item->nextItem()) {
        if (item->text() == name)
            return item->key();
    }
    return QString::null;
}

bool GDKMainWindow::addPackageToView(const QString &file)
{
    tagDataPackInfo info;
    if (!NK2_NOH_FileIsType(file.local8Bit(), NOH_DATA_GDK, &info))
        return false;
    QByteArray data;
    data.duplicate(info.title, info.titleSize);
    QString name = QTextCodec::codecForName("GBK")->toUnicode(info.name);
    NMQIconViewItem *item = new NMQIconViewItem(m_packs, name, QPixmap(data));
    m_packs->ensureItemVisible(item);
    item->setKey(file);
    if (info.title) {
        free(info.title);
        info.title = 0;
    }
    return true;
}

void GDKMainWindow::addOnePackage(const QString &file)
{
    if (addPackageToView(file)) {
        ulong count = m_packs->count();
        QString key = QString("PACK%1").arg(count - 1);
        m_config.writeEntry(key, file);
        m_config.writeEntry("PACK_NUM", QString("%1").arg(count));
    }
}

void GDKMainWindow::initTitleWidgets()
{
    m_btnFavorites = new NK2SkinButton(customBar(), gdkLoadPixmap(QString("favorites")),
                                       gdkLoadPixmap(QString("favorites_clk")),
                                       gdkLoadPixmap(QString("favorites_gry")), tr("收藏夹"));
    connect(m_btnFavorites, SIGNAL(clicked()), this, SLOT(showFavorites()));
    m_btnRefresh = new NK2SkinButton(customBar(), gdkLoadPixmap(QString("refresh")),
                                     gdkLoadPixmap(QString("refresh_clk")),
                                     gdkLoadPixmap(QString("refresh_gry")), tr("刷新"));
    connect(m_btnRefresh, SIGNAL(clicked()), this, SLOT(refreshPackages()));
    m_btnDelete = new NK2SkinButton(customBar(), gdkLoadPixmap(QString("delete")),
                                    gdkLoadPixmap(QString("delete_clk")),
                                    gdkLoadPixmap(QString("delete_gry")), tr("删除"));
    connect(m_btnDelete, SIGNAL(clicked()), this, SLOT(delPackage()));
}

void GDKMainWindow::loadData()
{
    m_packs->clear();
    QString value = m_config.readEntry("PACK_NUM");
    bool ok = true;
    int count = value.toInt(&ok);
    QString key("");
    int found = 0;
    if (ok && count > 0) {
        for (int i = 0; i < count; i++) {
            key = QString("PACK%1").arg(i);
            value = m_config.readEntry(key);
            if (value.isEmpty())
                continue;
            if (addPackageToView(value))
                found++;
        }
    }
    if (found <= 0)
        QTimer::singleShot(100, this, SLOT(refreshPackages()));
}

void GDKMainWindow::readConfig()
{
    NK2Config cfg(GDK_SETTINGS_PATH + GDK_DATA_FILE);
    QString value("");
    value = cfg.readEntry(s_keyKeywordList);
    m_history = QStringList::split(QChar('\t'), value);
}

void GDKMainWindow::initUI()
{
    readConfig();
    m_config.load(GDK_SETTINGS_PATH + GDK_DATA_FILE);
    setCaption(tr("几何辞典"));
    initTitleWidgets();
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    setFixedSize(320, 214);
    m_packs = new QIconView(this, 0, 0);
    m_packs->setGeometry(s_packsRect);
    initIconView();
    m_input = new NK2LineEdit(this, 0);
    m_input->setMaxLength(128);
    m_input->setGeometry(3, 2, 251, 22);
    QFont font(m_input->font());
    font.setPointSize(16);
    m_input->setFont(font);
    m_btnDown = new QToolButton(Qt::DownArrow, this, 0);
    m_btnDown->setGeometry(254, 1, 18, 22);
    connect(m_btnDown, SIGNAL(clicked()), this, SLOT(procBtnDownClicked()));
    m_btnSearch = new QPushButton(tr("搜索"), this, 0);
    m_btnSearch->setGeometry(275, 1, 42, 22);
    connect(m_btnSearch, SIGNAL(clicked()), this, SLOT(procBtnSearchClicked()));
    m_btnContent = new QRadioButton(tr("内容"), this, 0);
    m_btnKp = new QRadioButton(tr("知识点"), this, 0);
    m_btnContent->move(3, 26);
    m_btnKp->move(3, 48);
    for (int i = 0; i < 3; i++) {
        m_kpBoxes[i] = new QCheckBox(tr(s_kpNames[i].latin1()), this, 0);
        m_kpBoxes[i]->move(s_kpX[i], s_kpY[i]);
        m_kpBoxes[i]->setChecked(false);
        connect(m_kpBoxes[i], SIGNAL(clicked()), this, SLOT(kpChkBoxClicked2()));
    }
    m_btnContent->setChecked(true);
    connect(m_btnContent, SIGNAL(clicked()), this, SLOT(contentChkBoxClicked()));
    m_btnKp->setChecked(false);
    connect(m_btnKp, SIGNAL(clicked()), this, SLOT(kpChkBoxClicked1()));
    m_input->setDefInputMethods(0x381f, 8);
    connect(m_input, SIGNAL(focusIn()), this, SLOT(slotInputBoxFocusIn()));
    connect(m_input, SIGNAL(doubleClicked()), this, SLOT(showLemmaList()));
    connect(m_input, SIGNAL(clicked()), this, SLOT(hideLemmaList()));
    connect(m_input, SIGNAL(keyPressed(QKeyEvent *)), this, SLOT(lineEditKeyPressed(QKeyEvent *)));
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
    if (m_file.isEmpty())
        loadData();
    else
        QTimer::singleShot(100, this, SLOT(procDirectPackage()));
    setFocusProxy(m_input);
#ifdef NOAH_HOST_RESIZE
    m_packs->setResizeMode(QIconView::Adjust);
    m_page->add(m_packs, 0, 80, NoahPage::End, NoahPage::End - 20);
    m_page->add(m_input, 3, 2, NoahPage::End - 66, 24);
    m_page->add(m_btnDown, NoahPage::End - 66, 1, NoahPage::End - 48, 23);
    m_page->add(m_btnSearch, NoahPage::End - 45, 1, NoahPage::End - 3, 23);
    m_page->add(m_list, 2, 25, NoahPage::End - 47, 113);
#endif
}

GDKMainWindow::GDKMainWindow(const char *file, QWidget *parent, const char *name)
    : NK2Window(parent, "mainwindow", 0, 0)
{
    m_file = QString::fromLocal8Bit(file);
    initUI();
}

GDKMainWindow::GDKMainWindow(QWidget *parent, const char *name)
    : NK2Window(parent, "mainwindow", 0, 0), m_file("")
{
    initUI();
}

// Looks for packs on the card and the user disk.
void GDKMainWindow::refreshPackages()
{
    m_packs->clear();
    QString value = m_config.readEntry("PACK_NUM");
    bool ok = true;
    uint count = value.toUInt(&ok);
    QString key("");
    if (ok) {
        for (uint i = 0; i < count; i++) {
            key = QString("PACK%1").arg((ulong)i);
            m_config.removeEntry(key);
        }
        m_config.removeEntry("PACK_NUM");
    }
    NK2SearchFileDialog *dlg = new NK2SearchFileDialog(this, 0);
    connect(dlg, SIGNAL(oneFileHaveFound(const QString &)), this, SLOT(addOnePackage(const QString &)));
    QStringList list;
    list.append(QString("/mnt/mmc"));
    list.append(QString("/mnt/UsrDisk"));
    dlg->start(list, QString(".ssl"));
    dlg->exec();
    delete dlg;
    m_config.write(QString::null);
    if (m_packs->count() == 0) {
        QString msg = QTextCodec::codecForName("GBK")->toUnicode(
            "没有数据包,请到ww\nw.noahedu.com下载");   // RE: vendor: the line break in "www"
        NK2MessageBox::setCloseTime(5000);
        NK2MessageBox::information(this, QString::null, msg);
        close();
    }
}

void GDKMainWindow::saveConfig()
{
    NK2Config cfg(GDK_SETTINGS_PATH + GDK_DATA_FILE);
    QString list("");
    for (uint i = 0; i < m_history.count(); i++)
        list += m_history[i] + "\t";
    cfg.writeEntry(s_keyKeywordList, list);
    cfg.write(QString::null);
}

void GDKMainWindow::delPackage()
{
    QIconViewItem *item = m_packs->currentItem();
    if (!item) {
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, tr("数据包为空\n请选择一个数据包！"));
        return;
    }
    QString name = item->text();
    QString file = item->key();
    if (NK2MessageBox::query(QString(""), tr("是否删除当前数据包？"), tr("是"), tr("否"), this, 0)) {
        int index = m_packs->index(item);
        QString key = QString("PACK%1").arg(index);
        m_config.removeEntry(key);
        saveConfig();
        m_packs->takeItem(item);
    }
}

GDKMainWindow::~GDKMainWindow()
{
    saveConfig();
    NK2_NOH_Unload();
    for (int i = 0; i < 3; i++) {
        if (m_kpBoxes[i]) {
            delete m_kpBoxes[i];
            m_kpBoxes[i] = 0;
        }
    }
    if (m_list) {
        delete m_list;
        m_list = 0;
    }
    if (m_btnDown) {
        delete m_btnDown;
        m_btnDown = 0;
    }
    if (m_input) {
        delete m_input;
        m_input = 0;
    }
    if (m_btnSearch) {
        delete m_btnSearch;
        m_btnSearch = 0;
    }
    if (m_packs) {
        delete m_packs;
        m_packs = 0;
    }
    if (m_btnDelete) {
        delete m_btnDelete;
        m_btnDelete = 0;
    }
    if (m_btnRefresh) {
        delete m_btnRefresh;
        m_btnRefresh = 0;
    }
    if (m_btnFavorites) {
        delete m_btnFavorites;
        m_btnFavorites = 0;
    }
    if (m_btnContent) {
        delete m_btnContent;
        m_btnContent = 0;
    }
    if (m_btnKp) {
        delete m_btnKp;
        m_btnKp = 0;
    }
}

// Takes the keyword into the history.
bool GDKMainWindow::checkInput()
{
    bool kp = false;
    for (int i = 0; i < 3; i++) {
        if (m_kpBoxes[i]->isChecked()) {
            kp = true;
            break;
        }
    }
    if (!m_btnContent->isChecked() && !m_btnKp->isChecked())
        if (!kp) {
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, tr("请选择搜索类型！"));
        return false;
        }
    QString text = m_input->text();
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
    uint n = count;
    if (count >= 10) {
        n = count - 1;
        m_history.remove(m_history[n]);
    }
    m_history.prepend(text);
    m_list->clear();
    uint num = n + 1;
    for (uint i = 0; i < num; i++)
        m_list->insertItem(m_history[i], -1);
    m_btnDown->setEnabled(true);
    return true;
}

void GDKMainWindow::procBtnSearchClicked()
{
    hideLemmaList();
    if (m_packs->count() == 0) {
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, tr("资源包列表为空！"));
        return;
    }
    if (!checkInput())
        return;
    NK2_NOH_Unload();
    bool kinds[7];
    kinds[0] = false;
    for (int i = 0; i < 3; i++) {
        if (m_kpBoxes[i]->isChecked())
            (kinds + 1)[i] = true;
        else
            (kinds + 1)[i] = false;
    }
    kinds[4] = false;
    kinds[5] = false;
    kinds[6] = false;
    if (m_btnContent->isChecked()) {
        HBResult::showWindow(kinds, m_packs, HBResult::EIT_NORMAL, m_input->text(), this, 0);
    } else if (m_btnKp->isChecked()) {
        saveConfig();
        HBResult::showWindow(kinds, m_packs, HBResult::EIT_SENIOR, m_input->text(), this, 0);
    }
}

void GDKMainWindow::lineEditKeyPressed(QKeyEvent *e)
{
    if (e) {
        if (e->key() == Key_Up || e->key() == Key_Down) {
            showLemmaList();
            m_list->setFocus();
        }
        if (e->key() == Key_Enter)
            procBtnSearchClicked();
    }
}
