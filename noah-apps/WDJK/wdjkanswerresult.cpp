#include <qmovie.h>
#include <qpixmap.h>
#include <qtimer.h>
#include "wdjkanswerresult.h"
#include "wdjkglobal.h"

QString qembed_findData(const char *name);      // wdjkfilldisplay.cpp

WDJKAnswerResult::WDJKAnswerResult(T_INFO_Type type, QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, WStyle_Customize)
{
    QString unused = "";
    m_pPicture = 0;
    m_pText = 0;
    setBackgroundPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "dialogbg.png"));
#ifdef NOAH_HOST_PORT
    QDialog::setGeometry(noahPopupRect(parent, QRect(66, 45, 188, 92)));
#else
    QDialog::setGeometry(66, 45, 188, 92);
#endif
    m_pPicture = new QLabel(this);
    m_pText = new QLabel(this);
    m_pText->setTextFormat(RichText);
    initUIForShow(type);
    QTimer *timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(procTimeOut()));
    timer->start(1000, TRUE);
}

WDJKAnswerResult::~WDJKAnswerResult()
{
    if (m_pText)
        delete m_pText;
    if (m_pPicture)
        delete m_pPicture;
}

void WDJKAnswerResult::initUIForShow(const T_INFO_Type type)
{
    QString picture;
    QString text = "";
    switch (type) {
    case INFO_RIGHT:
        picture = DATAPATH + "/pics/np1000/wdjk/" + "deco_answerright.gif";
        text = tr("答对了！");
        break;
    case INFO_WRONG:
        picture = DATAPATH + "/pics/np1000/wdjk/" + "deco_answerwrong.gif";
        text = tr("答错了！");
        break;
    default:
        return;
    }
    QMovie movie(qembed_findData(picture.latin1()));
    m_pPicture->setGeometry(20, 15, 60, 60);
    m_pPicture->setMovie(movie);
    m_pText->setGeometry(84, 32, 120, 45);
    m_pText->setBackgroundOrigin(ParentOrigin);
    m_pText->setBackgroundPixmap(*backgroundPixmap());
    m_pText->setText(text);
}

void WDJKAnswerResult::procTimeOut()
{
    emit resultClose();
    close();
}
