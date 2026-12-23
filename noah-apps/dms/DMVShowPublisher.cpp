// DMVShowPublisher: the packages found on the disk and the SD card, as icons. The list is
// kept in /Settings/dmv.conf.
//
// Reconstructed from bin/dms.

#include "DMVShowPublisher.h"
#include <qapplication.h>
#include <qiconview.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qevent.h>
#include <qfile.h>
#include <qtimer.h>
#include <qtextcodec.h>
#include <qfontmetrics.h>
#include <qpe/config.h>
#include <qcopchannel_qws.h>
#include <stdlib.h>
#include "DMVParseISO9660.h"
#include "DMVDirView.h"
#include "nk2searchfiledialog.h"
#include "nk2messagebox.h"
#include "nk2tool.h"

extern int globalScreenWidth;
extern int globalScreenHeight;
extern int globalScreenFlag;

DMVShowPublisher::~DMVShowPublisher()
{
    qDebug("----887777777-------");
    if (m_dirView) {
        delete m_dirView;
        m_dirView = 0;
    }
    qApp->removeEventFilter(this);
}

void DMVShowPublisher::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        m_searched = false;
        loadPushliserInfo();
        break;
    case WindowDecorationInterface::ExtraB:
        m_back = true;
        close();
        break;
    default:
        break;
    }
}

void DMVShowPublisher::cardMessage(const QCString &msg, const QByteArray &)
{
    // vendor: every change is reported twice, the first is ignored
    static bool second = false;
    if (msg == "sd_device_changed()") {
        if (second) {
            if (isActiveWindow()) {
                m_searched = false;
                loadPushliserInfo();
            } else {
                m_needReload = true;
            }
        }
        second = !second;
    }
}

void DMVShowPublisher::loadPushliserInfo()
{
    if ((!m_onePackage && !m_searched) || !QFile::exists("/Settings/dmv.conf")) {
        QStringList paths;
        paths.append("/mnt/UsrDisk/");
        m_hasCard = NK2Tool::isExistsSDCard();
        if (m_hasCard)
            paths.append("/mnt/mmc/");
        m_fileNames.clear();
        NK2SearchFileDialog *dlg = new NK2SearchFileDialog(this);
        if (globalScreenFlag)
            dlg->move((globalScreenWidth - dlg->width()) / 2, (globalScreenHeight - dlg->height()) / 2);
        connect(dlg, SIGNAL(oneFileHaveFound(const QString &)),
                this, SLOT(addFileName( const QString & )));
        dlg->start(paths, "*.mtb");
        dlg->exec();
        dlg->hide();
        delete dlg;
        saveConfig();
        m_searched = true;
    } else if (!m_onePackage && m_searched) {
        loadConfig();
        if (m_fileNames.count() == 0)
            return;
    }
    m_iconView->clear();
    QString fileName;
    // RE: vendor quirk: without any file the message comes even when m_names still holds
    // the names of an earlier search.
    bool found = false;
    if (m_fileNames.count() > 0) {
        QStringList::Iterator it;
        for (it = m_fileNames.begin(); it != m_fileNames.end(); ++it) {
            fileName = *it;
            m_parse = new DMVParseISO9660(fileName, true);
            if (m_parse->isOk()) {
                QIconViewItem *item = new QIconViewItem(m_iconView, m_parse->name());
                item->setPixmap(QPixmap("icon.png"));
                item->setRenameEnabled(false);
                m_names.insert(fileName, m_parse->name());
            }
            delete m_parse;
            m_parse = 0;
        }
        if (!m_names.isEmpty())
            found = true;
    }
    if (!found) {
        QString msg = tr("没有发现数据包,请登录以下网站下载:\nwww.noahedu.com");
        NK2MessageBox::information(this, QString::null, msg, QString::null);
        m_back = true;
        close();
    } else {
        m_iconView->setSelected(m_iconView->firstItem(), true);
    }
    if (m_connectCard) {
        QCopChannel *channel = new QCopChannel("QPE/Card", this);
        connect(channel, SIGNAL(received(const QCString&,const QByteArray&)),
                this, SLOT(cardMessage(const QCString&,const QByteArray&)));
        m_connectCard = false;
    }
}

