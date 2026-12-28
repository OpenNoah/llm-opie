#include <qlayout.h>                // not needed
#include <qtoolbar.h>               // not needed
#include <qapplication.h>
#include <qfile.h>
#include <qheader.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <stdio.h>
#include "avtglobal.h"
#include "coursebrowser.h"
#include "nk2messagebox.h"
#include "nk2searchfiledialog.h"
#include "nk2skinbutton.h"
#include "pkgselector.h"
#include "vpackageparse.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

static const char USR_DISK2[] = "/mnt/UsrDisk";
static const char CARD2[] = "/mnt/mmc";
static const char CARD[] = "/mnt/mmc";
static const char USR_DISK[] = "/mnt/UsrDisk";
QString gs_strDirectOpenFileURL = QString::null;

inline PKGIconViewItem::PKGIconViewItem(QListView *parent, PKGReader *reader)
    : QListViewItem(parent), m_reader(reader)
{
    setText(0, m_reader->packageName());
    setPixmap(0, avtLoadPixmap("folder"));
}

PKGSelector::PKGSelector(int subject, QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 9, true)
{
    SetCurrentSubjectID(subject);
    loadAvxPkgFromConfig();
    m_first = true;
    initUI();
}

PKGSelector::~PKGSelector()
{
}

void PKGSelector::initUI()
{
    setName("AVT_PKGSelector");
#ifdef NOAH_HOST_RESIZE         // the rest is below the screen
    setFixedSize(320, 214);
#else
    setFixedSize(320, 240);
#endif
    QFont f(font());
    f.setPointSize(16);
    setFont(f);
    initTitleWidgets();
    m_iconView = new QListView(this);
    m_iconView->move(0, 0);
    m_iconView->setFixedSize(320, 214);
    initIconView();
    setFocusProxy(m_iconView);
#ifdef NOAH_HOST_RESIZE
    (new NoahPage(this))->add(m_iconView, 0, 0, NoahPage::End, NoahPage::End);
#endif
}

#ifdef NOAH_HOST_RESIZE
void PKGSelector::resizeEvent(QResizeEvent *e)
{
    if (e)
        NK2Dialog::resizeEvent(e);
    if (m_iconView->childCount())
        m_iconView->setColumnWidth(0, width() - (m_iconView->verticalScrollBar()->isVisible() ? 20 : 4));
}
#endif

void PKGSelector::initTitleWidgets()
{
    QString normal, clicked, gray;
    normal = clicked = gray = "fresh";
    if (!normal.isEmpty()) {
        clicked += "_clk";
        gray += "_gry";
    }
    m_button[0] = new NK2SkinButton(customBar(), avtLoadPixmap(normal), avtLoadPixmap(clicked), avtLoadPixmap(gray),
                                tr("刷新"));
    connect(m_button[0], SIGNAL(clicked()), this, SLOT(procTitleButtonClicked()));
}

void PKGSelector::initIconView()
{
    setFocusProxy(m_iconView);
    m_iconView->header()->hide();
    m_iconView->addColumn("Name");
    m_iconView->setAllColumnsShowFocus(true);
    m_iconView->setColumnWidth(0, 294);
    m_iconView->setSelectionMode(QListView::Single);
    m_iconView->setSorting(-1);
    connect(m_iconView, SIGNAL(clicked(QListViewItem *)), this, SLOT(procIconViewItemClicked(QListViewItem *)));
    connect(m_iconView, SIGNAL(returnPressed(QListViewItem *)), this, SLOT(procIconViewItemClicked(QListViewItem *)));
}

void PKGSelector::procTitleButtonClicked()
{
    qDebug("%s", __FUNCTION__);
    static void (PKGSelector::*const slot[])() = { &PKGSelector::procSearchPkg };
    for (int i = 0; i < 1; i++) {
        if (sender() == m_button[i]) {
            (this->*slot[i])();
            break;
        }
    }
}

void PKGSelector::showEvent(QShowEvent *e)
{
    NK2Dialog::showEvent(e);
    if (m_first) {
        QTimer::singleShot(50, this, SLOT(procFirstRun()));
        m_first = false;
    }
}

void PKGSelector::procFirstRun()
{
    if (gs_strDirectOpenFileURL != QString::null)
        procDirectOpenFile();
    else if (m_iconView->childCount() == 0)
        procFirstLoad();
}

