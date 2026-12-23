// HBBookSelector (see hbbookselector.h).

#include "hbbookselector.h"
#include <qiconview.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qdir.h>
#include <qstringlist.h>
#include <qpe/qpeapplication.h>
#include <qpe/applnk.h>
#include <qpe/global.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "nmqiconviewitem.h"
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include "nk2searchfiledialog.h"
#include "nk2noh.h"
#include "hbpublic.h"
#include "hbmainwindow.h"
#include <qlabel.h>

static QString s_selfIndexKey("SELFINDEX");     // the key of the "self index" item
QString g_strBookmarkName;
static QString s_false("FALSE");                // RE: unreferenced

QString HBBookSelector::currentPackage() const
{
    return m_curPackage;
}

void HBBookSelector::keyPressEvent(QKeyEvent *e)
{
    if (e) {
        NK2Window::keyPressEvent(e);
        if (e->key() == Key_Escape || e->key() == Key_Return)
            close();
    }
}

HBBookSelector::~HBBookSelector()
{
    NK2_NOH_Unload();
    if (m_mainWindow) {
        delete m_mainWindow;
        m_mainWindow = 0;
    }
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
}

void HBBookSelector::initTitleWidgets()
{
    m_btnRefresh = new NK2SkinButton(customBar(), hbLoadPixmap(QString("refresh")),
                                     hbLoadPixmap(QString("refresh_clk")),
                                     hbLoadPixmap(QString("refresh_gry")), tr("refresh"));
    connect(m_btnRefresh, SIGNAL(clicked()), this, SLOT(refreshPackages()));
    m_btnDelete = new NK2SkinButton(customBar(), hbLoadPixmap(QString("delete")),
                                    hbLoadPixmap(QString("delete_clk")),
                                    hbLoadPixmap(QString("delete_gry")), tr("delete"));
    connect(m_btnDelete, SIGNAL(clicked()), this, SLOT(delPackage()));
}

void HBBookSelector::procOpenSelfIndexApp()
{
    AppLnk lnk(QPEApplication::qpeDir() + "apps2/undisplay/" + "selfindex.desktop");
    if (lnk.isValid()) {
        QString cmd = QString("%1").arg(lnk.exec());
        Global::xxExecute(cmd);
    } else {
        lnk.setName(QString("selfindex"));
        lnk.setExec(QString("selfindex"));
        lnk.setType(QString("Application"));
        lnk.setIcon(QString("/opt/QtPalmtop/pics/np1000/HandBookcase/SELFINDEX"));
        Global::terminate(&lnk);
        Global::xxExecute(lnk.exec());
    }
}

HBBookSelector::HBBookSelector(QWidget *parent, const char *name)
    : NK2Window(parent, "first", 0, 0), m_file("")
{
    initUI();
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
    QStringList list;
    list.append(QString("/mnt/mmc"));
    list.append(QString("/mnt/UsrDisk"));
    dlg->start(list, QString(".ssl"));
    dlg->exec();
    m_config.write(QString::null);
#ifndef NOAH_NO_SYNC     // host builds: no flush
    sync();
#endif
    puts("define _RESULTLIST_");
    list.clear();
    dlg->getSearchResult(list);
    while (list.count()) {
        addOnePackage(list.first());
        list.remove(list.first());
    }
    delete dlg;
    if (m_iconView->count() == 0) {
        QString msg = QTextCodec::codecForName("GBK")->toUnicode(
            "没有数据包,请到ww\nw.noahedu.com下载");   // RE: vendor: the line break in "www"
        NK2MessageBox::setCloseTime(5000);
        NK2MessageBox::information(this, QString::null, msg);
        close();
    }
}

void HBBookSelector::delPackage()
{
    QIconViewItem *item = m_iconView->currentItem();
    if (item) {
        QString text = item->text();
        QString file = item->key();
        if (NK2MessageBox::query(QString(""), tr("Do you want to delete this\nitem and its file?"),
                                 tr("Yes"), tr("No"), this, 0)) {
            int index = m_iconView->index(item);
            QString key = QString("PACK%1").arg(index);
            m_config.removeEntry(key);
            m_iconView->takeItem(item);
            delete item;
            tagDataPackInfo info;
            if (NK2_NOH_FileIsType(file.local8Bit(), NOH_DATA_BOOK, &info)) {
                // RE: vendor: "_", the bookmark list is named with "_2_" (showMainWindow)
                QDir dir;
                dir.remove(HB_SETTINGS_PATH + QTextCodec::codecForName("GBK")->toUnicode(info.create)
                           + "_" + QString::number(info.packSize) + ".conf", true);
            }
            QDir dir;
            dir.remove(file, true);
        }
    }
}