void DMVShowPublisher::loadConfig()
{
    m_fileNames.clear();
    Config config("/Settings/dmv.conf", Config::File);
    config.setGroup("GroupMtb");
    QString fileName("");
    int count = config.readEntry("CountMtb", "0").toInt();
    for (int i = 0; i < count; i++) {
        fileName = config.readEntry(QString::number(i), "");
        if ("" != fileName)
            m_fileNames.append(fileName);
    }
}

bool DMVShowPublisher::eventFilter(QObject *o, QEvent *e)
{
    if (!isHidden() && isActiveWindow() && e->type() == QEvent::KeyPress) {
        QKeyEvent *k = (QKeyEvent *)e;
        switch (k->key()) {
        case Key_Escape:
            if (isActiveWindow()) {
                m_back = true;
                close();
                return true;
            }
            break;
        case Key_Enter:
            openDir(getSelectedItem());
            return true;
        }
    }
    return NMQDialog::eventFilter(o, e);
}

void DMVShowPublisher::openDir(QIconViewItem *item)
{
    if (!item)
        return;
    QString text = item->text();
    qDebug("------item strat ");
    QMap<QString, QString>::Iterator it = m_names.begin();
    QString fileName;
    QString name;
    while (it != m_names.end()) {
        fileName = it.key();
        name = it.data();
        if (name == text) {
            qDebug("======enter one package=%s ", fileName.latin1());
            if (m_dirView) {
                delete m_dirView;
                m_dirView = 0;
            }
            QTextCodec *codec = QTextCodec::codecForName("GBK");
            QString path = codec->toUnicode(fileName.latin1());
            bool there = false;
            if (fileName.find("/mnt/UsrDisk/") == 0)
                there = true;
            else if (fileName.find("/mnt/mmc/") == 0)
                there = NK2Tool::isExistsSDCard();
            if (there && QFile::exists(path)) {
                m_dirView = new DMVDirView(fileName, 0, "dirbrower");
                m_dirView->showMaximized();
                connect(m_dirView, SIGNAL(signalClose()), this, SLOT(closeDirWidget()));
                break;
            } else {
                m_iconView->takeItem(item);
                delete item;
                m_iconView->update();
                deleteFormConfig(fileName);
                QMessageBox::information(this, tr("提示"), tr("没有找到对应的教材包!!"), tr("确定"),
                                         QString::null, QString::null, 1);
            }
        }
        ++it;
    }
}

DMVShowPublisher::DMVShowPublisher(QString fileName, QWidget *parent, const char *name, WFlags f)
    : NMQDialog(parent, name, f)        // vendor: the flags land in modal
{
    SetCustomButtons(0);
    m_onePackage = true;
    m_fileNames.append(fileName);
    initUI();
}

void DMVShowPublisher::deleteFormConfig(QString fileName)
{
    Config config("/Settings/dmv.conf", Config::File);
    config.setGroup("GroupMtb");
    QString s("");
    int count = config.readEntry("CountMtb", "0").toInt();
    for (int i = 0; i < count; i++) {
        s = config.readEntry(QString::number(i), "");
        if (fileName == s) {
            config.removeEntry(QString::number(i));
            break;
        }
    }
}

QImage DMVShowPublisher::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path = getenv("OPIEDIR");
    if (path.right(1) != "/")
        path += "/";
    path += "pics/np1000/dms/";
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        path += (state & 1) && (state & 2) ? "refresh_clk.png" : "refresh.png";
        break;
    case WindowDecorationInterface::ExtraB:
        path += (state & 1) && (state & 2) ? "up_clk.png" : "up.png";
        break;
    default:
        break;
    }
    return QImage(path);
}

