#include "CCnchessView.h"
#include "Board.h"
#include "Graphic.h"

#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include <pthread.h>
#include "madplayer.h"
#include "madplayerinit.h"

extern "C" int playmp3(const char *);

CCnchessView *m_cnchessview;

void *computerTurn(void *view)
{
    ((CCnchessView *)view)->m_thinking = true;
    ((CCnchessView *)view)->OnLetComputerThink();
    ((CCnchessView *)view)->m_thinking = false;
#ifndef __mips__
    return 0;                   // not set on the device; the thread is not joined
#endif
}

CCnchessView::CCnchessView(QWidget *parent, const char *name, WFlags f)
    : QScrollView(parent, name, f)
{
    graphic.InitGraphic();
    m_pieceSelecting = NOMOVE;
    m_thinking = false;
#ifdef NOAH_HOST_PORT
    m_turnTimer = 0;
#endif
}

#ifdef NOAH_HOST_PORT
/* The host needs no thread for the computer's move, and Qt none that draws. */
void CCnchessView::timerEvent(QTimerEvent *e)
{
    if (e->timerId() != m_turnTimer) {
        QScrollView::timerEvent(e);
        return;
    }
    killTimer(m_turnTimer);
    m_turnTimer = 0;
    computerTurn(this);
}
#endif

CCnchessView::~CCnchessView()
{
}

void CCnchessView::stopMP3()
{
    StopMp3();
}

void CCnchessView::drawContents(QPainter *p, int, int, int, int)
{
    graphic.DrawBoard(p, m_Board.m_piece_interface, m_Board.m_color_interface, m_pieceSelecting);
}

void CCnchessView::contentsMousePressEvent(QMouseEvent *e)
{
    if (!bStart)
        return;
    if (!graphic.IsPtInBoard(e->pos()) || m_Board.m_gameState != HUMANTHINKING)
        return;

    short k = graphic.GetPiecePos(e->pos());
    short z = m_pieceSelecting;
    unsigned char color = m_Board.m_color_interface[k];

    if (color == m_Board.m_side_interface) {
        if (z != NOMOVE) {
            m_pieceSelecting = NOMOVE;
            RequireDrawCell(z);
        }
        m_pieceSelecting = k;
        RequireDrawCell(k);
    } else if (z != NOMOVE)
        if (m_Board.CheckLegalMove(z, k)) {
            bool humanwon = false;
            if (m_Board.UpdateNewMove(z, k))
                humanwon = true;
            m_pieceSelecting = NOMOVE;
            RequireDrawCell(z);
            RequireDrawCell(k);
            InitMp3();
            playmp3((QPEApplication::qpeDir() + "/data/cnchess/" + "luozi.mp3").latin1());
            m_Board.ChangeSide();
            if (!m_Board.IsThereLegalMove())
                humanwon = true;
            if (humanwon) {
                m_Board.m_gameState = GAMEOVER;
                QMessageBox *box = new QMessageBox(0, 0);
                box->setCaption(QTextCodec::codecForName("GBK")->toUnicode("胜败乃兵家常事"));
                box->setText(QTextCodec::codecForName("GBK")->toUnicode("大侠您棋功盖世，天下无敌"));
                box->show();
                emit stopTime();
                return;
            }
            m_Board.m_gameState = COMPUTERTHINKING;
            emit stopRedTime();
#ifdef NOAH_HOST_PORT
            if (!m_turnTimer) {
                m_thinking = true;
                m_turnTimer = startTimer(400);  // the sound of the move before
            }
            return;
#endif
            if (!m_thinking) {
                pthread_t thread;
                pthread_attr_t attr;
                pthread_attr_init(&attr);
                pthread_attr_setscope(&attr, PTHREAD_SCOPE_SYSTEM);
                pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
                pthread_create(&thread, &attr, computerTurn, this);
            }
        }
}

void CCnchessView::RequireDrawCell(short pos)
{
    QRect rect = graphic.GetPieceRect(pos);
    repaintContents(rect.left(), rect.top(), rect.right() - rect.left(), rect.bottom() - rect.top(), false);
}

/* Runs in the thread of computerTurn(), with all its drawing */
void CCnchessView::OnLetComputerThink()
{
    if (m_Board.m_gameState == GAMEOVER)
        return;

    m_Board.ComputerThink();
    short z = m_Board.m_newmove.from;
    short k = m_Board.m_newmove.dest;

    bool compwon = false;
    if (m_Board.UpdateNewMove(z, k))
        compwon = true;
    RequireDrawCell(z);
    RequireDrawCell(k);
    playmp3((QPEApplication::qpeDir() + "/data/cnchess/" + "luozi.mp3").latin1());
    QTimer::singleShot(1000, this, SLOT(stopMP3()));
    m_Board.ChangeSide();
    if (!m_Board.IsThereLegalMove())
        compwon = true;
    if (compwon) {
        m_Board.m_gameState = GAMEOVER;
        QMessageBox *box = new QMessageBox(0, 0);
        box->setCaption(QTextCodec::codecForName("GBK")->toUnicode("胜败乃兵家常事"));
        box->setText(QTextCodec::codecForName("GBK")->toUnicode("大侠输，大侠请重新来过吧"));
        box->show();
        emit stopTime();
        return;
    }
    m_Board.m_gameState = HUMANTHINKING;
    emit stopBlackTime();
}
