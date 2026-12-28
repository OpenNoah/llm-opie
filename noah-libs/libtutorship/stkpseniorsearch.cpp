// ST_KPSeniorSearch: looks for a word in the knowledge points (libtutorship.so).
#include <iostream>

#include "stkpseniorsearch.h"

#include <qapplication.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qtextcodec.h>

#include <qpeapplication.h>

#include "tutorship.h"

ST_KPSeniorSearch::ST_KPSeniorSearch(QString k, std::vector<tagKp *> *l, std::vector<tagKp *> *r, QWidget *parent, const char *name)
    : QDialog(parent, name, true, WStyle_Customize), kps(l), result(r)
{
    keyword = k;
    if (result)
        result->clear();
    inName.clear();
    inText.clear();
    code = 0;
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    QVBoxLayout *layout = new QVBoxLayout(this);
    label = new QLabel(this);
    label->setAlignment(AlignCenter);
    layout->addWidget(label);
    resize(192, 56);
    setGeometry((QApplication::desktop()->width() - width()) / 2, (QApplication::desktop()->height() - height()) / 2,
                width(), height());
#ifdef NOAH_HOST_RESIZE
    qvCentre(this);
#endif
    QPixmap back(nk2_qembed_findData("POPUP_BG.png"));
    if (!back.isNull()) {
        setBackgroundPixmap(back);
        label->setBackgroundOrigin(ParentOrigin);
        label->setBackgroundPixmap(back);
    }
    closeTimer = 0;
    label->setText(QTextCodec::codecForName("GBK")->toUnicode("正在搜索，请稍候..."));
    QPalette p(label->palette());
    p.setColor(QColorGroup::Foreground, white);
    label->setPalette(p);
    searchTimer = startTimer(0);
}

ST_KPSeniorSearch::~ST_KPSeniorSearch()
{
}

int ST_KPSeniorSearch::KPSeniorSearch(QString k, std::vector<tagKp *> *l, std::vector<tagKp *> *r, QWidget *parent)
{
    ST_KPSeniorSearch w(k, l, r, parent, "seniorsearch");
    w.show();
    w.exec();
    return w.code;
}

void ST_KPSeniorSearch::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == searchTimer) {
        killTimers();
        procSeniorSearch();
        accept();
    } else if (e->timerId() == closeTimer) {
        killTimers();
        accept();
    }
    QObject::timerEvent(e);
}

// First the points with this name, then those with the word in the name, then those with it in the text
void ST_KPSeniorSearch::procSeniorSearch()
{
    for (uint i = 0; i < kps->size(); i++) {
        tagKp *kp = kps->at(i);
        // a point that only has points below it is left out
        if (i != kps->size() - 1) {
            if (!kp->parent) {
                if (kps->at(i + 1)->parent)
                    continue;
            }
        }
        if (kp->name.compare(keyword) == 0) {
            result->push_back(kp);
            continue;
        }
        if (kp->name.find(keyword, 0, false) != -1) {
            inName.push_back(kp);
            continue;
        }
        for (int pos = kp->desc.find(keyword, 0, false); pos >= 0; pos = kp->desc.find(keyword, pos + 1, false)) {
            // not inside a tag
            int open = kp->desc.findRev('<', pos, false);
            if (open >= 0) {
                int close = kp->desc.findRev('>', pos, false);
                if (close < 0 || close <= open)
                    continue;
            }
            inText.push_back(kp);
            break;
        }
    }
    for (uint i = 0; i < inName.size(); i++)
        result->push_back(inName.at(i));
    for (uint i = 0; i < inText.size(); i++)
        result->push_back(inText.at(i));
}
