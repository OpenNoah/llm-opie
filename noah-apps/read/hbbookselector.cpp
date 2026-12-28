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

HBBookSelector::HBBookSelector(QWidget *parent, const char *name)
    : NK2Window(parent, "first", 0, 0)
{
    initUI();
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

void HBBookSelector::initUI()
{
    setName("selectBook");
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    m_config.load(READ_SETTINGS_PATH + "datapacks.conf");
    setCaption(YCC_GBK(QString("英语阅读")));
    initTitleWidgets();
    m_iconView = new QIconView(this, 0, 0);
    setCentralWidget(m_iconView);
    initIconView();
    loadData();
    m_mainWindow = 0;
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
            m_mainWindow = new RCMainWindow(key, info.name, this, "mainWindow");
            m_mainWindow->setName("mainWindow");
        }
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
    if (m_iconView->count() == 0) {
#ifdef NOAH_HOST_PORT
        QString msg = YCC_GBK("没有数据包,请到\nwww.noahedu.com下载");
#else
        QString msg = YCC_GBK("没有数据包,请到ww\nw.noahedu.com下载");   // RE: vendor: the line break in "www"
#endif
        NK2MessageBox::setCloseTime(5000);
        NK2MessageBox::information(this, QString::null, msg);
        close();
    }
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

void HBBookSelector::keyPressEvent(QKeyEvent *e)
{
    if (e) {
        NK2Window::keyPressEvent(e);
        if (e->key() == Key_Escape || e->key() == Key_Return)
            close();
    }
}

QString HBBookSelector::currentPackage() const
{
    return m_curPackage;
}
