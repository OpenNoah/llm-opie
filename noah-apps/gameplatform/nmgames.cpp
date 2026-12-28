#include <qpe/config.h>
#include "nmfilebrowser.h"
#include "nmgames.h"
#include "nmlistbox.h"
#include "nmwaiter.h"
#include <qapplication.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qimage.h>
#include <qmessagebox.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/applnk.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#endif
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif

#ifndef __mips__
#define sprintf(buf, ...) snprintf(buf, sizeof(buf), __VA_ARGS__)       // vendor bug: long names
#endif

const char *imageArray[4] = { "clear_a", "delete_a", "auto_add_a", "add_a" };
const char *imageArrayDown[4] = { "clear_b", "delete_b", "auto_add_b", "add_b" };

int NMGames::iKey = 0;

static inline QString gbk(const char *s)
{
    QString text(s);
    text = QTextCodec::codecForName("GBK")->toUnicode(s);
    return text;
}

NMGames::NMGames(QWidget *parent, int, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), browser(0)
#ifdef NOAH_HOST_PORT
      , current(0), list(0)
#endif
{
    printf("####%s#####\n", __FUNCTION__);
    setCaption(gbk(GAMES_NAME));
    Init();
    reserved = 0;
}

NMGames::~NMGames()
{
    printf("####%s#####\n", __FUNCTION__);
    if (list)
        delete list;
#ifndef __mips__
    // vendor bug: these stay
    delete files;
    delete waiter;
    delete browser;
#endif
}

void NMGames::Init()
{
    files = new QMap<int, QString>;
    waiter = new NMWaiter;
    printf("####%s#####\n", __FUNCTION__);
    int x = (QApplication::desktop()->width() - waiter->width()) / 2;
    int y = (QApplication::desktop()->height() - waiter->height()) / 2;
    waiter->move(x, y);
    list = new NMListBox(this);
    list->setHScrollBarMode(QScrollView::AlwaysOff);
    list->setGeometry(0, 0, 320, 214);
    connect(list, SIGNAL(releasedKeyDownAtBottomItem(QListBoxItem *)), this, SLOT(setListBoxTopItem(QListBoxItem *)));
    connect(list, SIGNAL(releasedKeyUpAtTopItem(QListBoxItem *)), this, SLOT(setListBoxBottomItem(QListBoxItem *)));
    connect(list, SIGNAL(pressed(QListBoxItem *)), this, SLOT(Play(QListBoxItem *)));
    connect(list, SIGNAL(releasedKeyEnter(QListBoxItem * )), this, SLOT(Play(QListBoxItem *)));
    SetCustomButtons(4);
    showMaximized();
    button[0] = &NMGames::ClearItems;
    button[1] = &NMGames::removeItem;
    button[2] = &NMGames::RefreshFile;
    button[3] = &NMGames::openFile;
#ifdef NOAH_HOST_RESIZE
    noahOwnLayout(this);
#endif
    SearchFile();
}

#ifdef NOAH_HOST_RESIZE
void NMGames::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    if (list)
        list->resize(size());
}
#endif

void NMGames::ButtonClicked(WindowDecorationInterface::Button b)
{
    printf("####%s#####\n", __FUNCTION__);
#ifndef __mips__
    if (b < WindowDecorationInterface::ExtraA || b > WindowDecorationInterface::ExtraD)
        return;                         // vendor bug: not checked
#endif
    (this->*button[b - WindowDecorationInterface::ExtraA])();
}

QString NMGames::GetButtonTip(WindowDecorationInterface::Button b)
{
    printf("####%s#####\n", __FUNCTION__);
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = gbk("清空所有记录");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = gbk("删除所选记录");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = gbk("刷新游戏列表");
        break;
    case WindowDecorationInterface::ExtraD:
        tip = gbk("手动添加游戏");
        break;
    }
    return tip;
}

// Not called.
void NMGames::AutoAddFile()
{
    printf("####%s#####\n", __FUNCTION__);
    waiter->startWait();
    QTimer::singleShot(0, this, SLOT(AutoSearchFile()));
}

void NMGames::RefreshFile()
{
    printf("####%s#####\n", __FUNCTION__);
    waiter->startWait();
    QTimer::singleShot(0, this, SLOT(UpdateFile()));
}

QString NMGames::GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const
{
    QString src;
    const char *name;
    if ((state & 1) && (state & 2)) {
        printf("####%s#####\n", __FUNCTION__);
        name = imageArrayDown[b - WindowDecorationInterface::ExtraA];
    } else {
        printf("####%s#####\n", __FUNCTION__);
        name = imageArray[b - WindowDecorationInterface::ExtraA];
    }
    src += QString(name);
    return src;
}

