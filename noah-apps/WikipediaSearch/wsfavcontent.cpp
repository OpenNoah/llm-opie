// WSFavContent (see wsfavcontent.h).

#include "wsfavcontent.h"
#include <qpopupmenu.h>
#include <qframe.h>
#include <qlayout.h>
#include <qlistbox.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include <stdlib.h>
#include <string.h>
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include "nk2noh.h"
#include "hbresult.h"
#include "wstextbrowser.h"
#include "wsformat.h"
#include <qlistview.h>
#include <qhbox.h>
#include <qdir.h>

ulong WSFavContent::currentOffset()
{
    return m_offset;
}

void WSFavContent::closeEvent(QCloseEvent *e)
{
    NK2Window::closeEvent(e);
}

QStringList WSFavContent::getLemmaList()
{
    return m_lemmas;
}

void WSFavContent::procClear()
{
    if (m_list->currentItem() < 0)
        return;
    if (NK2MessageBox::query(QString(""), tr("Do you want to clear\nall the items?"), tr("Yes"),
                             tr("No"), this, 0)) {
        m_view->setText(QString(""), QString::null);
        m_list->clear();
        m_lemmas.clear();
    }
}

void WSFavContent::loadData()
{
    char name[256];
    memset(name, 0, sizeof(name));
    m_list->clear();
    m_view->setText(QString(""), QString::null);
    for (uint i = 0; i < m_lemmas.count(); i++) {
        bool ok;
        ulong offset = m_lemmas[i].toUInt(&ok);
        if (ok && NK2_NOH_GetFileName(offset, name))
            m_list->insertItem(QTextCodec::codecForName("GBK")->toUnicode(name), -1);
        else
            m_lemmas[i] = "";
    }
    m_lemmas.remove(QString(""));
}

WSFavContent::~WSFavContent()
{
    HBResult::freeWindow();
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
}

void WSFavContent::refresh(const QStringList &list)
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

void WSFavContent::procDelete()
{
    int index = m_list->currentItem();
    if (index < 0)
        return;
    if (NK2MessageBox::query(QString(""), tr("Do you want to delete\nthis item?"), tr("Yes"),
                             tr("No"), this, 0)) {
        m_view->setText(QString(""), QString::null);
        m_lemmas.remove(m_lemmas.at(index));
        m_list->removeItem(index);
        int sel = index ? index - 1 : 0;
        m_list->setSelected(sel, true);
    }
}

void WSFavContent::initTitleWidgets()
{
    static const char *tips[3] = { "Read", "Delete", "Clear" };
    static const char *icons[3] = { "load", "delete", "clear" };
    for (int i = 0; i < 3; i++) {
        m_titleButtons[i] = new NK2SkinButton(customBar(),
                wsLoadPixmap(QString(icons[i])),
                wsLoadPixmap(QString(icons[i]) + "_clk"),
                wsLoadPixmap(QString(icons[i]) + "_gry"),
                tr(tips[i]));
        connect(m_titleButtons[i], SIGNAL(clicked()), this, SLOT(procTitleButtonClicked()));
    }
}

void WSFavContent::initUI()
{
    initTitleWidgets();
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    QFrame *frame = new QFrame(this, 0, 0, true);
    m_frame = frame;
    setCentralWidget(frame);
    m_list = new QListBox(frame, 0, 0);
    m_list->setFixedWidth(96);
    connect(m_list, SIGNAL(selectionChanged()), this, SLOT(procSelectionChanged()));
    connect(m_list, SIGNAL(doubleClicked(QListBoxItem *)), this, SLOT(procRead()));
    connect(m_list, SIGNAL(returnPressed(QListBoxItem *)), this, SLOT(procRead()));
    m_list->setSelectionMode(QListBox::Single);
    QFont font(m_list->font());
    font.setPointSize(16);
    m_list->setFont(font);
    m_view = new WSTextBrowser(frame, 0);
    m_view->setFont(font);
    m_layout = new QHBoxLayout(frame, 0, -1, 0);
    m_layout->addWidget(m_list);
    m_layout->addWidget(m_view);
    loadData();
}

WSFavContent::WSFavContent(const QStringList &list, QWidget *parent, const char *name)
    : NK2Window(parent, "favcontent", 1, 0), m_lemmas(list)
{
    initUI();
}

void WSFavContent::procSelectionChanged()
{
    int index = m_list->currentItem();
    if (index < 0)
        return;
    ulong offset = m_lemmas[index].toUInt();
    char *text = 0;
    tagFileItemStruct item;
    item.offset = offset;
    item.size = (nk2_ulong32)-1;
    if (NK2_NOH_GetFileContent(item, 0, &text) == (ulong)-1) {
        m_view->setText(QTextCodec::codecForName("GBK")->toUnicode(
                NK2_NOH_GetLastErrorString()), QString::null);
        return;
    }
    m_view->setText(WSFormat::getSummary(text, QString(""), 0), QString::null);
    if (text)
        free(text);
}

void WSFavContent::procRead()
{
    int index = m_list->currentItem();
    if (index < 0)
        return;
    tagFileItemStruct item;
    item.offset = m_lemmas[index].toUInt();
    item.size = (nk2_ulong32)-1;
    m_offset = item.offset;
    if (item.offset == (nk2_ulong32)-1) {
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, tr("Not found this file!"));
        return;
    }
    HBResult::showWindow(QString(""), item, this, 0);
}

void WSFavContent::procTitleButtonClicked()
{
    int i;
    for (i = 0; i < 3; i++) {
        if (sender() == m_titleButtons[i])
            break;
    }
    switch (i) {
    case 0:
        procRead();
        break;
    case 1:
        procDelete();
        break;
    case 2:
        procClear();
        break;
    }
}
