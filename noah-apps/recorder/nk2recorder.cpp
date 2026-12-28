#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <qdir.h>
#include <qfile.h>
#include <qheader.h>
#include <qlabel.h>
#include <qlistview.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include "librecorder.h"
#include "global.h"
#include "nk2playthread.h"
#include "nk2recoderdialog.h"
#include "nk2recorder.h"
#include "nk2renfiledlg.h"
#include "nk2slider.h"
#include "nkbbutton.h"
#ifdef NOAH_HOST_PORT
#include <qobjectlist.h>
#include <qpe/noahfileops.h>
#include <qpe/noahresize.h>
#define sync()                      // the whole computer's disks
#endif

const char *fillChar = "00000000";
const char *savePath = "/mnt/UsrDisk/娱乐/数码录音/";

NK2Recorder::NK2Recorder(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    setWFlags(WStyle_ContextHelp);
    setCaption(tr("数码录音"));
    SetCustomButtons(2);
    pathOK = checkAndSetCurrPath();
    initUI();
    QTimer::singleShot(200, this, SLOT(addFileToListAndPlay()));
#ifdef NOAH_HOST_RESIZE
    noahOwnLayout(this);
#else
    setFixedSize(320, 214);
#endif
    setSizePolicy(QSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed));
    showMaximized();
}

