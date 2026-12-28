// GDKViewAll (see gdkviewall.h).

#include <iostream>
#include "gdkviewall.h"
#include <qapplication.h>
#include <qframe.h>
#include <qlayout.h>
#include <qlistbox.h>
#include <qtextbrowser.h>
#include <qtextcodec.h>
#include <qregexp.h>
#include <qpe/qpeapplication.h>
#include <stdlib.h>
#include <string.h>
#include "nk2skinbutton.h"
#include "nk2waitdialog.h"
#include "gdkviewhtml.h"
#include "gdkpublic.h"
#include "gdkcodes.h"

static QColor s_gray(128, 128, 128);

static const char *const s_icons[2] = { "view", "up" };
static const char *const s_tips[2] = { "浏览", "返回" };

static GDKViewHtml *s_pViewHtml;

void GDKViewAll::procUp()
{
    close();
}

void GDKViewAll::closeEvent(QCloseEvent *e)
{
    NK2Window::closeEvent(e);
}

GDKViewAll::~GDKViewAll()
{
    for (int i = 0; i < 2; i++) {
        if (m_titleButtons[i]) {
            delete m_titleButtons[i];
            m_titleButtons[i] = 0;
        }
    }
    if (m_list) {
        delete m_list;
        m_list = 0;
    }
    if (m_view) {
        delete m_view;
        m_view = 0;
    }
}

void GDKViewAll::procRead(QListBoxItem *)
{
    if (m_item.offset == (nk2_ulong32)-1 || !m_ready) {
        m_ready = true;
        return;
    }
    NK2WaitDialog *wait = new NK2WaitDialog(QString(""), this, "WaitDlg");
    wait->start();
    qApp->processEvents();
    char *content = 0;
    char name[256] = "";
    NK2_GDK_GetPathName(m_item, name);
    NK2_NOH_GetFileAllContent(m_item, &content);
    QString path(name);
    QString text(content);
    if (content) {
        free(content);
        content = 0;
    }
    s_pViewHtml = new GDKViewHtml(m_item, path, text, 0, 0);
    wait->stop();
    s_pViewHtml->showMaximized();
}

void GDKViewAll::procTitleButtonClicked()
{
    if (sender() == m_titleButtons[0] || sender() == m_titleButtons[1]) {
        if (sender() == m_titleButtons[0])
            procRead(m_list->item(m_list->currentItem()));
        else
            procUp();
    }
}

void GDKViewAll::initTitleWidgets()
{
    for (int i = 0; i < 2; i++) {
        m_titleButtons[i] = new NK2SkinButton(customBar(), gdkLoadIconSet(QString(s_icons[i])), tr(s_tips[i]));
        connect(m_titleButtons[i], SIGNAL(clicked()), this, SLOT(procTitleButtonClicked()));
    }
}

void GDKViewAll::loadData()
{
    m_item.offset = m_offsets[m_list->currentItem()];
    m_item.size = m_sizes[m_list->currentItem()];
    m_view->setText(QString(""), QString::null);
    char *content = 0;
    NK2_NOH_GetFileAllContent(m_item, &content);
    QString text(content);
    // The pictures ("/src..gif") are copied to /tmp.
    int start[1000];
    int stop[1000];
    QString files[1000];
    QString copies[1000];
    QString rest(text);
    QString rest2(text);
    int i = 0;
    int p = text.find("/src");
    int q = text.find("gif");
    while (p != -1) {
        rest = rest.mid(p + 4, rest.length() - p - 4);
        rest2 = rest2.mid(q + 3, rest2.length() - q - 3);
        if (i == 0) {
            start[i] = p;
            stop[i] = q;
        } else {
            start[i] = p + 4 + start[i - 1];
            stop[i] = q + 3 + stop[i - 1];
        }
        files[i] = text.mid(start[i], stop[i] - start[i] + 3);
        copies[i] = files[i];
        copies[i].replace(QRegExp(QString("/src/photo/body/")), QString(GDK_TMP));
        NK2_NOH_CopyFile(QTextCodec::codecForName("GBK")->fromUnicode(files[i]),
                         QTextCodec::codecForName("GBK")->fromUnicode(copies[i]));
        p = rest.find("/src");
        q = rest2.find("gif");
        i++;
    }
    text = text.replace(QRegExp(QString("/src/photo/body/")), QString(GDK_TMP));
#ifdef __mips__
    // RE: vendor: a QString passed to a "..." function: the compiler puts a trap in its place, so the program ends here
    // (SIGTRAP) and nothing is known of the rest of the function.
    qDebug("%s", text);
#else
    // as GDKFavContent does it
    m_view->setText(QTextCodec::codecForName("GBK")->toUnicode(text.latin1()), QString::null);
    if (content)
        free(content);
#endif
}

