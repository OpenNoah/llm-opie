#include "playlist.h"

#include <iostream>
#include <pthread.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qheader.h>
#include <qmessagebox.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "hintwnd.h"
#include "mainwnd.h"
#include "nmfilebrowser.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahmedialist.h>
#include <qpe/noahrootfs.h>
#endif

#ifndef __mips__
#define sprintf(buf, ...) snprintf(buf, sizeof(buf), __VA_ARGS__)       // Vendor bug: long names
#endif

/* file: char[256] */
#ifdef __mips__
#define COPYNAME(file, name) strcpy(file, name)
#else
#define COPYNAME(file, name) (*file = 0, strncat(file, name, 255))      // Vendor bug: long names
#endif

static const char *listFile = "/Settings/vainteract.conf";

bool islistSeting;              // "update" runs
QString hintover("");
QString hintnofind("");
hintWnd *listhint;
static pthread_t s_thread;

/* An empty file: all films in the two directories.
 * Vendor bug: a thread of its own fills the list, nothing is locked. */
void *load_list(void *);

/* The pictures of the four buttons in the title bar */
static const char *const clickedImages[] = { "clear_clk.png", "delete_clk.png", "autoadd_clk.png", "add_clk.png" };
static const char *const images[] = { "clear.png", "delete.png", "autoadd.png", "add.png" };

playList::playList(QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f)
{
    setCaption(tr("play list"));
    setName("playlist");
    SetCustomButtons(4);
    maximum = 0;
    number = 0;
    list = new QListView(this);
    list->header()->hide();
    list->setGeometry(0, 0, 320, 214);
    list->setAllColumnsShowFocus(true);
    list->setVScrollBarMode(QScrollView::AlwaysOn);
    list->addColumn("Path", 0);
    list->addColumn("Name", 300);
    list->addColumn("Sort", 0);
    list->setSorting(2);
    clicked = list->currentItem();
    hintover = tr("find over");
    hintnofind = tr("find nothing");
    clearWFlags(WStyle_Minimize);
    islistSeting = false;
#ifdef NOAH_HOST_PORT           // widgets are the main thread's
    load_list(list);
#else
    pthread_create(&s_thread, 0, load_list, list);
    pthread_detach(s_thread);
#endif
    browser = 0;
    connect(list, SIGNAL(doubleClicked( QListViewItem *)), this, SLOT(play(QListViewItem * )));
    connect(list, SIGNAL(clicked ( QListViewItem *)), this, SLOT(clickplay(QListViewItem * )));
    number = 0;
    maximum = 0;
}

bool playList::getCurFile(char *file)
{
    QListViewItem *item = list->currentItem();
    maximum = list->childCount();
    if (maximum == 0) {
        QMessageBox::information(0, tr("file hint"), tr("playlist is nil"), tr("ok"));
    } else {
        if (!item) {
            item = list->firstChild();
            if (!item)
                return false;
        }
        QTextCodec *codec = QTextCodec::codecForName("gbk");
        if (QFile::exists(codec->toUnicode(item->text(0).ascii()))) {
            COPYNAME(file, item->text(0).ascii());
            list->setCurrentItem(item);
            if (list->firstChild() == item)
                number = 1;
            else if (!item->nextSibling())
                number = maximum;
            else
                number = maximum - 1;
            return true;
        } else {
            list->setCurrentItem(item);
            QMessageBox::information(0, tr("file hint"), tr("file is nonentity!"), tr("ok"));
            deleteItem();
            item = list->currentItem();
        }
    }
    return false;
}

playList::~playList()
{
    if (list)
        delete list;
    if (listhint)
        delete listhint;
}

QString playList::GetButtonTip(WindowDecorationInterface::Button b)
{
    static const QString tips[] = { tr("clear"), tr("delete"), tr("update"), tr("add") };
    if (b >= WindowDecorationInterface::ExtraA && b <= WindowDecorationInterface::ExtraD)
        return tips[b - WindowDecorationInterface::ExtraA];
    return NMTitleButtonsInterface::GetButtonTip(b);
}

QImage playList::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    const char *name;
    mainWnd *wnd = (mainWnd *)qApp->mainWidget();
    if ((state & 1) && (state & 2))
        name = clickedImages[b - WindowDecorationInterface::ExtraA];
    else
        name = images[b - WindowDecorationInterface::ExtraA];
    return QImage(wnd->skinPath + name);
}

