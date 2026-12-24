/*
 * zjgsanswerresult.cpp: ZJGSAnswerResult (see zjgsanswerresult.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <qlabel.h>
#include <qmovie.h>
#include <qpixmap.h>
#include <qtimer.h>
#include "zjgsglobal.h"
#include "zjgsanswerresult.h"

ZJGSAnswerResult::ZJGSAnswerResult(T_Dlg_Type type, int score, bool ok, QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, WStyle_Customize), m_unused(0)
{
    NOAH_VIEW_SCALED(this)
    QString s = "";
    m_score = score;
    m_ok = ok;
    m_pPicture = 0;
    m_pText = 0;
    QDialog::setGeometry(66, 65, 188, 92);
    m_pPicture = new QLabel(this);
    m_pText = new QLabel(this);
    m_pText->setTextFormat(RichText);
    QPixmap pixmap(so_qembed_findData("ar_bk.png"));
    setBackgroundPixmap(pixmap);
    initUIForShow(type);
    QTimer *timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(procTimeOut()));
    timer->start(1000, TRUE);
}

ZJGSAnswerResult::~ZJGSAnswerResult()
{
    DELETE_PTR(m_pText)
    DELETE_PTR(m_pPicture)
}

void ZJGSAnswerResult::initUIForShow(const T_Dlg_Type type)
{
    QString picture;
    QString text = "";
    switch (type) {
    case DLG_RIGHT:
        picture = "ar_right_bk.gif";
        text = tr("答案正确,<br>");
        text += tr("本题得%1分");
        text = text.arg(m_score);
        break;
    case DLG_ERROR:
        picture = "ar_error_bk.gif";
        text = tr("答案错误,<br>");
        text += tr("本题不得分");
        break;
    case DLG_PROMPT:
        picture = "ar_prompt_bk.gif";
        if (m_ok) {
            text = tr("提示一次,<br>");
            text += tr("本题扣%1分");
            text = text.arg(m_score);
        } else {
            text = tr("超过提示次数,<br>");
            text += tr("不能再提示");
        }
        break;
    case DLG_QUERY:
        picture = "ar_prompt_bk.gif";
        if (m_ok) {
            text = tr("查询一次,<br>");
            text += tr("本题扣%1分");
            text = text.arg(m_score);
        } else {
            text = tr("超过查询次数,<br>");
            text += tr("不能再查询");
        }
        break;
    case DLG_CHINESE:
        picture = "ar_prompt_bk.gif";
        if (m_ok) {
            text = tr("显示中文一次,<br>");
            text += tr("本题扣%1分");
            text = text.arg(m_score);
        } else {
            text = tr("超过查询次数,<br>");
            text += tr("不能再查询");
        }
        break;
    default:
        return;
    }
    QMovie movie(so_qembed_findData(picture));
    m_pPicture->setGeometry(20, 15, 60, 60);
    m_pPicture->setBackgroundMode(NoBackground);
    m_pPicture->setMovie(movie);
    m_pText->setGeometry(84, 32, 120, 45);
    m_pText->setBackgroundOrigin(ParentOrigin);
    m_pText->setBackgroundPixmap(*backgroundPixmap());
    qDebug(text.latin1());
    m_pText->setText(text);
}

void ZJGSAnswerResult::procTimeOut()
{
    close();
}