void PKGSelector::procFirstLoad()
{
    procChangeSubject(GetCurrentSubjectID());
}

void PKGSelector::procChangeSubject(int subject)
{
    SetCurrentSubjectID(subject);
    m_config.load(GetConfigDir() + PKG_CONFIG_NAME);
    setCaption(tr("%1视频学习").arg(QTextCodec::codecForName("GBK")->toUnicode(GetSubjectName_CN(GetCurrentSubjectID()))));
    procLoadPkg();
}

void PKGSelector::procLoadPkg()
{
    loadPkgFromConfig();
    if (m_iconView->childCount() == 0) {
        procSearchPkg();
    } else {
        m_iconView->setCurrentItem(m_iconView->firstChild());
        m_iconView->setSelected(m_iconView->firstChild(), true);
        m_iconView->verticalScrollBar()->setValue(0);
    }
}

void PKGSelector::loadPkgFromConfig()
{
    m_iconView->clear();
    QString s = m_config.readEntry("PACK_NUM");
    bool ok = true;
    int count = s.toInt(&ok);
    QString key("");
    if (ok) {
        for (int i = 0; i < count; i++) {
            key = QString("PACK%1").arg(i);
            s = m_config.readEntry(key);
            if (s.length() != 0)
                addPackageToView(s);
        }
    }
}

void PKGSelector::loadAvxPkgFromConfig()
{
    gs_allAvxPackageList.setAutoDelete(true);
    gs_allAvxPackageList.clear();
    m_avxConfig.load(GetConfigDir() + "avxpkgconfig.conf");
    QString s = m_avxConfig.readEntry("PACK_NUM");
    bool ok = true;
    int count = s.toInt(&ok);
    QString key("");
    if (ok) {
        for (int i = 0; i < count; i++) {
            key = QString("PACK%1").arg(i);
            s = m_avxConfig.readEntry(key);
            if (s.length() != 0)
                addPackageToList(s);
        }
    }
}

int PKGSelector::addPackageToView(const QString &fileName)
{
    if (!QFile::exists(fileName))
        return 0;
    PKGReader *reader = new PKGReader(fileName);
    PKGIconViewItem *item = new PKGIconViewItem(m_iconView, reader);
    m_iconView->ensureItemVisible(item);
#ifdef NOAH_HOST_RESIZE
    if (width() != 320) {
        resizeEvent(0);
        return 1;
    }
#endif
    if (m_iconView->verticalScrollBar()->isVisible())
        m_iconView->setColumnWidth(0, 300);
    else
        m_iconView->setColumnWidth(0, 316);
    return 1;
}

int PKGSelector::addPackageToList(const QString &fileName)
{
    QString id("");
    if (VPackageParse::getVFileID(QTextCodec::codecForName("GBK")->fromUnicode(fileName), id) != 0)
        return 0;
    if (id == QString::null || !id || id == "") {
        printf("ID is NULL\n");
        return 0;
    }
    id = QTextCodec::codecForName("GBK")->toUnicode(id.ascii());
    tagAvxInfo *info = new tagAvxInfo;
    info->fileName = fileName;
    info->id = id;
    gs_allAvxPackageList.append(info);
    return 1;
}

void PKGSelector::addOnePackage(const QString &fileName)
{
    if (addPackageToView(fileName)) {
        uint count = m_iconView->childCount();
        QString key = QString("PACK%1").arg(count - 1);
        m_config.writeEntry(key, fileName);
        m_config.writeEntry("PACK_NUM", QString("%1").arg(count));
        m_config.write(QString::null);
    }
}

void PKGSelector::procOneAvxPackage(const QString &fileName)
{
    if (addPackageToList(fileName)) {
        uint count = gs_allAvxPackageList.count();
        QString key = QString("PACK%1").arg(count - 1);
        m_avxConfig.writeEntry(key, fileName);
        m_avxConfig.writeEntry("PACK_NUM", QString("%1").arg(count));
        m_avxConfig.write(QString::null);
    }
}

