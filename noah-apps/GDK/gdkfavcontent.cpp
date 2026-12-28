// GDKFavContent (see gdkfavcontent.h).

#include <iostream>
#include "gdkfavcontent.h"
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
#include "nk2messagebox.h"
#include "nk2waitdialog.h"
#include "gdkpublic.h"
#include "gdkmainwindow.h"
#include "gdkviewhtml.h"
#include "gdkcodes.h"

static QColor s_white(Qt::white);       // unused

static const char *const s_icons[3] = { "delete", "clear", "up" };
static const char *const s_iconsClk[3] = { "delete_clk", "clear_clk", "up_clk" };
static const char *const s_iconsGry[3] = { "delete_gry", "clear_gry", "up_gry" };
static const char *const s_tips[3] = { "删除", "清空", "返回" };
void GDKFavContent::procTitleButtonClicked()
{
    int i;
    for (i = 0; i < 3; i++) {
        if (sender() == m_titleButtons[i])
            break;
    }
    switch (i) {
    case 0:
        procDelete();
        break;
    case 1:
        procClear();
        break;
    case 2:
        procUp();
        break;
    }
}

void GDKFavContent::procDelete()
{
    int index = m_list->currentItem();
    if (index < 0)
        return;
    if (NK2MessageBox::query(QString(""), tr("是否要删除该项？"), tr("是"), tr("否"), this, 0)) {
        m_view->setText(QString(""), QString::null);
        m_lemmas.remove(m_lemmas.at(index));
        m_list->removeItem(index);
    }
}

void GDKFavContent::procClear()
{
    if (m_list->currentItem() < 0)
        return;
    if (NK2MessageBox::query(QString(""), tr("是否要全部删除？"), tr("是"), tr("否"), this, 0)) {
        m_view->setText(QString(""), QString::null);
        m_list->clear();
        m_lemmas.clear();
    }
}

void GDKFavContent::refresh(const QStringList &list)
{
    QString name = m_list->text(m_list->currentItem());
    m_lemmas = list;
    loadData();
    for (uint i = 0; i < m_list->count(); i++) {
        if (name == m_list->text(i)) {
            m_list->setSelected(i, true);
            break;
        }
    }
}