void NK2Recorder::initUI()
{
    initParam();
    list = new QListView(this, "filelist");
    list->setGeometry(0, 0, 320, 145);
    list->setFrameStyle(0);
    list->setShowSortIndicator(true);
    header = list->header();
    header->setMovingEnabled(false);
    header->setResizeEnabled(false);
    list->addColumn(tr(""), 16);
    list->addColumn(tr("文件名"), 144);
    list->addColumn(tr("大小"), 60);
    list->addColumn(tr("创建时间"), 82);
    list->addColumn(tr(""), 0);
    list->setAllColumnsShowFocus(true);
    list->setVScrollBarMode(QScrollView::AlwaysOn);
    list->setHScrollBarMode(QScrollView::AlwaysOff);
    list->setFont(QFont("times", 12));
    list->setSorting(1, true);
    connect(list, SIGNAL(pressed( QListViewItem * )), this, SLOT(play( QListViewItem * )));
    connect(header, SIGNAL(clicked(int )), this, SLOT(sortColumn(int )));
    initList();

    panel = new QWidget(this);
    panel->setGeometry(0, 145, 320, 70);
    QPixmap back(g_Opie_Pic_Path + "recoderback.png");
    panel->setBackgroundPixmap(back);

    allTimeText = timeToString(QTime(0, 0, 0));
    curTimeText = timeToString(QTime(0, 0, 0));
    QString text = curTimeText;
    curTimeLabel = new QLabel(text, panel);
    curTimeLabel->setFont(QFont("times", 12));
    curTimeLabel->setGeometry(180, 27, 60, 10);
    curTimeLabel->setAlignment(AlignCenter);
    curTimeLabel->setBackgroundOrigin(ParentOrigin);
    curTimeLabel->setBackgroundPixmap(back);
    QPalette pal(curTimeLabel->palette());
    QColor color(Qt::white);
    pal.setColor(QColorGroup::Foreground, color);
    curTimeLabel->setPalette(pal);

    text = allTimeText;
    allTimeLabel = new QLabel(text, panel);
    allTimeLabel->setFont(QFont("times", 12));
    allTimeLabel->setGeometry(240, 27, 60, 10);
    allTimeLabel->setAlignment(AlignCenter);
    allTimeLabel->setBackgroundOrigin(ParentOrigin);
    allTimeLabel->setBackgroundPixmap(back);
    allTimeLabel->setPalette(pal);

    QPixmap sliderBack(g_Opie_Pic_Path + "slider_bk.png");
    QPixmap sliderBar(g_Opie_Pic_Path + "sliderbar.png");
    QPixmap slider(g_Opie_Pic_Path + "slider.png");
    QPixmap sliderClk(g_Opie_Pic_Path + "slider.png");
    QPixmap sliderGry(g_Opie_Pic_Path + "slider.png");
    playSlider = new NK2Slider(sliderBack, sliderBar, slider, sliderClk, sliderGry, panel);
    playSlider->setGeometry(4, 5, 312, 16);
    playSlider->setBackgroundOrigin(ParentOrigin);
    playSlider->setBackgroundPixmap(back);
    playSlider->setValue(0);
    playSlider->setDisable(true);

    QPixmap volBack(g_Opie_Pic_Path + "VOLBAR_BK.png");
    QPixmap volBar(g_Opie_Pic_Path + "VOLBAR.png");
    QPixmap vol(g_Opie_Pic_Path + "VOLSLIDER.png");
    QPixmap volClk(g_Opie_Pic_Path + "VOLSLIDER.png");
    QPixmap volGry(g_Opie_Pic_Path + "VOLSLIDER.png");
    volSlider = new NK2Slider(volBack, volBar, vol, volClk, volGry, panel);
    volSlider->setGeometry(165, 40, 150, 21);
    volSlider->setBackgroundOrigin(ParentOrigin);
    volSlider->setBackgroundPixmap(back);
    volSlider->setMinValue(0);
    volSlider->setMaxValue(100);
    curVoice = getVol();
    volSlider->setValue(curVoice);
    connect(volSlider, SIGNAL(valueChanged(int)), this, SLOT(setVol(int)));

    QPixmap record(g_Opie_Pic_Path + "RECORD.png");
    QPixmap recordClk(g_Opie_Pic_Path + "RECORD_CLK.png");
    QPixmap recordGry(g_Opie_Pic_Path + "RECORD_GRY.png");
    recordBtn = new NKBButton(record, recordClk, recordGry, "", panel);
    recordBtn->setGeometry(120, 27, 39, 39);
    recordBtn->setBackgroundOrigin(ParentOrigin);
    recordBtn->setBackgroundPixmap(back);
    connect(recordBtn, SIGNAL(clicked()), this, SLOT(btnRecord()));

    QPixmap playPix(g_Opie_Pic_Path + "PLAY.png");
    QPixmap playClk(g_Opie_Pic_Path + "PLAY_CLK.png");
    QPixmap playGry(g_Opie_Pic_Path + "PLAY_GRY.png");
    playBtn = new NKBButton(playPix, playClk, playGry, "", panel);
    playBtn->setGeometry(4, 27, 71, 39);
    playBtn->setBackgroundOrigin(ParentOrigin);
    playBtn->setBackgroundPixmap(back);
    connect(playBtn, SIGNAL(clicked()), this, SLOT(btnPlay2Pause()));

    QPixmap pause(g_Opie_Pic_Path + "PAUSE.png");
    QPixmap pauseClk(g_Opie_Pic_Path + "PAUSE_CLK.png");
    QPixmap pauseGry(g_Opie_Pic_Path + "PAUSE_GRY.png");
    pauseBtn = new NKBButton(pause, pauseClk, pauseGry, "", panel);
    pauseBtn->setGeometry(4, 27, 71, 39);
    pauseBtn->setBackgroundOrigin(ParentOrigin);
    pauseBtn->setBackgroundPixmap(back);
    connect(pauseBtn, SIGNAL(clicked()), this, SLOT(btnPlay2Pause()));
    pauseBtn->hide();

    QPixmap stop(g_Opie_Pic_Path + "STOP.png");
    QPixmap stopClk(g_Opie_Pic_Path + "STOP_CLK.png");
    QPixmap stopGry(g_Opie_Pic_Path + "STOP_GRY.png");
    stopBtn = new NKBButton(stop, stopClk, stopGry, "", panel);
    stopBtn->setDown(true);
    stopBtn->setGeometry(78, 27, 39, 39);
    stopBtn->setBackgroundOrigin(ParentOrigin);
    stopBtn->setBackgroundPixmap(back);
    connect(stopBtn, SIGNAL(clicked()), this, SLOT(btnStop()));

    // for voiceBtn
    QPixmap voice(g_Opie_Pic_Path + "VOL.png");
    QPixmap voiceClk(g_Opie_Pic_Path + "MUTE.png");
    QPixmap voiceGry(g_Opie_Pic_Path + "MUTE.png");

    sampleRate = 22;
    state = Stopped;
    timer = new QTimer(this);
    initButtonEnable();
}

