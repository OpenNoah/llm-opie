#include "playlist.h"

#include <iostream>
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
#include "mainwnd.h"
#include "nmfilebrowser.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahmedialist.h>
#include <qpe/noahrootfs.h>
#define FILMS "avi rm rmvb mp4 3gp asf flv mpg mpeg mov wmv"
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

static const char *listFile = "/Settings/cinema.conf";

/* The pictures of the four buttons in the title bar */
static const char *const clickedImages[] = { "play_clk_2.png", "clear_clk.png", "delete_clk.png", "add_clk.png" };
static const char *const images[] = { "play_2.png", "clear.png", "delete.png", "add.png" };

playList::playList(QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f)
{
    maximum = 0;
    number = 0;
    setCaption(tr("list"));
    setName("playlist");
    SetCustomButtons(4);
    list = new QListView(this);
    list->header()->hide();
    list->setGeometry(0, 0, 320, 214);
    list->setAllColumnsShowFocus(true);
    list->setVScrollBarMode(QScrollView::AlwaysOn);
    list->addColumn(tr("Path"), 0);
    list->addColumn(tr("Name"), 300);
    list->addColumn("Sort", 0);
    clicked = list->currentItem();
    list->setSorting(2);
    clearWFlags(WStyle_Minimize);
    browser = 0;
    connect(list, SIGNAL(doubleClicked( QListViewItem *)), this, SLOT(play(QListViewItem * )));
    connect(list, SIGNAL(clicked ( QListViewItem *)), this, SLOT(clickplay(QListViewItem * )));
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
}

QString playList::GetButtonTip(WindowDecorationInterface::Button b)
{
    static const QString tips[] = { tr("play"), tr("clear"), tr("delete"), tr("add") };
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
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        play(list->currentItem());
        break;
    case WindowDecorationInterface::ExtraB:
        if (list->childCount()) {
            if (QMessageBox::information(this, tr("clear hint"), tr("do you clear it?"), tr("yes"), tr("no")) == 0)
                clearItems();
        }
        break;
    case WindowDecorationInterface::ExtraC:
        if (list->childCount()) {
            if (QMessageBox::information(this, tr("delete hint"), tr("do you delete it?"), tr("yes"), tr("no")) == 0)
                deleteItem();
        }
        break;
    case WindowDecorationInterface::ExtraD:
        if (!browser) {
            browser = new NMFileBrowser(0, 0, false, 0);
            QTextCodec *codec = QTextCodec::codecForName("gbk");
            browser->setDir(codec->toUnicode("/mnt/UsrDisk/娱乐/诺亚影视/"));
            browser->setNameFilter("*.avi | *.rm | *.mp4 | *.rmvb | *.3gp | *.asf | *.flv | *.mpg | *.mov | *.mpeg | *.wmv");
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
                        const QStringList found = noahFindMedia(codec->fromUnicode(path), FILMS);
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
                        sprintf(command, "find %s -name '*.rm' -type f >> %s", path.ascii(), "/tmp/playlist~");
                        system(command);
                        sprintf(command, "find %s -name '*.rmvb' -type f >> %s", path.ascii(), "/tmp/playlist~");
                        system(command);
                        sprintf(command, "find %s -name '*.mp4' -type f >> %s", path.ascii(), "/tmp/playlist~");
                        system(command);
                        sprintf(command, "find %s -name '*.3gp' -type f >> %s", path.ascii(), "/tmp/playlist~");
                        system(command);
                        sprintf(command, "find %s -name '*.asf' -type f >> %s", path.ascii(), "/tmp/playlist~");
                        system(command);
                        sprintf(command, "find %s -name '*.flv' -type f >> %s", path.ascii(), "/tmp/playlist~");
                        system(command);
                        sprintf(command, "find %s -name '*.mpg' -type f >> %s", path.ascii(), "/tmp/playlist~");
                        system(command);
                        sprintf(command, "find %s -name '*.mpeg' -type f >> %s", path.ascii(), "/tmp/playlist~");
                        system(command);
                        sprintf(command, "find %s -name '*.mov' -type f >> %s", path.ascii(), "/tmp/playlist~");
                        system(command);
                        sprintf(command, "find %s -name '*.wmv' -type f >> %s", path.ascii(), "/tmp/playlist~");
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
        sprintf(command, "/bin/busybox grep -ve '%s' %s > %s", file.ascii(), backup, listFile);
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

/* An empty list: all films in the two directories */
void playList::load_list()
{
#ifdef NOAH_HOST_PORT
    if (QFileInfo(listFile).size() == 0)
        noahWriteList(listFile, noahFindMedia("/mnt/UsrDisk/娱乐/诺亚影视", FILMS)
                                + noahFindMedia("/mnt/mmc/娱乐/诺亚影视", FILMS));
#endif
    char line[257];
    QFile f(listFile);
    QTextCodec *codec = QTextCodec::codecForName("gbk");
    if (f.open(IO_ReadWrite)) {
#ifndef NOAH_HOST_PORT
        if (!f.size()) {
            char command[256];
            memset(command, 0, 256);
            sprintf(command, "find /mnt/UsrDisk/娱乐/诺亚影视/ -name '*.avi' -type f > %s", listFile);
            system(command);
            sprintf(command, "find /mnt/mmc/娱乐/诺亚影视/ -name '*.avi' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/UsrDisk/娱乐/诺亚影视/ -name '*.rm' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/mmc/娱乐/诺亚影视/ -name '*.rm' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/UsrDisk/娱乐/诺亚影视/ -name '*.rmvb' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/mmc/娱乐/诺亚影视/ -name '*.rmvb' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/UsrDisk/娱乐/诺亚影视/ -name '*.mp4' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/mmc/娱乐/诺亚影视/ -name '*.mp4' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/UsrDisk/娱乐/诺亚影视/ -name '*.3gp' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/mmc/娱乐/诺亚影视/ -name '*.3gp' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/UsrDisk/娱乐/诺亚影视/ -name '*.asf' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/mmc/娱乐/诺亚影视/ -name '*.asf' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/UsrDisk/娱乐/诺亚影视/ -name '*.flv' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/mmc/娱乐/诺亚影视/ -name '*.flv' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/UsrDisk/娱乐/诺亚影视/ -name '*.mpg' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/mmc/娱乐/诺亚影视/ -name '*.mpg' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/UsrDisk/娱乐/诺亚影视/ -name '*.mpeg' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/mmc/娱乐/诺亚影视/ -name '*.mpeg' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/UsrDisk/娱乐/诺亚影视/ -name '*.mov' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/mmc/娱乐/诺亚影视/ -name '*.mov' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/UsrDisk/娱乐/诺亚影视/ -name '*.wmv' -type f >> %s", listFile);
            system(command);
            sprintf(command, "find /mnt/mmc/娱乐/诺亚影视/ -name '*.wmv' -type f >> %s", listFile);
            system(command);
            sync();
        }
#endif
        while (f.readLine(line, 256) != -1) {
            QString s(line);
            int pos = s.findRev("/");
            s.replace(QRegExp("[\r\n]"), "");
            new QListViewItem(list, s, codec->toUnicode(s.right(s.length() - pos - 1).latin1()),
                              s.right(s.length() - pos - 1));
        }
        f.close();
    }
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

void playList::getmaxnum(int &current, int &max)
{
    maximum = list->childCount();
    current = number;
    max = maximum;
    printf("yecy playList max n=%d, cur=%d\n", maximum, number);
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
    e->accept();
}