QString DMVShowPublisher::GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const
{
    QString path = getenv("OPIEDIR");
    if (path.right(1) != "/")
        path += "/";
    path += "pics/np1000/dms/";
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        path += (state & 1) && (state & 2) ? "refresh_clk.png" : "refresh.png";
        break;
    case WindowDecorationInterface::ExtraB:
        path += (state & 1) && (state & 2) ? "up_clk.png" : "up.png";
        break;
    default:
        break;
    }
    return path;
}

DMVShowPublisher::DMVShowPublisher(QWidget *parent, const char *name, WFlags f)
    : NMQDialog(parent, name, f, 0, true)        // vendor: the flags land in modal
{
    SetCustomButtons(2);
    m_onePackage = false;
    initUI();
}

void DMVShowPublisher::initUI()
{
    m_connectCard = true;
    m_searched = true;
    m_back = false;
    m_dirView = 0;
    m_parse = 0;
    m_hasCard = false;
    m_needReload = false;
    setFixedSize(globalScreenWidth, globalScreenHeight);
    QFont ft(font());
    ft.setPointSize(16);
    setFont(ft);
    clearWFlags(WStyle_ContextHelp);
    qApp->installEventFilter(this);
    setCaption(tr("例题浏览"));
    m_iconView = new QIconView(this);
    m_iconView->setSelectionMode(QIconView::Single);
    m_iconView->setFixedSize(globalScreenWidth, globalScreenHeight - 50);
    m_iconView->move(0, 0);
    setFocusProxy(m_iconView);
    m_iconView->setFrameStyle(QFrame::NoFrame);
    m_iconView->setShowToolTips(false);
    m_iconView->setUpdatesEnabled(true);
    m_iconView->setItemsMovable(false);
    m_iconView->setAutoArrange(true);
    m_iconView->setSelectionMode(QIconView::Single);
    m_iconView->setMargin(0);
    m_iconView->setSpacing(2);
    m_iconView->setSorting(false);
    m_iconView->setWordWrapIconText(true);
    QFontMetrics fm(m_iconView->font());
    int w = fm.width(tr("国"));
    m_iconView->setMaxItemWidth(w * 5);
    connect(m_iconView, SIGNAL(clicked( QIconViewItem * )), this, SLOT(openDir( QIconViewItem * )));
    QTimer::singleShot(50, this, SLOT(loadPushliserInfo()));
}

QString DMVShowPublisher::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("刷新");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("返回上一级");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void DMVShowPublisher::addFileName(const QString &fileName)
{
    QTextCodec *codec = QTextCodec::codecForName("GBK");
    QString s = codec->fromUnicode(fileName);
    m_fileNames.append(s);
}

void DMVShowPublisher::saveConfig()
{
    Config config("/Settings/dmv.conf", Config::File);
    config.setGroup("GroupMtb");
    config.clearGroup();
    int i = 0;
    QStringList::Iterator it;
    for (it = m_fileNames.begin(); it != m_fileNames.end(); ++it) {
        config.writeEntry(QString::number(i), *it);
        i++;
    }
    config.writeEntry("CountMtb", i);
}

void DMVShowPublisher::closeEvent(QCloseEvent *e)
{
    emit signalClose();
    NMQDialog::closeEvent(e);
}

void DMVShowPublisher::paintEvent(QPaintEvent *e)
{
    if (m_needReload && isVisible()) {
        m_needReload = false;
        QTimer::singleShot(50, this, SLOT(loadPushliserInfo()));
    }
    NMQDialog::paintEvent(e);
}

QIconViewItem *DMVShowPublisher::getSelectedItem()
{
    QIconViewItem *item = m_iconView->firstItem();
    if (item && !item->nextItem()) {
        m_iconView->setSelected(item, true);
        return item;
    }
    for (; item; item = item->nextItem()) {
        if (item->isSelected())
            break;
    }
    return item;
}

void DMVShowPublisher::closeDirWidget()
{
    if (m_dirView) {
        delete m_dirView;
        m_dirView = 0;
    }
}
