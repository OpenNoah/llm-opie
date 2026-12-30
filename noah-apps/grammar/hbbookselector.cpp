// HBBookSelector (see hbbookselector.h).

#include <iostream>
#include "hbbookselector.h"
#include <qiconview.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qdir.h>
#include <qstringlist.h>
#include <qpe/qpeapplication.h>
#include <stdlib.h>
#include <string.h>
#include "nmqiconviewitem.h"
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include "nk2searchfiledialog.h"
#include "readpublic.h"
#include "readnoh.h"
#include "yccpublic.h"
#include "rcmainwindow.h"

QString g_strBookmarkName;
tagDataPackInfo info;                       // of the package looked at last
static QString s_false("FALSE");            // RE: unreferenced

HBBookSelector::HBBookSelector(QWidget *parent, const char *package)
    : NK2Window(parent, package, 0, 0)
{
    initUI();
    m_first = true;
    memset(m_package, 0, sizeof(m_package));
#ifdef __mips__
    if (package)
        strcpy(m_package, package);
#else
    if (package)
        strncpy(m_package, package, sizeof(m_package) - 1);     // vendor: no check
#endif
    showMaximized();
}

HBBookSelector::~HBBookSelector()
{
    if (m_iconView) {
        delete m_iconView;
        m_iconView = 0;
    }
    if (m_btnRefresh) {
        delete m_btnRefresh;
        m_btnRefresh = 0;
    }
    if (m_btnDelete) {
        delete m_btnDelete;
        m_btnDelete = 0;
    }
    if (m_mainWindow) {
        delete m_mainWindow;
        m_mainWindow = 0;
    }
}

void HBBookSelector::initTitleWidgets()
{
    QString path = QPEApplication::qpeDir() + YCC_PICS;
    m_btnRefresh = new NK2SkinButton(customBar(), QPixmap(path + "fresh.png"), QPixmap(path + "fresh.png"),
                                     QPixmap(path + "fresh_clk.png"), tr("refresh"));
    connect(m_btnRefresh, SIGNAL(clicked()), this, SLOT(refreshPackages()));
    m_btnDelete = new NK2SkinButton(customBar(), QPixmap(path + "delete.png"), QPixmap(path + "delete_clk.png"),
                                    QPixmap(path + "delete_gry.png"), tr("delete"));
    connect(m_btnDelete, SIGNAL(clicked()), this, SLOT(delPackage()));
}

void HBBookSelector::initIconView()
{
    setFocusProxy(m_iconView);
    m_iconView->setFrameStyle(0);
    m_iconView->setShowToolTips(false);
    m_iconView->setUpdatesEnabled(true);
    m_iconView->setItemsMovable(false);
    m_iconView->setAutoArrange(true);
    m_iconView->setSelectionMode(QIconView::NoSelection);
    m_iconView->setMargin(0);
    m_iconView->setSpacing(10);
    m_iconView->setSorting(true, true);
    m_iconView->setWordWrapIconText(true);
    QFontMetrics fm(m_iconView->font());
    int w = fm.width(QTextCodec::codecForName("GBK")->toUnicode("国"));
    m_iconView->setMaxItemWidth(w * 5);
    connect(m_iconView, SIGNAL(clicked(QIconViewItem *)),
            this, SLOT(procIconViewItemClicked(QIconViewItem *)));
    connect(m_iconView, SIGNAL(returnPressed(QIconViewItem *)),
            this, SLOT(procIconViewItemClicked(QIconViewItem *)));
}

void HBBookSelector::procIconViewItemClicked(QIconViewItem *item)
{
    if (item) {
        QString key = item->key();
        if (NK2_NOH_FileIsType(key.local8Bit(), &info)) {
            if (info.title) {
#ifdef __mips__
                delete info.title;
#else
                free(info.title);           // vendor: delete; it comes from malloc
#endif
                info.title = 0;
            }
            if (m_mainWindow) {
                delete m_mainWindow;
                m_mainWindow = 0;
            }
            m_mainWindow = new RCMainWindow(key, this, info.name, FALSE, 1, TRUE);
            m_mainWindow->setName("mainWindow");
            m_mainWindow->exec(FALSE);
        }
    }
}

void HBBookSelector::showEvent(QShowEvent *e)
{
    QWidget::showEvent(e);
    if (m_first) {
        connect(&m_timer, SIGNAL(timeout()), this, SLOT(processOneStepA()));
        m_timer.start(0, true);
    }
}