void HBBookSelector::initUI()
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    m_mainWindow = 0;
    m_config.load(HB_SETTINGS_PATH + "datapacks.conf");
    setCaption(tr("Hand Bookcase"));
    initTitleWidgets();
    m_iconView = new QIconView(this, 0, 0);
    setCentralWidget(m_iconView);
    initIconView();
    if (m_file.isEmpty())
        loadData();
    else
        QTimer::singleShot(100, this, SLOT(procDirectPackage()));
}

bool HBBookSelector::showMainWindow(const QString &file)
{
    QString title;
    if (NK2_NOH_Init(file.local8Bit(), NOH_DATA_BOOK)) {
        tagDataPackInfo info;
        if (NK2_NOH_GetDataPackInfo(&info, 0)) {
            title = QTextCodec::codecForName("GBK")->toUnicode(info.name);
            g_strBookmarkName = HB_SETTINGS_PATH + QTextCodec::codecForName("GBK")->toUnicode(info.create)
                                + "_2_" + QString::number(info.packSize) + ".conf";
        } else {
            g_strBookmarkName = HB_SETTINGS_PATH + "hbbookmark.conf";
            title = QTextCodec::codecForName("GBK")->toUnicode("图书");
        }
        m_mainWindow = new HBMainWindow(title, this, 0);
        m_mainWindow->exec(true);
        if (m_mainWindow) {
            delete m_mainWindow;
            m_mainWindow = 0;
        }
        NK2_NOH_Unload();
        return true;
    } else {
        QString msg = tr("Load file failed:\n");
        msg += QTextCodec::codecForName("GBK")->toUnicode(NK2_NOH_GetLastErrorString());
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, msg);
        return false;
    }
}

void HBBookSelector::procDirectPackage()
{
    showMainWindow(m_file);
    QTimer::singleShot(100, this, SLOT(loadData()));
}

void HBBookSelector::addSelfIndexItem()
{
    NMQIconViewItem *item = new NMQIconViewItem(m_iconView, tr("self index"),
                                                hbLoadPixmap(QString("SELFINDEX")));
    m_iconView->ensureItemVisible(item);
    item->setKey(s_selfIndexKey);
}

bool HBBookSelector::addPackageToView(const QString &file)
{
    tagDataPackInfo info;
    if (NK2_NOH_FileIsType(file.local8Bit(), NOH_DATA_BOOK, &info)) {
        QByteArray data;
        data.duplicate(info.title, info.titleSize);
        QString name = QTextCodec::codecForName("GBK")->toUnicode(info.name);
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
    m_iconView->setSorting(false, true);
    m_iconView->setWordWrapIconText(true);
    QFontMetrics fm(m_iconView->font());
    int w = fm.width(QTextCodec::codecForName("GBK")->toUnicode("国"));
    m_iconView->setMaxItemWidth(w * 5);
    connect(m_iconView, SIGNAL(clicked(QIconViewItem *)),
            this, SLOT(procIconViewItemClicked(QIconViewItem *)));
    connect(m_iconView, SIGNAL(returnPressed(QIconViewItem *)),
            this, SLOT(procIconViewItemClicked(QIconViewItem *)));
}

HBBookSelector::HBBookSelector(const char *file, QWidget *parent, const char *name)
    : NK2Window(parent, "first", 0, 0)
{
    m_file = QString::fromLocal8Bit(file);
    initUI();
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
    if (added <= 0)
        QTimer::singleShot(100, this, SLOT(refreshPackages()));
}

void HBBookSelector::procIconViewItemClicked(QIconViewItem *item)
{
    if (item) {
        QString key = item->key();
        if (s_selfIndexKey == key)
            procOpenSelfIndexApp();
        else
            showMainWindow(key);
    }
}

int HBBookSelector::directShowMainWindow(const char *file)
{
    QString title;
    if (NK2_NOH_Init(file, NOH_DATA_BOOK)) {
        tagDataPackInfo info;
        if (NK2_NOH_GetDataPackInfo(&info, 0)) {
            title = QTextCodec::codecForName("GBK")->toUnicode(info.name);
            g_strBookmarkName = HB_SETTINGS_PATH + QTextCodec::codecForName("GBK")->toUnicode(info.create)
                                + "_2_" + QString::number(info.packSize) + ".conf";
        } else {
            g_strBookmarkName = HB_SETTINGS_PATH + "hbbookmark.conf";
            title = QTextCodec::codecForName("GBK")->toUnicode("图书");
        }
        HBMainWindow *w = new HBMainWindow(title, 0, 0);
        qApp->setMainWidget(w);
        w->showMaximized();
        ((QPEApplication *)qApp)->exec();    // RE: vendor: QPEApplication::exec
        puts("qApp->exec");
        delete w;
        NK2_NOH_Unload();
        return 1;
    } else {
        QString msg = tr("Load file failed:\n");
        msg += QTextCodec::codecForName("GBK")->toUnicode(NK2_NOH_GetLastErrorString());
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(0, QString::null, msg);
        return 0;
    }
}