void PKGSelector::procSearchPkg()
{
    qDebug("[%s:%d]%s", "pkgselector.cpp", 199, __FUNCTION__);
    m_iconView->clear();
    m_iconView->repaint();
    qApp->processEvents();
    QString s = m_config.readEntry("PACK_NUM");
    bool ok = true;
    uint count = s.toUInt(&ok);
    QString key("");
    if (ok) {
        for (uint i = 0; i < count; i++) {
            key = QString("PACK%1").arg(i);
            m_config.removeEntry(key);
        }
        m_config.removeEntry("PACK_NUM");
    }
    m_config.write(QString::null);
    NK2SearchFileDialog *dialog = new NK2SearchFileDialog(this);
    connect(dialog, SIGNAL(oneFileHaveFound(const QString &)), this, SLOT(addOnePackage(const QString &)));
    QStringList dirs;
    dirs.append(CARD);
    dirs.append(USR_DISK);
    dialog->start(dirs, QTextCodec::codecForName("GBK")->toUnicode(QString("*%1").arg(AVT_GetTextPackageExt(GetCurrentSubjectID())).latin1()));
    dialog->exec();
    delete dialog;
    if (m_iconView->childCount() <= 0) {
        QString s = tr("没有发现数据包,请登录以下网站下载\nwww.noahedu.com");
        NK2MessageBox::setCloseTime(5000);
        NK2MessageBox::information(this, QString::null, s, QString::null, QString::null, QString::null);
        NK2MessageBox::setCloseTime(2000);
        close();
    } else {
        m_iconView->setCurrentItem(m_iconView->firstChild());
        m_iconView->verticalScrollBar()->setValue(0);
        qApp->processEvents();
        QString s = m_avxConfig.readEntry("PACK_NUM");
        bool ok = true;
        uint count = s.toUInt(&ok);
        QString key("");
        if (ok) {
            for (uint i = 0; i < count; i++) {
                key = QString("PACK%1").arg(i);
                m_avxConfig.removeEntry(key);
            }
            m_avxConfig.removeEntry("PACK_NUM");
        }
        m_avxConfig.write(QString::null);
        dialog = new NK2SearchFileDialog(this);
        connect(dialog, SIGNAL(oneFileHaveFound(const QString &)), this, SLOT(procOneAvxPackage(const QString &)));
        dirs.clear();
        dirs.append(CARD);
        dirs.append(USR_DISK);
        dialog->start(dirs, QTextCodec::codecForName("GBK")->toUnicode(AVT_GetAviPackageExt(GetCurrentSubjectID())));
        dialog->exec();
        delete dialog;
    }
}

void PKGSelector::procIconViewItemClicked(QListViewItem *item)
{
    qDebug("procIconViewItemClicked()");
    if (!item)
        return;
    QString path = ((PKGIconViewItem *)item)->m_reader->fileName();
    QFile file(path);
    if (!file.exists()) {
        path.replace(QRegExp(USR_DISK2), tr("本地磁盘:"));
        path.replace(QRegExp(CARD2), tr("存储卡:"));
        path.replace(QRegExp("/"), "\\");
        NK2MessageBox::setCloseTime(4000);
        NK2MessageBox::warning(this, "", tr("“") + path + tr("”文件不存在"), QString::null, QString::null, QString::null);
        NK2MessageBox::setCloseTime(2000);
    } else {
        CourseBrowser browser(((PKGIconViewItem *)item)->m_reader, this, "coursebrowser");
#ifdef NOAH_HOST_PORT
        noahShowPage(&browser);
#else
        browser.showMaximized();
#endif
        browser.exec();
    }
}

void PKGSelector::procDirectOpenFile()
{
    QFile file(gs_strDirectOpenFileURL);
    if (!file.exists()) {
        QString path = gs_strDirectOpenFileURL;
        path.replace(QRegExp(USR_DISK2), tr("本地磁盘:"));
        path.replace(QRegExp(CARD2), tr("存储卡:"));
        path.replace(QRegExp("/"), "\\");
        NK2MessageBox::setCloseTime(4000);
        NK2MessageBox::warning(this, "", tr("“") + path + tr("”文件不存在"), QString::null, QString::null, QString::null);
        NK2MessageBox::setCloseTime(2000);
    } else {
        PKGReader *reader = new PKGReader(gs_strDirectOpenFileURL);
        {
            CourseBrowser browser(reader, this, "coursebrowser");
            browser.exec();
        }
        delete reader;
    }
    gs_strDirectOpenFileURL = QString::null;
    procFirstLoad();
}