#ifdef NOAH_HOST_RESIZE
/* The list grows, the controls stay together in the middle below it */
void NK2Recorder::resizeEvent(QResizeEvent *)
{
    if (!panel)
        return;
    int extra = QMAX(0, width() - 320);
    int dx = extra / 2 - (playSlider->x() - 4);
    list->setGeometry(0, 0, width(), height() - 69);
    list->setColumnWidth(1, 144 + extra);
    panel->setGeometry(0, height() - 69, width(), 70);
    QObjectListIt it(*panel->children());
    for (QObject *o; (o = it.current()); ++it)
        if (o->isWidgetType())
            ((QWidget *)o)->move(((QWidget *)o)->x() + dx, ((QWidget *)o)->y());
}
#endif

void NK2Recorder::initList()
{
    QString path("./");
    QString filter("*.wav");
    QDir dir(path);
    const QFileInfoList *files = dir.entryInfoList(filter, QDir::Files | QDir::Hidden, QDir::Time);
    if (files) {
        QFileInfoListIterator it(*files);
        QString current = QDir::currentDirPath();
        QPixmap pix(g_Opie_Pic_Path + "VOL.png");
        QFileInfo *info;
        while ((info = it.current())) {
            QString name = info->fileName();
            // this one is added by addFileToListAndPlay()
            if (!(g_Param_FileName.startsWith(current) && g_Param_FileName.contains(name))) {
                QListViewItem *item = new QListViewItem(list);
                int bytes = info->size();
                int size = (int)(bytes * 10.0 / 1024 * 0.1);
                if (bytes > 0 && size == 0)
                    size = 1;
                QString sizeText = QString::number(size) + "K";
                QDate date = info->lastModified().date();
                QString dateText = (fillChar + QString::number(date.year())).right(4) + "-"
                    + (fillChar + QString::number(date.month())).right(2) + "-"
                    + (fillChar + QString::number(date.day())).right(2);
                item->setPixmap(0, pix);
                item->setText(1, name);
                item->setText(2, sizeText);
                item->setText(3, dateText);
                item->setText(4, (fillChar + sizeText).right(8));
                item->setText(6, info->fileName());
                ++it;
            } else
                ++it;
        }
    }
}

void NK2Recorder::addFileToListAndPlay()
{
    if (!g_Param_FileName.isEmpty()) {
        addFileToList(g_Param_FileName);
        btnPlay2Pause();
    }
    setCurItem(list->firstChild());
    list->setSelected(list->firstChild(), true);
}

void NK2Recorder::btnRecord()
{
    qDebug("----::recordBtn()----");
    if (state == Stopped) {
        NK2RecoderDialog *dlg = new NK2RecoderDialog(sampleRate, this, "record_dialog");
        int result = dlg->getState();
        if (result > 0) {
            QString name = dlg->getFileName();
            QPEApplication::grabKeyboard();
            int ret = dlg->exec(false);
            QPEApplication::ungrabKeyboard();
            if (ret == QDialog::Accepted) {
                QString newName("");
                if (doRenameFile(name, newName, true))
                    addFileToList(newName);
                else if (saveNew)
                    addFileToList(name);
            } else
                doDeleteFile(name, false);
            delete dlg;
            sync();
            if (isVisible())
                raise();
        } else {
            QString text("");
            if (result == 0)
                text = tr(" 没有足够的可用空间!<br> 请释放磁盘空间再试!");
            else if (result == -1)
                text = tr(" 初始化录音失败!");
            else if (result == -2)
                text = tr(" 初始化录音失败!");
            showMessageDlg(text);
            delete dlg;
            return;
        }
    }
    initButtonEnable();
}

