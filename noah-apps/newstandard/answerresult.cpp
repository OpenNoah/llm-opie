/*
 * answerresult.cpp: NKBAnswerResult, the right/wrong box (see
 * answerresult.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qlabel.h>
#include <qmovie.h>
#include <qpixmap.h>
#include <qtimer.h>
#include "nkbglobal.h"
#include "answerresult.h"

void NKBAnswerResult::procTimeOut()
{
    close();
}

NKBAnswerResult::~NKBAnswerResult()
{
}

void NKBAnswerResult::initUIForShow()
{
    QString picture;
    QString text("");
    switch (m_result) {
    case 0:
        picture = "/pics/np1000/dict/deco_answerright.gif";
        text = tr(" 哇!太棒了");
        break;
    case 1:
        picture = "/pics/np1000/dict/deco_answerwrong.gif";
        text = tr("答错了!再想想!");
        break;
    default:
        return;
    }
    QMovie movie(Dict_qembed_findData(picture.latin1()), 1024);
    m_pPicture->setGeometry(10, 15, 60, 60);
    m_pPicture->setBackgroundMode(QWidget::NoBackground);
    m_pPicture->setMovie(movie);
    m_pText->setGeometry(72, 30, 120, 45);
    m_pText->setBackgroundOrigin(QWidget::ParentOrigin);
    m_pText->setBackgroundPixmap(*backgroundPixmap());
    m_pText->setText(text);
}

NKBAnswerResult::NKBAnswerResult(int result, int n, bool b, QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, WStyle_Customize), m_unusedD4(0)
{
    QString unused("");
    m_result = result;
    m_unusedE0 = b;
    m_unusedDC = n;
    m_pPicture = 0;
    m_pText = 0;
    setGeometry(66, 74, 188, 92);
    m_pPicture = new QLabel(this, 0, 0);
    m_pText = new QLabel(this, 0, 0);
    m_pText->setTextFormat(Qt::RichText);
    QPixmap bg(Dict_qembed_findData(QString("/pics/np1000/dict/deco_answerdialogbg.png").latin1()));
    setBackgroundPixmap(bg);
    initUIForShow();
    QTimer *timer = new QTimer(this, 0);
    connect(timer, SIGNAL(timeout()), this, SLOT(procTimeOut()));
    timer->start(1000, TRUE);
}
