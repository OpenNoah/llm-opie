#include <qcopchannel_qws.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qimage.h>
#include <qmessagebox.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/applnk.h>
#include <qpe/config.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "mainlistwindow.h"
#include "nm_map.h"
#include "nmfilebrowser.h"
#include "nmlistbox.h"
#include "player.h"

#ifndef __mips__
#define sprintf(buf, ...) snprintf(buf, sizeof(buf), __VA_ARGS__)       // Vendor bug: long names
#define strcpy(buf, text) qstrncpy(buf, text, sizeof(buf))
#endif

static int iKey = 0;

void MainListWindow::SearchingLesson(char *path)
{
    char command[256];
    memset(command, 0, 256);
    char tmp[] = "/Settings/searchTmpFile";
    sprintf(command, "find %s -name '*.[Ss][Ww][Ff]' -type f > %s", path, tmp);
    system(command);
    sprintf(command, "find %s -name '*.[Nn][Ww][Ff]' -type f >> %s", path, tmp);
    system(command);
    QFile f(tmp);
    if (f.open(IO_ReadOnly)) {
        QString name;
        QString title;
        QTextCodec::codecForName("gbk");
        char line[256];
        while (f.readLine(line, 255) != -1) {
            name = QTextCodec::codecForName("gbk")->toUnicode(line);
            name.replace(QRegExp("[\r\n]"), "");
            int slash = name.findRev("/");
            title = name.right(name.length() - slash - 1);
            title = title.left(title.length() - 4);
            list->insertItem(iKey, title);
            files->insert(iKey, name);
            iKey++;
        }
        f.close();
    }
}

QString MainListWindow::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraD:
        tip = tr("open");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("refresh");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("delete");
        break;
    case WindowDecorationInterface::ExtraA:
        tip = tr("clear");
        break;
    }
    return tip;
}

void MainListWindow::openFile()
{
    if (!browser) {
        browser = new NMFileBrowser(0, 0, false, 0);
        connect(browser, SIGNAL(lostFocus()), this, SLOT(endOpenFile()));
    }
    QString dir = QTextCodec::codecForName("gbk")->toUnicode("/mnt/UsrDisk/娱乐/闪客地带/");
    browser->setDir(dir);
    browser->setNameFilter("*.nwf *.swf");
    browser->setMultiSelection(true);
    browser->showMaximized();
}

MainListWindow::MainListWindow(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    leaving = false;
    Init();
}

void MainListWindow::ButtonClicked(WindowDecorationInterface::Button b)
{
#ifndef __mips__
    if (b < WindowDecorationInterface::ExtraA || b > WindowDecorationInterface::ExtraD)
        return;                         // Vendor bug: not checked
#endif
    (this->*button[b - 4])();
}

void MainListWindow::AutoAddFile()
{
    QTimer::singleShot(0, this, SLOT(AutoSearchFile()));
}

MainListWindow::~MainListWindow()
{
    if (playing) {
        if (player)
            delete player;
        player = 0;
    }
    SaveConfig();
    if (list)
        delete list;
    list = 0;
    delete files;
    files = 0;
    if (browser) {
        delete browser;
        browser = 0;
    }
    QCopChannel::send("QPE/IME", "imeEnableShow()");
}

void MainListWindow::ClearItems()
{
    if (!list->count())
        return;
    if (QMessageBox::information(this, tr("clear"), tr("delete all items?"), tr("ok"), tr("cancel")))
        return;
    list->clear();
    files->clear();
    iKey = 0;
}

void MainListWindow::Init()
{
    setCaption(tr("flash"));
    clearWFlags(WStyle_Minimize);
    setWFlags(getWFlags() | WStyle_ContextHelp);
    setName("FlashWindow");
    browser = 0;
    player = 0;
    NM_Map::createMap();
    files = NM_Map::getMap();
    list = new NMListBox(this);
    list->setGeometry(0, 0, 320, 220);
    connect(list, SIGNAL(releasedKeyDownAtBottomItem(QListBoxItem *)), this, SLOT(setListBoxTopItem(QListBoxItem *)));
    connect(list, SIGNAL(releasedKeyUpAtTopItem(QListBoxItem *)), this, SLOT(setListBoxBottomItem(QListBoxItem *)));
    connect(list, SIGNAL(clicked(QListBoxItem *)), this, SLOT(OpenFlashClick(QListBoxItem *)));
    connect(list, SIGNAL(doubleClicked(QListBoxItem *)), this, SLOT(OpenFlash(QListBoxItem *)));
    connect(list, SIGNAL(releasedKeyEnter(QListBoxItem * )), this, SLOT(OpenFlash(QListBoxItem *)));
    setFocusProxy(list);
    SetCustomButtons(4);
    button[0] = &MainListWindow::ClearItems;
    button[1] = &MainListWindow::removeItem;
    button[2] = &MainListWindow::refreshFile;
    button[3] = &MainListWindow::openFile;
    LoadConfig();
    if (!list->count())
        AutoAddFile();
    playing = false;
    list->installEventFilter(this);
    installEventFilter(this);
    showMaximized();
    QCopChannel::send("QPE/IME", "imeUnableShow()");
}

