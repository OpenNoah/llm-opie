// DMVMainWindow: the start window.
//
// Reconstructed from bin/dms.

#include "DMVMainWindow.h"
#include <qpe/qpeapplication.h>
#include <qpe/applnk.h>
#include <qpe/global.h>
#include <qpe/config.h>
#include <qtextcodec.h>
#include <qlistview.h>
#include <qheader.h>
#include <qmessagebox.h>
#include <qfile.h>
#include <qevent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "nk2pushbutton.h"
#include "nk2tool.h"
#include "mainwindow.h"
#include "DMVShowPublisher.h"
#include "DMVShowWidget.h"

int globalScreenWidth = 320;    // set by main()
int globalScreenHeight = 240;
int globalScreenFlag;           // 1: 480 pixels wide
QString M_ShowFileName("");  // the demonstration animation

DMVMainWindow::DMVMainWindow(QWidget *parent, const char *name, WFlags f)
    : NMQMainWindow(parent, name, f, true)
{
    if (globalScreenFlag == 1)
        M_ShowFileName = "/mnt/UsrDisk/学习/图形计算/数学画板/数学画板.nwf";
    else
        M_ShowFileName = "/mnt/UsrDisk/数学/图形计算/数学画板/数学画板.nwf";
    m_publisher = 0;
    m_dmsWindow = 0;
    m_showWidget = 0;
#ifdef NOAH_HOST_RESIZE
    m_layout = 0;
#endif
    QFont ft(font());
    ft.setPointSize(16);
    setFont(ft);
    QPEApplication::grabKeyboard();
    initUI();
}

void DMVMainWindow::initUI()
{
    qApp->installEventFilter(this);
    setCaption(tr("数学画板"));

    QPixmap back = getPixmap("dmsBackgroud.png");
    if (back.width() != globalScreenWidth) {
        QString name("dmsBackgroud");
        if (globalScreenWidth == 320) {
            name += "320.png";
            back = getPixmap(name.latin1());
        }
    }
    setBackgroundPixmap(back);

    QPixmap new1 = getPixmap("createnew1.png");
    QPixmap new2 = getPixmap("createnew1_clk.png");
    m_newBtn = new NK2PushButton(new1, new2, new2, this);
    m_newBtn->setGeometry(18, 32, 124, 32);
    connect(m_newBtn, SIGNAL(clicked()), this, SLOT(clickedNewCreateBtn()));

    QPixmap open1 = getPixmap("openall1.png");
    QPixmap open2 = getPixmap("openall1_clk.png");
    m_openBtn = new NK2PushButton(open1, open2, open2, this);
    m_openBtn->setGeometry(18, 90, 124, 32);
    connect(m_openBtn, SIGNAL(clicked()), this, SLOT(clickedOpenBtn()));

    QPixmap demo1 = getPixmap("flashhelp1.png");
    QPixmap demo2 = getPixmap("flashhelp1_clk.png");
    m_demoBtn = new NK2PushButton(demo1, demo2, demo2, this);
    m_demoBtn->setGeometry(18, 148, 124, 32);
    connect(m_demoBtn, SIGNAL(clicked()), this, SLOT(clickedDemoBtn()));

    m_list = new QListView(this, "file list");
    connect(m_list, SIGNAL(clicked( QListViewItem * )),
            this, SLOT(clickedMyList( QListViewItem * )));
    m_list->addColumn(tr("例题"));
    m_list->header()->hide();
    m_list->setAllColumnsShowFocus(true);
    m_list->setGeometry(151, 68, 151, 111);
    m_list->setHScrollBarMode(QScrollView::AlwaysOff);
    m_list->setVScrollBarMode(QScrollView::AlwaysOff);
    m_list->setLineWidth(2);
    if (globalScreenFlag == 1) {
        m_newBtn->setGeometry(22, 53, 159, 33);
        m_openBtn->setGeometry(22, 101, 159, 33);
        m_demoBtn->setGeometry(22, 147, 159, 33);
        m_list->setGeometry(201, 54, 255, 165);
    }
    readRecordInitList();
#ifdef NOAH_HOST_RESIZE
    noahOwnLayout(this);
    m_layout = new NoahStretch(this, QSize(320, 214));
    m_layout->stretch(m_list);
#endif
}

