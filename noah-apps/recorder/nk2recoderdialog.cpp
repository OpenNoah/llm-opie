#include <stdio.h>
#include <unistd.h>
#include <qdatetime.h>
#include <qfile.h>
#include <qlabel.h>
#include <qlcdnumber.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qtimer.h>
#include "global.h"
#include "nk2recoderdialog.h"
#include "nk2recordthread.h"

NK2RecoderDialog::NK2RecoderDialog(int &sampleRate, QWidget *parent, const char *name)
    : NMQDialog(parent, name, true, WStyle_Customize, false)
{
    seconds = 0;
    maxSeconds = -1;
    pausePressed = false;
    setFont(QFont("times", 16));
    setFixedSize(284, 150);
    initUI();
    thread = new NK2RecordThread(fileName, sampleRate);
    if (thread->getState() >= 0) {
        maxSeconds = thread->getMaxTime();
        printf("most big space is %d\n", maxSeconds);
        if (maxSeconds > 120) {
            usleep(600000);
            thread->recordFile();
            if (thread->getState() >= 0) {
                state = 1;
                timer->start(300);
            } else {
                state = -2;
                thread->destroyFile();
            }
        } else {
            state = 0;
            thread->destroyFile();
        }
    } else
        state = -1;
}

void NK2RecoderDialog::initUI()
{
    QPixmap back(g_Opie_Pic_Path + "recorddlgback.png");
    setBackgroundPixmap(back);

    movieLabel = new QLabel(this);
    movie = QMovie(g_Opie_Pic_Path + "recordmoive.gif");
    movieLabel->setGeometry(90, 45, 98, 58);
    movieLabel->setBackgroundOrigin(ParentOrigin);
    movieLabel->setBackgroundPixmap(back);
    movieLabel->setMovie(movie);

    textLabel = new QLabel(tr(" 录音中 ..."), this);
    textLabel->setGeometry(116, 40, 108, 20);
    textLabel->setBackgroundOrigin(ParentOrigin);
    textLabel->setBackgroundPixmap(back);
    textLabel->setFont(QFont("times", 16));
    textLabel->hide();

    timeLCD = new QLCDNumber(10, this, "RecordTime");
    timeLCD->setGeometry(75, 10, 108, 30);
    timeLCD->setFrameStyle(0);
    timeLCD->setBackgroundOrigin(ParentOrigin);
    timeLCD->setBackgroundPixmap(back);
    timeLCD->setFont(QFont("times", 16));
    QPalette pal(timeLCD->palette());
    pal.setColor(QColorGroup::Light, Qt::white);
    pal.setColor(QColorGroup::Midlight, Qt::white);
    pal.setColor(QColorGroup::Dark, Qt::white);
    pal.setColor(QColorGroup::Foreground, Qt::white);
    QString text = tr("00:00:00");
    timeLCD->setPalette(pal);
    timeLCD->display(text);

    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(timeout()));

    // not used
    QPixmap stop(g_Opie_Pic_Path + "recordStop.png");
    QPixmap stopClk(g_Opie_Pic_Path + "recordStop_CLK.png");
    QPixmap stopGry(g_Opie_Pic_Path + "recordStop.png");

    stopBtn = new QPushButton(tr("结束"), this);
    stopBtn->setGeometry(150, 110, 60, 24);
    stopBtn->setBackgroundOrigin(ParentOrigin);
    stopBtn->setBackgroundPixmap(back);
    stopBtn->setFocusPolicy(NoFocus);
    connect(stopBtn, SIGNAL(clicked()), this, SLOT(clickedStopBtn()));

    pauseBtn = new QPushButton(tr("暂停"), this);
    pauseBtn->setGeometry(60, 110, 60, 24);
    pauseBtn->setBackgroundOrigin(ParentOrigin);
    pauseBtn->setBackgroundPixmap(back);
    pauseBtn->setFocusPolicy(NoFocus);
    connect(pauseBtn, SIGNAL(clicked()), this, SLOT(clickedPauseBtn()));

    fileName = getRecordFileName();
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

void NK2RecoderDialog::timeout()
{
    int n = thread->getRecTime() / 10;
    if (n != seconds) {
        maxSeconds = thread->getMaxTime();
        if (maxSeconds < seconds + 120) {
            timer->stop();
            spaceLeftStop();
        }
        seconds = n;
        QTime time(0, 0, 0);
        QTime now = time.addSecs(seconds);
        QString text("");
        text += twoDigits(now.hour());
        text += ":";
        text += twoDigits(now.minute());
        text += ":";
        text += twoDigits(now.second());
        timeLCD->display(text);
    }
    if (pausePressed)
        pauseContinue();
}

void NK2RecoderDialog::spaceLeftStop()
{
    textLabel->setText(tr(" 录音停止..."));
    movie.pause();
    timer->stop();
    thread->stopFile();
    thread->destroyFile();
    QString text = tr("磁盘空间不足\n停止录音");
    QMessageBox box(tr("提示"), text, QMessageBox::Information,
                    QMessageBox::Ok | QMessageBox::Default, 0, 0, this);
    box.setButtonText(QMessageBox::Ok, tr("确定"));
    QTimer::singleShot(2000, &box, SLOT(reject()));
    box.exec();
    accept();
}

#define DELETE(p) if (p) { delete p; p = 0; }

NK2RecoderDialog::~NK2RecoderDialog()
{
#ifdef NOAH_HOST_PORT               // closed in another way than by its buttons
    if (state == 1)
        thread->destroyFile();
#endif
    DELETE(movieLabel)
    DELETE(textLabel)
    DELETE(timeLCD)
    DELETE(stopBtn)
    DELETE(pauseBtn)
    DELETE(thread)
}

void NK2RecoderDialog::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    int key = e->key();
    if (key == Key_Escape) {
        if (state == 1) {
            timer->stop();
            thread->stopFile();
            thread->destroyFile();
            accept();
        }
    } else if (key == Key_Return || key == Key_Enter)
        clickedPauseBtn();
}

void NK2RecoderDialog::clickedPauseBtn()
{
    if (thread->isPause())
        pauseContinue();
    else
        pausePressed = true;    // done by timeout()
}

void NK2RecoderDialog::pauseContinue()
{
    if (!thread->isPause()) {
        pausePressed = false;
        timer->stop();
        thread->pauseFile();
        textLabel->setText(tr(" 录音暂停..."));
        movie.pause();
        pauseBtn->setText(tr("继续"));
    } else {
        timer->start(300);
        thread->resumeFile();
        textLabel->setText(tr(" 录音中..."));
        movie.unpause();
        pauseBtn->setText(tr("暂停"));
    }
}

QString NK2RecoderDialog::getRecordFileName()
{
    QDateTime now = QDateTime::currentDateTime();
    QDate date = now.date();
    QTime time = now.time();
    fileName = QString::number(date.year());
    if (date.month() < 10)
        fileName += "0";
    fileName += QString::number(date.month());
    if (date.day() < 10)
        fileName += "0";
    fileName += QString::number(date.day());
    if (time.hour() < 10)
        fileName += "0";
    fileName += QString::number(time.hour());
    if (time.minute() < 10)
        fileName += "0";
    fileName += QString::number(time.minute());
    char c = 'a';
    while (QFile::exists(fileName + ".wav"))
        fileName += c++;
    fileName += ".wav";
    return fileName;
}

void NK2RecoderDialog::clickedStopBtn()
{
    timer->stop();
    thread->stopFile();
    thread->destroyFile();
    accept();
}
