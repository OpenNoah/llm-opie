/*
 * studyanswerresult.cpp: see studyanswerresult.h. Reconstructed from the
 * vendor library (NP1501, g++ 4.1.2).
 */
#include <qlabel.h>
#include <qmovie.h>
#include <qpixmap.h>
#include <qtimer.h>
#include "studyanswerresult.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif
#include "nmcommonwidget.h"

StudyAnswerResult::StudyAnswerResult(int result, int seconds, bool flag, QWidget *parent,
                                     const char *name)
    : NMQDialog(parent, name, TRUE, WStyle_Customize), m_unused(0)
{
    QString s("");                      /* Vendor quirk: not used */
    m_result = result;
    m_seconds = seconds;
    m_flag = flag;
    m_picture = 0;
    m_text = 0;
    setGeometry(66, 74, 188, 92);
#ifdef NOAH_HOST_RESIZE
    move(noahPopupPos(0, 66, 74));
#endif
    m_picture = new QLabel(this);
    m_picture->setGeometry(10, 15, 60, 60);
    m_picture->setFixedSize(60, 60);
    m_picture->setFrameStyle(QFrame::Plain);
    m_text = new QLabel(this);
    m_text->setTextFormat(RichText);
    QPixmap background(Dict_qembed_findData(
        QString("/pics/np1000/dict/deco_answerdialogbg.png").latin1()));
    setBackgroundPixmap(background);
    initUIForShow();
    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(procTimeOut()));
    m_timer->start(1000, TRUE);
}

StudyAnswerResult::~StudyAnswerResult()
{
}

void StudyAnswerResult::initUIForShow()
{
    QString picture;
    QString text("");
    switch (m_result) {
    case Right:
        picture = "/pics/np1000/dict/deco_answerright.gif";
        text = tr(" \xcd\xdb!\xcc\xab\xb0\xf4\xc1\xcb");      /* 哇!太棒了 (great) */
        break;
    case Wrong:
        picture = "/pics/np1000/dict/deco_answerwrong.gif";
        text = tr("\xb4\xf0\xb4\xed\xc1\xcb!\xd4\xd9\xcf\xeb\xcf\xeb!");  /* 答错了!再想想! (wrong, think again) */
        break;
    default:
        return;
    }
    QMovie movie(Dict_qembed_findData(picture.latin1()));
    m_picture->setMovie(movie);
    m_text->setGeometry(72, 30, 120, 45);
    m_text->setBackgroundOrigin(ParentOrigin);
    m_text->setBackgroundPixmap(*backgroundPixmap());
    m_text->setText(text);
}

void StudyAnswerResult::procTimeOut()
{
    close();
}