void playList::ButtonClicked(WindowDecorationInterface::Button b)
{
    char command[256];
    memset(command, 0, 256);
    QTextCodec *codec = QTextCodec::codecForName("gbk");
    QString wait = tr("Is finding,wait");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (list->childCount()) {
            if (QMessageBox::information(this, tr("clear hint"), tr("do you clear it?"), tr("yes"), tr("no")) == 0)
                clearItems();
        }
        break;
    case WindowDecorationInterface::ExtraB:
        if (list->childCount()) {
            if (QMessageBox::information(this, tr("delete hint"), tr("do you delete it?"), tr("yes"), tr("no")) == 0)
                deleteItem();
        }
        break;
    case WindowDecorationInterface::ExtraC:
#ifdef NOAH_HOST_PORT
        noahWriteList(listFile, noahFindMedia("/mnt/UsrDisk", "avi avm") + noahFindMedia("/mnt/mmc", "avi avm"));
        list->clear();
        clicked = 0;
        load_list(list);
        if (listhint)
            delete listhint;
        listhint = new hintWnd(this, list->childCount() ? hintover : hintnofind, 1000, "dialogbg.png", "right.gif");
        listhint->exec();
        break;
#endif
        sprintf(command, "find /mnt/UsrDisk/ -name '*.avi' -type f > %s", listFile);
        system(command);
        sprintf(command, "find /mnt/mmc/ -name '*.avi' -type f >> %s", listFile);
        system(command);
        sprintf(command, "find /mnt/UsrDisk/ -name '*.avm' -type f >> %s", listFile);
        system(command);
        sprintf(command, "find /mnt/mmc/ -name '*.avm' -type f >> %s", listFile);
        system(command);
        list->clear();
        islistSeting = true;
        if (listhint)
            delete listhint;
        listhint = new hintWnd(this, wait, 500, "dialogbg.png", "right.gif");
        listhint->setcircle(true, wait);
        pthread_create(&s_thread, 0, load_list, list);
        pthread_detach(s_thread);
        listhint->exec();
        break;
    case WindowDecorationInterface::ExtraD:
        if (!browser) {
            browser = new NMFileBrowser(0, 0, false, 0);
            browser->setDir(codec->toUnicode("/mnt/UsrDisk/学习/听说全能/影音互动/"));
            browser->setNameFilter("*.avi | *.avm");
            browser->setMultiSelection(true);
            connect(browser, SIGNAL(lostFocus()), this, SLOT(addItem()));
        }
        browser->showMaximized();
        break;
    }
}

void playList::play(QListViewItem *)
{
    ((mainWnd *)qApp->mainWidget())->run_dallycmd(CMD_PLAY);
    close();
}

bool playList::findItem(QString &file)
{
    int n = list->childCount();
    QListViewItem *item = list->firstChild();
    for (int i = 0; i < n; i++) {
        if (!strcmp(file.latin1(), item->text(0).latin1()))
            return true;
        item = item->nextSibling();
    }
    return false;
}

/* The chosen file, the marked files and those in the marked directories */
void playList::addItem()
{
    char command[512];
    QString path;
    QTextCodec *codec = QTextCodec::codecForName("gbk");
    if (browser->result() == 1) {
        if (browser->isMultiSelection()) {
            QStringList files;
            NMFileItem *item = browser->firstChild();
            if (!item || !(item = (NMFileItem *)item->nextSibling()))
                return;
            do {
                if (item->isSelected()) {
                    path = item->getFilePath();
                    if (QFileInfo(path).isFile()) {
                        path = codec->fromUnicode(path);
                        if (!findItem(path)) {
                            int pos = path.findRev("/");
                            new QListViewItem(list, path, codec->toUnicode(path.right(path.length() - pos - 1).latin1()),
                                              path.right(path.length() - pos - 1));
#ifdef NOAH_HOST_PORT
                            noahAppendToList(listFile, path);
                        }
                    } else if (path.right(3) != "/..") {
                        const QStringList found = noahFindMedia(codec->fromUnicode(path), "avi avm");
                        for (QStringList::ConstIterator f = found.begin(); f != found.end(); ++f) {
                            QString s = *f;
                            if (!findItem(s)) {
                                const QString name = s.mid(s.findRev("/") + 1);
                                new QListViewItem(list, s, codec->toUnicode(name.latin1()), name);
                                noahAppendToList(listFile, s);
                            }
                        }
                    }
#else
                            sprintf(command, "echo '%s' >> %s", path.ascii(), listFile);
                            system(command);
                        }
                    } else {
                        path = codec->fromUnicode(path);
                        sprintf(command, "find %s -name '*.avi' -type f > %s", path.ascii(), "/tmp/playlist~");
                        system(command);
                        sprintf(command, "find %s -name '*.avm' -type f >> %s", path.ascii(), "/tmp/playlist~");
                        system(command);
                        QFile f("/tmp/playlist~");
                        if (f.open(IO_ReadWrite)) {
                            char line[257];
                            while (f.readLine(line, 256) != -1) {
                                QString s(line);
                                int pos = s.findRev("/");
                                s.replace(QRegExp("[\r\n]"), "");
                                if (!findItem(s)) {
                                    new QListViewItem(list, s, codec->toUnicode(s.right(s.length() - pos - 1).latin1()),
                                                      s.right(s.length() - pos - 1));
                                    sprintf(command, "echo '%s' >> %s", s.ascii(), listFile);
                                    system(command);
                                }
                            }
                            f.close();
                        }
                        system("rm /tmp/playlist~ -f");
                    }
#endif
                }
            } while ((item = (NMFileItem *)item->nextSibling()));
        } else if (browser->selectedItem()) {
            path = browser->selectedItem()->getFilePath();
            path = codec->fromUnicode(path);
            if (!findItem(path)) {
#ifdef __mips__
                char num[5];                        // Vendor bug: too short from 1,000 films on
#else
                char num[16];
#endif
                sprintf(num, "%03d.", list->childCount() + 1);
                int pos = path.findRev("/");
                new QListViewItem(list, path, codec->toUnicode(path.right(path.length() - pos - 1).latin1()),
                                  path.right(path.length() - pos - 1));
#ifdef NOAH_HOST_PORT
                noahAppendToList(listFile, path);
#else
                sprintf(command, "echo '%s' >> %s", path.ascii(), listFile);
                system(command);
#endif
            }
        }
    }
}