#ifdef NOAH_HOST_RESIZE
void DMVMainWindow::resizeEvent(QResizeEvent *e)
{
    NMQMainWindow::resizeEvent(e);
    if (m_layout)
        m_layout->apply();
}
#endif

QPixmap DMVMainWindow::getPixmap(const char *name)
{
    QString path = getenv("OPIEDIR");
    if (path.right(1) != "/")
        path += "/";
    path = path + "pics/np1000/dms/";
    path = path + name;
    return QPixmap(path);
}

void DMVMainWindow::clickedDemoBtn()
{
    QString name = QTextCodec::codecForName("gbk")->fromUnicode(M_ShowFileName);
    if (QFile::exists(QTextCodec::codecForName("gbk")->toUnicode(M_ShowFileName.latin1())))
        NK2_NEPlayer(M_ShowFileName.latin1());
    else {
        QString msg = tr("没有找到演示文件!!");
        QMessageBox::information(this, tr("提示"), msg, tr("确定"),
                                 QString::null, QString::null, 1);
    }
}

// Plays an animation with the neplayer, or starts that if it is not running yet.
void DMVMainWindow::NK2_NEPlayer(const char *fileName)
{
    AppLnk app(QPEApplication::qpeDir() + "apps2/undisplay/" + "neplayer.desktop");
    if (app.isValid()) {
        Global::terminate(&app);
        QString cmd = QString("%1######%2").arg(app.exec())
                          .arg(QTextCodec::codecForName("gbk")->toUnicode(fileName));
        Global::xxExecute(cmd);
    } else {
        char cmd[500];
        memset(cmd, 0, 500);
#ifdef __mips__
        sprintf(cmd, "neplayer######%s", fileName);     // vendor: no length check
#else
        sprintf(cmd, "neplayer######%.480s", fileName);
#endif
        Global::xxExecute(QTextCodec::codecForName("gbk")->toUnicode(cmd));
    }
}

DMVMainWindow::~DMVMainWindow()
{
    qApp->removeEventFilter(this);
    QPEApplication::ungrabKeyboard();
#ifdef NOAH_HOST_RESIZE
    delete m_layout;
    m_layout = 0;
#endif
    if (m_publisher) {
        delete m_publisher;
        m_publisher = 0;
    }
    if (m_dmsWindow) {
        delete m_dmsWindow;
        m_dmsWindow = 0;
    }
    if (m_showWidget) {
        delete m_showWidget;
        m_showWidget = 0;
    }
}

void DMVMainWindow::clickedMyList(QListViewItem *item)
{
    if (!item)
        return;
    int index = item->text(6).toInt();
    QString sourcePath = m_sourcePaths.at(index);
    QString dirPath = m_dirPaths.at(index);
    QString fileName = m_fileNames.at(index);
    QTextCodec *codec = QTextCodec::codecForName("GBK");
    QString path = codec->toUnicode(sourcePath.latin1());
    bool there = false;
    if (sourcePath.find("/mnt/UsrDisk/") == 0)
        there = true;
    else if (sourcePath.find("/mnt/mmc/") == 0)
        there = NK2Tool::isExistsSDCard();
    if (there && QFile::exists(path)) {
        if (m_showWidget) {
            delete m_showWidget;
            m_showWidget = 0;
        }
        m_showWidget = new DMVShowWidget(sourcePath, dirPath, fileName, 0, "showqustion");
        connect(m_showWidget, SIGNAL(signalClose()), this, SLOT(closeShowWidget()));
        m_showWidget->showMaximized();
    } else {
        QMessageBox::information(this, tr("提示"), tr("没有找到对应的教材包!!"), tr("确定"),
                                 QString::null, QString::null, 1);
        m_list->takeItem(item);
        deleteRecordFormFile(index);
    }
}