void HBBookSelector::addOnePackage(const QString &file)
{
    if (addPackageToView(file)) {
        uint n = m_iconView->count();
        QString key = QString("PACK%1").arg(n - 1);
        m_config.writeEntry(key, file);
        m_config.writeEntry(QString("PACK_NUM"), QString("%1").arg(n));
    }
}

void HBBookSelector::processOneStepA()
{
    m_first = false;
    QString ext = m_package;
    ext = ext.upper();
    ext = ext.right(4);
    if (ext != ".SSL") {
        m_timer.stop();
        return;
    }
    if (!NK2_NOH_FileIsType(m_package, &info)) {
        m_timer.stop();
        return;
    }

    if (info.title) {
#ifdef __mips__
        delete info.title;
#else
        free(info.title);                   // vendor: delete; it comes from malloc
#endif
        info.title = 0;
    }
    if (m_mainWindow) {
        delete m_mainWindow;
        m_mainWindow = 0;
    }
    m_mainWindow = new RCMainWindow(YCC_GBK(m_package), this, info.name, FALSE, 1, TRUE);
    m_mainWindow->setName("mainWindow");
    m_mainWindow->exec(FALSE);
}

void HBBookSelector::keyPressEvent(QKeyEvent *e)
{
    if (e) {
        NK2Window::keyPressEvent(e);
        if (e->key() == Key_Escape || e->key() == Key_Return)
            close();
    }
}

void HBBookSelector::loadData()
{
    m_iconView->clear();
    QString value = m_config.readEntry(QString("PACK_NUM"));
    bool ok = true;
    int num = value.toInt(&ok);
    QString key("");
    int added = 0;
    if (ok && num > 0) {
        for (int i = 0; i < num; i++) {
            key = QString("PACK%1").arg(i);
            value = m_config.readEntry(key);
            if (!value.isEmpty() && addPackageToView(value))
                added++;
        }
    }
    // vendor bug: also when a book was given as argument and is open by then; the focus stays with this window after the search
    if (added <= 0)
        QTimer::singleShot(100, this, SLOT(refreshPackages()));
}

void HBBookSelector::refreshPackages()
{
    m_iconView->clear();
    QString value = m_config.readEntry(QString("PACK_NUM"));
    bool ok = true;
    uint num = value.toUInt(&ok);
    QString key("");
    if (ok) {
        for (uint i = 0; i < num; i++) {
            key = QString("PACK%1").arg(i);
            m_config.removeEntry(key);
        }
        m_config.removeEntry(QString("PACK_NUM"));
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
#ifdef NOAH_HOST_PORT       // the search of the first start runs over an open book: the keys went to the list behind it
    if (m_mainWindow && m_mainWindow->isVisible()) {
        m_mainWindow->raise();
        m_mainWindow->setActiveWindow();
    }
#endif
    if (m_iconView->count() == 0) {
        QString msg = YCC_GBK("没有数据包,请到ww\nw.noahedu.com下载");   // RE: vendor: the line break in "www"
        NK2MessageBox::setCloseTime(5000);
        NK2MessageBox::information(this, QString::null, msg);
        close();
    }
}

void HBBookSelector::initUI()
{
    setName("gramSelect");
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    m_config.load(GRAMMAR_SETTINGS_PATH + "datapacks.conf");
    setCaption(YCC_GBK(QString("语法大全")));
    initTitleWidgets();
    m_iconView = new QIconView(this, 0, 0);
    setCentralWidget(m_iconView);
    initIconView();
    loadData();
    m_mainWindow = 0;
}

bool HBBookSelector::addPackageToView(const QString &file)
{
    if (NK2_NOH_FileIsType(file.local8Bit(), &info)) {
        QByteArray data;
        data.duplicate(info.title, info.titleSize);
        QString name = YCC_GBK(info.name);
        NMQIconViewItem *item = new NMQIconViewItem(m_iconView, name, QPixmap(data));
        item->setKey(file);
        if (info.title) {
            free(info.title);
            info.title = 0;
        }
        return true;
    }
    return false;
}

void HBBookSelector::delPackage()
{
    QIconViewItem *item = m_iconView->currentItem();
    if (item) {
        QString text = item->text();
        QString file = item->key();
        if (NK2MessageBox::query(QString(""), YCC_GBK("确定删除此图标和文件吗?"), YCC_GBK("是"), YCC_GBK("否"), this, 0)) {
            int index = m_iconView->index(item);
            QString key = QString("PACK%1").arg(index);
            m_config.removeEntry(key);
            m_iconView->takeItem(item);
            delete item;
            QDir dir;
            dir.remove(file, true);
        }
    }
}

QString HBBookSelector::currentPackage() const
{
    return m_curPackage;
}
