// CSBookSelector (see csbookselector.h).

#include "csbookselector.h"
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
#include "cspublic.h"
#include "csmainwindow.h"
#include <qlabel.h>

QString g_strBookmarkName;
static QString s_false("FALSE");                // RE: unreferenced

QString CSBookSelector::currentPackage() const
{
    return m_curPackage;
}

void CSBookSelector::keyPressEvent(QKeyEvent *e)
{
    if (e) {
        NK2Window::keyPressEvent(e);
        if (e->key() == Key_Escape || e->key() == Key_Return)
            close();
    }
}

CSBookSelector::~CSBookSelector()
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

void CSBookSelector::initTitleWidgets()
{
    m_btnRefresh = new NK2SkinButton(customBar(), csLoadPixmap(QString("refresh")),
                                     csLoadPixmap(QString("refresh_clk")),
                                     csLoadPixmap(QString("refresh_gry")), tr("refresh"));
    connect(m_btnRefresh, SIGNAL(clicked()), this, SLOT(refreshPackages()));
    m_btnDelete = new NK2SkinButton(customBar(), csLoadPixmap(QString("delete")),
                                    csLoadPixmap(QString("delete_clk")),
                                    csLoadPixmap(QString("delete_gry")), tr("delete"));
    connect(m_btnDelete, SIGNAL(clicked()), this, SLOT(delPackage()));
}

CSBookSelector::CSBookSelector(QWidget *parent, const char *name)
    : NK2Window(parent, "first", 0, 0), m_file("")
{
    initUI();
}

void CSBookSelector::refreshPackages()
{
    // RE: same behaviour, not instruction-identical: registers.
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
    dlg->show();
    QStringList list;
    list.append(QString("/mnt/mmc"));
    list.append(QString("/mnt/UsrDisk"));
    dlg->start(list, QString(".ssl"));
    dlg->exec();
    m_config.write(QString::null);
#ifndef NOAH_NO_SYNC     // host builds: no flush
    sync();
#endif
    list.clear();
    dlg->getSearchResult(list);
    while (list.count()) {
        addOnePackage(list.first());
        list.remove(list.first());
    }
    delete dlg;
    if (m_iconView->count() == 0) {
        QString msg = QTextCodec::codecForName("GBK")->toUnicode(
#ifdef NOAH_HOST_PORT
            "没有数据包,请到\nwww.noahedu.com下载");
#else
            "没有数据包,请到ww\nw.noahedu.com下载");   // RE: vendor: the line break in "www"
#endif
        NK2MessageBox::setCloseTime(5000);
        NK2MessageBox::information(this, QString::null, msg);
        close();
    }
}

void CSBookSelector::delPackage()
{
    QIconViewItem *item = m_iconView->currentItem();
    if (item) {
        QString text = item->text();
        QString file = item->key();
        if (NK2MessageBox::query(QString(""), tr("Do you want to delete this\nitem and its file?"),
                                 tr("Yes"), tr("No"), this, 0)) {
            int index = m_iconView->index(item);
            QString key = QString("PACK%1").arg(index);
#ifdef NOAH_HOST_PORT           // vendor: the icons are sorted, the entries not: another one was removed
            const int num = m_config.readEntry(QString("PACK_NUM")).toInt();
            for (int i = 0; i < num; i++) {
                key = QString("PACK%1").arg(i);
                if (m_config.readEntry(key) == file)
                    break;
            }
#endif
            m_config.removeEntry(key);
            m_iconView->takeItem(item);
            delete item;
            tagDataPackInfo info;
            if (NK2_NOH_FileIsType(file.local8Bit(), NOH_DATA_COMP, &info)) {
                QDir dir;
                dir.remove(CS_SETTINGS_PATH + QTextCodec::codecForName("GBK")->toUnicode(info.create)
                           + "_" + QString::number(info.packSize) + ".conf", true);
            }
            QDir dir;
            dir.remove(file, true);
        }
    }
}

void CSBookSelector::initUI()
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    m_mainWindow = 0;
    m_config.load(CS_SETTINGS_PATH + "datapacks.conf");
    setCaption(tr("Chinese Search"));
    initTitleWidgets();
    m_iconView = new QIconView(this, 0, 0);
    setCentralWidget(m_iconView);
    initIconView();
    if (m_file.isEmpty())
        loadData();
    else
        QTimer::singleShot(100, this, SLOT(procDirectPackage()));
}

bool CSBookSelector::showMainWindow(const QString &file)
{
    QString title;
    if (NK2_NOH_Init(file.local8Bit(), NOH_DATA_COMP)) {
        tagDataPackInfo info;
        if (NK2_NOH_GetDataPackInfo(&info, 0)) {
            title = QTextCodec::codecForName("GBK")->toUnicode(info.name);
            g_strBookmarkName = CS_SETTINGS_PATH + QTextCodec::codecForName("GBK")->toUnicode(info.create)
                                + "_" + QString::number(info.packSize) + ".conf";
        } else {
            g_strBookmarkName = CS_SETTINGS_PATH + "csbookmark.conf";
            title = QTextCodec::codecForName("GBK")->toUnicode("图书");
        }
        m_mainWindow = new CSMainWindow(title, this, 0);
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

void CSBookSelector::procDirectPackage()
{
    showMainWindow(m_file);
    QTimer::singleShot(100, this, SLOT(loadData()));
}

bool CSBookSelector::addPackageToView(const QString &file)
{
    tagDataPackInfo info;
    if (NK2_NOH_FileIsType(file.local8Bit(), NOH_DATA_COMP, &info)) {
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

void CSBookSelector::initIconView()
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

CSBookSelector::CSBookSelector(const char *file, QWidget *parent, const char *name)
    : NK2Window(parent, "first", 0, 0)
{
    m_file = QString::fromLocal8Bit(file);
    initUI();
}

void CSBookSelector::addOnePackage(const QString &file)
{
    if (addPackageToView(file)) {
        uint n = m_iconView->count();
        QString key = QString("PACK%1").arg(n - 1);
        m_config.writeEntry(key, file);
        m_config.writeEntry(QString("PACK_NUM"), QString("%1").arg(n));
    }
}

void CSBookSelector::loadData()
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

void CSBookSelector::procIconViewItemClicked(QIconViewItem *item)
{
    if (item) {
        QString key = item->key();
        showMainWindow(key);
    }
}

int CSBookSelector::directShowMainWindow(const char *file)
{
    QString title;
    if (NK2_NOH_Init(file, NOH_DATA_COMP)) {
        tagDataPackInfo info;
        if (NK2_NOH_GetDataPackInfo(&info, 0)) {
            title = QTextCodec::codecForName("GBK")->toUnicode(info.name);
            g_strBookmarkName = CS_SETTINGS_PATH + QTextCodec::codecForName("GBK")->toUnicode(info.create)
                                + "_" + QString::number(info.packSize) + ".conf";
        } else {
            g_strBookmarkName = CS_SETTINGS_PATH + "csbookmark.conf";
            title = QTextCodec::codecForName("GBK")->toUnicode("图书");
        }
        CSMainWindow *w = new CSMainWindow(title, 0, 0);
        qApp->setMainWidget(w);
        w->showMaximized();
        ((QPEApplication *)qApp)->exec();    // RE: vendor: QPEApplication::exec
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