void GDKViewAll::procSelectionChanged()
{
    loadData();
    m_ready = false;
}

void GDKViewAll::initUI()
{
    m_item.offset = (nk2_ulong32)-1;
    m_item.size = (nk2_ulong32)-1;
    initTitleWidgets();
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    setFixedSize(320, 214);
    QFrame *frame = new QFrame(this, 0, 0, true);
    m_frame = frame;
    setCentralWidget(frame);
    m_list = new QListBox(frame, 0, 0);
    m_list->setFixedWidth(96);
    connect(m_list, SIGNAL(selectionChanged()), this, SLOT(procSelectionChanged()));
    connect(m_list, SIGNAL(clicked(QListBoxItem *)), this, SLOT(procRead(QListBoxItem *)));
    connect(m_list, SIGNAL(doubleClicked(QListBoxItem *)), this, SLOT(procRead(QListBoxItem *)));
    connect(m_list, SIGNAL(returnPressed(QListBoxItem *)), this, SLOT(procRead(QListBoxItem *)));
    m_list->setSelectionMode(QListBox::Single);
    QFont font(m_list->font());
    font.setPointSize(16);
    m_list->setFont(font);
    m_view = new QTextBrowser(frame, 0);
    m_view->setTextFormat(Qt::RichText);
    m_view->setFont(font);
    QColorGroup group(colorGroup());
    QColor color(group.foreground());
    if (color.red() == 255)
        m_view->setPaper(QBrush(s_gray));
    m_layout = new QHBoxLayout(frame, 0, -1, 0);
    m_layout->addWidget(m_list);
    m_layout->addWidget(m_view);
    // The themes are in the third or the fourth level of the folder tree.
    uint n = 0;
    tagDirContentStruct dir;
    memset(&dir, 0, sizeof(dir));
    NK2_NOH_GetDirContent(QTextCodec::codecForName("GBK")->fromUnicode(QString("/")), &dir);
    for (ulong a = 0; a < dir.count; a++) {
        tagDirContentStruct dir2;
        memset(&dir2, 0, sizeof(dir2));
        QString path = QTextCodec::codecForName("GBK")->toUnicode(dir.path);
        path += QTextCodec::codecForName("GBK")->toUnicode(dir.items[a].name);
        NK2_NOH_GetDirContent(QTextCodec::codecForName("GBK")->fromUnicode(path), &dir2);
        for (ulong b = 0; b < dir2.count; b++) {
            tagDirContentStruct dir3;
            memset(&dir3, 0, sizeof(dir3));
            QString folder(dir2.path);
            QString name(dir2.items[b].name);
            QString path2 = QTextCodec::codecForName("GBK")->toUnicode((folder + "/" + name).latin1());
            NK2_NOH_GetDirContent(QTextCodec::codecForName("GBK")->fromUnicode(path2), &dir3);
            for (ulong c = 0; c < dir3.count; c++) {
                tagDirContentStruct dir4;
                memset(&dir4, 0, sizeof(dir4));
                QString folder(dir3.path);
                QString name(dir3.items[c].name);
                QString path3 = QTextCodec::codecForName("GBK")->toUnicode((folder + "/" + name).latin1());
                if (!NK2_NOH_GetDirContent(QTextCodec::codecForName("GBK")->fromUnicode(path3), &dir4)) {
                    QString no(dir3.items[c].name);
                    m_names[n] = no;
                    m_offsets[n] = dir3.items[c].offset;
                    m_sizes[n] = dir3.items[c].size;
                    n++;
                } else {
                    for (ulong d = 0; d < dir4.count; d++) {
                        QString no(dir4.items[d].name);
                        m_names[n] = no;
                        m_offsets[n] = dir4.items[d].offset;
                        m_sizes[n] = dir4.items[d].size;
                        n++;
                    }
                }
                if (dir4.items) {
                    free(dir4.items);
                    dir4.items = 0;
                }
            }
            if (dir3.items) {
                free(dir3.items);
                dir3.items = 0;
            }
        }
        if (dir2.items) {
            free(dir2.items);
            dir2.items = 0;
        }
    }
    if (dir.items) {
        free(dir.items);
        dir.items = 0;
    }
    for (uint i = 0; i < n; i++) {
        QString no = QTextCodec::codecForName("GBK")->toUnicode(m_names[i].latin1());
        m_list->insertItem(tr("第") + no + tr("题"), -1);
    }
    m_list->setCurrentItem(0);
    loadData();
    m_ready = true;
}

GDKViewAll::GDKViewAll(QWidget *parent, const char *name)
    : NK2Window(parent, "viewmenu", 1, 0)
{
    initUI();
}