QImage NMGames::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    printf("####%s#####\n", __FUNCTION__);
    return QImage("/opt/QtPalmtop/pics/np1000/games/gameplatform/" + GetButtonImageSrc(b, state) + ".png");
}

void NMGames::openFile()
{
    printf("####%s#####\n", __FUNCTION__);
    if (!browser) {
        browser = new NMFileBrowser(0, 0, false, 0);
        connect(browser, SIGNAL(lostFocus()), this, SLOT(endOpenFile()));
    }
    char path[1024];
    sprintf(path, "%s/%s", u_home, GAMES_DIR);
    QString dir;
    dir = QTextCodec::codecForName("gbk")->toUnicode(path);
    browser->setDir(dir);
    browser->setNameFilter(tr(GAMES_FILES));
    browser->setMultiSelection(true);
    browser->showMaximized();
}

void NMGames::endOpenFile()
{
    printf("####%s#####\n", __PRETTY_FUNCTION__);
    if (browser->result() == 1) {
        if (browser->isMultiSelection()) {
            QStringList paths;
            NMFileItem *item = browser->firstChild();
            if (!item)
                return;
            while (item) {
                if (item->isSelected())
                    paths.append(item->getFilePath());
                item = (NMFileItem *)item->nextSibling();
            }
            if (paths.count() == 0)
                return;
            QString text = QString("Count:%1\n").arg(paths.count());
            QString name;
            QFileInfo info;
            QStringList::Iterator it;
            for (it = paths.begin(); it != paths.end(); ++it) {
                info.setFile(*it);
                name = info.fileName();
                if (name.left(2) == ".." || name.left(1) == ".")
                    continue;
                // vendor bug: games already in the list are taken again
#ifdef NOAH_HOST_PORT
                const QString path = (*it).local8Bit();
                QMap<int, QString>::Iterator known = files->begin();
                while (known != files->end() && known.data() != path)
                    ++known;
                if (known != files->end() && list->findItem(name))
                    continue;
#endif
                iKey++;
                list->insertItem(iKey, name);
                files->insert(iKey, QString((*it).local8Bit()));
                printf("=====iKey is:%d, fileName is:%s====\n", iKey, info.fileName().ascii());
            }
        } else {
            if (browser->selectedItem())
                printf("=====fileName 2 is:%s=======\n", browser->selectedItem()->getFilePath().ascii());
        }
    } else
        printf("Cancel\n");
}

// The first click only selects.
void NMGames::Play(QListBoxItem *item)
{
    printf("####%s#####\n", __FUNCTION__);
    if (current != item) {
        current = item;
        return;
    }
    if (!current) {
        printf("file is null\n");
        return;
    }
    int id = list->ID(item);
    QMap<int, QString>::Iterator it = files->find(id);
#ifndef __mips__
    if (it == files->end())
        return;                         // vendor bug: not checked
#endif
    AppLnk lnk;
    QString text = list->text(list->currentItem());
    printf("\n 1 = %s\n", text.latin1());
    int index = text.findRev('.');
    printf("\n index = %d\n", index);
#ifndef __mips__
    if (index < 0)
        return;                         // vendor bug: reads before the text
#endif
#ifdef ARCADE_GAMES
    if (!noahLaunch("mameplayer", QTextCodec::codecForName("gbk")->toUnicode(it.data().latin1())))
        noahNotSupported(this);
    return;
#endif
    if (strcasecmp(text.latin1() + index, ".nes") == 0) {
        printf("\n game type = .nes \n");
        lnk = AppLnk(QPEApplication::qpeDir() + "apps2/undisplay/nesplayer.desktop");
    } else if (strcasecmp(text.latin1() + index, ".gbc") == 0) {
        printf("\n game type = .gbc \n");
        lnk = AppLnk(QPEApplication::qpeDir() + "apps2/undisplay/gbcplayer.desktop");
    } else if (strcasecmp(text.latin1() + index, ".gb") == 0) {
        printf("\n game type = .gb \n");
        lnk = AppLnk(QPEApplication::qpeDir() + "apps2/undisplay/gbcplayer.desktop");
    }
#ifdef SFC_GAMES
    // vendor bug: .sfc is searched for, but not started
    else if (strcasecmp(text.latin1() + index, ".smc") == 0) {
        printf("\n game type = .smc \n");
        lnk = AppLnk(QPEApplication::qpeDir() + "apps2/undisplay/sfcplayer.desktop");
    } else if (strcasecmp(text.latin1() + index, ".zip") == 0) {
        printf("\n game type = .zip \n");
        lnk = AppLnk(QPEApplication::qpeDir() + "apps2/undisplay/sfcplayer.desktop");
    } else if (strcasecmp(text.latin1() + index, ".058") == 0) {
        printf("\n game type = .058 \n");
        lnk = AppLnk(QPEApplication::qpeDir() + "apps2/undisplay/sfcplayer.desktop");
    } else if (strcasecmp(text.latin1() + index, ".fig") == 0) {
        printf("\n game type = .fig \n");
        lnk = AppLnk(QPEApplication::qpeDir() + "apps2/undisplay/sfcplayer.desktop");
    }
#ifdef NOAH_HOST_PORT
    else if (strcasecmp(text.latin1() + index, ".sfc") == 0)
        lnk = AppLnk(QPEApplication::qpeDir() + "apps2/undisplay/sfcplayer.desktop");
#endif
    printf("11111111111\n");
#endif
    if (lnk.isValid()) {
#ifdef NOAH_HOST_PORT           // a program of its own, also without the desktop
        if (!noahLaunch(lnk.exec(), QTextCodec::codecForName("gbk")->toUnicode(it.data().latin1())))
            noahNotSupported(this);
        return;
#endif
        Global::terminate(&lnk);
        QString command = QString("%1######%2").arg(lnk.exec())
                          .arg(QTextCodec::codecForName("gbk")->toUnicode(it.data().latin1()));
        Global::xxExecute(command);
#ifdef SFC_GAMES
        printf("222222222222\n");
#endif
    }
}

