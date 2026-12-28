#include <qfont.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <stdio.h>
#include "avtglobal.h"
#include "coursebrowser.h"
#include "nk2messagebox.h"
#include "pkgreader.h"
#include "studywnd.h"
#include "viewsheet.h"
#include "xplist.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

// For debugging, not called
void printDirTree(tagDir *dir, int level)
{
    if (!dir)
        return;
    for (int i = 0; i < level; i++)
        printf("    ");
    printf("%s(%d,0x%02X)\n", dir->name, dir->hasChild, dir->type);
    for (int i = 0; i < dir->count; i++)
        printDirTree(&dir->child[i], level + 1);
}

CourseBrowser::CourseBrowser(PKGReader *reader, QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 9, true), m_reader(reader)
{
    setName("AVT_CourseBrowser");
    m_first = true;
    if (m_reader)
        setCaption(m_reader->packageName());
    else
        setCaption(tr("视频学习"));
#ifdef NOAH_HOST_RESIZE         // the rest is below the screen
    setFixedSize(320, 214);
#else
    setFixedSize(320, 240);
#endif
    m_list = new XPList(this);
    QFont f(font());
    f.setPointSize(16);
    m_list->setFont(f);
    connect(m_list, SIGNAL(clicked(XPListItem *)), this, SLOT(procSelected(XPListItem *)));
    m_list->move(0, 0);
    m_list->setFixedSize(320, 214);
    m_online = avtLoadPixmap("online");
#ifdef NOAH_HOST_RESIZE
    (new NoahPage(this))->add(m_list, 0, 0, NoahPage::End, NoahPage::End);
#endif
}

CourseBrowser::~CourseBrowser()
{
    AVT_Fini();
}

void CourseBrowser::showEvent(QShowEvent *e)
{
    NK2Dialog::showEvent(e);
    if (m_first) {
        QTimer::singleShot(50, this, SLOT(procLoadPackage()));
        m_first = false;
    }
}

void CourseBrowser::procLoadPackage()
{
    int err = AVT_Init(QTextCodec::codecForName("GBK")->fromUnicode(m_reader->fileName()));
    if (err != AVT_OK) {
        QString s = tr("打开数据包失败(%1)").arg(err);
        NK2MessageBox::setCloseTime(5000);
        NK2MessageBox::information(this, QString::null, s, QString::null, QString::null, QString::null);
        NK2MessageBox::setCloseTime(2000);
        close();
    } else {
        tagDir *root = AVT_GetRootDir();
        if (root && root->count > 0) {
            tagDir *dir = root->child;
            if (dir) {
                for (int i = 0; i < dir->count; i++) {
                    QString name = QTextCodec::codecForName("GBK")->toUnicode(dir->child[i].name);
                    XPListItem *item = new XPListItem(name);
                    tagDir *d = &dir->child[i];
                    item->m_dir = dir;
                    if (d->count > 0)
                        CreateSubItemByDir(item, d);
                    m_list->addItem(item);
                }
            }
        }
        m_list->update();
    }
}

void CourseBrowser::CreateSubItemByDir(XPListItem *parent, T_Dir *dir)
{
    if (dir->hasChild != 1)
        return;
    for (int i = 0; i < dir->count; i++) {
        QString name = QTextCodec::codecForName("GBK")->toUnicode(dir->child[i].name);
        XPListItem *item = new XPListItem(name);
        tagDir *d = &dir->child[i];
        item->m_dir = d;
        if (d->type == '0' && d->count > 0) {
            int j;
            for (j = 0; j < d->count; j++) {
                if (d->child[j].count == 0)
                    break;
            }
            if (j == d->count)
                CreateSubItemByDir(item, d);
        }
        if (item->isSingle()) {
            if (GetAvxByDir(item->m_dir) != 0)
                item->m_pixmap = m_online;
        }
        item->m_parent = parent;
        parent->m_child.append(item);
    }
}

void CourseBrowser::procSelected(XPListItem *item)
{
    StudyWnd wnd(item->m_dir, this, "StudyWnd");
#ifdef NOAH_HOST_PORT
    noahShowPage(&wnd);
#else
    wnd.showMaximized();
#endif
    wnd.exec();
}