void NK2Recorder::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        btnRename();
        break;
    case WindowDecorationInterface::ExtraB:
        btnDeleteFile();
        break;
    }
}

void NK2Recorder::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Return:
    case Key_Enter:
    case Key_F21:
    case Key_F22:
        curItem = list->currentItem();
        btnPlay2Pause();
        break;
    case Key_Escape:
        if (state == Playing || state == Paused)
            btnStop();
        else
            close();
        break;
    case Key_F23:
        btnStop();
        break;
    case Key_E:
        btnRename();
        break;
    case Key_W:
        btnDeleteFile();
        break;
    default:
        QWidget::keyPressEvent(e);
        break;
    }
}

void NK2Recorder::btnRename()
{
    QListViewItem *item = list->currentItem();
    if (item) {
        QString oldName = item->text(1);
        QString newName("");
        if (doRenameFile(oldName, newName, false)) {
            list->takeItem(item);
            addFileToList(newName);
        }
    }
}

void NK2Recorder::addFileToList(QString &fileName)
{
    QListViewItem *item = new QListViewItem(list);
    QFileInfo info(fileName);
    QPixmap pix(g_Opie_Pic_Path + "VOL.png");
    QString name = info.fileName();
    int bytes = info.size();
    int size = (int)(bytes * 10.0 / 1024 * 0.1);
    if (bytes > 0 && size == 0)
        size = 1;
    QString sizeText = QString::number(size) + "K";
    QDate date = info.lastModified().date();
    QString dateText = (fillChar + QString::number(date.year())).right(4) + "-"
        + (fillChar + QString::number(date.month())).right(2) + "-"
        + (fillChar + QString::number(date.day())).right(2);
    item->setPixmap(0, pix);
    item->setText(1, name);
    item->setText(2, sizeText);
    item->setText(3, dateText);
    item->setText(4, (fillChar + sizeText).right(8));
    name = info.dirPath();
    name += "/";
    name += info.fileName();
    item->setText(6, name);
    setCurItem(item);
    list->setCurrentItem(item);
}

void NK2Recorder::timeout()
{
    if (state != Playing)
        return;
    curTime = playThread->getCurrentPlaytime();
    QTime time(0, 0, 0);
    curTimeText = timeToString(time.addSecs((int)curTime / 10));
    QString text = curTimeText;
    curTimeLabel->setText(text);
    curTimeLabel->repaint();
    text = allTimeText;
    allTimeLabel->setText(text);
    allTimeLabel->repaint();
    playSlider->setValue((int)curTime);
    if (playThread->isStop()) {
        printf("m_pPlayThread->isStop()\n");
        btnStop();
    }
}

void NK2Recorder::play(QListViewItem *item)
{
    if (!item)
        return;
    if (item != curItem) {
        setCurItem(item);
        btnStop();
    } else
        btnPlay2Pause();
}

void NK2Recorder::btnPlay2Pause()
{
    switch (state) {
    case Playing:
        playThread->pauseFile();
        state = Paused;
        playSlider->setDisable(true);
        disconnect(playSlider, SIGNAL(valueChanged(int)), this, SLOT(setPlayPos(int)));
        break;
    case Stopped:
        btnStop();
        if (initStartPlayStatus())
            state = Playing;
        break;
    case Paused:
        playThread->resumeFile();
        state = Playing;
        playSlider->setDisable(false);
        connect(playSlider, SIGNAL(valueChanged(int)), this, SLOT(setPlayPos(int)));
        break;
    default:
        qWarning("----录音机状态错误------");
        break;
    }
    initButtonEnable();
}

