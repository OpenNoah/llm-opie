#include "vlesson.h"
#include <qheader.h>
#include <qimage.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vinformleader.h"
#include "vpackageparse.h"
#include "vplayer.h"
#include "vteacherintro.h"
#include <qinputdialog.h>                // not needed
#ifdef NOAH_HOST_PORT
#include <qpe/noahpage.h>
#include <qpe/noahresize.h>
extern bool noah_qws_rootless();        // libqte
#endif

VLesson::VLesson(const char *file, QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f)
{
    clearWFlags(WStyle_Minimize);
    setName("AVT_VLesson");
    setCaption(tr("视频讲堂"));
    fileName = 0;
    fileType = 0;
    fileName = new char[strlen(file) + 1];
    fileName[0] = 0;
    strcpy(fileName, file);
    fileName[strlen(file)] = 0;
    list.setAutoDelete(true);
    list.clear();
    creatUI();
#ifdef NOAH_HOST_RESIZE
    if (isTopLevel()) {
        noahOwnLayout(this);
        setMinimumSize(320, 160);
    }
#endif
}

VLesson::~VLesson()
{
    if (picLabel)
        picLabel->removeEventFilter(this);
    if (playRect) {
        delete playRect;
        playRect = 0;
    }
    if (picLabel) {
        delete picLabel;
        picLabel = 0;
    }
    if (playList) {
        delete playList;
        playList = 0;
    }
    if (leaderBtn) {
        delete leaderBtn;
        leaderBtn = 0;
    }
    if (teacherBtn) {
        delete teacherBtn;
        teacherBtn = 0;
    }
    if (hbox1) {
        delete hbox1;
        hbox1 = 0;
    }
    if (hbox2) {
        delete hbox2;
        hbox2 = 0;
    }
    if (vbox) {
        delete vbox;
        vbox = 0;
    }
    if (fileName) {
#ifdef __mips__
        delete fileName;
#else
        delete[] fileName;                      // Vendor bug: delete
#endif
        fileName = 0;
    }
    list.clear();
}

void VLesson::creatUI()
{
    playRect = 0;
    picLabel = 0;
    playList = 0;
    leaderBtn = 0;
    teacherBtn = 0;
    hbox1 = 0;
    hbox2 = 0;
    vbox = 0;
    picLabel = new QLabel(this, "vpic", WStyle_Customize | WStyle_Tool);
    picLabel->installEventFilter(this);
    picLabel->setFixedSize(240, 164);
    picLabel->setScaledContents(true);
    playList = new VPlayList(this);
    playList->setFixedSize(80, 164);
    playList->header()->hide();
    playList->setAllColumnsShowFocus(true);
    playList->setVScrollBarMode(QScrollView::Auto);
    playList->setHScrollBarMode(QScrollView::Auto);
    leaderBtn = new QPushButton(this);
    leaderBtn->setText(tr("知识导读"));
    teacherBtn = new QPushButton(this);
    teacherBtn->setText(tr("教师简介"));
    hbox1 = new QHBoxLayout(0, 0, 0);
    hbox2 = new QHBoxLayout(0, 0, 60);
    vbox = new QVBoxLayout(this, 0, 0);
    setUIContent();
    hbox1->addWidget(picLabel);
    hbox1->addWidget(playList);
    hbox2->setAlignment(Qt::AlignHCenter);
    hbox2->addWidget(leaderBtn);
    hbox2->addWidget(teacherBtn);
    vbox->setAlignment(Qt::AlignTop);
    vbox->addLayout(hbox1);
    vbox->addLayout(hbox2);
    connect(this, SIGNAL(play()), this, SLOT(playCurVido()));
    connect(playList, SIGNAL(play()), this, SLOT(playCurVido()));
    connect(leaderBtn, SIGNAL(clicked()), this, SLOT(toShowLeader()));
    connect(teacherBtn, SIGNAL(clicked()), this, SLOT(toShowTeacher()));
    playList->setFocus();
}

void VLesson::setUIContent()
{
    printf("suxc: fn= '%s'\n", fileName);
    VPackageParse parse(fileName);
    if (!parse.isVFile()) {
        printf("==suxc===error: isVFile()==false\n");
        return;
    }
    fileType = parse.GetVFileType();
    T_CONTENTITEM item;
    item = parse.getVTimeTagStruct();
    getPlayList(item.data);
    playList->set_list(list);
    playList->setFocus();
    playList->setCurrentItem(playList->firstChild());
    playList->setSelected(playList->firstChild(), true);
    item = parse.getVPicStruct();
#ifdef NOAH_HOST_RESIZE
    picture = QImage(item.data);
    if (!hasList)
        playList->hide();
    else
        playList->show();
    showPicture();
}

void VLesson::resizeEvent(QResizeEvent *)
{
    if (playList)
        showPicture();
}

// The picture and the list in the vendor's proportions; below them the buttons
void VLesson::showPicture()
{
    if (picture.isNull())
        return;
    QPixmap pixmap;
    const int base = isTopLevel() ? 214 : 193;
    const int high = height() < 100 ? 164 : 164 * height() / base, wide = width() < 200 ? 320 : width();
    playList->setFixedSize(wide / 4, high);
    picLabel->setFixedSize(hasList ? wide - wide / 4 : wide, high);
    pixmap.convertFromImage(picture.smoothScale(picLabel->width(), high));
#else
    QPixmap pixmap(item.data);
#endif
#ifndef NOAH_HOST_RESIZE
    if (!hasList) {
        playList->hide();
        picLabel->setFixedWidth(320);
        pixmap = pixmap.convertToImage().smoothScale(320, 164);
    } else {
        playList->show();
        picLabel->setFixedWidth(240);
        pixmap = pixmap.convertToImage().smoothScale(240, 164);
    }
#endif
    int w = pixmap.width();
    int h = pixmap.height();
#ifndef __mips__
    delete playRect;
#endif
    playRect = new QRect((w - 40) / 2, (h - 40) / 2, 40, 40);
    QPainter p(&pixmap);
    QPixmap icon(QString(getenv("OPIEDIR")) + "/pics/np1000.bak/AVTeach/vplayicon.png");
    p.drawPixmap(playRect->x(), playRect->y(), icon);
    p.end();
    picLabel->setPixmap(pixmap);
}