GDKFavContent::~GDKFavContent()
{
    for (int i = 0; i < 3; i++) {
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
    if (m_layout) {
        delete m_layout;
        m_layout = 0;
    }
    if (m_frame) {
        delete m_frame;
        m_frame = 0;
    }
}

void GDKFavContent::procSelectionChanged()
{
    if (m_list->count() == 0)
        return;
    m_ready = 1;
    m_view->setText(QString(""), QString::null);
    QString text = m_list->text(m_list->currentItem());
    QStringList parts = QStringList::split(QChar('/'), text);
    QString file = g_pMainWindow->getFileNameByPackName(parts.first());
    m_item.offset = (nk2_ulong32)-1;
    if (file.isEmpty()) {
        m_view->setText(tr("此资源包已被移除"), QString::null);
    } else {
        NK2_NOH_Unload();
        if (!initEngine(file)) {
            m_view->setText(QTextCodec::codecForName("GBK")->toUnicode(NK2_NOH_GetLastErrorString()), QString::null);
        } else {
            m_item = NK2_NOH_GetFileIndex(QTextCodec::codecForName("GBK")->fromUnicode(parts[1]));
            if (m_item.offset == (nk2_ulong32)-2) {
                m_view->setText(tr("没有这个题号"), QString::null);
            } else if (m_item.offset == (nk2_ulong32)-1) {
                m_view->setText(QTextCodec::codecForName("GBK")->toUnicode(NK2_NOH_GetLastErrorString()), QString::null);
            } else {
                char *content = 0;
                if (NK2_NOH_GetFileAllContent(m_item, &content) == (ulong)-1) {
                    m_view->setText(QTextCodec::codecForName("GBK")->toUnicode(NK2_NOH_GetLastErrorString()), QString::null);
                } else {
                    QString text(content);
                    int end = text.find("<解/>");
                    text = text.replace(end, text.length() - end, QString(""));
                    text = text.replace(QRegExp(QString("<br/>")), QString(""));
                    int from = text.find(">");
                    int ask = text.find("<问/>");
                    if (from + 1 != ask && ask != -1)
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
                    m_view->setText(QTextCodec::codecForName("GBK")->toUnicode(text.latin1()), QString::null);
                    if (content) {
                        free(content);
                        content = 0;
                    }
                    return;
                }
            }
        }
    }
}

GDKFavContent::GDKFavContent(const QStringList &list, QWidget *parent, const char *name)
    : NK2Window(parent, "favcontent", 1, 0), m_lemmas(list)
{
    initUI();
}

void GDKFavContent::initUI()
{
    initTitleWidgets();
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    QFrame *frame = new QFrame(this, 0, 0, true);
    m_frame = frame;
    setCentralWidget(frame);
    m_list = new QListBox(frame, 0, 0);
    m_list->setFixedWidth(116);
    connect(m_list, SIGNAL(selectionChanged()), this, SLOT(procSelectionChanged()));
    connect(m_list, SIGNAL(clicked(QListBoxItem *)), this, SLOT(procRead(QListBoxItem *)));
    connect(m_list, SIGNAL(returnPressed(QListBoxItem *)), this, SLOT(procEnterRead(QListBoxItem *)));
    m_list->setSelectionMode(QListBox::Single);
    QFont font(m_list->font());
    font.setPointSize(16);
    m_list->setFont(font);
    m_view = new QTextBrowser(frame, 0);
    m_view->setTextFormat(Qt::RichText);
    m_view->setFont(font);
    QColorGroup group(frame->colorGroup());
    QColor color(group.foreground());
    if (color.red() == 255) {
        // a dark theme: the pictures are black on white
        QColorGroup paper(m_view->paperColorGroup());
        paper.setBrush(QColorGroup::Text, QBrush(QColor(0, 0, 0)));
        m_view->setPaperColorGroup(paper);
        m_view->setPaper(QBrush(QColor(210, 210, 210)));
    }
    m_layout = new QHBoxLayout(frame, 0, -1, 0);
    m_layout->addWidget(m_list);
    m_layout->addWidget(m_view);
    loadData();
    m_ready = 1;
}

void GDKFavContent::loadData()
{
    m_view->setText(QString(""), QString::null);
    m_list->clear();
    m_list->insertStringList(m_lemmas);
}

void GDKFavContent::initTitleWidgets()
{
    for (int i = 0; i < 3; i++) {
        m_titleButtons[i] = new NK2SkinButton(customBar(),
                gdkLoadPixmap(QString(s_icons[i])),
                gdkLoadPixmap(QString(s_iconsClk[i])),
                gdkLoadPixmap(QString(s_iconsGry[i])),
                tr(s_tips[i]));
        connect(m_titleButtons[i], SIGNAL(clicked()), this, SLOT(procTitleButtonClicked()));
    }
}

void GDKFavContent::procRead(QListBoxItem *)
{
    if (m_item.offset == (nk2_ulong32)-1 || !m_ready || m_list->count() == 0) {
        m_ready = 1;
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

void GDKFavContent::procEnterRead(QListBoxItem *)
{
    if (m_item.offset == (nk2_ulong32)-1 || m_list->count() == 0)
        return;
    m_ready = 1;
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

bool GDKFavContent::initEngine(const QString &file)
{
    return NK2_NOH_Init(file.local8Bit(), NOH_DATA_GDK) != 0;
}

QStringList GDKFavContent::getLemmaList()
{
    return m_lemmas;
}

void GDKFavContent::closeEvent(QCloseEvent *e)
{
    NK2Window::closeEvent(e);
}


void GDKFavContent::procUp()
{
    close();
}

ulong GDKFavContent::current()
{
    return m_current;
}
