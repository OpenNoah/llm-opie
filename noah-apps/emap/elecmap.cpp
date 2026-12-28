#include "elecmap.h"
#include <iostream>
#include <qdatetime.h>
#include <qdir.h>
#include <qheader.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qtextcodec.h>
#include <qpe/qcopenvelope_qws.h>
#include "nk2imageview.h"
#include "nk2messagebox.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#endif

#define MAP_DIR "/mnt/UsrDisk/娱乐/电子地图/"

void NK2ElecMap::initFileList()
{
    QTextCodec *codec = QTextCodec::codecForName("GBK");
    QString path = codec->toUnicode(MAP_DIR);
    QString filter("*.jpg;*.bmp;*.png");
#ifdef NOAH_HOST_PORT
    noahMakeDirs(path);                 // where the maps go
#endif
    QDir dir(path, QString::null, QDir::IgnoreCase, QDir::All);
    if (dir.isReadable()) {
        const QFileInfoList *files = dir.entryInfoList(filter, QDir::Files, QDir::Time);
        if (files) {
            QFileInfoListIterator it(*files);
            QFileInfo *info;
            while ((info = it.current())) {
                QListViewItem *item = new QListViewItem(list);
                QString name = info->fileName();
                QString size = QString::number((int)(info->size() * 10.0 / 1024) * 0.1) + "K";
                QDate day = info->lastModified().date();
                // np1501: daysInMonth() where day() is meant
                QString date = QString::number(day.year()) + "-" + QString::number(day.month()) + "-"
#ifdef NOAH_HOST_PORT
                    + QString::number(day.day());
#else
                    + QString::number(day.daysInMonth());
#endif
                item->setText(0, name);
                item->setText(1, size);
                item->setText(2, date);
                item->setText(6, info->fileName());
                ++it;
            }
        }
    }
}

NK2ElecMap::~NK2ElecMap()
{
    if (viewer) {
        delete viewer;
        viewer = 0;
    }
}

void NK2ElecMap::clickedLoadMap(QListViewItem *)
{
    loadMap();
}

void NK2ElecMap::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape)
        close();
    else
        QMainWindow::keyPressEvent(e);
}

void NK2ElecMap::initUI()
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    label = new QLabel(tr("请选择地图:"), this);
    layout->addWidget(label);
    label->setFont(QFont("Helvetica", 18, QFont::Bold));
    list = new MyListView(this, "file list");
#line 131
    CHECK_PTR(list);
    layout->addWidget(list);
    list->addColumn(tr("Name"), 166);
    list->addColumn(tr("Size"), 50);
    list->addColumn(tr("Date"), 84);
    list->setAllColumnsShowFocus(true);
    list->setVScrollBarMode(QScrollView::AlwaysOn);
    connect(list, SIGNAL(clicked( QListViewItem * )), this, SLOT(clickedLoadMap( QListViewItem * )));
    connect(list, SIGNAL(pressEnterKey()), this, SLOT(loadMap()));
    initFileList();
    list->setCurrentItem(list->firstChild());
    list->header()->hide();
    viewer = 0;
}

void NK2ElecMap::loadMap()
{
    QListViewItem *item = list->currentItem();
    if (!item)
        return;
    QTextCodec *codec = QTextCodec::codecForName("GBK");
    QString name = codec->fromUnicode(item->text(0));
    name = MAP_DIR + name;
    codec = QTextCodec::codecForName("GBK");
    name = codec->toUnicode(name.latin1());
    if (viewer) {
        delete viewer;
        viewer = 0;
    }
    viewer = new NK2ImageView(name, 0, "imageview", 0);
    viewer->showMaximized();
}

void NK2ElecMap::showTipMessage()
{
    if (list->childCount() == 0) {
        NK2MessageBox::setCloseTime(3000);
        NK2MessageBox::information(this, QString::null, tr("    请下载地图文件!"), QString::null,
                                   QString::null, QString::null, 0, -1);
        close();
    }
}

NK2ElecMap::NK2ElecMap(QWidget *parent, const char *name)
    : QMainWindow(parent, name)
{
#ifdef NOAH_HOST_RESIZE
    resize(320, 214);
#else
    setFixedSize(320, 214);
#endif
    setCaption(tr("电子地图"));
    clearWFlags(WStyle_Minimize);
    setFont(QFont("times", 16, QFont::Normal));
    QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
    initUI();
    showMaximized();
    QTimer::singleShot(100, this, SLOT(showTipMessage()));
}

/* Left and right are up and down. */
void MyListView::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Left) {
        QKeyEvent *k = new QKeyEvent(QEvent::KeyPress, Key_Up, 0, 0);
        QListView::keyPressEvent(k);
        delete k;
    } else if (e->key() == Key_Right) {
        QKeyEvent *k = new QKeyEvent(QEvent::KeyPress, Key_Down, 0, 0);
        QListView::keyPressEvent(k);
        delete k;
    } else if (e->key() == Key_Enter) {
        emit pressEnterKey();
    } else if (e->key() == Key_Menu) {
    } else {
        QListView::keyPressEvent(e);
    }
}

#ifdef NOAH_HOST_RESIZE
void MyListView::resizeEvent(QResizeEvent *e)
{
    QListView::resizeEvent(e);
    if (columns() > 0)                  // the names get the room
        setColumnWidth(0, QMAX(width() - 154, 100));
}
#endif
