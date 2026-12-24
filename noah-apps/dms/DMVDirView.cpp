// DMVDirView: the directories and pages of a package.
//
// Reconstructed from bin/dms. The line number of the CHECK_PTR is compiled in: keep the
// line count above it.

#include "DMVDirView.h"
#include <qapplication.h>
#include <qlistview.h>
#include <qheader.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qevent.h>
#include <qdir.h>
#include <qpe/config.h>
#include <stdlib.h>
#include "DMVParseISO9660.h"
#include "DMVShowWidget.h"

extern int globalScreenWidth;
extern int globalScreenHeight;
extern int globalScreenFlag;

// The name is uic's, the pictures are files.
QPixmap qembed_findImage(const char *name)
{
    QString path = getenv("OPIEDIR");
    if (path.right(1) != "/")
        path += "/";
    path = path + "pics/np1000/dms/";
    path = path + name + ".png";
    return QPixmap(path);
}




















DMVDirView::DMVDirView(QString fileName, QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f, true), m_back(false)
{
    m_showWidget = 0;
    setFixedSize(globalScreenWidth, globalScreenHeight);
    QFont ft(font());
    ft.setPointSize(16);
    setFont(ft);
    SetCustomButtons(1);
    qApp->installEventFilter(this);
    setCaption(tr("选择文件"));
    m_list = new QListView(this);
    CHECK_PTR(m_list);
    m_list->addColumn(tr("图标"), 40);
    m_list->addColumn(tr("名称"), globalScreenWidth - 60);
    m_list->setAllColumnsShowFocus(true);
    m_list->setHScrollBarMode(QScrollView::AlwaysOff);
    m_list->setSorting(-1, false);
    m_list->setSelectionMode(QListView::Single);
    m_list->header()->hide();
    connect(m_list, SIGNAL(clicked( QListViewItem * )), this, SLOT(openDir( QListViewItem * )));
    m_list->setFixedSize(globalScreenWidth, globalScreenHeight - 40);
    m_list->move(0, 0);
    m_parse = new DMVParseISO9660(fileName, false);
    loadCurrDir();
}

DMVDirView::~DMVDirView()
{
    if (m_parse) {
        delete m_parse;
        m_parse = 0;
    }
    if (m_showWidget) {
        delete m_showWidget;
        m_showWidget = 0;
    }
    qApp->removeEventFilter(this);
}

void DMVDirView::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (m_parse->backDir())
            loadCurrDir();
        else {
            m_back = true;
            close();
        }
        break;
    case WindowDecorationInterface::ExtraB:
        m_back = true;
        close();
        break;
    default:
        break;
    }
}

bool DMVDirView::eventFilter(QObject *o, QEvent *e)
{
    if (isActiveWindow() && e->type() == QEvent::KeyPress) {
        QKeyEvent *k = (QKeyEvent *)e;
        switch (k->key()) {
        case Key_Escape:
            if (isActiveWindow()) {
                if (m_parse->backDir())
                    loadCurrDir();
                else {
                    m_back = true;
                    close();
                }
                return true;
            }
            break;
        case Key_Enter:
            qDebug("------current name,  Key_Enter DMVDirView ");
            openDir(m_list->currentItem());
            return true;
        }
    }
    return NMQWidget::eventFilter(o, e);
}

// Not called; the vendor's name is not known.
void DMVDirView::openRootDir()
{
    if (m_parse) {
        m_parse->setRootDir();
        loadCurrDir();
    }
}

void DMVDirView::openDir(QListViewItem *item)
{
    if (!item)
        return;
    QString name = item->text(1);
    int r = m_parse->cdDir(name);
    if (r == 1)
        loadCurrDir();
    else if (r == 2) {
        QString dir = m_parse->currDir();
        if (QDir::currentDirPath() != dir) {
            if (!QDir::setCurrent(dir)) {
                QString msg = tr("找不到题目文件!!!");
                QMessageBox::information(this, tr("提示"), msg, tr("确定"),
                                         QString::null, QString::null, 1);
                close();
                return;
            }
        }
        QString xml = m_parse->xmlName();
        if (!m_showWidget) {
            m_showWidget = new DMVShowWidget(m_parse->tags(), xml, 0, "showqustion");
            connect(m_showWidget, SIGNAL(signalClose()), this, SLOT(closeShowWidget()));
        } else
            m_showWidget->setXMLFile(xml);
        m_showWidget->showMaximized();
        saveConfig(xml, name);
    }
}

