// ST_KPSearchResult: the knowledge points with a word in them, ten on a page (libtutorship.so).
#include <iostream>

#include "stkpsearchresult.h"

#include <qaccel.h>
#include <qapplication.h>
#include <qhbox.h>
#include <qiconset.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qregexp.h>
#include <qtextcodec.h>

#include <qpeapplication.h>

#include "cstkpviewwindow.h"
#include "stqskinbutton.h"
#include "tutorship.h"
#include "wstextbrowser.h"

#define POINTS_ON_PAGE 10
#define TEXT_SHOWN     45           // so many letters of the text of a point

static QString pageString = QTextCodec::codecForName("GBK")->toUnicode("第%1页 共%2页");
static QString countString = QTextCodec::codecForName("GBK")->toUnicode("共找到%1条信息");
static QString linkString = "<font size=\"5\" color=\"#0000FF\"><a href=\"%1\">%1</a></font>";
QString KEYWORD_STRING = "<font color=\"#FF0000\">%1</font>";

void ST_KPSearchResult::timerEvent(QTimerEvent *)
{
    killTimers();
    loadPageByIndex();
}

void ST_KPSearchResult::procNextPage()
{
    if (page < pages) {
        page++;
        loadPageByIndex();
    }
}

void ST_KPSearchResult::procPriorPage()
{
    if (page > 1) {
        page--;
        loadPageByIndex();
    }
}

void ST_KPSearchResult::loadPageByIndex()
{
    if (pages > 0) {
        if (page <= 0)
            page = 1;
        else if (page > pages)
            page = pages;
        btnPrior->setEnabled(page > 1);
        btnNext->setEnabled(page < pages);
        label->setText(pageString.arg(page).arg(pages));
        organiseData();
    } else {
        btnPrior->setEnabled(false);
        btnNext->setEnabled(false);
        label->setText(pageString.arg(0).arg(0));
    }
    btnPrior->update();
    btnNext->update();
}

void ST_KPSearchResult::organiseData()
{
    if (result) {
        QString s;
        for (int i = (page - 1) * POINTS_ON_PAGE; i < page * POINTS_ON_PAGE; i++) {
            if (i >= result->size())
                break;
            QString t = kp_format(result->at(i), i, keyword);
            s += t;
        }
        view->setText(s);
    } else
        view->setText("");
}

// The line for a point: its name as a link with its number, and the beginning of its text without the tags
QString kp_format(tagKp *kp, int number, QString keyword)
{
    QString s = QString::null;
    if (kp) {
        QString name = kp->name;
        name.replace(QRegExp(keyword), KEYWORD_STRING.arg(keyword));
        s += linkString.arg(number).arg(name);
        s += " <br/>";
        QString text = QString::null;
        int i, depth = 0;
        for (i = 0; text.length() < TEXT_SHOWN && i < kp->desc.length(); i++) {
            if (kp->desc.at(i) == '<')
                depth++;
            else if (kp->desc.at(i) == '>')
                depth--;
            else if (depth == 0) {
                QChar c = kp->desc.at(i);
                text += c;
            }
        }
        text.replace(QRegExp(keyword), KEYWORD_STRING.arg(keyword));
        s += text;
        s += "...<br/>";
    }
    return s;
}

void ST_KPSearchResult::showWindow(QString k, QString z, std::vector<tagKp *> *r, QWidget *parent)
{
    ST_KPSearchResult w(k, z, r, parent, "libtutorship_searchresult");
    w.showMaximized();
    w.setActiveWindow();
    w.exec();
}

void ST_KPSearchResult::procLinkClicked(const QString &link)
{
    qDebug(link.latin1());
    bool ok;
    int i = link.toInt(&ok);
    if (!ok)
        return;
    if (!result)
        return;
    if (i < 0)
        return;
    if (i >= result->size())
        return;
    CSTKpViewWindow w(zip, result->at(i), this, "libtutorship_kpviewwindow", keyword);
    w.showMaximized();
    w.exec();
}

ST_KPSearchResult::ST_KPSearchResult(QString k, QString z, std::vector<tagKp *> *r, QWidget *parent, const char *name)
    : STQDialog(parent, name), keyword(k), zip(z)
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
#ifndef NOAH_HOST_RESIZE
    setFixedSize(320, 214);
#endif
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    zip = z;
    result = r;
    QVBoxLayout *layout = new QVBoxLayout(this);
    view = new WSTextBrowser(this);
    view->setTextFormat(RichText);
    view->resetHighlightedText();
    view->setHScrollBarMode(QScrollView::AlwaysOff);
    connect(view, SIGNAL(linkClicked(const QString &)), this, SLOT(procLinkClicked(const QString &)));
    layout->addWidget(view);
    bar = new QHBox(this);
    bar->setBackgroundPixmap(QPixmap(nk2_qembed_findData("buttonbar.png")));
    bar->setFixedHeight(26);
    layout->addWidget(bar);
    label = new QLabel(bar);
    label->setFixedSize(120, 26);
    label->setBackgroundOrigin(ParentOrigin);
    label->setBackgroundPixmap(QPixmap(nk2_qembed_findData("buttonbar.png")));
    btnPrior = new STQSkinButton(QTextCodec::codecForName("GBK")->toUnicode("[上一页]"), bar, QIconSet());
    btnPrior->setFixedSize(80, 24);
    connect(btnPrior, SIGNAL(clicked()), this, SLOT(procPriorPage()));
    btnNext = new STQSkinButton(QTextCodec::codecForName("GBK")->toUnicode("[下一页]"), bar, QIconSet());
    btnNext->setFixedSize(80, 24);
    connect(btnNext, SIGNAL(clicked()), this, SLOT(procNextPage()));
    btnPrior->setEnabled(false);
    btnNext->setEnabled(false);
    label->setText(pageString.arg(0).arg(0));
    QWidget::setCaption(countString.arg(0));
    if (result) {
        page = 1;
        pages = result->size() / POINTS_ON_PAGE + (result->size() % POINTS_ON_PAGE ? 1 : 0);
        QWidget::setCaption(countString.arg((uint)result->size()));
    } else {
        page = 0;
        pages = 0;
        QWidget::setCaption(countString.arg(0));
    }
    startTimer(0);
    QAccel *a = new QAccel(this);
    a->connectItem(a->insertItem(Key_Escape), this, SLOT(close()));
    QAccel *b = new QAccel(this);
    b->connectItem(b->insertItem(Key_PageDown), this, SLOT(procNextPage()));
    QAccel *c = new QAccel(this);
    c->connectItem(c->insertItem(Key_PageUp), this, SLOT(procPriorPage()));
}