void playList::deleteItem()
{
    char backup[257];
    char command[512];
    QListViewItem *item = list->currentItem();
    if (item) {
        QString file = item->text(0);
        list->removeItem(item);
#ifdef NOAH_HOST_PORT
        noahRemoveFromList(listFile, file);
        return;
#else
        sprintf(backup, "%s~", listFile);
        rename(listFile, backup);
        sprintf(command, "/bin/busybox grep  -ve '%s' %s >> %s", file.ascii(), backup, listFile);
        system(command);
#endif
    }
}

void playList::clearItems()
{
    list->clear();
#ifdef NOAH_HOST_PORT
    clicked = 0;
    remove(NOAH_PATH_C(listFile));
#else
    remove(listFile);
#endif
}

void playList::clickplay(QListViewItem *item)
{
    if (item && list->childCount()) {
        if (item == clicked) {
            if (list->childCount())
                play(item);
        } else
            clicked = item;
    }
}

void *load_list(void *p)
{
    char line[257];
    QListView *list = (QListView *)p;
    QFile f(listFile);
    int count = 0;
#ifdef NOAH_HOST_PORT
    if (QFileInfo(listFile).size() == 0)
        noahWriteList(listFile, noahFindMedia("/mnt/UsrDisk/学习/听说全能/影音互动", "avi avm")
                                + noahFindMedia("/mnt/mmc/学习/听说全能/影音互动", "avi avm"));
#endif
    if (f.open(IO_ReadWrite)) {
#ifndef NOAH_HOST_PORT
        if (!f.size()) {
            char command[256];
            memset(command, 0, 256);
            sprintf(command, "find /mnt/UsrDisk/学习/听说全能/影音互动/ -name '*.avi' -type f > %s", listFile);
            system(command);
            sprintf(command, "find /mnt/mmc/学习/听说全能/影音互动/ -name '*.avi' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/UsrDisk/学习/听说全能/影音互动/ -name '*.avm' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/mmc/学习/听说全能/影音互动/ -name '*.avm' -type f >> %s", listFile);
            system(command);
            sync();
        }
#endif
        QTextCodec *codec = QTextCodec::codecForName("gbk");
        while (f.readLine(line, 256) != -1) {
            QString s(line);
            int pos = s.findRev("/");
            s.replace(QRegExp("[\r\n]"), "");
            new QListViewItem(list, s, codec->toUnicode(s.right(s.length() - pos - 1).latin1()),
                              s.right(s.length() - pos - 1));
            count++;
        }
        f.close();
    }
    if (islistSeting && listhint) {
        if (count)
            listhint->setcircle(true, hintover);
        else
            listhint->setcircle(true, hintnofind);
        listhint->setcircle(false, hintover);
    }
    islistSeting = false;
#ifndef __mips__
    return 0;                   // not set on the device; the thread is not joined
#endif
}

void playList::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        close();
        break;
    case Key_Return:
    case Key_Enter:
        play(0);
        break;
    }
}

bool playList::next()
{
    QListViewItem *item = list->currentItem();
    if (item && item->nextSibling()) {
        list->setCurrentItem(item->nextSibling());
        return true;
    }
    return false;
}

bool playList::first()
{
    QListViewItem *item = list->firstChild();
    bool found = false;
    if (item) {
        list->setCurrentItem(item);
        found = true;
    }
    return found;
}

int playList::getmaxnum(int &current, int &max)
{
    int n = list->childCount();
    maximum = n;
    current = number;
    max = maximum;
    return n;
}

bool playList::previous()
{
    QListViewItem *item = list->currentItem();
    if (item) {
        item = item->itemAbove();
        if (item) {
            list->setCurrentItem(item);
            return true;
        }
    }
    return false;
}

void playList::closeEvent(QCloseEvent *e)
{
    qApp->mainWidget()->show();
    e->accept();
}