void DMVDirView::loadCurrDir()
{
    if (!m_parse)
        return;
    if (!m_parse->isDirOk()) {
        QString msg = tr("同步教材数据错误!!");
        QMessageBox::information(this, tr("提示"), msg, tr("确定"),
                                 QString::null, QString::null, 1);
        return;
    }
    m_list->clear();
    QMap<int, DMVDirInfo> list = m_parse->getShowList();
    int count = list.count();
    setCaption(m_parse->getParentNodeName());
    QString name;
    bool selected = false;
    for (int i = count - 1; i >= 0; i--) {
        name = list[i].name();
        int type = list[i].type();
        QListViewItem *item = new QListViewItem(m_list);
        if (type == 0) {
            QPixmap icon("icon.png");
            item->setPixmap(0, icon);
        } else if (type == DMVDirInfo::Dir)
            item->setPixmap(0, qembed_findImage("folderView"));
        else if (type == DMVDirInfo::Item)
            item->setPixmap(0, qembed_findImage("QuestionView"));
        else if (type == DMVDirInfo::LastDir) {
            item->setPixmap(0, qembed_findImage("folderView"));
            selected = true;
            m_list->setSelected(item, true);
            qDebug("-----hhhhhhhhhhhhhhh--------");
        }
        item->setText(1, name);
    }
    if (!selected) {
        m_list->setCurrentItem(m_list->firstChild());
        m_list->setSelected(m_list->firstChild(), true);
    }
}

// Adds a page to the list of the start window ([Gourp1] ... in dmv.ini, 5 or 7 entries).
void DMVDirView::saveConfig(QString fileName, QString showName)
{
    int max = 5;
    if (globalScreenFlag == 1)
        max = 7;
    QString sourcePath = m_parse->fileName();
#ifdef NOAH_HOST_ROOTFS
    QString dirPath = DMVParseISO9660::deviceDir(QDir::currentDirPath());
#else
    QString dirPath = QDir::currentDirPath();
#endif
    Config config("/Settings/dmv.ini", Config::File);
    config.setGroup("GourpCount");
    int count = config.readEntry("count", "0").toInt();
    int index = config.readEntry("index", "0").toInt();
    QString group("Gourp");
    bool found = false;
    for (int i = 0; i < count; i++) {
        config.setGroup(group + QString::number(i + 1));
        QString oldSourcePath = config.readEntry("sourcePath", "");
        QString oldDirPath = config.readEntry("dirPath", "");
        QString oldFileName = config.readEntry("filename", "");
        QString oldShowName = config.readEntry("showname", "");
        if (sourcePath == oldSourcePath && dirPath == oldDirPath && fileName == oldFileName
            && showName == oldShowName) {
            found = true;
            break;
        }
    }
    if (!found) {
        QString version = QString::number(0.98);
        if (count < max) {
            config.setGroup("GourpCount");
            config.writeEntry("count", count + 1);
            config.writeEntry("index", ++index);
            config.writeEntry("version", version);
        } else {
            if (index < max)
                index++;
            else
                index = 1;
            config.setGroup("GourpCount");
            config.writeEntry("index", index);
            config.writeEntry("version", version);
        }
        config.setGroup(group + QString::number(index));
        config.writeEntry("sourcePath", sourcePath);
        config.writeEntry("dirPath", dirPath);
        config.writeEntry("filename", fileName);
        config.writeEntry("showname", showName);
    }
}

QImage DMVDirView::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path = getenv("OPIEDIR");
    if (path.right(1) != "/")
        path += "/";
    path += "pics/np1000/dms/";
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        path += (state & 1) && (state & 2) ? "up_clk.png" : "up.png";
        break;
    case WindowDecorationInterface::ExtraB:
        path += (state & 1) && (state & 2) ? "open_clk.png" : "open.png";
        break;
    default:
        break;
    }
    return QImage(path);
}

QString DMVDirView::GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const
{
    QString path = getenv("OPIEDIR");
    if (path.right(1) != "/")
        path += "/";
    path += "pics/np1000/dms/";
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        path += (state & 1) && (state & 2) ? "up_clk.png" : "up.png";
        break;
    case WindowDecorationInterface::ExtraB:
        path += (state & 1) && (state & 2) ? "open_clk.png" : "open.png";
        break;
    default:
        break;
    }
    return path;
}

QString DMVDirView::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("返回上一级");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("返回主目录");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void DMVDirView::closeEvent(QCloseEvent *e)
{
    NMQWidget::closeEvent(e);
    emit signalClose();
}

void DMVDirView::closeShowWidget()
{
    if (m_showWidget) {
        delete m_showWidget;
        m_showWidget = 0;
    }
}