void DMVMainWindow::closeWidgetPublisher()
{
    readRecordInitList();
}

// The pages DMVDirView::saveConfig() noted.
void DMVMainWindow::readRecordInitList()
{
    int max = 5;                // vendor: not used, see DMVDirView::saveConfig()
    if (globalScreenFlag == 1)
        max = 7;
    m_sourcePaths.clear();
    m_dirPaths.clear();
    m_fileNames.clear();
    m_list->clear();
    Config config("/Settings/dmv.ini", Config::File);
    config.setGroup("GourpCount");
    double version = config.readEntry("version", "0.0").toDouble();
    if (version < 0.98) {
        QFile::remove("/Settings/dmv.ini");
        return;
    }
    int count = config.readEntry("count", "0").toInt();
    QString group("Gourp");
    for (int i = 0; i < count; i++) {
        config.setGroup(group + QString::number(i + 1));
        QString sourcePath = config.readEntry("sourcePath", "");
        QString dirPath = config.readEntry("dirPath", "");
        QString fileName = config.readEntry("filename", "");
        QString showName = config.readEntry("showname", "");
        m_sourcePaths.push_back(sourcePath);
        m_dirPaths.push_back(dirPath);
        m_fileNames.push_back(fileName);
        if (sourcePath != "" && dirPath != "" && fileName != "" && showName != "") {
            QListViewItem *item = new QListViewItem(m_list);
            item->setText(0, showName);
            item->setText(6, QString::number(i));       // read back by clickedMyList()
        }
    }
}

void DMVMainWindow::deleteRecordFormFile(int index)
{
    Config config("/Settings/dmv.ini", Config::File);
    QString group("Gourp");
    config.setGroup(group + QString::number(index + 1));
    config.writeEntry("sourcePath", "");
    config.writeEntry("dirPath", "");
    config.writeEntry("filename", "");
    config.writeEntry("showname", "");
}

void DMVMainWindow::clickedNewCreateBtn()
{
    if (m_showWidget) {
        delete m_showWidget;
        m_showWidget = 0;
    }
    if (m_dmsWindow) {
        delete m_dmsWindow;
        m_dmsWindow = 0;
    }
    m_dmsWindow = new MainWindow(false, "");
    connect(m_dmsWindow, SIGNAL(signalClose()), this, SLOT(closeDMSWindow()));
    if (m_dmsWindow) {
        m_dmsWindow->createFunBtn();
        m_dmsWindow->showMaximized();
    }
}

void DMVMainWindow::clickedOpenBtn()
{
    if (m_showWidget) {
        delete m_showWidget;
        m_showWidget = 0;
    }
    if (m_dmsWindow) {
        delete m_dmsWindow;
        m_dmsWindow = 0;
    }
    if (!m_publisher) {
        m_publisher = new DMVShowPublisher(this, "publisher");
        connect(m_publisher, SIGNAL(signalClose()), this, SLOT(closeWidgetPublisher()));
    }
    m_publisher->showMaximized();
}

bool DMVMainWindow::eventFilter(QObject *o, QEvent *e)
{
    if (isActiveWindow() && e->type() == QEvent::KeyPress) {
        QKeyEvent *k = (QKeyEvent *)e;
        switch (k->key()) {
        case Key_Escape:
            close();
            return true;
        case 0x1055:        // a vendor key
            return true;
        }
    }
    return NMQMainWindow::eventFilter(o, e);
}

void DMVMainWindow::closeDMSWindow()
{
    if (m_dmsWindow) {
        delete m_dmsWindow;
        m_dmsWindow = 0;
    }
}

void DMVMainWindow::closeShowWidget()
{
    if (m_showWidget) {
        delete m_showWidget;
        m_showWidget = 0;
    }
}
