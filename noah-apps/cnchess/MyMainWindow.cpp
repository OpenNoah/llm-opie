#include "MyMainWindow.h"
#include "CCnchessView.h"
#include "Board.h"

#include <qlabel.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include "vendorkeys.h"         // the text of the About box names its author

#define tr8(s) QTextCodec::codecForName("GBK")->toUnicode(s)

bool bStart;

MyMainWindow::~MyMainWindow()
{
    if (timer) {
        delete timer;
        timer = 0;
    }
}

void MyMainWindow::init()
{
    flag = false;
    redLabel = 0;
    blackLabel = 0;
    timer = 0;
    redTime = 0;
    blackTime = 0;
}

void MyMainWindow::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        close();
        break;
    case Key_Enter:
        fileNew();
        break;
    default:
        QMainWindow::keyPressEvent(e);
    }
}

void MyMainWindow::fileNew()
{
    if (m_cnchessview->m_thinking)
        return;
    bStart = true;
    redTime = 0;
    blackTime = 0;
    redLabel->setText("00:00");
    blackLabel->setText("00:00");
    m_Board.InitData();
    m_cnchessview->updateContents(m_cnchessview->rect());
#ifdef NOAH_HOST_PORT           // after a finished game the clock stood still
    stopTime();
    connect(timer, SIGNAL(timeout()), this, SLOT(showRedTime()));
#endif
    timer->start(1000, false);
}

void MyMainWindow::fileOpen()
{
}

void MyMainWindow::fileSave()
{
}

void MyMainWindow::filePrint()
{
}

void MyMainWindow::fileQuit()
{
    close();
}

void MyMainWindow::editUndo()
{
    short from, dest;
#ifndef __mips__
    from = dest = 0;            // vendor bug: not set if there is no move to take back
#endif
    if (m_cnchessview->m_thinking)
        return;
    m_Board.UndoMove(from, dest);
    m_cnchessview->RequireDrawCell(from);
    m_cnchessview->RequireDrawCell(dest);
}

void MyMainWindow::editRedo()
{
    short from, dest;
#ifndef __mips__
    from = dest = 0;            // the same
#endif
    if (m_cnchessview->m_thinking)
        return;
    m_Board.RedoMove(from, dest);
    m_cnchessview->RequireDrawCell(from);
    m_cnchessview->RequireDrawCell(dest);
}

void MyMainWindow::helpAbout()
{
    QMessageBox::about(0, tr8("关于"), tr8(CNCHESS_ABOUT));
}

void MyMainWindow::helpAboutQt()
{
    QMessageBox::aboutQt(0, tr8("关于Qt"));
}

void MyMainWindow::helpManual()
{
}

