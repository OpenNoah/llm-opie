// CSTKpViewWindow: a knowledge point (libtutorship.so).
#include <iostream>

#include "cstkpviewwindow.h"

#include <stdio.h>
#include <string.h>

#include <qaccel.h>
#include <qapplication.h>
#include <qlayout.h>
#include <qtextcodec.h>

#include <qpeapplication.h>

#include "../../noah-apps/nk2public/src/tqcrypt.h"
#include "../libprecise/readzip.h"
#include "cstmsgwindow.h"
#include "cstpractisesetwindow.h"
#include "cstshowfilewindow.h"
#include "ctextedit.h"
#include "stsampleviewwnd.h"
#include "stwaitdialog.h"
#include "tutorship.h"

static const char INDEX_FILE[] = "topic.math/sort_id.index";
static const char DATA_FILE[] = "topic.math/data";

extern QString KEYWORD_STRING;

#define TITLE_FIRST ((WindowDecorationInterface::Button)4)

enum { TitlePractise, TitleStudy, TitleSample, TitleBackground, TitleButtons };

// What the buttons in the title are at the moment, and how many. RE: vendor: for all windows of this kind together
static int titleMap[TitleButtons] = { TitlePractise, TitleStudy, TitleSample, TitleBackground };
static const QString titleTips[TitleButtons] = { "练习", "学习", "典型例题", "背景知识" };
static const QString titlePictures[TitleButtons] = { "PRACTISE", "STUDY", "SAMPLE", "BACKGROUND" };
static const int titleWidths[TitleButtons] = { 40, 40, 63, 63 };
static int titleCount;

typedef void (CSTKpViewWindow::*TitleSlot)();
static const TitleSlot titleSlots[TitleButtons] = {
    &CSTKpViewWindow::slot_practise, &CSTKpViewWindow::slot_study, &CSTKpViewWindow::slot_sample, &CSTKpViewWindow::slot_background
};

// The examples are given as a list of numbers; sort_id.index has the places of the questions sorted by their numbers
void CSTKpViewWindow::slot_sample()
{
    QString ids = kp->sample;
    qDebug(ids.latin1());
    STWaitDialog *wait = new STWaitDialog(QObject::tr("组织数据，请稍候"), this, "WaitDlg");
    wait->start();
    qApp->processEvents();
    QList<CRubricIndex> list;
    list.setAutoDelete(true);
    if (!st_gs_loadZip(zip.latin1())) {
        wait->stop();
        delete wait;
        CSTMsgWindow w(QObject::tr("加载试题包文件失败"), 2000);
        w.exec();
        return;
    }
    int indexOffset = 0, indexSize = 0, dataOffset = 0, dataSize = 0;
    if (st_gs_zipFileList->search_file(INDEX_FILE, &indexOffset, &indexSize) != 0) {
        wait->stop();
        delete wait;
        CSTMsgWindow w(QObject::tr("试题包未包含sort_id.index文件"), 2000);
        w.exec();
        return;
    }
    if (st_gs_zipFileList->search_file(DATA_FILE, &dataOffset, &dataSize) != 0) {
        wait->stop();
        delete wait;
        CSTMsgWindow w(QObject::tr("试题包未包含data文件"), 2000);
        w.exec();
        return;
    }
    FILE *f = fopen(zip.latin1(), "rb");
    if (f) {
        fseek(f, indexOffset, SEEK_SET);
        int n;
        fread(&n, 4, 1, f);
        int *offsets = new int[n];
        int *sizes = new int[n];
        for (int i = 0; i < n; i++) {
            fread(&offsets[i], 4, 1, f);
            fread(&sizes[i], 4, 1, f);
        }
        QString id;
        int i = -1;
        do {
            id = QString::null;
            for (i++; i < ids.length() && ids.at(i) >= '0' && ids.at(i) <= '9'; i++) {
                QChar c = ids.at(i);
                id += c;
            }
            if (id != QString::null && id != "") {
                int low = 0;
                int high = n - 1;
                while (low <= high) {
                    int mid = (low + high) / 2;
                    fseek(f, offsets[mid] + dataOffset, SEEK_SET);
                    char *buf = new char[sizes[mid] + 1];
                    memset(buf, 0, sizes[mid] + 1);
                    fread(buf, 1, sizes[mid], f);
                    decrypt_one_tq((unsigned char *)buf, offsets[mid], sizes[mid]);
                    QString text = QTextCodec::codecForName("GBK")->toUnicode(buf, sizes[mid]);
                    int start = text.find('"', text.find("qid"));
                    int end = text.find('"', start + 1);
                    QString s = text.mid(start + 1, end - start - 1);
                    if (id == s) {
                        qDebug((id + " >> OK").latin1());
                        list.append(new CRubricIndex(zip, offsets[mid] + dataOffset, sizes[mid]));
                        break;          // RE: vendor: buf is not freed
                    } else if (id < s)
                        high = mid - 1;
                    else
                        low = mid + 1;
                    delete[] buf;
                }
            }
        } while (i < ids.length());
        delete[] offsets;
        delete[] sizes;
        fclose(f);
    } else {
        wait->stop();
        delete wait;
        CSTMsgWindow w(QObject::tr("打开试题包文件失败"), 2000);
        w.exec();
        return;
    }
    wait->stop();
    delete wait;
    if (list.count()) {
        STSampleViewWnd w(&list, this, "libtutorship_sampleviewwnd");
        w.showMaximized();
        w.exec();
    } else {
        CSTMsgWindow w(QObject::tr("未找到典型例题"), 2000);
        w.exec();
        return;
    }
}

