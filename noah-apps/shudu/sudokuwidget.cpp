#include "sudokuwidget.h"
#include "helpwidget.h"
#include "sudgen.h"

#include <qpe/resource.h>
#include <qtimer.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qmessagebox.h>
#include <qtextcodec.h>

#include <stdlib.h>
#include <string.h>

#include "madplayer.h"
#include "madplayerinit.h"
extern "C" int playmp3(const char *);
#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds

SudokuWidget::SudokuWidget(QWidget *parent, const char *name, WFlags)
    : QMainWindow(parent, name, WStyle_Customize), playing(FALSE)
{
    setFixedSize(320, 240);
    minute = "00";
    second = "00";
    QImage image = Resource::loadImage("np1000/shudu/startbg");
    QPixmap pix;
    pix.convertFromImage(image.smoothScale(width(), height()));
    setBackgroundPixmap(pix);
    clock = new QTimer(this);
    connect(clock, SIGNAL(timeout()), this, SLOT(updatetime()));
    move(0, 0);
    // Vendor bugs: soundReady is not set if another program is playing,
    // and the grid is not either: a key before the first game writes into it and may say "You Win!"
#ifndef __mips__
    soundReady = 0;
    wrong = FALSE;
    memset(puzzle, 0, sizeof(puzzle));
    memset(input, 0, sizeof(input));
#endif
    soundFree = 1;
    if (IsMp3OnIdle()) {
        soundReady = InitMp3();
        soundFree = 0;
    }
    musicTimer = new QTimer(this);
    connect(musicTimer, SIGNAL(timeout()), this, SLOT(loopMusic()));
}

SudokuWidget::~SudokuWidget()
{
    DestroyMp3();
}

void SudokuWidget::paintEvent(QPaintEvent *)
{
    QImage startImage = Resource::loadImage("np1000/shudu/start");
    QPixmap start;
    start.convertFromImage(startImage);
    QImage restartImage = Resource::loadImage("np1000/shudu/restart");
    QPixmap restart;
    restart.convertFromImage(restartImage);
    QImage endImage = Resource::loadImage("np1000/shudu/end");
    QPixmap end;
    end.convertFromImage(endImage);
    QImage helpImage = Resource::loadImage("np1000/shudu/help");
    QPixmap help;
    help.convertFromImage(helpImage);
    QImage titleImage = Resource::loadImage("np1000/shudu/minishudu");
    QPixmap title;
    title.convertFromImage(titleImage);

    QPixmap buffer(width(), height());
    buffer.fill(this, 0, 0);
    QPainter p;
    p.begin(&buffer);
    p.drawPixmap(235, 20, QPixmap(title));
    if (playing)
        p.drawPixmap(235, 95, QPixmap(restart));
    else
        p.drawPixmap(235, 95, QPixmap(start));
    p.drawPixmap(235, 135, QPixmap(help));
    p.drawPixmap(235, 175, QPixmap(end));
    p.setPen(white);
    p.drawText(260, 90, QString("%1:%2").arg(minute).arg(second));
    for (int i = 0; i < 10; i++) {
        if (i % 3)
            p.setPen(QColor(125, 125, 125));
        else
            p.setPen(QColor(0, 0, 0));
        p.drawLine(i * 25 + 10, 8, i * 25 + 10, 233);
        p.drawLine(10, i * 25 + 8, 235, i * 25 + 8);
    }
    p.setPen(QColor(255, 0, 0));
    p.drawRect(cur.x() * 25 + 12, cur.y() * 25 + 10, 22, 22);
    if (playing) {
        wrong = FALSE;
        for (int i = 0; i < 9; i++)
            for (int j = 0; j < 9; j++)
                drawNumber(&p, i, j);
    }
    p.end();
    if (!buffer.isNull())
        bitBlt(this, 0, 0, &buffer);
}