void MainListWindow::SaveConfig()
{
    Config config("Flash");
    config.setGroup("File");
    config.writeEntry("FileCount", (int)files->count());
    QMap<int, QString>::Iterator it;
    int i = 0;
    it = files->begin();
    while (it != files->end()) {
        QString key = "File" + QString("%1").arg(i);
        QString path = it.data();
        config.writeEntry(key, path);
        i++;
        ++it;
    }
    config.write();
}

void MainListWindow::SetPlayFlag()
{
    playing = false;
    showMaximized();
}

void MainListWindow::AutoSearchFile()
{
    list->clear();
    files->clear();
    iKey = 0;
    SearchingLesson("/mnt/UsrDisk/娱乐/闪客地带/");
    SearchingLesson("/mnt/mmc/娱乐/闪客地带/");
    if (list->count()) {
        list->setSelected(0, true);
        list->triggerUpdate(true);
        current = list->item(0);
    } else
        current = 0;
}

void MainListWindow::endOpenFile()
{
    if (browser->result() != 1)
        return;
    if (!browser->isMultiSelection())
        return;
    NMFileItem *item = browser->firstChild();
    if (!item)
        return;
    while (item) {
        QString path;
        if (item->isSelected()) {
            path = item->getFilePath();
            char name[256] = {0};
            memset(name, 0, 256);
            strcpy(name, QTextCodec::codecForName("gbk")->fromUnicode(path));
            if (QFileInfo(path).isFile()) {
                if (!NM_Map::findflashbydata(path)) {
                    char *slash = strrchr(name, '/');
                    char base[256] = {0};
                    memset(base, 0, 256);
                    memmove(base, slash + 1, strlen(slash) - 1);
                    QString title = QTextCodec::codecForName("gbk")->toUnicode(base);
                    title = title.left(title.length() - 4);
                    list->insertItem(iKey, title);
                    QString full = QTextCodec::codecForName("gbk")->toUnicode(name);
                    files->insert(iKey, full);
                    iKey++;
                }
            } else {
                QString end = path.right(3);
                if (end != "/..") {
                    char command[256];
                    memset(command, 0, 256);
                    char tmp[] = "/Settings/searchTmpFile";
                    sprintf(command, "find %s -name '*.swf' -type f > %s", name, tmp);
                    system(command);
                    sprintf(command, "find %s -name '*.swf' -type f >> %s", name, tmp);
                    system(command);
                    sprintf(command, "find %s -name '*.nwf' -type f >> %s", name, tmp);
                    system(command);
                    QFile f(tmp);
                    if (f.open(IO_ReadOnly)) {
                        QString found;
                        QString title;
                        QTextCodec::codecForName("gbk");
                        char line[256];
                        while (f.readLine(line, 255) != -1) {
                            found = QTextCodec::codecForName("gbk")->toUnicode(line);
                            found.replace(QRegExp("[\r\n]"), "");
                            if (!NM_Map::findflashbydata(found)) {
                                int slash = found.findRev("/");
                                title = found.right(found.length() - slash - 1);
                                title = title.left(title.length() - 4);
                                list->insertItem(iKey, title);
                                files->insert(iKey, found);
                                iKey++;
                            }
                        }
                        f.close();
                    }
                }
            }
        }
        item = (NMFileItem *)item->nextSibling();
    }
    if (list->count()) {
        list->setSelected(0, true);
        list->triggerUpdate(true);
        current = list->item(0);
    } else
        current = 0;
}

void MainListWindow::refreshFile()
{
    list->clear();
    files->clear();
    iKey = 0;
    SearchingLesson("/mnt/UsrDisk/");
    SearchingLesson("/mnt/mmc/");
    if (list->count()) {
        list->setSelected(0, true);
        list->triggerUpdate(true);
        current = list->item(0);
    } else
        current = 0;
}

void MainListWindow::LoadConfig()
{
    iKey = 0;
    Config config("Flash");
    config.setGroup("File");
    int count = config.readNumEntry("FileCount", 2);
    for (int i = 0; i < count; i++) {
        QString key = "File" + QString("%1").arg(i);
        QString path = config.readEntry(key);
        char name[256] = {0};
        memset(name, 0, 256);
        strcpy(name, QTextCodec::codecForName("gbk")->fromUnicode(path));
        if (access(name, F_OK) != 0)
            continue;
        char *slash = strrchr(name, '/');
        char base[256] = {0};
        memset(base, 0, 256);
        memmove(base, slash + 1, strlen(slash) - 1);
        QString title = QTextCodec::codecForName("gbk")->toUnicode(base);
        title = title.left(title.length() - 4);
        list->insertItem(i, title);
        QString full = QTextCodec::codecForName("gbk")->toUnicode(name);
        files->insert(i, full);
        iKey++;                         // Vendor bug: after a missing file the next number is one in use
    }
}

