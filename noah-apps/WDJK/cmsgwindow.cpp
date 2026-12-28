#include <qpe/qpeapplication.h>
#include <qpe/config.h>
#include <qfile.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <stdlib.h>
#include "cmsgwindow.h"
#include "creadzip.h"
#include "wdjkglobal.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#endif

CMsgWindow::CMsgWindow(QWidget *parent, const char *name)
    : QDialog(parent, name, TRUE, WStyle_Customize)
{
    QPalette pal(palette());
    pal.setColor(QColorGroup::Foreground, white);
    setPalette(pal);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    resize(192, 56);
#ifdef NOAH_HOST_PORT
    PLACE_POPUP(parent);
#else
    setGeometry((QApplication::desktop()->width() - width()) / 2,
                (QApplication::desktop()->height() - height()) / 2, width(), height());
#endif
    QHBoxLayout *layout = new QHBoxLayout(this, 0);
    m_pLabel = new QLabel(tr("正在搜索句库文件"), this);
    setBackgroundPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "Infobackimage.png"));
    m_pLabel->setBackgroundOrigin(ParentOrigin);
    m_pLabel->setBackgroundPixmap(*backgroundPixmap());
    m_pLabel->installEventFilter(this);
    layout->addWidget(m_pLabel);
    m_pLabel->setAlignment(AlignCenter);
    m_missingTimer = 0;
    m_searchTimer = 0;
    m_foundTimer = 0;
}

void CMsgWindow::showEvent(QShowEvent *e)
{
#ifndef NOAH_HOST_PORT
    int x = (QApplication::desktop()->width() - width()) / 2;
    setGeometry(x, y(), width(), height());
#endif
    m_searchTimer = startTimer(0);
    QDialog::showEvent(e);
}

void CMsgWindow::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == m_missingTimer) {
        killTimers();
        reject();
        return;
    }
    if (e->timerId() == m_foundTimer) {
        killTimers();
        accept();
        return;
    }
    if (e->timerId() == m_searchTimer) {
        killTimer(m_searchTimer);
        SearchPackage();
        if (!QFile::exists(DICTPATH)) {
            m_pLabel->setText(tr("未发现句库文件"));
            repaint();
            m_missingTimer = startTimer(2000);
        } else {
            m_pLabel->setText(tr("已找到句库文件"));
            repaint();
            m_foundTimer = startTimer(1000);
        }
    }
    QDialog::timerEvent(e);
}

// The libraries under dir go to list.
int CMsgWindow::SearchSpecifPath(const char *dir, QStringList *list)
{
    list->clear();
#ifdef NOAH_HOST_PORT
    *list = noahFind(dir, "*.ssl");
    return !list->isEmpty();
#else
    QString cmd = QString("find %1 -name *.ssl -print > /tmp/sslfile.lst").arg(dir);
    system(cmd.latin1());
#endif
    QFile file("/tmp/sslfile.lst");
    if (!file.exists())
        return 0;
    file.open(IO_ReadOnly);
    while (!file.atEnd()) {
        QString line;
        if (file.readLine(line, 1024) == -1)
            break;
        list->append(QTextCodec::codecForLocale()->toUnicode(line.replace(QRegExp("\n"), QString::null).latin1()));
    }
    file.close();
    return 1;
}

bool CMsgWindow::CheckPackage(const QString &path)
{
    CReadZip zip(path.local8Bit());
    return zip.isValid();
}

// The first good library of each place; the disk goes before the card.
void CMsgWindow::SearchPackage()
{
    Config cfg("wdjk");
    cfg.setGroup("wdjkpath");
    QStringList dirs = QStringList() << "/mnt/mmc" << "/mnt/UsrDisk";
    QStringList files;
    for (QStringList::Iterator dir = dirs.begin(); dir != dirs.end(); ++dir) {
        if (SearchSpecifPath((*dir).local8Bit(), &files)) {
            for (QStringList::Iterator file = files.begin(); file != files.end(); ++file) {
                if (CheckPackage(*file)) {
                    DICTPATH = *file;
                    break;
                }
            }
        }
    }
    cfg.writeEntry("path", DICTPATH);
    cfg.write();
    cfg.write("/Settings/wdjk.conf");
#ifndef NOAH_HOST_PORT
    system("sync");
#endif
}