void SudokuWidget::mouseReleaseEvent(QMouseEvent *e)
{
    switch ((unsigned char)validRect(e)) {
    case 1:
        clock->stop();
        minute = "00";
        second = "00";
        playing = TRUE;
        newGame();
        repaint(FALSE);
        clock->start(1000);
        break;
    case 2: {
        HelpWidget w(tr("helpinfo"));
        w.setCaption(tr("help"));
        w.exec(FALSE);
        break;
    }
    case 3:
        close();
        break;
    default: {
        int x = e->x();
        int y = e->y();
        if ((x > 10 && x < 235) && (y > 8 && y < 233)) {
            cur.setX((x - 10) / 25);
            cur.setY((y - 8) / 25);
            repaint(FALSE);
        }
    }
    }
}

void SudokuWidget::keyPressEvent(QKeyEvent *e)
{
    int x = cur.x();
    int y = cur.y();

    switch (e->key()) {
    case Key_1:
    case Key_Q:
        if (puzzle[x][y] == 0)
            input[x][y] = 1;
        break;
    case Key_2:
    case Key_W:
        if (puzzle[x][y] == 0)
            input[x][y] = 2;
        break;
    case Key_3:
    case Key_E:
        if (puzzle[x][y] == 0)
            input[x][y] = 3;
        break;
    case Key_4:
    case Key_R:
        if (puzzle[x][y] == 0)
            input[x][y] = 4;
        break;
    case Key_5:
    case Key_T:
        if (puzzle[x][y] == 0)
            input[x][y] = 5;
        break;
    case Key_6:
    case Key_Y:
        if (puzzle[x][y] == 0)
            input[x][y] = 6;
        break;
    case Key_7:
    case Key_U:
        if (puzzle[x][y] == 0)
            input[x][y] = 7;
        break;
    case Key_8:
    case Key_I:
        if (puzzle[x][y] == 0)
            input[x][y] = 8;
        break;
    case Key_9:
    case Key_O:
        if (puzzle[x][y] == 0)
            input[x][y] = 9;
        break;
    case Key_Left:
        if (x > 0)
            cur.setX(x - 1);
        break;
    case Key_Right:
        if (x < 8)
            cur.setX(x + 1);
        break;
    case Key_Up:
        if (y > 0)
            cur.setY(y - 1);
        break;
    case Key_Down:
        if (y < 8)
            cur.setY(y + 1);
        break;
    case Key_Escape:
        if (QMessageBox::information(this, tr("Tips"), tr("<qt>Do you want to leave game?</qt>"),
                                     QMessageBox::Yes, QMessageBox::No) == QMessageBox::Yes)
            close();
        break;
    default: {
        QString text = e->text();
        if (text == "1") {
            if (puzzle[x][y] == 0)
                input[x][y] = 1;
        } else if (text == "2") {
            if (puzzle[x][y] == 0)
                input[x][y] = 2;
        } else if (text == "3") {
            if (puzzle[x][y] == 0)
                input[x][y] = 3;
        } else if (text == "4") {
            if (puzzle[x][y] == 0)
                input[x][y] = 4;
        } else if (text == "5") {
            if (puzzle[x][y] == 0)
                input[x][y] = 5;
        } else if (text == "6") {
            if (puzzle[x][y] == 0)
                input[x][y] = 6;
        } else if (text == "7") {
            if (puzzle[x][y] == 0)
                input[x][y] = 7;
        } else if (text == "8") {
            if (puzzle[x][y] == 0)
                input[x][y] = 8;
        } else if (text == "9") {
            if (puzzle[x][y] == 0)
                input[x][y] = 9;
        }
    }
    }
    repaint(FALSE);
    if (IsFinished()) {
        playing = FALSE;
        QMessageBox::warning(0, tr("tip"), tr("You Win!"), tr("OK"));
    }
}

void SudokuWidget::onLeftMenuClicked()
{
    if (QMessageBox::warning(0, tr("tip"), tr("New Game?"), tr("OK"), tr("Cancel")) == 0)
        newGame();
}

void SudokuWidget::onRightMenuClicked()
{
    if (puzzle[cur.x()][cur.y()] == 0)
        input[cur.x()][cur.y()] = 0;
    repaint(FALSE);
}

void SudokuWidget::onOKPressed()
{
}

