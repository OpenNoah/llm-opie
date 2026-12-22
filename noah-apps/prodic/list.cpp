/*
 * list.cpp: NETList, the list of the installed dictionaries (see list.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <qdir.h>
#include <qfile.h>
#include <qregexp.h>
#include <qstringlist.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qapplication.h>
#include "netglobal.h"
#include "list.h"
#include "mapstrlistbox.h"
#include "querymain.h"
#include "nmgui.h"

void NETList::slot_init()
{
    updateList();
}

/* Fills the list: the device's directory, then the card's if there is one. */
void NETList::updateList()
{
    m_pList->clear();
    SearchFilesRun("/mnt/UsrDisk/辞典/其他辞典/专业词典/");
    QDir dir(QString::fromLocal8Bit("/mnt/mmc/辞典/专业词典/"));
    if (dir.isReadable())
        SearchFilesRun("/mnt/mmc/辞典/专业词典/");
    m_pList->setCurrentItem(0);
    m_pList->setSelected(0, TRUE);
}

/* Adds a file under its name up to the first dot. */
void NETList::addFileToList(QString file)
{
    QString path(file);
    QStringList list = QStringList::split(QString("/"), file);
    file = list.last();
    list = QStringList::split(QString("."), file);
    file = list.first();
    m_pList->insertItem(path, file, -1);
}

bool NETList::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Escape) {
            close();
        } else if (ke->key() == Key_Return || ke->key() == Key_Enter) {
            int item = m_pList->currentItem();
            procClicked(m_pList->item(item));
        } else if (ke->key() == Key_Left || ke->key() == Key_F9) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_Prior, ke->ascii(), ke->state());
            QApplication::postEvent(m_pList, ev);
            return TRUE;
        } else if (ke->key() == Key_Right || ke->key() == Key_F10) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_Next, ke->ascii(), ke->state());
            QApplication::postEvent(m_pList, ev);
            return TRUE;
        }
    }
    return NMQWidget::event(e);
}

void NETList::procClicked(QListBoxItem *item)
{
    if (item == 0)
        return;
    QString path = m_pList->PATH(item);
    QString name = item->text();
    showQueryMain(path, name);
}

/* Opens the query window; a long name is cut in the caption. */
void NETList::showQueryMain(QString path, QString name)
{
    if (m_pQueryMain) {
        delete m_pQueryMain;
        m_pQueryMain = 0;
    }
    int length = name.length();
    if (length >= 7) {
        g_strCaption = name.left(5);
        g_strCaption += QObject::tr("...");
    } else {
        g_strCaption = name;
    }
    m_pQueryMain = new NETQueryMain(path, 0, "Initial", 0);
    m_pQueryMain->move(-1, -1);
    m_pQueryMain->show();
}

NETList::NETList(QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f, FALSE)
{
    setCaption(tr("专业词典"));
    setFixedSize(320, 214);
    clearWFlags(WStyle_Minimize);
    m_pQueryMain = 0;
    m_pList = new MapStrListBox(this, "filelist", 0);
    m_pList->setFixedSize(320, 215);
    m_pList->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pList->setVScrollBarMode(QScrollView::Auto);
    connect(m_pList, SIGNAL(clicked ( QListBoxItem *)), this, SLOT(procClicked( QListBoxItem * )));
    SetCustomButtons(1);
    QTimer::singleShot(50, this, SLOT(slot_init()));
}

QImage NETList::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path("");
    QString refresh("");
    bool pressed = (state & 1) && (state & 2);
    if (pressed)
        refresh = "/pics/np1000/dict/autoadd_clk.png";
    else
        refresh = "/pics/np1000/dict/autoadd.png";
    path += loadBtnPic(b, refresh);
    if (path.isEmpty())
        return QImage(0);
    return QImage(Dict_qembed_findData(path.latin1()));
}

QString NETList::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("刷新词典列表");
        break;
    default:
        tip = NMQWidget::GetButtonTip(b);
        break;
    }
    return tip;
}

/* Adds the *.dic files below dir, which find(1) writes to a file. */
void NETList::SearchFilesRun(const char *dir)
{
#ifdef NOAH_HOST_ROOTFS
    QDir d(QString::fromLocal8Bit(dir));
    d.setFilter(QDir::Dirs | QDir::Files | QDir::Hidden);
    const QStringList names = d.entryList();
    for (QStringList::ConstIterator it = names.begin(); it != names.end(); ++it) {
        if (*it == "." || *it == "..")
            continue;
        QFileInfo info(d, *it);
        if (info.isDir() && !info.isSymLink())
            SearchFilesRun(info.filePath().local8Bit());
        if ((*it).right(4) == ".dic")
            addFileToList(info.filePath());
    }
    return;
#endif
    QString cmd = QString("find %1 -name *.dic -print > /tmp/netdic.lst").arg(QString(dir));
    system(cmd.latin1());
    QFile file(QString("/tmp/netdic.lst"));
    if (file.exists()) {
        file.open(IO_ReadOnly);
        while (!file.atEnd()) {
            QString line;
            if (file.readLine(line, 1024) == -1)
                break;
            addFileToList(QTextCodec::codecForLocale()->toUnicode(
                line.replace(QRegExp(QString("\n")), QString::null).latin1()));
        }
        file.close();
    }
}

/* The picture of a title button, as GetButtonImage() picks it. */
QString NETList::loadBtnPic(WindowDecorationInterface::Button b, QString refresh) const
{
    QString pic;
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        pic = refresh;
        break;
    default:
        break;
    }
    return pic;
}

void NETList::slot_close()
{
    printf("===zfalcon>>>>>NETList::slot_close\n");
}

/* The query window is not deleted (vendor). */
NETList::~NETList()
{
    if (m_pList) {
        delete m_pList;
        m_pList = 0;
    }
}

void NETList::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        QTimer::singleShot(1, this, SLOT(updateList()));
        break;
    default:
        NMQWidget::ButtonClicked(b);
        break;
    }
}

int NETList::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        return 2;
    default:
        /* the result is dropped (vendor) */
        NMQWidget::GetButtonIntervalWidth(b);
        break;
    }
    return 0;
}