bool NK2Recorder::initStartPlayStatus()
{
    if (playThread) {
        delete playThread;
        playThread = 0;
    }
    if (!curItem)
        return false;
    QString name = curItem->text(6);
    playThread = new NK2PlayThread(name);
    if (playThread->getState() < 0) {
        delete playThread;
        playThread = 0;
        QString text = tr("声音设备被使用!");
        showMessageDlg(text);
        return false;
    }
    if (name.isEmpty() || !QFile::exists(name)) {
        QString text = QObject::tr("无效的文件名!<br>或该文件不存在!<br>");
        showMessageDlg(text);
        return false;
    }
    curFile = name;
    playThread->playFile();
    allTime = playThread->getAlltime();
    printf("this file play time is %d\n", allTime);
    playSlider->setMinValue(0);
#ifdef NOAH_HOST_PORT               // the slider divides by it
    playSlider->setMaxValue(allTime > 0 ? allTime : 1);
#else
    playSlider->setMaxValue(allTime);
#endif
    QTime time(0, 0, 0);
    allTimeText = timeToString(time.addSecs(allTime / 10));
    name = curTimeText;
    curTimeLabel->setText(name);
    name = allTimeText;
    allTimeLabel->setText(name);
    playSlider->setDisable(false);
    connect(playSlider, SIGNAL(valueChanged(int)), this, SLOT(setPlayPos(int)));
    timer->start(300);
    connect(timer, SIGNAL(timeout()), this, SLOT(timeout()));
    return true;
}

bool NK2Recorder::doRenameFile(const QString &oldName, QString &newName, bool recorded)
{
    newName = "";
    QString text("");
    saveNew = true;
    if (oldName.length() < 5)
        return false;
    QString name = oldName;
    name.truncate(oldName.find(".wav"));
    NK2RenFileDlg *dlg = new NK2RenFileDlg(name, this, "rename_file_dialog");
    if (recorded)
        dlg->setCaption(tr("保存"));
    if (dlg->exec(false) != QDialog::Accepted) {
        if (recorded) {
            doDeleteFile(oldName, false);
            saveNew = false;
        }
        return false;
    }
    newName = dlg->getFileName();
    delete dlg;
    newName += ".wav";
    name = oldName;
    if (oldName.contains(".wav", false) <= 0)
        name += ".wav";
    QString path("./");
    QDir dir(path);
    if (name.upper().compare(newName.upper()) == 0) {
        if (recorded)
            return true;
        return false;
    }
    if (QFile::exists(newName)) {
        text = tr("无法重命名:指定的文件名已存在.<br>请另外指定文件名！");
        showMessageDlg(text);
        return false;
    }
    if (!dir.rename(name, newName, false)) {
        text = tr("无法重命名:指定的文件名不合法.<br>采用默认的文件名命名！");
        showMessageDlg(text);
        return false;
    }
    sync();
    return true;
}

void NK2Recorder::btnDeleteFile()
{
    int count = list->childCount();
    if (count > 0) {
        QListViewItem *item = list->currentItem();
        if (item) {
            QListViewItem *next = 0;
            if (count != 1) {
                next = item->itemBelow();
                if (!next)
                    next = item->itemAbove();
            }
            QString name = item->text(6);
            if (doDeleteFile(name, true)) {
                if (next) {
                    setCurItem(next);
                    list->setCurrentItem(next);
                } else {
                    setCurItem(list->firstChild());
                    list->setCurrentItem(list->firstChild());
                }
                list->takeItem(item);
            }
            initButtonEnable();
        }
    }
}