CSTKpViewWindow::CSTKpViewWindow(QString &z, tagKp *k, QWidget *parent, const char *name, QString w)
    : STQDialog(parent, name), zip(z), keyword(w)
{
    qDebug("class CSTKpViewWindow: CSTKpViewWindow() In");
    clearWFlags(WStyle_Minimize);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    kp = k;
    initUI();
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Escape), this, SLOT(close()));
    qDebug("class CSTKpViewWindow: CSTKpViewWindow() Out");
}

void CSTKpViewWindow::initUI()
{
    qDebug("class CSTKpViewWindow: initUI() In");
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    view = new CTextEdit(this);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(view);
    QFont f(view->font());
    f.setPointSize(gs_nFontSize);
    view->setFont(f);
    view->setTextFormat(RichText);
    QString text = st_converRichText(kp->desc, zip);
    printf("class CSTKpViewWindow: initUI() In strTmp\n");
    if (keyword != QString::null && keyword != "") {
        int pos = text.find(keyword, 0, false);
        while (pos >= 0) {
            int open = text.findRev('<', pos, false);
            int close;
            if (open < 0 || ((close = text.findRev('>', pos, false)) >= 0 && open < close)) {
                QString s = KEYWORD_STRING.arg(keyword);
                text.replace(pos, keyword.length(), s);
                pos = text.find(keyword, pos + s.length() + 1, false);
            } else
                pos = text.find(keyword, pos + 1, false);
        }
    }
    view->setText(text);
    view->setFocus();
    initTitle();
    qDebug("class CSTKpViewWindow: initUI() Out");
}

// Exercises are always there, the other buttons only if the point has something for them
void CSTKpViewWindow::initTitle()
{
    titleCount = 1;
    titleMap[0] = TitlePractise;
    if (kp->film == QString::null || kp->film == "" || !st_gs_loadZip(zip.latin1()))
        study = false;
    else {
        int offset = 0, size = 0;
        QString file = kp->film.stripWhiteSpace();
        if (file.at(0) == '/')
            file = file.right(file.length() - 1);
        if (st_gs_zipFileList->search_file(file.latin1(), &offset, &size) != 0)
            study = false;
        else {
            study = true;
            titleCount++;
            titleMap[titleCount - 1] = TitleStudy;
        }
    }
    if (!(kp->sample == QString::null || kp->sample == "")) {
        titleCount++;
        titleMap[titleCount - 1] = TitleSample;
    }
    // RE: vendor: the background of the point above, never its own
    if (kp->parent && !(kp->parent->background == QString::null || kp->parent->background == "")) {
        titleCount++;
        titleMap[titleCount - 1] = TitleBackground;
    }
    SetCustomButtons(titleCount);
}

void CSTKpViewWindow::slot_study()
{
    qDebug("class CSTKpViewWindow: slot_study() In");
    if (st_gs_loadZip(zip.latin1()) && st_g_QuoterType == 0) {
        int r = CRegister::package_register(st_gs_zipFileList, true, false, this);
        if (r != 0 && r != 4)
            return;
    }
    if (kp->film == QString::null || kp->film == "") {
        CSTMsgWindow w(tr("对不起，无相关学习课件"), 2000);
        w.exec();
    } else
        st_openFileInZip(zip, kp->film, kp->name, this);
    qDebug("class CSTKpViewWindow: slot_study() Out");
}

void CSTKpViewWindow::slot_practise()
{
    qDebug("class CSTKpViewWindow: slot_practise() In");
    if (st_gs_loadZip(zip.latin1()) && st_g_QuoterType == 0) {
        int r = CRegister::package_register(st_gs_zipFileList, true, false, this);
        if (r != 0 && r != 4)
            return;
    }
    CSTPractiseSetWindow w(zip, kp->name, this, "libtutorship_practisesetwindow");
    w.show();
    w.exec(false);
    qDebug("class CSTKpViewWindow: slot_practise() Out");
}

void CSTKpViewWindow::slot_background()
{
    if (kp->parent) {
        QString text = st_converRichText(kp->parent->background, zip);
        CSTShowFileWindow w(text, QTextCodec::codecForName("GBK")->toUnicode("背景知识"), this, "libtutorship_stshowfilewindow");
        w.showMaximized();
        w.exec();
    }
}

QImage CSTKpViewWindow::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    if (b >= 4 && b < 4 + TitleButtons) {
        if ((state & 1) && (state & 2))
            return QImage(nk2_qembed_findData((titlePictures[titleMap[b - 4]] + "_CLK.png").latin1()));
        else
            return QImage(nk2_qembed_findData((titlePictures[titleMap[b - 4]] + "_NOR.png").latin1()));
    }
    return NMTitleButtonsInterface::GetButtonImage(b, state);
}

QString CSTKpViewWindow::GetButtonTip(WindowDecorationInterface::Button b)
{
    if (b >= 4 && b < 4 + TitleButtons)
        return tr(titleTips[titleMap[b - 4]].latin1());
    return NMTitleButtonsInterface::GetButtonTip(b);
}

void CSTKpViewWindow::ButtonClicked(WindowDecorationInterface::Button b)
{
    if (b >= 4 && b < 4 + TitleButtons)
        (this->*titleSlots[titleMap[b - 4]])();
    else
        NMTitleButtonsInterface::ButtonClicked(b);
}

int CSTKpViewWindow::GetButtonWidth(WindowDecorationInterface::Button b)
{
    if (b >= 4 && b < 4 + TitleButtons)
        return titleWidths[titleMap[b - 4]];
    return NMTitleButtonsInterface::GetButtonWidth(b);
}

int CSTKpViewWindow::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    return NMTitleButtonsInterface::GetButtonIntervalWidth(b);
}