void MainListWindow::setListBoxBottomItem(QListBoxItem *)
{
    int count = list->count();
    if (count > 1) {
        list->setSelected(count - 1, true);
        list->triggerUpdate(true);
    }
}

void MainListWindow::OpenFlash(QListBoxItem *item)
{
    if (playing)
        return;
    playing = true;
    file = NM_Map::findflash(list->ID(item));
    if (file.isEmpty())
        return;                         // Vendor bug: playing stays set, no film starts any more
    system("killall -9 audio");
    char name[256] = {0};
    memset(name, 0, 256);
    strcpy(name, QTextCodec::codecForName("gbk")->fromUnicode(file));
    if (file.right(4).lower() == ".nwf") {
        AppLnk lnk(QPEApplication::qpeDir() + "apps2/undisplay/" + "neplayer.desktop");
        if (lnk.isValid()) {
            Global::terminate(&lnk);
            QString text = QString("%1######%2######%3######%4######%5").arg(lnk.exec())
                           .arg(QTextCodec::codecForName("gbk")->toUnicode(name)).arg(0).arg(0).arg(1);
            Global::xxExecute(text);
            playing = false;
        }
    } else {
        player = new Player(name, 0, 0, 0);
        connect(player, SIGNAL(finished()), this, SLOT(SetPlayFlag()));
        player->show();
    }
}

void MainListWindow::removeItem()
{
    if (!list->count())
        return;
    int index = list->currentItem();
    if (index == -1)
        return;
    int id = list->ID(list->item(index));
    if (QMessageBox::information(this, tr("delete"), tr("delete the item?"), tr("ok"), tr("cancel")))
        return;
    files->remove(id);
    int count = list->count();
    list->removeItem(index);
    if (index == count - 1) {
        list->setSelected(0, true);
        list->triggerUpdate(true);
    } else
        list->setSelected(index, true);
}

bool MainListWindow::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::KeyPress) {
        QKeyEvent *k = (QKeyEvent *)e;
        switch (k->key()) {
        case Key_Escape:
            leaving = true;
            close();
            break;
        case Key_Menu:
            leaving = true;
            showMinimized();
            break;
        }
    } else if (e->type() == QEvent::WindowDeactivate) {
    } else if (e->type() == QEvent::WindowActivate) {
        leaving = false;
    }
    return QObject::eventFilter(o, e);
}

// The first click only selects.
void MainListWindow::OpenFlashClick(QListBoxItem *item)
{
    if (!item)
        return;
    if (item != current) {
        current = item;
        return;
    }
    OpenFlash(item);
}

void MainListWindow::setListBoxTopItem(QListBoxItem *)
{
    list->setSelected(0, true);
    list->triggerUpdate(true);
}

QImage MainListWindow::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QImage image(0);
    switch (b) {
    case WindowDecorationInterface::ExtraD:
        if ((state & 1) && (state & 2))
            image = QImage(QString(QPEApplication::qpeDir() += QString("pics/np1000/flash/")) + "add_clk.png");
        else
            image = QImage(QString(QPEApplication::qpeDir() += QString("pics/np1000/flash/")) + "add.png");
        break;
    case WindowDecorationInterface::ExtraC:
        if ((state & 1) && (state & 2))
            image = QImage(QString(QPEApplication::qpeDir() += QString("pics/np1000/flash/")) + "autoadd_clk.png");
        else
            image = QImage(QString(QPEApplication::qpeDir() += QString("pics/np1000/flash/")) + "autoadd.png");
        break;
    case WindowDecorationInterface::ExtraB:
        if ((state & 1) && (state & 2))
            image = QImage(QString(QPEApplication::qpeDir() += QString("pics/np1000/flash/")) + "delete_clk.png");
        else
            image = QImage(QString(QPEApplication::qpeDir() += QString("pics/np1000/flash/")) + "delete.png");
        break;
    case WindowDecorationInterface::ExtraA:
        if ((state & 1) && (state & 2))
            image = QImage(QString(QPEApplication::qpeDir() += QString("pics/np1000/flash/")) + "clear_clk.png");
        else
            image = QImage(QString(QPEApplication::qpeDir() += QString("pics/np1000/flash/")) + "clear.png");
        break;
    default:
        image = QImage();
        break;
    }
    return image;
}