bool NK2Recorder::doDeleteFile(const QString &fileName, bool ask)
{
    if (fileName.isEmpty())
        return false;
    if (curFile.compare(fileName) == 0)
        btnStop();
    bool ok = true;
    if (ask) {
        QString text = tr("是否确认删除文件:<br>  ") + fileName + tr("?");
        QMessageBox box(tr("提示"), text, QMessageBox::Critical,
                        QMessageBox::Yes | QMessageBox::Default, QMessageBox::No | QMessageBox::Escape, 0);
        box.setButtonText(QMessageBox::Yes, tr("是"));
        box.setButtonText(QMessageBox::No, tr("否"));
        ok = box.exec() == QMessageBox::Yes;
    }
    if (ok) {
        if (QFile::exists(fileName)) {
            if (!QFile::remove(fileName)) {
                printf("delete file fail\n");
                return false;
            }
            sync();
            return true;
        }
        return false;
    }
    return false;
}

void NK2Recorder::btnStop()
{
    switch (state) {
    case Playing:
    case Paused:
        state = Stopped;
        initEndPlayStatus();
        usleep(300000);
        initButtonEnable();
        break;
    }
}

void NK2Recorder::initEndPlayStatus()
{
    if (playThread) {
        delete playThread;
        playThread = 0;
    }
    curTime = 0;
    allTimeText = timeToString(QTime(0, 0, 0));
    curTimeText = timeToString(QTime(0, 0, 0));
    QString text = curTimeText;
    curTimeLabel->setText(text);
    text = allTimeText;
    allTimeLabel->setText(text);
    playSlider->setValue(0);
    playSlider->setDisable(true);
    disconnect(playSlider, SIGNAL(valueChanged(int)), this, SLOT(setPlayPos(int)));
    timer->stop();
    disconnect(timer, SIGNAL(timeout()), this, SLOT(timeout()));
    allTime = 0;
}

static inline QString twoDigits(int n)
{
    QString format;
    if (n < 10)
        format = "0%1";
    else
        format = "%1";
    return format.arg(n);
}

QString NK2Recorder::timeToString(QTime time)
{
    QString str("");
    str += twoDigits(time.hour());
    str += ":";
    str += twoDigits(time.minute());
    str += ":";
    str += twoDigits(time.second());
    return str;
}

NK2Recorder::~NK2Recorder()
{
    delParam();
}

QImage NK2Recorder::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString name("");
    switch (state) {
    case 2:
        name += loadBtnPic(b, "rename_clk.png", "delete_clk.png");
        break;
    case 4:
        name += loadBtnPic(b, "rename_gry.png", "delete_gry.png");
        break;
    case 1:
        break;
    default:
        name += loadBtnPic(b, "rename.png", "delete.png");
        break;
    }
    if (name.isEmpty())
        return 0;
    return QImage(g_Opie_Pic_Path + name);
}

QString NK2Recorder::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("文件重命名");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("删除文件");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void NK2Recorder::showMessageDlg(const QString &text)
{
    QMessageBox box(tr("提示"), text, QMessageBox::Information,
                    QMessageBox::Ok | QMessageBox::Default, 0, 0, this);
    box.setButtonText(QMessageBox::Ok, tr("确定"));
    box.exec();
}

bool NK2Recorder::checkAndSetCurrPath()
{
#ifdef NOAH_HOST_PORT
    noahMakeDirs(QString::fromLocal8Bit(savePath));
#else
    char command[128];
    sprintf(command, "mkdir -p %s", savePath);
    system(command);
#endif
    QDir::setCurrent(QString::fromLocal8Bit(savePath));
    return true;
}

void NK2Recorder::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Up:
    case Key_Down:
    case Key_PageUp:
    case Key_PageDown: {
        QListViewItem *item = list->currentItem();
        if (item) {
            setCurItem(item);
        }
        break;
    }
    case Key_Left:
#ifdef NOAH_HOST_PORT               // Vendor bug: -1
        if (curVoice > 0)
#else
        if (curVoice >= 0)
#endif
            curVoice--;
        setVol(curVoice);
        return;
    case Key_Right:
        if (curVoice < 100)
            curVoice++;
        setVol(curVoice);
        return;
    }
    QWidget::keyReleaseEvent(e);
}