void NMGames::setListBoxBottomItem(QListBoxItem *)
{
    printf("####%s#####\n", __FUNCTION__);
    int count = list->count();
    if (count > 1) {
        list->setSelected(count - 1, true);
        list->triggerUpdate(true);
        current = list->item(list->currentItem());
    }
}

void NMGames::setListBoxTopItem(QListBoxItem *)
{
    printf("####%s#####\n", __FUNCTION__);
    list->setSelected(0, true);
    list->triggerUpdate(true);
    current = list->item(list->currentItem());
}

// The folder of the games, on the disk and on the card.
void NMGames::SearchFile()
{
    printf("####%s#####\n", __FUNCTION__);
    files->clear();
    list->clear();
    char path[1024];
    sprintf(path, "%s/%s", u_home, GAMES_DIR);
    SearchingLesson(path);
    sprintf(path, "%s/%s", sd_home, GAMES_DIR);
    SearchingLesson(path);
    list->setSelected(0, true);
    list->triggerUpdate(true);
    current = list->item(list->currentItem());
}

// The folder of the games and the whole card.
void NMGames::AutoSearchFile()
{
    printf("####%s#####\n", __FUNCTION__);
    files->clear();
    list->clear();
    char path[1024];
    sprintf(path, "%s/%s", u_home, GAMES_DIR);
    SearchingLesson(path);
    SearchingLesson(sd_home);
    list->setSelected(0, true);
    list->triggerUpdate(true);
    waiter->stopWait();
    current = list->item(list->currentItem());
}

// The whole disk and the whole card.
void NMGames::UpdateFile()
{
    printf("##%s###\n", __PRETTY_FUNCTION__);
    files->clear();
    list->clear();
    SearchingLesson(u_home);
    SearchingLesson(sd_home);
    list->setSelected(0, true);
    list->triggerUpdate(true);
    waiter->stopWait();
    current = list->item(list->currentItem());
}

// Takes the game out of the list; its number stays in files.
void NMGames::removeItem()
{
    printf("####%s#####\n", __FUNCTION__);
    int index = list->currentItem();
    if (index == -1) {
        printf("no exist current item\n");
        return;
    }
    if (QMessageBox::information(this, gbk("删除"), gbk("删除该记录?"), gbk("确定"), gbk("取消")))
        return;
    int count = list->count();
    list->removeItem(index);
    if (index == count - 1) {
        list->setSelected(0, true);
        list->triggerUpdate(true);
    } else
        list->setSelected(index, true);
    current = list->item(list->currentItem());
}

void NMGames::insertItem(QString &)
{
    printf("####%s#####\n", __FUNCTION__);
}

void NMGames::ClearItems()
{
    printf("####%s#####\n", __FUNCTION__);
    if (QMessageBox::information(this, gbk("删除全部"), gbk("删除全部记录?"), gbk("确定"), gbk("取消")))
        return;
    list->clear();
    files->clear();
    iKey = 0;
#ifndef __mips__
    current = 0;                        // vendor bug: points to the deleted entry
#endif
}

void NMGames::keyPressEvent(QKeyEvent *e)
{
    printf("####%s#####\n", __FUNCTION__);
    if (e->key() == Key_Escape)
        close();
    else {
        e->ignore();
        printf("=====e->key() is:%d=======\n", e->key());
    }
}

