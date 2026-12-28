// GDKProPreview (see gdkpropreview.h).

#include <iostream>
#include "gdkpropreview.h"
#include <qapplication.h>
#include <qframe.h>
#include <qlayout.h>
#include <qlistbox.h>
#include <qtextview.h>
#include <qtextcodec.h>
#include <qregexp.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include <stdlib.h>
#include <string.h>
#include "nk2skinbutton.h"
#include "nk2waitdialog.h"
#include "gdkviewhtml.h"
#include "gdkpublic.h"
#include "gdkcodes.h"

static QColor s_white(Qt::white);       // unused

static const char *const s_icons[2] = { "view", "up" };
static const char *const s_iconsClk[2] = { "view_clk", "up_clk" };
static const char *const s_iconsGry[2] = { "view_gry", "up_gry" };
static const char *const s_tips[2] = { "浏览", "返回" };

GDKProPreview *GDKProPreview::s_pWindow = 0;

void GDKProPreview::procUp()
{
    close();
}

void GDKProPreview::closeEvent(QCloseEvent *e)
{
    NK2Window::closeEvent(e);
    qDebug("GDKProPreview::closeEvent");
    if (s_pWindow) {
        delete s_pWindow;
        s_pWindow = 0;
    }
}

GDKProPreview::~GDKProPreview()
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

void GDKProPreview::procEnterRead(QListBoxItem *)
{
    if (m_item.offset == (nk2_ulong32)-1)
        return;
    m_ready = true;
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
    wait->stop();
    delete wait;
    GDKViewHtml::showWindow(m_item, path, text, this, 0);
}

void GDKProPreview::procRead(QListBoxItem *)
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
    wait->stop();
    delete wait;
    GDKViewHtml::showWindow(m_item, path, text, this, 0);
}

void GDKProPreview::procTitleButtonClicked()
{
    if (sender() == m_titleButtons[0] || sender() == m_titleButtons[1]) {
        if (sender() == m_titleButtons[0])
            procRead(m_list->item(m_list->currentItem()));
        else
            procUp();
    }
}

void GDKProPreview::initTitleWidgets()
{
    for (int i = 0; i < 2; i++) {
        m_titleButtons[i] = new NK2SkinButton(customBar(),
                gdkLoadPixmap(QString(s_icons[i])),
                gdkLoadPixmap(QString(s_iconsClk[i])),
                gdkLoadPixmap(QString(s_iconsGry[i])),
                tr(s_tips[i]));
        connect(m_titleButtons[i], SIGNAL(clicked()), this, SLOT(procTitleButtonClicked()));
    }
}

void GDKProPreview::initUI()
{
    m_item.offset = (nk2_ulong32)-1;
    m_item.size = (nk2_ulong32)-1;
    initTitleWidgets();
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    setFixedSize(320, 214);
    QFrame *frame = new QFrame(this, 0, 0, true);
    m_frame = frame;
    setCentralWidget(frame);
    setCaption(m_title);
    m_list = new QListBox(frame, 0, 0);
    m_list->setFixedWidth(96);
    connect(m_list, SIGNAL(selectionChanged()), this, SLOT(procSelectionChanged()));
    connect(m_list, SIGNAL(clicked(QListBoxItem *)), this, SLOT(procRead(QListBoxItem *)));
    connect(m_list, SIGNAL(returnPressed(QListBoxItem *)), this, SLOT(procEnterRead(QListBoxItem *)));
    m_list->setSelectionMode(QListBox::Single);
    QFont font(m_list->font());
    font.setPointSize(16);
    m_list->setFont(font);
    m_view = new QTextView(frame, 0);
    m_view->setTextFormat(Qt::RichText);
    m_view->setFont(font);
    QColorGroup group(frame->colorGroup());
    QColor color(group.foreground());
    if (color.red() == 255) {
        // a dark theme: the pictures are black on white
        QColorGroup paper(m_view->paperColorGroup());
        paper.setBrush(QColorGroup::Text, QBrush(QColor(0, 0, 0)));
        m_view->setPaperColorGroup(paper);
        m_view->setPaper(QBrush(QColor(220, 220, 220)));
    }
    m_layout = new QHBoxLayout(frame, 0, -1, 0);
    m_layout->addWidget(m_list);
    m_layout->addWidget(m_view);
    m_ready = true;
    if (m_dir->count)
        QTimer::singleShot(100, this, SLOT(initListBox()));
}

GDKProPreview::GDKProPreview(tagDirContentStruct *dir, QString title, QWidget *parent, const char *name)
    : NK2Window(parent, "viewmenu", 1, 0), m_title(title), m_dir(dir)
{
    initUI();
}

void GDKProPreview::showWindow(tagDirContentStruct *dir, QString title, QWidget *parent, const char *name)
{
    if (s_pWindow) {
        delete s_pWindow;
        s_pWindow = 0;
    }
    s_pWindow = new GDKProPreview(dir, title, parent, name);
    s_pWindow->exec(true);
}

void GDKProPreview::loadData()
{
    m_view->setText(QString(""));
    QString no = m_list->text(m_list->currentItem());
    no.replace(QRegExp(tr("第")), QString(""));
    no.replace(QRegExp(tr("题")), QString(""));
    m_item = NK2_NOH_GetFileIndex(QTextCodec::codecForName("GBK")->fromUnicode(no));
    if (m_item.offset == (nk2_ulong32)-2) {
        m_view->setText(tr("没有这个题号"));
        m_item.offset = (nk2_ulong32)-1;
        return;
    }
    if (m_item.offset == (nk2_ulong32)-1) {
        m_view->setText(QTextCodec::codecForName("GBK")->toUnicode(NK2_NOH_GetLastErrorString()));
        return;
    }
    char *content = 0;
    NK2_NOH_GetFileAllContent(m_item, &content);
    QString text(content);
    int end = text.find("<解/>");
    text = text.replace(end, text.length() - end, QString(""));
    text = text.replace(QRegExp(QString("<br/>")), QString(""));
    int from = text.find(">") + 1;
    int ask = text.find("<问/>");
    if (from != ask && ask != -1)
        text = text.insert(text.find("<问/>"), QString("<br/>"));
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
            start[i] = start[i - 1] + p + 4;
            stop[i] = stop[i - 1] + q + 3;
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
    m_view->setText(QTextCodec::codecForName("GBK")->toUnicode(text.latin1()));
    if (content) {
        free(content);
        content = 0;
    }
}

void GDKProPreview::procSelectionChanged()
{
    loadData();
    m_ready = true;
}

// The numbers, sorted by value: the items get leading spaces for that, which are taken out afterwards.
void GDKProPreview::initListBox()
{
    NK2WaitDialog *wait = new NK2WaitDialog(QString(""), this, "WaitDlg");
    wait->start();
    qApp->processEvents();
    QString text("");
    m_list->clear();
    for (uint i = 0; i < m_dir->count; i++) {
        int len = strlen(m_dir->items[i].name);
        if (len < 1)
            text = "    ";
        else if (len == 1)
            text = "   ";
        else if (len == 2)
            text = "  ";
        else if (len == 3)
            text = " ";
        else
            text = "";
        text += QString(m_dir->items[i].name);
        m_list->insertItem(text, -1);
    }
    m_list->sort(true);
    QString no("");
    for (uint i = 0; i < m_dir->count; i++) {
        no = m_list->text(i).replace(QRegExp(QString(" ")), QString(""));
        no.insert(0, tr("第"));
        no += tr("题");
        m_list->changeItem(no, i);
    }
    m_list->setCurrentItem(0);
    loadData();
    m_ready = true;
    wait->stop();
    delete wait;
}
