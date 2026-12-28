// YccSearchShowMain (see yccsearchshowmain.h).

#include "yccsearchshowmain.h"
#include <iostream>
#include <stdlib.h>
#include <string.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qregexp.h>
#include <qscrollbar.h>
#include "yccpublic.h"
#include "yccbutton.h"
#include "yccfilebrowse.h"
#include "wstextbrowser.h"

GramParam param;

YccSearchShowMain::YccSearchShowMain(QString key, QString file, QWidget *parent, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    QFont font("times", 12);
    QPixmap back, normal, pressed;
    m_key = key;
    m_file = file;
    m_count = 0;
    m_inName = QString::null;
    m_inText = QString::null;
#ifndef __mips__
    m_gram = 0;                         // vendor: never set when the window is not shown
#endif
    m_view = new WSTextBrowser(this);
    m_view->setTextFormat(RichText);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    connect(m_view, SIGNAL(linkClicked( const QString&)), this, SLOT(clickList(const QString &)));
    connect(m_view, SIGNAL(keyLeft( )), this, SLOT(lastButClk()));
    connect(m_view, SIGNAL(keyRight( )), this, SLOT(nextButClk()));
    m_scroll = m_view->verticalScrollBar();
    connect(m_scroll, SIGNAL(valueChanged( int )), this, SLOT(clickStep(int)));
    YCC_LOAD(back, "task_bg.png");
    m_bar = new QLabel(this);
    m_bar->setBackgroundPixmap(back);
    m_bar->setFont(font);
    m_number = new QLabel(m_bar);
    m_number->setBackgroundPixmap(back);
    normal.convertFromImage(QImage(QPEApplication::qpeDir() + "task_bg.png"));     // not there: the path is missing
    YCC_LOAD(pressed, "button_clk.png");
    m_last = new yccButton(normal, pressed, "[上一页]", m_bar);
    m_last->setEnabled(FALSE);
    m_last->setMaximumWidth(65);
    m_last->setMaximumHeight(19);
    connect(m_last, SIGNAL(pressed()), this, SLOT(lastButClk()));
    m_next = new yccButton(normal, pressed, "[下一页]", m_bar);
    m_next->setMaximumWidth(65);
    m_next->setMaximumHeight(19);
    connect(m_next, SIGNAL(pressed()), this, SLOT(nextButClk()));
    m_barLayout = new QHBoxLayout(m_bar);
    m_barLayout->addWidget(m_number);
    m_barLayout->addWidget(m_last);
    m_barLayout->addWidget(m_next);
    m_layout = new QVBoxLayout(this);
    m_layout->addWidget(m_view);
    m_layout->addWidget(m_bar);
    showMaximized();
}

YccSearchShowMain::~YccSearchShowMain()
{
    if (GRAM_IS_OPEN(m_gram))
        GramClose(&m_gram);
    free(param.key);
    free(param.found);
    param.key = NULL;
    param.found = NULL;
}

void YccSearchShowMain::showEvent(QShowEvent *e)
{
    inint(m_key, m_file);
    QWidget::showEvent(e);
}

GramHandle YccSearchShowMain::searchInit(QString file)
{
    param.key = NULL;
    param.found = NULL;
    m_gram = GramOpen(file, 0);
    if (!GRAM_IS_OPEN(m_gram))
        return m_gram;
    param.key = (char *)malloc(1024);
    param.found = (char *)malloc(1024);
    memset(param.key, 0, 1024);
    memset(param.found, 0, 1024);
    param.size = 1024;
    return m_gram;
}