void NMGames::keyReleaseEvent(QKeyEvent *e)
{
    printf("####%s#####\n", __FUNCTION__);
    switch (e->key()) {
    case Key_Up:
    case Key_Down:
        current = list->item(list->currentItem());
        break;
    default:
        printf("=====e->key() is:%d=======\n", e->key());
        break;
    }
}

// Is it a .nes file? Its name without the ending goes to name. Not called.
bool NMGames::IsNMGamesFile(unsigned char *path, char *name, int *type)
{
    char ext[5] = { 0 };
    printf("####%s#####\n", __FUNCTION__);
    *type = -1;
    if (!path)
        return false;
    int len = strlen((char *)path);
    if (len <= 4)
        return false;
    unsigned char *dot = path + len - 4;
    memcpy(ext, dot, 4);
    for (int i = 0; i < 4; i++) {
        if (ext[i] >= 'A' && ext[i] <= 'Z')
            ext[i] += 'a' - 'A';
    }
    if (memcmp(ext, ".nes", 4) == 0)
        *type = 0;
    if (*type == -1)
        return false;
    if (name) {
        int i = len - 1;
        while (i >= 0 && path[i] != '/')
            i--;
        i++;
        *dot = 0;
        strcpy(name, (char *)path + i);
        *dot = '.';
    }
    return true;
}

void NMGames::SearchingLesson(const char *path)
{
#ifdef NOAH_HOST_PORT
    QTextCodec *codec = QTextCodec::codecForName("gbk");
    const QString dir = codec->toUnicode(path);
#ifdef ARCADE_GAMES
    const char *const patterns[] = { "*.[zZ][iI][pP]", "*.7[zZ]", 0 };
#elif defined(SFC_GAMES)
    // vendor bug: .zip can be added by hand, but is not searched for
    const char *const patterns[] = { "*.[zZ][iI][pP]", "*.[sS][mM][cC]", "*.058", "*.[sS][fF][cC]", "*.[fF][iI][gG]", 0 };
#else
    const char *const patterns[] = { "*.[nN][eE][sS]", "*.[gG][bB][cC]", "*.[gG][bB]", 0 };
#endif
    const bool own = strstr(path, GAMES_DIR) != 0;
    for (int i = 0; patterns[i]; i++) {
        if (strchr(patterns[i], 'z') && !own)
            continue;                   // archives elsewhere are not games
        QStringList found = noahFind(dir, patterns[i]);
        found.sort();
        for (QStringList::Iterator it = found.begin(); it != found.end(); ++it) {
            iKey++;
            list->insertItem(iKey, (*it).mid((*it).findRev('/') + 1));
            files->insert(iKey, QString(codec->fromUnicode(*it)));
        }
    }
#else
    char command[256];
    memset(command, 0, 256);
    char tmp[] = "/tmp/searchTmpFile";
    printf("####%s#####\n", __FUNCTION__);
#ifdef SFC_GAMES
    // vendor bug: .zip can be added by hand, but is not searched for
    sprintf(command, "find %s -name '*.[sS][mM][cC]' -type f > %s", path, tmp);
    system(command);
    sprintf(command, "find %s -name '*.058' -type f >> %s", path, tmp);
    system(command);
    sprintf(command, "find %s -name '*.[sS][fF][cC]' -type f >> %s", path, tmp);
    system(command);
    sprintf(command, "find %s -name '*.[fF][iI][gG]' -type f >> %s", path, tmp);
    system(command);
#else
    sprintf(command, "find %s -name '*.[nN][eE][sS]' -type f > %s", path, tmp);
    system(command);
    sprintf(command, "find %s -name '*.[gG][bB][cC]' -type f >> %s", path, tmp);
    system(command);
    sprintf(command, "find %s -name '*.[gG][bB]' -type f >> %s", path, tmp);
    system(command);
#endif
    QFile f(tmp);
    if (f.open(IO_ReadOnly)) {
        QString name;
        QString title;
        QTextCodec *codec = QTextCodec::codecForName("gbk");
        char line[256];
        while (f.readLine(line, 255) != -1) {
            iKey++;
            name = QString(line).stripWhiteSpace();
            name.replace(QRegExp("[\r\n]"), "");
            int slash = name.findRev("/");
            title = codec->toUnicode(name.right(name.length() - slash - 1).latin1());
            list->insertItem(iKey, title);
            files->insert(iKey, name);
        }
        f.close();
    }
#endif
}

bool NMGames::event(QEvent *e)
{
    printf("####%s#####\n", __FUNCTION__);
    return NMQWidget::event(e);
}

void NMGames::timerEvent(QTimerEvent *)
{
    printf("####%s#####\n", __FUNCTION__);
}
