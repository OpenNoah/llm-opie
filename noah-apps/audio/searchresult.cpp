#include "searchresult.h"

#include <iostream>
#include <qfile.h>
#include <qfileinfo.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "button3state.h"
#include "mainwnd.h"
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#ifdef NOAH_HOST_PORT
#include <qpe/noahmedialist.h>
#endif

#ifndef __mips__
#define sprintf(buf, ...) snprintf(buf, sizeof(buf), __VA_ARGS__)       // Vendor bug: long names
#endif

searchResult::searchResult(QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f), list(this)
{
    list.resize(320, 220);
    list.setVScrollBarMode(QScrollView::AlwaysOn);
    list.setAllColumnsShowFocus(true);
    list.addColumn(tr("path"), 0);
    list.addColumn(tr("name"), 220);
    list.addColumn(tr("size"), 80);
    list.addColumn(tr("sort"), 0);
    list.setSorting(3);
    list.setMultiSelection(true);
    NOAH_VIEW_SCALED(this)
    setCaption(tr("my music"));
    setName("searchResult");
    SetCustomButtons(1);
}

searchResult::~searchResult()
{
    std::cout << "=======searchResult::~searchResult()=============" << std::endl;
}

int searchResult::GetButtonWidth(WindowDecorationInterface::Button)
{
    static int width = QImage(QString(PICTURES) + "digital/ok.png").width();
    return width;
}

QImage searchResult::GetButtonImage(WindowDecorationInterface::Button, int) const
{
    return QImage(QString(PICTURES) + "digital/ok.png");
}

void searchResult::ButtonClicked(WindowDecorationInterface::Button)
{
    QListViewItem *item = list.firstChild();
    mainWnd *wnd = (mainWnd *)qApp->mainWidget();
    while (item) {
        if (item->isSelected())
            wnd->addItem2List(item->text(0), true);
        item = item->nextSibling();
    }
    QApplication::postEvent(this, new QEvent(QEvent::Close));
}

bool searchResult::searchFile(const char *dir, const char *word)
{
#ifndef NOAH_HOST_PORT
    char command[256];
    memset(command, 0, 256);
#endif
    if (!strcmp(word, ""))
        return false;
    list.clear();
#ifdef NOAH_HOST_PORT
    const char *tmp = "/tmp/audiosearch";
    noahWriteList(tmp, noahFindMedia(dir, "mp3 wma wav", word) + noahFindMedia("/mnt/mmc", "mp3 wma wav", word));
#else
    char tmp[] = "/tmp/~searchTmpFile";
    sprintf(command, "find %s -name \"*%s*\" -type f | /bin/busybox grep -e \".[Mm][Pp]3\" > %s", dir, word, tmp);
    system(command);
    // Vendor bug: "grep" is missing in the other five, they find nothing
    sprintf(command, "find /mnt/mmc/ -name \"*%s*\" -type f | /bin/busybox -e \".[Mm][Pp]3\" >> %s", word, tmp);
    system(command);
    sprintf(command, "find %s -name \"*%s*\" -type f | /bin/busybox -e \".[Ww][Mm][Aa]\" >> %s", dir, word, tmp);
    system(command);
    sprintf(command, "find /mnt/mmc/ -name \"*%s*\" -type f | /bin/busybox -e \".[Ww][Mm][Aa]\" >> %s", word, tmp);
    system(command);
    sprintf(command, "find %s -name \"*%s*\" -type f | /bin/busybox -e \".[Ww][Aa][Vv]\" >> %s", dir, word, tmp);
    system(command);
    sprintf(command, "find /mnt/mmc/ -name \"*%s*\" -type f | /bin/busybox -e \".[Ww][Aa][Vv]\" >> %s", word, tmp);
    system(command);
#endif

    QFile f(tmp);
    if (f.open(IO_ReadOnly)) {
        QString path;
        char size[16] = { 0 };
        QTextCodec *codec = QTextCodec::codecForName("gbk");
        if (f.size() == 0)
            return false;
        char line[257];
        while (f.readLine(line, 256) != -1) {
            path = QString(line).stripWhiteSpace();
            path.replace(QRegExp("[\r\n]"), "");
            int n = QFileInfo(codec->toUnicode(path.latin1())).size();
            if (n / (1024 * 1024))
                sprintf(size, "%d.%03dM", n / (1024 * 1024), n / 1024 % 1024);
            else if (n / 1024)
                sprintf(size, "%d.%03dK", n / 1024, n % 1024);
            else
                sprintf(size, "%dB", n);
            int pos = path.findRev("/");
            new QListViewItem(&list, path, codec->toUnicode(path.right(path.length() - pos - 1).latin1()), size,
                              path.right(path.length() - pos - 1));
        }
        f.close();
    }
#ifdef NOAH_HOST_PORT
    QFile::remove(tmp);
#else
    sprintf(command, "rm -f \"%s\"", tmp);
    system(command);
#endif
    return true;
}

void searchResult::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        close();
        break;
    case Key_Enter: {
        QListViewItem *item = list.firstChild();
        mainWnd *wnd = (mainWnd *)qApp->mainWidget();
        while (item) {
            if (item->isSelected())
                wnd->addItem2List(item->text(0), true);
            item = item->nextSibling();
        }
        close();
        break;
    }
    }
    QWidget::keyReleaseEvent(e);
}

void searchResult::closeEvent(QCloseEvent *e)
{
    qApp->mainWidget()->show();
    e->accept();
#ifndef NOAH_HOST_PORT          // a key's event still goes to it
    delete this;
#endif
}
