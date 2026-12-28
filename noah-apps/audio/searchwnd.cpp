#include "searchwnd.h"

#include <iostream>
#include <qcopchannel_qws.h>
#include <qimage.h>
#include <qpainter.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "button3state.h"
#include "hintwnd.h"
#include "searchresult.h"
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds

searchWnd::searchWnd(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f), edit(this), okButton(tr("OK"), this), cancelButton(tr("Cancel"), this)
{
    QPixmap bg;
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    edit.setGeometry(15, 40, 223, 28);
    okButton.setGeometry(200, 70, 50, 26);
    cancelButton.setGeometry(255, 70, 50, 26);
    connect(&okButton, SIGNAL(clicked()), this, SLOT(searchFile()));
    connect(&cancelButton, SIGNAL(clicked()), this, SLOT(close()));
    NOAH_VIEW_SCALED(this)
    setCaption(tr("search"));
    bg.convertFromImage(QImage(QString(PICTURES) + "digital/search.png"));
    setBackgroundPixmap(bg);
    setFixedSize(bg.width(), bg.height());
}

searchWnd::~searchWnd()
{
    std::cout << "=======searchWnd::~searchWnd()=============" << std::endl;
}

void searchWnd::searchFile()
{
    QPainter p(this);
    QPen pen;
    pen.setColor(white);
    p.setPen(pen);
    p.drawImage(50, 74, QImage(QString(PICTURES) + "digital/hint_bg.png"));
    p.drawText(70, 100, tr("searching, please wait!"));
#ifdef NOAH_HOST_PORT           // it does not delete itself, see there
    static searchResult *last;
    delete last;
    last = 0;
#endif
    searchResult *result = new searchResult(0, 0, 0);
    if (result->searchFile("/mnt/UsrDisk/", QTextCodec::codecForName("gbk")->fromUnicode(edit.text()))) {
        QCopChannel::send("QPE/IME", "hideInputMethod()");
#ifdef NOAH_HOST_PORT
        last = result;
#endif
        result->showMaximized();
        hide();
    } else {
        hintWnd hint(1000, this, 0, true, 0, true);
        hint.setGeometry(50, 100, 200, 100);
        hint.setCaption(tr("hint"));
        hint.setText(10, 10, tr("empty!"));
        hint.exec(false);
        delete result;
    }
}

void searchWnd::paintEvent(QPaintEvent *e)
{
    QWidget::paintEvent(e);
    QPainter p(this);
    p.drawText(40, 25, tr("please input key word:"));
}

void searchWnd::closeEvent(QCloseEvent *e)
{
    qApp->mainWidget()->show();
    e->accept();
}

void searchWnd::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        close();
        return;
    case Key_Enter:
        searchFile();
        break;
    }
    QWidget::keyReleaseEvent(e);
}

bool searchWnd::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate)
        edit.setFocus();
    return QWidget::event(e);
}