/* "[00:00:00][00:10:00]name\r\n" for each part, 100 parts at most. Without text the whole film is one part. */
void VLesson::getPlayList(const QArray<char> &data)
{
    list.setAutoDelete(true);
    list.clear();
    int iLen = data.size();
    QString str;
    if (iLen == 0) {
        hasList = false;
        T_LISTCON *item = new T_LISTCON;
        item->timeStart = "[00:00:00]";
        item->timeEnd = "[10:00:00]";
        item->name = fileName;
        list.resize(1);
        list.insert(0, item);
        return;
    }
    hasList = true;
    int pos = 0;
    int n = 0;
    while (pos < iLen) {
        T_LISTCON *item = new T_LISTCON;
        int iP0 = data.find('[', pos);
        if (iP0 < 0) {
            printf("(suxc)error: not found '['\n");
            return;
        }
        int iP1 = data.find(']', iP0);
        if (iP1 < 0) {
            printf("(suxc)error: not found ']'\n");
            return;
        }
        iP1++;
        if (iP1 - iP0 != 10) {
            printf("(suxc)error: time label error (10!=(iP1-iP0+1))!\n");
            return;
        }
        for (int i = iP0; i < iP1; i++)
            item->timeStart += data[i];
        iP0 = data.find('[', iP1);
        if (iP0 < 0) {
            printf("(suxc)error: not found '['\n");
            return;
        }
        iP1 = data.find(']', iP0);
        if (iP1 < 0) {
            printf("(suxc)error: not found ']'\n");
            return;
        }
        iP1++;
        if (iP1 - iP0 != 10) {
            printf("(suxc)error: time label error (10!=(iP1-iP0+1))!\n");
            return;
        }
        for (int i = iP0; i < iP1; i++)
            item->timeEnd += data[i];
        pos = data.find('\r', iP1);
        if (pos < 0)
            pos = iLen;
        for (int i = iP1; i < pos; i++)
            item->name += data[i];
        list.resize(n + 1);
        list.insert(n, item);
        n++;
        if (n == 100)
            break;
    }
}

void VLesson::playCurVido()
{
    printf("%s\n", __PRETTY_FUNCTION__);
    T_PLAY_PARAMETER param;
    param.fileName = fileName;
    param.fileType = fileType;
    param.offset = 0;
    param.list = list;
    VPlayer *player = new VPlayer(&param, this, 0, true);
    if (player->testdsp()) {
        QListViewItem *item = playList->currentItem();
        if (!item)
            item = playList->firstChild();
        QString timeStart = playList->getItemTimeStart(item);
        player->initFirstPlay(timeStart);
#ifdef NOAH_HOST_PORT
        if (!noah_qws_rootless())
#endif
        player->showMaximized();
        player->exec(false);
    }
    delete player;
    param.list.clear();
}

void VLesson::toShowLeader()
{
    printf("%s\n", __PRETTY_FUNCTION__);
    QString text;
    VPackageParse *parse = new VPackageParse(fileName);
    if (!parse || !parse->isVFile()) {
        printf("==suxc===error: isVFile()==false\n");
        if (parse)
            delete parse;
        return;
    }
    text = parse->getLeaderHtmlStr();
    VInformLeader *dlg = new VInformLeader(text, this, 0, true);
#ifdef NOAH_HOST_PORT
    noahShowPage(dlg);
#else
    dlg->showMaximized();
#endif
    dlg->exec(false);
    delete dlg;
    delete parse;
}

void VLesson::toShowTeacher()
{
    printf("%s\n", __PRETTY_FUNCTION__);
    QString text, pic;
    VPackageParse *parse = new VPackageParse(fileName);
    if (!parse || !parse->isVFile()) {
        printf("==suxc===error: isVFile()==false\n");
        if (parse)
            delete parse;
        return;
    }
    parse->outTeacherIntro(text, pic);
    VTeacherIntro *dlg = new VTeacherIntro(text, pic, this, 0, true);
#ifdef NOAH_HOST_PORT
    noahShowPage(dlg);
#else
    dlg->showMaximized();
#endif
    dlg->exec(false);
    delete dlg;
    delete parse;
}

bool VLesson::eventFilter(QObject *o, QEvent *e)
{
#ifdef NOAH_HOST_PORT           // a window opened by the press would lose its first click
    if (o == picLabel && e->type() == QEvent::MouseButtonRelease && playRect) {
#else
    if (o == picLabel && e->type() == QEvent::MouseButtonPress) {
#endif
        int ix = ((QMouseEvent *)e)->x();
        int iy = ((QMouseEvent *)e)->y();
        int iIx = playRect->x();
        int iIy = playRect->y();
        printf("ix=%d,iy=%d;iIx=%d,iIy=%d\n", ix, iy, iIx, iIy);
        printf("w=%d,h=%d\n", picLabel->width(), picLabel->height());
        if (ix >= iIx && ix <= iIx + 40 && iy >= iIy && iy <= iIy + 40) {
            emit play();
            return true;
        }
    }
    return false;
}

void VLesson::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        close();
        break;
    }
    QWidget::keyPressEvent(e);
}

void VLesson::showEvent(QShowEvent *e)
{
    playList->setFocus();
    QWidget::showEvent(e);
}