// not called, the name is ours
void NK2Recorder::printTime(const QString &text)
{
    printf("%s %d:%d:%d:%d\n", text.latin1(), QTime::currentTime().hour(), QTime::currentTime().minute(),
           QTime::currentTime().second(), QTime::currentTime().msec());
}

void NK2Recorder::sortColumn(int column)
{
    if (column == 2) {
        ascending = !ascending;
        list->setSorting(4, ascending);     // the size with leading zeros
        header->setSortIndicator(2, ascending);
    }
}

void NK2Recorder::initButtonEnable()
{
    int count = 0;
    if (list)
        count = list->childCount();
    switch (state) {
    case Stopped:
        playBtn->setEnabled(false);
        if (count > 0 && pathOK)
            playBtn->setEnabled(true);
        playBtn->show();
        recordBtn->setEnabled(true);
        stopBtn->setEnabled(false);
        stopBtn->show();
        pauseBtn->setEnabled(true);
        pauseBtn->hide();
        curFile = "";
        break;
    case Playing:
        recordBtn->setEnabled(false);
        playBtn->setEnabled(false);
        playBtn->hide();
        stopBtn->setEnabled(true);
        stopBtn->show();
        pauseBtn->setEnabled(true);
        pauseBtn->show();
        break;
    case Paused:
        recordBtn->setEnabled(false);
        playBtn->setEnabled(true);
        playBtn->show();
        pauseBtn->hide();
        stopBtn->setEnabled(true);
        stopBtn->show();
        curFile = "";
        break;
    case Recording:
        recordBtn->setEnabled(false);
        playBtn->setEnabled(false);
        pauseBtn->setEnabled(true);
        pauseBtn->hide();
        stopBtn->setEnabled(true);
        stopBtn->show();
        curFile = "";
        break;
    default:
        qWarning("----录音机状态错误------");
        break;
    }
}

#define DELETE(p) if (p) { delete p; p = 0; }

void NK2Recorder::delParam()
{
    DELETE(list)
    DELETE(curTimeLabel)
    DELETE(allTimeLabel)
    DELETE(playSlider)
    DELETE(volSlider)
    DELETE(recordBtn)
    DELETE(playBtn)
    DELETE(pauseBtn)
    DELETE(stopBtn)
    DELETE(timer)
    DELETE(voiceBtn)
    DELETE(playThread)
    DELETE(panel)
}

QString NK2Recorder::loadBtnPic(WindowDecorationInterface::Button b, QString renamePic, QString deletePic) const
{
    QString name("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        name = renamePic;
        break;
    case WindowDecorationInterface::ExtraB:
        name = deletePic;
        break;
    }
    return name;
}

void NK2Recorder::initParam()
{
    curTime = 0;
    allTime = 0;
    curVoice = 0;
    list = 0;
    curTimeLabel = 0;
    allTimeLabel = 0;
    playSlider = 0;
    volSlider = 0;
    recordBtn = 0;
    playBtn = 0;
    pauseBtn = 0;
    stopBtn = 0;
    timer = 0;
    voiceBtn = 0;
    playThread = 0;
    panel = 0;
    curItem = 0;
    lastItem = 0;
    curFile = "";
    ascending = false;
}

void NK2Recorder::btnVoice()
{
    if (curVoice)
        setVol(0);
    else
        setVol(60);
}

void NK2Recorder::setVol(int vol)
{
    printf("-----------------------------------------void NK2Recorder::setVol m_nCurVoice=%d\n", curVoice);
    curVoice = vol;
    setVolume(vol);
    volSlider->setValue(curVoice);
}

int NK2Recorder::getVol()
{
    return getVolume();
}

void NK2Recorder::setPlayPos(int pos)
{
    printf("NK2Recorder::setPlayPos %d\n", pos);
    playThread->setPlayPos(pos);
}

int NK2Recorder::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
    case WindowDecorationInterface::ExtraB:
        return 2;
    }
    return 0;
}