void YccSearchShowMain::inint(QString key, QString file)
{
    char name[1024];
    QString all;
    int size = 1024;
    m_inName = QString::null;
    m_inText = QString::null;
    if (!GRAM_IS_OPEN(searchInit(file)))
        return;
    char *text = (char *)malloc(size);
    if (!text)
        return;
    memset(text, 0, size);
#ifdef __mips__
    strcpy(param.key, key);
#else
    strncpy(param.key, key.isNull() ? "" : key.latin1(), 1023);     // vendor: no check
#endif
    int num = GramSearch(m_gram, &param);
    m_count = 0;
    while (m_count < num) {
        int id = GramGetId(m_gram, m_count);
        GramGetName(m_gram, id, 1024, name);
        if (!strstr(name, param.key)) {
            m_inText += createTitle(name, id, key);
            memset(text, 0, size);
            int len = GramGetContent(m_gram, id, size, text);
            if (len > size) {
                size = len;
                free(text);
                text = (char *)malloc(size);
                memset(text, 0, size);
                GramGetContent(m_gram, id, size, text);
            }
            m_inText += createData(text, key);
            m_count++;
        } else {
            m_inName += createTitle(name, id, key);
            memset(text, 0, size);
            int len = GramGetContent(m_gram, id, size, text);
            if (len > size) {
                size = len;
                free(text);
                text = (char *)malloc(size);
                memset(text, 0, size);
                GramGetContent(m_gram, id, size, text);
            }
            m_inName += createData(text, key);
            m_count++;
        }
    }
    free(text);
    setCaption(YCC_GBK("共找到" + QString::number(m_count) + "条相关结果"));
    all = QString::null;
    if (m_inName == QString::null && m_inText != QString::null)
        all = m_inText;
    else if (m_inName != QString::null && m_inText == QString::null)
        all = m_inName;
    else
        all = m_inName + m_inText;
    if (all != QString::null) {
        m_view->setText(YCC_GBK(all));
        m_height = m_view->contentsHeight();
    } else {
        m_height = 0;
    }
#ifdef NOAH_HOST_PORT
    m_pageHeight = m_view->visibleHeight();
#else
    m_pageHeight = 175;
#endif
    m_pages = m_height / m_pageHeight;
    if (m_height % m_pageHeight != 0)
        m_pages++;
    m_pos = 0;
    m_page = 0;
    m_scroll->setMaxValue(m_pages);
    m_scroll->setMinValue(0);
    m_lineStep = m_scroll->lineStep();
    m_number->setText(YCC_GBK("第" + QString::number(m_page + 1) + "页 共" + QString::number(m_pages) + "页"));
    showTau();
}

/* The name as a link, the key in it red */
QString YccSearchShowMain::createTitle(QString name, int id, QString key)
{
    QString title = name;
    title = title.replace(QRegExp(key), QString("<font color=\"#FF0000\">%1</font>").arg(key));
    title = QString("<font color=\"#0000FF\">%1</font></a>").arg(title);
    title = QString("<a href= %1_%2 \">").arg(id).arg(name) + title;
    return title;
}

/* The first 76 bytes of the text, the key in it red */
QString YccSearchShowMain::createData(char *text, QString key)
{
    QString data;
    char buf[256];
    int n = 0;
    int i = 0;
    memset(buf, 0, sizeof(buf));
    while (text[i] != 0) {
        if (text[i] & 0x80) {
            buf[n++] = text[i++];
#ifndef __mips__
            if (text[i] == 0)               // half a character at the end
                break;
#endif
        }
        buf[n++] = text[i++];
        if (i >= 76)
            break;
    }
    data = QString(buf);
    data = data.replace(QRegExp(key), QString("<font color=\"#FF0000\">%1</font>").arg(key));
    data += "...</br>";
    return data;
}

void YccSearchShowMain::clickList(const QString &href)
{
    QString id, name;
    bool ok = FALSE;
    int i = href.find('_');
    int len = href.length();
    id = href.left(i);
    name = href.right(len - i - 1);
    YccFileBrowse dlg(id.toInt(&ok), this, name, FALSE, 1, FALSE);
    dlg.setName("zsdShowMain");
    dlg.exec(FALSE);
}

void YccSearchShowMain::clickStep(int value)
{
    m_pos = value;
    if (m_pos == m_height - m_pageHeight - m_lineStep)
        m_page = m_pages - 1;
    else
        m_page = m_pos / m_pageHeight;
    m_number->setText(YCC_GBK("第" + QString::number(m_page + 1) + "页 共" + QString::number(m_pages) + "页"));
    showTau();
}

void YccSearchShowMain::lastButClk()
{
    if (m_pos > m_pageHeight) {
        if (m_pos % m_pageHeight == 0)
            m_pos -= m_pageHeight;
        else if (m_pos + m_pageHeight + m_lineStep == m_height)
            m_pos -= m_pos % m_pageHeight;
        else
            m_pos = m_pos - m_pos % m_pageHeight - m_pageHeight;
    } else {
        m_pos = 0;
    }
    m_scroll->setValue(m_pos);
}

void YccSearchShowMain::nextButClk()
{
    if (m_pos < m_height - m_pageHeight)
        m_pos += m_pageHeight;
    m_scroll->setValue(m_pos);
}

void YccSearchShowMain::showTau()
{
    if (m_page == 0)
        m_last->setEnabled(FALSE);
    else
        m_last->setEnabled(TRUE);
    if (m_page == m_pages - 1)
        m_next->setEnabled(FALSE);
    else
        m_next->setEnabled(TRUE);
}