void SudokuWidget::updatetime()
{
    int m = minute.toInt();
    int s = second.toInt();

    if (m < 0 || s < 0) {
        minute = "00";
        second = "00";
        return;
    }
    if (s < 59) {
        s++;
    } else {
        s = 0;
        if (m < 59)
            m++;
        else
            m = 0;
    }
    if (s < 10)
        second = QString("0%1").arg(s);
    else
        second = QString("%1").arg(s);
    if (m < 10)
        minute = QString("0%1").arg(m);
    else
        minute = QString("%1").arg(m);
    repaint(240, 50, 80, 50, FALSE);
}

void SudokuWidget::drawNumber(QPainter *p, int col, int row)
{
    int n;

    if (puzzle[col][row]) {
        n = puzzle[col][row];
        p->setPen(QColor(0, 0, 0));
    } else if (input[col][row]) {
        n = input[col][row];
        if (checkValue(col, row))
            p->setPen(QColor(0, 0, 255));
        else
            p->setPen(QColor(255, 0, 0));
    } else
        return;
    p->drawText(col * 25 + 10, row * 25 + 8, 25, 25, AlignCenter, QString::number(n));
}

void SudokuWidget::newGame()
{
    cur.setX(0);
    cur.setY(0);
    generateMap();
}

bool SudokuWidget::generateMap()
{
    sud_struct s;

    sudgen(&s);
    for (int i = 0; i < 9; i++)
        for (int j = 0; j < 9; j++) {
            puzzle[i][j] = s.cell[i][j];
            input[i][j] = 0;
        }
    solve(&s);
    return TRUE;
}

// what the user has filled in is not in the same column, row or block
bool SudokuWidget::checkValue(int col, int row)
{
    int i, j;

    for (i = 0; i < 9; i++)
        if (i != col && (input[col][row] == puzzle[i][row] || input[col][row] == input[i][row])) {
            wrong = TRUE;
            return FALSE;
        }
    for (j = 0; j < 9; j++)
        if (j != row && (input[col][row] == puzzle[col][j] || input[col][row] == input[col][j])) {
            wrong = TRUE;
            return FALSE;
        }
    for (i = col / 3 * 3; i < col / 3 * 3 + 3; i++)
        for (j = row / 3 * 3; j < row / 3 * 3 + 3; j++)
            if ((i != col || j != row) && (input[col][row] == puzzle[i][j] || input[col][row] == input[i][j])) {
                wrong = TRUE;
                return FALSE;
            }
    return TRUE;
}

bool SudokuWidget::IsFinished()
{
    if (wrong)
        return FALSE;
    for (int i = 0; i < 9; i++)
        for (int j = 0; j < 9; j++)
            if (puzzle[i][j] == 0 && input[i][j] == 0)
                return FALSE;
    return TRUE;
}

// the button under the pen: 1 = start, 2 = help, 3 = end
int SudokuWidget::validRect(QMouseEvent *e)
{
    if (e->x() >= 235 && e->x() <= 315) {
        if (e->y() >= 100 && e->y() <= 130)
            return 1;
        if (e->y() >= 140 && e->y() <= 170)
            return 2;
        if (e->y() >= 180 && e->y() <= 210)
            return 3;
    }
    return 0;
}

void SudokuWidget::PlayMusic(QString file)
{
    if (!soundReady)
        return;
    if (!IsMp3OnIdle() || !soundFree)
        StopMusic();
    char name[256];
    memset(name, 0, 256);
    memset(name, 0, 256);
    QString path;
    path = getenv("OPIEDIR");
    path += "/data/minigame/shudu/";
    QString full = path + file;
    strcpy(name, QTextCodec::codecForName("gbk")->fromUnicode(full));
    playmp3(NOAH_PATH_C(name));
}

void SudokuWidget::StopMusic()
{
    if (!IsMp3OnIdle())
        StopMp3();
}

void SudokuWidget::loopMusic()
{
    musicTimer->start(178000, TRUE);
    PlayMusic("bgmusic.mp3");
}

void SudokuWidget::focusInEvent(QFocusEvent *e)
{
    if (playing)
        clock->start(1000);
    musicTimer->start(1000, TRUE);
    QWidget::focusInEvent(e);
}

void SudokuWidget::focusOutEvent(QFocusEvent *e)
{
    if (playing)
        clock->stop();
    musicTimer->stop();
    StopMusic();
    QWidget::focusOutEvent(e);
}