MyMainWindow::MyMainWindow()
    : QMainWindow(0, "MainWindow", WStyle_Customize)
{
    setCaption(tr8("中国象棋"));
    init();

    QHBoxLayout *layout = new QHBoxLayout(this, 0, -1, 0);
    QWidget *board = new QWidget(this, 0, 0);
    board->setFixedSize(236, 240);
    QWidget *tool = new QWidget(this, 0, 0);
    tool->setFixedSize(84, 240);
    board->setBackgroundPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "backpixmain.png"));
    tool->setBackgroundPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "backpixtool.png"));

    QVBoxLayout *toolLayout = new QVBoxLayout(tool, 0, 2, 0);

    blackLabel = new QLabel(tool, 0, 0);
    blackLabel->setBackgroundOrigin(ParentOrigin);
    blackLabel->setBackgroundPixmap(*tool->backgroundPixmap());
    blackLabel->setAlignment(AlignCenter);
    blackLabel->setText("00:00");
    blackLabel->setFixedSize(60, 40);

    QPushButton *newButton = new QPushButton(tool, 0);
    newButton->setBackgroundPixmap(*tool->backgroundPixmap());
    newButton->setPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "new.png"));
    newButton->setFixedSize(58, 23);
    connect(newButton, SIGNAL(clicked()), this, SLOT(fileNew()));

    QPushButton *redoButton = new QPushButton(tool, 0);
    redoButton->setBackgroundPixmap(*tool->backgroundPixmap());
    redoButton->setPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "anew.png"));
    redoButton->setFixedSize(58, 23);
    connect(redoButton, SIGNAL(clicked()), this, SLOT(editRedo()));

    QPushButton *undoButton = new QPushButton(tool, 0);
    undoButton->setBackgroundPixmap(*tool->backgroundPixmap());
    undoButton->setPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "backstep.png"));
    undoButton->setFixedSize(58, 23);
    connect(undoButton, SIGNAL(clicked()), this, SLOT(editUndo()));

    QPushButton *exitButton = new QPushButton(tool, 0);
    exitButton->setBackgroundPixmap(*tool->backgroundPixmap());
    exitButton->setPixmap(QPixmap(QPEApplication::qpeDir() + "/pics/np1000/cnchess/" + "exit.png"));
    exitButton->setFixedSize(58, 23);
    connect(exitButton, SIGNAL(clicked()), this, SLOT(fileQuit()));

    redLabel = new QLabel(tool, 0, 0);
    redLabel->setBackgroundOrigin(ParentOrigin);
    redLabel->setBackgroundPixmap(*tool->backgroundPixmap());
    redLabel->setAlignment(AlignCenter);
    redLabel->setText("00:00");
    redLabel->setFixedSize(60, 40);

    toolLayout->addWidget(blackLabel);
    toolLayout->addWidget(newButton);
    toolLayout->addWidget(undoButton);
    toolLayout->addWidget(redoButton);
    toolLayout->addWidget(exitButton);
    toolLayout->addWidget(redLabel);

    m_cnchessview = new CCnchessView(board, "CnchessView", WRepaintNoErase);
    m_cnchessview->setFrameShape(QFrame::NoFrame);
    m_cnchessview->setFrameStyle(QFrame::NoFrame);
    m_cnchessview->setFixedSize(236, 240);

    layout->addWidget(board);
    layout->addWidget(tool);

    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(showRedTime()));
    connect(m_cnchessview, SIGNAL(stopRedTime()), this, SLOT(stopRedTime()));
    connect(m_cnchessview, SIGNAL(stopBlackTime()), this, SLOT(stopBlackTime()));
    connect(m_cnchessview, SIGNAL(stopTime()), this, SLOT(stopTime()));
}

void MyMainWindow::showRedTime()
{
    redTime++;
    int m = redTime / 60;
    int s = redTime % 60;
    QString min = QString::number(m);
    QString sec = QString::number(s);
    if (m < 10) {
        if (s < 10)
            redLabel->setText("0" + min + ":" + "0" + sec);
        else
            redLabel->setText("0" + min + ":" + sec);
    } else {
        if (s < 10)
            redLabel->setText(min + ":" + "0" + sec);
        else
            redLabel->setText(min + ":" + sec);
    }
}

void MyMainWindow::showBlackTime()
{
    blackTime++;
    int m = blackTime / 60;
    int s = blackTime % 60;
    QString min = QString::number(m);
    QString sec = QString::number(s);
    if (m < 10) {
        if (s < 10)
            blackLabel->setText("0" + min + ":" + "0" + sec);
        else
            blackLabel->setText("0" + min + ":" + sec);
    } else {
        if (s < 10)
            blackLabel->setText(min + ":" + "0" + sec);
        else
            blackLabel->setText(min + ":" + sec);
    }
}

void MyMainWindow::stopRedTime()
{
    disconnect(timer, SIGNAL(timeout()), this, SLOT(showRedTime()));
    connect(timer, SIGNAL(timeout()), this, SLOT(showBlackTime()));
}

void MyMainWindow::stopBlackTime()
{
    disconnect(timer, SIGNAL(timeout()), this, SLOT(showBlackTime()));
    connect(timer, SIGNAL(timeout()), this, SLOT(showRedTime()));
}

void MyMainWindow::stopTime()
{
    timer->stop();
    disconnect(timer, SIGNAL(timeout()), this, SLOT(showBlackTime()));
    disconnect(timer, SIGNAL(timeout()), this, SLOT(showRedTime()));
}

void MyMainWindow::closeEvent(QCloseEvent *e)
{
    if (QMessageBox::warning(this, tr8("提示"), tr8("你确定要离开游戏么?"), tr8("确定"), tr8("取消"),
                             QString::null, 0, -1) == 0)
        QMainWindow::closeEvent(e);
}
